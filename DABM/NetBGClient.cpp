#include "stdafx.h"
#include "DABM.h"
#include "NetBGClient.h"

CNetBGClient::CNetBGClient()
{
	fnShowMessage = NULL;
	m_hNetEvent = NULL;
	m_Client = nullptr;
	m_ClientType = 0;
	m_usPort = 9527;
	m_nPackHeadFlag = 0x169;
	m_EndChar = _T("");
	m_strRemoteAddress = _T("127.0.0.1");
	m_NetCmd.evt = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_NetCmd.bEnableRev = 1;
	m_NetCmd.nIndex = 0;
	nCurCodePage = CP_ACP;
}


BOOL CNetBGClient::Init(LPCTSTR lpszRemoteAddress, USHORT usPort, UINT nDevId , BYTE bClientType)
{
	Close();
	m_NetCmd.nId = nDevId;
	m_ClientType = bClientType;
	m_strRemoteAddress = lpszRemoteAddress;
	m_strRemoteAddress.Remove(' ');
	m_usPort = usPort;
	if (bClientType&0x0f)
	{
		ITcpPackClient* p=HP_Create_TcpPackClient(this);
		m_Client = ITcpPackClient::ToS(p);
		p->SetMaxPackSize(0x01FFF);
		p->SetPackHeaderFlag(m_nPackHeadFlag);
	}
	else
	{
		ITcpPullClient* p = HP_Create_TcpPullClient(this);
		m_Client = ITcpPullClient::ToS(p);
	}
	m_Client->SetNoDelay(TRUE);
	if (!m_Client->Start(lpszRemoteAddress, usPort))
	{
		CString str;
		str.Format(_T("初始化链接:%s,端口：%d失败"), lpszRemoteAddress, usPort);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 2);
	}
	return TRUE;
}

BOOL CNetBGClient::Close()
{
	if (m_Client)
	{
		m_Client->Stop();
		if (m_ClientType & 0x0f)
		{
			ITcpPackClient* p = ITcpPackClient::FromS(m_Client);
			HP_Destroy_TcpPackClient(p);
		}
		else
		{
			ITcpPullClient* p = ITcpPullClient::FromS(m_Client);
			HP_Destroy_TcpPullClient(p);
		}
		m_Client = nullptr;
	}
	ResetEvent(m_NetCmd.evt);
	return TRUE;
}

BOOL CNetBGClient::SetDevId(UINT nDevId)
{

	CString str;
	m_NetCmd.nId = nDevId;
	str.Format(_T("CLIENT%d"),nDevId);
	return SendMsg(str);
}

BYTE CNetBGClient::GetClientState()
{
	if (m_Client)
		return m_Client->GetState();
	return SS_STOPPED;
}

CNetBGClient::~CNetBGClient()
{
	fnShowMessage = NULL;
	fnUpdateNetsts = NULL;
	Close();
	CloseHandle(m_NetCmd.evt);
}

EnHandleResult CNetBGClient::OnSend(ITcpClient* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
{
	vector<BYTE> p;
	BYTE* pBody = (BYTE*)pData;
	CString str;
	if (m_ClientType & 0x0f)
	{
		pBody += 4;
		iLength -= 4;
	}
	p.assign(pBody, pBody + iLength);
	p.push_back(0);
	CString Cmd_str;
	Cmd_str = CA2T((LPCSTR)p.data());
	str.Format(_T("发送至服务编号:%ld,长度：%ld,内容: %s"), dwConnID, iLength, Cmd_str);
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 3);
	return HR_OK;
}

EnHandleResult CNetBGClient::OnReceive(ITcpClient* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
{
	if (!(m_ClientType & 0x0f))
		return HR_OK;
	CString str;
	CString Cmd_str;
	vector<BYTE> buffer(pData, pData+ iLength);
	buffer.push_back(0);
	iLength = 1;
	for (vector<BYTE>::iterator iter = find(buffer.begin(), buffer.end(), 0x0); iter != buffer.end();iter = find(buffer.begin(), buffer.end(), 0x00))
	{
		if (iter == buffer.begin()) {
			while ((++iter) != buffer.end() && (*iter == 0)) {}
			buffer.erase(buffer.begin(), iter);
			continue;
		}
		Cmd_str = CA2T((LPCSTR)((LPCSTR)buffer.data()));
		str.Format(_T("接收自服务编号:%llu,长度：%ld,内容%d: %s"), dwConnID, Cmd_str.GetLength(), iLength++,Cmd_str);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 3);
		DealPacket(pSender, dwConnID, Cmd_str);
		buffer.erase(buffer.begin(), iter + 1);
	}
	return HR_OK;
}

EnHandleResult CNetBGClient::OnReceive(ITcpClient* pSender, CONNID dwConnID, int iLength)
{
	if (m_ClientType & 0x0f)
		return HR_OK;

	ITcpPullClient* pClient = ITcpPullClient::FromS(pSender);
	vector<BYTE> buffer(iLength+1,0);
	EnFetchResult result = pClient->Fetch( buffer.data(), iLength);
	int nClientId(0);
	CString strRec;
	CString str;
	CString EndChar;
	static CString Cmd_str(_T(""));
	if (result == FR_OK)
	{
		int nSeg = 1;
		for (vector<BYTE>::iterator iter= find(buffer.begin(), buffer.end(), 0x0); iter!=buffer.end(); iter = find(buffer.begin(), buffer.end(), 0x00))
		{
			if (iter == buffer.begin()) {
				while ((++iter) != buffer.end() && (*iter == 0)){}
				buffer.erase(buffer.begin(), iter);
				continue;
			}
			strRec = CA2T((LPCSTR)((LPCSTR)buffer.data()));
			str.Format(_T("接收自服务编号:%llu,长度：%ld,内容%d: %s"), dwConnID, strRec.GetLength(), nSeg++, strRec);
			if (fnShowMessage)
				fnShowMessage(str, TRUE, 3);
			if (!m_EndChar.IsEmpty())
			{
				EndChar = m_EndChar;
				Cmd_str += strRec;
				int EndCharsize = EndChar.GetLength();
				for (nClientId = Cmd_str.Find(EndChar, 0); nClientId != -1; nClientId = Cmd_str.Find(EndChar, 0))
				{
					if(nClientId>0)
						DealPacket(pSender, dwConnID, Cmd_str.Left(nClientId));
					Cmd_str.Delete(0, nClientId+ EndCharsize);
				}
			}
			else
				DealPacket(pSender, dwConnID, strRec);
			buffer.erase(buffer.begin(), iter+1);
		}
	}
	return HR_OK;
}

EnHandleResult CNetBGClient::OnClose(ITcpClient* pSender, CONNID dwConnID, EnSocketOperation enOperation, int iErrorCode)
{
	CString str;
	CString str2;
	CString str3;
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
	str3 = pSender->GetLastErrorDesc();

	if (iErrorCode != SE_OK)
		str.Format(_T("<连接标识服务编号:%llu异常断开,操作:%s%s异常码：%d>"), dwConnID, str2, str3,iErrorCode);
	else
		str.Format(_T("<连接标识服务编号:%llu断开>"), dwConnID);
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 5);
	if (fnUpdateNetsts)
		fnUpdateNetsts(0);
	return HR_OK;
}

EnHandleResult CNetBGClient::OnConnect(ITcpClient* pSender, CONNID dwConnID)
{
	CString str;
	TCHAR szAddress[50];
	int iAddressLen = sizeof(szAddress) / sizeof(TCHAR);
	USHORT usPort;
	pSender->GetRemoteHost(szAddress, iAddressLen, usPort);
	str.Format(_T("已连接服务端:%llu：%s"), dwConnID, szAddress);
	if (fnShowMessage)
		fnShowMessage(str, TRUE, 3);
	if (fnUpdateNetsts) 
		fnUpdateNetsts(1);
	return HR_OK;
}

BOOL CNetBGClient::IsConnect()
{
	if (m_Client)
		return m_Client->IsConnected();
	return FALSE;
}

BOOL CNetBGClient::ReConnect()
{
	if (IsConnect())
		return TRUE;
	return m_Client->Start(m_strRemoteAddress, m_usPort);
}

void CNetBGClient::SetTcpPackHeadFlag(UINT nFlag)
{
	m_nPackHeadFlag = nFlag;
	if ((m_ClientType & 0x0f )&&m_Client)
	{
		ITcpPackClient* p = ITcpPackClient::FromS(m_Client);
		p->SetPackHeaderFlag(m_nPackHeadFlag);
	}
}

BOOL CNetBGClient::SendMsg(CString strMsg, UINT nConvertCodePage)
{
	if (!m_Client)
		return FALSE;
	CStringA desc = CT2A((LPCTSTR)strMsg, nConvertCodePage);
	nCurCodePage = nConvertCodePage;
	desc += m_EndChar;
	int desc_len = (int)strlen(desc) ;
	if (m_EndChar.IsEmpty())
		desc_len += 1;
	if (m_NetCmd.evt)
		ResetEvent(m_NetCmd.evt);
	return m_Client->Send((BYTE*)(LPCSTR)desc, desc_len);
}

BOOL CNetBGClient::DealPacket(ITcpClient* pSender, CONNID dwConnID, LPCTSTR lpszMsg)
{
	int nClientId(0);
	CString str;
	CString Cmd_str(lpszMsg);
	if (Cmd_str.Left(3) == _T("Who"))
	{
		SetDevId(m_NetCmd.nId);
	}
	else	if (Cmd_str.Left(10) == _T("Missing ID"))
	{
		str = _T("设备号未表明");
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 1);
	}
	else	if (Cmd_str.Left(13) == _T("Duplicated ID"))
	{
		str.Format(_T("设备号:%d已占用"), m_NetCmd.nId);
		if (fnShowMessage)
			fnShowMessage(str, TRUE, 2);
	}
	if (m_NetCmd.bEnableRev)
	{
		m_NetCmd.nIndex++;
		m_NetCmd.buffer.enqueue(Cmd_str);
		if (m_NetCmd.evt)
			SetEvent(m_NetCmd.evt);
	}
	if(m_hNetEvent)
		SetEvent(m_hNetEvent);
	return 1;
}

void CNetBGClient::DisConnect()
{
	if (m_Client)
		m_Client->Stop();
}
