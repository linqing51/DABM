#include "stdafx.h"
#include "DABM.h"
#include "NetBGServer.h"


CNetBGServer::CNetBGServer()
{
	fnShowMessage = NULL;
	m_Server = nullptr;
	m_ServerType = 0;
	m_nPackHeadFlag = 0x169;
	m_EndChar = _T("");
	nCurCodePage = CP_ACP;
}

CNetBGServer::~CNetBGServer()
{
	fnShowMessage = NULL;
	Close();
}

BOOL CNetBGServer::Init(LPCTSTR lpszAddress, USHORT usPort, BYTE bServerType /*= 0*/)
{
	Close();
	m_ServerType = bServerType;
	if (bServerType&0x0f)
	{
		ITcpPackServer* p = HP_Create_TcpPackServer(this);
		m_Server = ITcpPackServer::ToS(p);
		p->SetMaxPackSize(0x01FFF);
		p->SetPackHeaderFlag(m_nPackHeadFlag);
	}
	else
	{
		ITcpPullServer* p = HP_Create_TcpPullServer(this);
		m_Server = ITcpPullServer::ToS(p);
	}
	m_Server->SetSendPolicy(SP_DIRECT);
	m_Server->SetNoDelay(TRUE);
	return m_Server->Start(lpszAddress, usPort);
}

BOOL CNetBGServer::Close()
{
	if (m_Server)
	{
		m_Server->Stop();
		if (m_ServerType & 0x0f)
		{
			ITcpPackServer* p = ITcpPackServer::FromS(m_Server);
			HP_Destroy_TcpPackServer(p);
		} 
		else
		{
			ITcpPullServer* p = ITcpPullServer::FromS(m_Server);
			HP_Destroy_TcpPullServer(p);
		}
		m_Server = nullptr;
	}
	return TRUE;
}

BYTE CNetBGServer::GetServerState()
{
	if (m_Server)
		return m_Server->GetState();
	return SS_STOPPED;
}

BOOL CNetBGServer::IsConnect(CONNID dwConnID)
{
	if (m_Server)
		return m_Server->IsConnected(dwConnID);
	return FALSE;
	std::vector<CONNID> ids;
	DWORD num(0);
	num=m_Server->GetConnectionCount();
	if (!num)
		return FALSE;
	ids.resize(num);
	m_Server->GetAllConnectionIDs(ids.data(), num);
	vector<CONNID>::iterator it = std::find(ids.begin(), ids.end(), dwConnID);
	if (it == ids.end())
		return FALSE;
	return TRUE;
}

BOOL CNetBGServer::GetConnectNum()
{
	if (m_Server)
		return m_Server->GetConnectionCount();
	return 0;
}

void CNetBGServer::SetTcpPackHeadFlag(UINT nFlag)
{
	m_nPackHeadFlag = nFlag;
	if ((m_ServerType & 0x0f )&&m_Server)
	{
		ITcpPackServer* p = ITcpPackServer::FromS(m_Server);
		p->SetPackHeaderFlag(m_nPackHeadFlag);
	}
}

void CNetBGServer::DisConnect(CONNID dwConnID)
{
	if (m_Server)
		m_Server->Disconnect(dwConnID);
}

BOOL CNetBGServer::SendMsg(CONNID dwConnID, CString strMsg, UINT nConvertCodePage)
{
	if (!m_Server)
		return FALSE;
	CStringA desc = CT2A((LPCTSTR)strMsg, nConvertCodePage);
	desc += m_EndChar;
	int desc_len = (int)strlen(desc);
	if (m_EndChar.IsEmpty())
		desc_len += 1;
	nCurCodePage = nConvertCodePage;
	return m_Server->Send(dwConnID, (BYTE*)(LPCSTR)desc, desc_len);
}

BOOL CNetBGServer::SendDevMsg(UINT DevID, CString strMsg, UINT nConvertCodePage)
{
	if (m_NetCmd[DevID].nId == -1)
		return FALSE;
	return SendMsg(m_NetCmd[DevID].nId,strMsg, nConvertCodePage);
}

BOOL CNetBGServer::DealPacket(ITcpServer * pSender, CONNID dwConnID, LPCTSTR lpszMsg)
{
	int nClientId(0);
	CString str;
	CString Cmd_str(lpszMsg);
	PVOID pnID = 0;
	if ((m_ServerType&0xf0)&&(Cmd_str.Left(6) == _T("CLIENT")))
	{
		Cmd_str.Delete(0, 6);
		Cmd_str.TrimLeft(_T(":"));
		if (AfxExtractSubString(str, Cmd_str, 0, ',')&& (!str.IsEmpty()))//','
		{
			nClientId = STR_INT(str);
			if(!(m_NetCmd[nClientId].nId ^ dwConnID))
				return HR_OK;

			if (m_NetCmd[nClientId].nId!=-1)
			{
				str.Format(_T("冲突：已存在设备:%d"), nClientId);
				if (fnShowMessage)
					fnShowMessage(str, TRUE, 2);
				SendMsg(dwConnID, _T("Duplicated ID"));
				return HR_OK;
			}
			pnID = (PVOID*)nClientId;
			m_NetCmd[nClientId].nId = dwConnID;
			m_NetCmd[nClientId].nDevType = 0;
			if (AfxExtractSubString(str, Cmd_str, 2, ','))//','
			{
				if (str.IsEmpty())
				{
					str.Format(_T("设备:%d,名称未表明"), nClientId+1);
					if (fnShowMessage)
						fnShowMessage(str, TRUE, 1);
					m_NetCmd[nClientId].name = _T("");
				}
				else
					m_NetCmd[nClientId].name = str;
			}
			str.Format(_T("设备:%d已连接"), nClientId+1);
			if (fnShowMessage)
				fnShowMessage(str, TRUE, 3);
			pSender->SetConnectionExtra(dwConnID, (PVOID)nClientId);
			if (!m_NetCmd[nClientId].evt)
				m_NetCmd[nClientId].evt=CreateEventW(NULL,FALSE,FALSE,NULL);
			SendMsg(dwConnID, _T("Acceptable ID"));
			m_NetCmd[nClientId].bEnableRev = 1;
			return 1;
		}
		str.Format(_T("客户编号:%d设备标识号未表明"), dwConnID);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 1);
		SendMsg(dwConnID, _T("Missing ID"));
		return 0;
	}
	else
	{
		pSender->GetConnectionExtra(dwConnID, (PVOID*)&pnID);
		int nID = (int)pnID;
		auto& context = m_NetCmd[nID];
		if (context.bEnableRev)
		{
			context.nIndex++;
			context.buffer.enqueue(Cmd_str);
			if (context.evt)
				SetEvent(context.evt);
		}
		SetEvent(theApp.m_hNetEvent);
/*		str.Format(_T("接收客户端:%d,消息内容: %s"), nID, Cmd_str);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 5);
*/	}
	return 1;
}

EnHandleResult CNetBGServer::OnPrepareListen(ITcpServer* pSender, SOCKET soListen)
{
	return HR_OK;
}

EnHandleResult CNetBGServer::OnShutdown(ITcpServer* pSender)
{
	return HR_OK;
}

EnHandleResult CNetBGServer::OnAccept(ITcpServer* pSender, CONNID dwConnID, UINT_PTR soClient)
{
	CString str;
	TCHAR szAddress[50];
	int iAddressLen = sizeof(szAddress) / sizeof(TCHAR);
	USHORT usPort;
	pSender->GetRemoteAddress(dwConnID, szAddress, iAddressLen, usPort);
	str.Format(_T("客户设备%llu：%s已连接"), dwConnID, szAddress);
	if (m_ServerType & 0xf0)
	{

		SendMsg(dwConnID, _T("Who"));
		str+=_T(",等待其表明身份标识");
	}
	else
	{
		int nClientId(m_NetCmd.size());
		for (auto&context: m_NetCmd)
		{
			if (context.second.nId == -1)
			{
				nClientId = context.first;
				break;
			}
		}
		m_NetCmd[nClientId].nId = dwConnID;
		m_NetCmd[nClientId].nDevType = 0;
		m_NetCmd[nClientId].nIndex = 0;
		m_NetCmd[nClientId].bEnableRev = 1;
		pSender->SetConnectionExtra(dwConnID, (PVOID)nClientId);
		if (!m_NetCmd[nClientId].evt)
			m_NetCmd[nClientId].evt = CreateEventW(NULL, FALSE, FALSE, NULL);

	}
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 5);
	return HR_OK;
}

EnHandleResult CNetBGServer::OnReceive(ITcpServer* pSender, CONNID dwConnID, int iLength)
{
	if (m_ServerType & 0x0f)
		return HR_OK;
	 
	ITcpPullServer* pServer = ITcpPullServer::FromS(pSender);
	vector<BYTE> buffer(iLength + 1, 0);
	EnFetchResult result = pServer->Fetch(dwConnID, buffer.data(), iLength);
	int nClientId(0);
	CString strRec;
	CString str;
	CString EndChar;
	static CString Cmd_str(_T(""));
	if (result == FR_OK)
	{
		int nSeg = 1;
		for (vector<BYTE>::iterator iter = find(buffer.begin(), buffer.end(), 0x0); iter != buffer.end(); iter = find(buffer.begin(), buffer.end(), 0x00))
		{
			if (iter == buffer.begin()) {
				while ((++iter) != buffer.end() && (*iter == 0)){}
				buffer.erase(buffer.begin(), iter);
				continue;
			}
			strRec = CA2T((LPCSTR)((LPCSTR)buffer.data()));
			str.Format(_T("接收自客户编号:%llu,长度：%ld,内容%d: %s"), dwConnID, strRec.GetLength(), nSeg++, strRec);
			if (fnShowMessage)
				fnShowMessage(str, TRUE, 3);
			if (!m_EndChar.IsEmpty())
			{
				EndChar = m_EndChar;
				Cmd_str += strRec;
				int EndCharsize = EndChar.GetLength();
				for (nClientId = Cmd_str.Find(EndChar, 0); nClientId != -1; nClientId = Cmd_str.Find(EndChar, 0))
				{
					if (nClientId > 0)
						DealPacket(pSender, dwConnID, Cmd_str.Left(nClientId));
					Cmd_str.Delete(0, nClientId + EndCharsize);
				}
			}
			else
				DealPacket(pSender, dwConnID, strRec);
			buffer.erase(buffer.begin(), iter + 1);
		}
	}
	return HR_OK;
}

EnHandleResult CNetBGServer::OnReceive(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
{
	if (!(m_ServerType & 0x0f))
		return HR_OK;
	CString str;
	CString Cmd_str;
	vector<BYTE> buffer(pData, pData + iLength);
	buffer.push_back(0);
	iLength = 1;
	for (vector<BYTE>::iterator iter = find(buffer.begin(), buffer.end(), 0x0); iter != buffer.end(); iter = find(buffer.begin(), buffer.end(), 0x00))
	{
		if (iter == buffer.begin()) {
			while ((++iter) != buffer.end() && (*iter == 0)) {}
			buffer.erase(buffer.begin(), iter);
			continue;
		}
		Cmd_str = CA2T((LPCSTR)((LPCSTR)buffer.data()));
		str.Format(_T("接收自客户编号:%llu,长度：%ld,内容%d: %s"), dwConnID, Cmd_str.GetLength(), iLength++, Cmd_str);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 3);
		DealPacket(pSender, dwConnID, Cmd_str);
		buffer.erase(buffer.begin(), iter + 1);
	}
	return HR_OK;
}

EnHandleResult CNetBGServer::OnSend(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
{
	vector<BYTE> p;
	BYTE* pBody = (BYTE*)pData;
	CString str;
	if (m_ServerType & 0x0f)
	{
		pBody += 4;
		iLength -=4;
	}
	p.assign(pBody, pBody+ iLength);
	p.push_back(0);
	CString Cmd_str;
	Cmd_str = CA2T((LPCSTR)p.data(), CP_UTF8/* nCurCodePage*/);
	str.Format(_T("发送至客户编号:%d,长度：%d,内容: %s"), dwConnID, iLength, Cmd_str);
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 3);
	return HR_OK;
}

EnHandleResult CNetBGServer::OnClose(ITcpServer* pSender, CONNID dwConnID, EnSocketOperation enOperation, int iErrorCode)
{
	CString str;
	CString str2;
	TCHAR str3[256] = {0};
	switch (enOperation)
	{
	case SO_UNKNOWN:
		str2 = _T("未知");
		break;
	case SO_ACCEPT:
		str2 = _T("接受连接");
		break;
	case SO_CONNECT:
		str2 = _T("连接");
		break;
	case SO_SEND:
		str2 = _T("发送");
		break;
	case SO_RECEIVE:
		str2 = _T("接收");
		break;
	case SO_CLOSE:
		str2 = _T("关闭");
		break;
	}
//	_wcserror_s(str3,iErrorCode);
	if (iErrorCode != SE_OK)
		str.Format(_T("<连接标识客户编号:%ld异常断开,操作:%s%s异常码：%d>"), dwConnID, str2, str3, iErrorCode);
	else
		str.Format(_T("<连接标识客户编号:%ld断开>"), dwConnID);
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 5);
	PVOID pnID = 0;
	pSender->GetConnectionExtra(dwConnID, (PVOID*)&pnID);
	m_NetCmd[(int)pnID].nId=-1;
	return HR_OK;
}
