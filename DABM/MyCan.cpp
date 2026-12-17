#include "stdafx.h"
#include "MyCan.h"
#include "AdvCanIO.h"


CMyCan::CMyCan()
{
	m_hShutdownEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hCanRecvEvent = CreateEventW(NULL, TRUE, TRUE, NULL);
}


CMyCan::~CMyCan()
{
	Close();
}

BOOL CMyCan::Close()
{
	if (m_hShutdownEvent != NULL)
		SetEvent(m_hShutdownEvent);

	acCanClose(m_hDevice);
	m_hDevice = INVALID_HANDLE_VALUE;
	return 1;
}

BOOL CMyCan::CloseConect(UINT nConnectId)
{
	return TRUE;
}

int CMyCan::GetConectID()
{
	return m_nConnectId;
}

BOOL CMyCan::StartMonitoring(BOOL bStart)
{
	if (m_hDevice == INVALID_HANDLE_VALUE || m_hDevice == NULL)
		return 0;
	CString str;
	if (bStart)
	{
		if (m_bThreadAlive)
			return 1;
		CWinThread* pThread(NULL);
		pThread=AfxBeginThread(CommThread,this);
		if (!pThread)
		{
			if (ShowMessage)
				ShowMessage(_T("后台CAN监控线程启动失败"), TRUE, 5);
			return 0;
		}
	}else
		SetEvent(m_hShutdownEvent);
	return 1;
}

UINT CMyCan::CommThread(LPVOID pParam)
{
	CMyCan* pCan = (CMyCan*)pParam;
	if (!pCan)
		return 0;
	pCan->m_bThreadAlive = TRUE;
	DWORD	ReceiveFlag = 0;
	DWORD   CobId = 0;
	DWORD	Length = 0;
	BYTE	Data[8];
	DWORD	dwRead = 0;
	CString strTemp, str;
	int     ret;
	BYTE	byBuf[100];
	OVERLAPPED ov;
	std::map<UINT, UINT>::iterator it;
	while (WAIT_TIMEOUT==::WaitForSingleObject(pCan->m_hShutdownEvent,1))
	{
		strTemp = _T("");
		ZeroMemory(byBuf, 100);
		IcanMsg *pBuf = (IcanMsg *)byBuf;
		memset(&ov, 0, sizeof(OVERLAPPED));
		ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
		ret = acCanRead(pCan->m_hDevice, pBuf, 1, &dwRead, &ov);
		CloseHandle(ov.hEvent);
		if (ret == SUCCESS || ret == TIME_OUT)
		{
			SetEvent(pCan->m_hCanRecvEvent);
			TraceMsg(_T("SetEvent:%d \r\n"), pBuf->data[1]);
			if (ret == TIME_OUT)
			{
				pCan->m_nRcvTimeOut++;
			}

			if (pBuf->id != ERRORID)
				pCan->m_nRcvNum += dwRead;
		}
		else {
			continue;
		}
		if (dwRead > 0)
		{
			ReceiveFlag = pBuf->flags;
			CobId = pBuf->id;
			if (ReceiveFlag & MSG_RTR) {
				Length = 0;
				ZeroMemory(Data, 8);
			}
			else {
				Length = pBuf->length;
				memcpy(Data, pBuf->data, 8);
			}

			if (ReceiveFlag & MSG_EXT)
				strTemp += " EFF";
			else
				strTemp += " SFF";
			if (ReceiveFlag & MSG_RTR)
				strTemp += "|RTR";
			if (ReceiveFlag & MSG_SELF)
				strTemp += "|SELF";

			if (ReceiveFlag & MSG_BOVR)
			{
				pCan->m_nBOverRun++;
				strTemp += "Buffer overrun error";
			}
			if (ReceiveFlag & MSG_OVR)
			{
				pCan->m_nOverRun++;
				strTemp += "Fifo overrun error";
			}
			if (ReceiveFlag & MSG_BUSOFF)
			{
				pCan->m_nBusOff++;
				strTemp += "Bus off error";
			}
			if (ReceiveFlag & MSG_PASSIVE)
			{
				strTemp += "Passive error";
				pCan->m_nPassive++;
			}

			if (CobId != ERRORID)
			{
				pCan->m_nConnectId = CobId;
				if (pCan->DealPacket)
				{
// 					pCan->cs.Lock();
					pCan->DealPacket(pBuf);
// 					pCan->cs.Unlock();
				}
			}
		}
	}
	pCan->m_bThreadAlive = FALSE;
	return 0;
}

BOOL CMyCan::Init(HWND pPortOwner, CString Connect_str)
{
	TCHAR  PortName[50] = _T("CAN1");		// portnumber
	UINT  baud = 500;			// baudrate
	BYTE  nFilterMode = 1;		// 1:single 0:dual
	UINT  ReadTimeout = 500;		// 
	UINT  WriteTimeout = 11;		// 

	int Ret;
	CString str;
	if (AfxExtractSubString(str, Connect_str, 0, ','))//','
	{
		if (!str.IsEmpty())
			_tcsncpy_s(PortName, _countof(PortName), str, _TRUNCATE);
	}
	if (AfxExtractSubString(str, Connect_str, 1, ','))//','
	{
		if (!str.IsEmpty())
			baud = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 2, ','))//','
	{
		if (!str.IsEmpty())
			nFilterMode = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 3, ','))//','
	{
		if (!str.IsEmpty())
			ReadTimeout = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 4, ','))//','
	{
		if (!str.IsEmpty())
			WriteTimeout = STR_INT(str);
	}
	if (WriteTimeout < 10)
		WriteTimeout = 10;
	if (ReadTimeout < 10)
		ReadTimeout = 10;

	m_hDevice= acCanOpen(PortName,0);
	if (m_hDevice == INVALID_HANDLE_VALUE || m_hDevice == NULL)
	{
		if (ShowMessage)
		{
			str.Format(_T("%s打开错误"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acEnterResetMode(m_hDevice);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Enter reset mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	//set param
	Ret = acSetBaud(m_hDevice, baud);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Baud Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acSetAcceptanceFilter(m_hDevice, 0xffffffff, 0xffffffff);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set AccetpanceCode and AcceptanceMask Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetListenOnlyMode(m_hDevice, 0);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Listen Mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetSelfReception(m_hDevice, 0);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Self Reception Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acSetAcceptanceFilterMode(m_hDevice, nFilterMode);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Accetpance filter mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetTimeOut(m_hDevice, ReadTimeout, WriteTimeout);               //Set time out
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set TimeOut Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acEnterWorkMode(m_hDevice);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Enter work mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	return 1;
}

BOOL CMyCan::Init(HWND pPortOwner, UINT nPortnr, UINT baud, UINT nFilterMode, UINT ReadTimeout,UINT  WriteTimeout)
{
	if (baud == 0)
		baud = 500;
	if (nFilterMode >>1)
		nFilterMode = 1;
	if (WriteTimeout < 10)
		WriteTimeout = 10;
	if (ReadTimeout < 10)
		ReadTimeout = 10;
	int Ret;
	CString str;
	TCHAR  PortName[50];
	ZeroMemory(PortName, sizeof(PortName));
	str.Format(_T("CAN%d"), nPortnr);
	_tcsncpy_s(PortName, _countof(PortName), str, _TRUNCATE);

	m_hDevice = acCanOpen(PortName, 0);
	if (m_hDevice == INVALID_HANDLE_VALUE || m_hDevice == NULL)
	{
		if (ShowMessage)
		{
			str.Format(_T("%s打开错误"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acEnterResetMode(m_hDevice);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Enter reset mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	//set param
	Ret = acSetBaud(m_hDevice, baud);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Baud Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acSetAcceptanceFilter(m_hDevice, 0xffffffff, 0xffffffff);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set AccetpanceCode and AcceptanceMask Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetListenOnlyMode(m_hDevice, 0);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Listen Mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetSelfReception(m_hDevice, 0);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Self Reception Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}

	Ret = acSetAcceptanceFilterMode(m_hDevice, nFilterMode);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set Accetpance filter mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acSetTimeOut(m_hDevice, ReadTimeout, WriteTimeout);               //Set time out
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Set TimeOut Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	Ret = acEnterWorkMode(m_hDevice);
	if (Ret < 0)
	{
		acCanClose(m_hDevice);
		m_hDevice = INVALID_HANDLE_VALUE;
		if (ShowMessage)
		{
			str.Format(_T("%s Enter work mode Error"), PortName);
			ShowMessage(str, TRUE, 5);
		}
		return FALSE;
	}
	return 1;
}

BOOL CMyCan::IsConect(UINT nConnectId)
{
	return m_nConnectId;
}

BOOL CMyCan::Send(UINT nConnectId, CString Data_str)
{
	CStringA szCmdCode;
	szCmdCode = Data_str;
	IcanMsg tx;
	ULONG   ulWritten;
	ZeroMemory(tx.data, 8);
	for (int i = 0; i < (Data_str.GetLength()>>1); i++)
		tx.data[i] = strtol(szCmdCode.Mid(i * 2, 2), NULL, 16);

	tx.flags = 0;
	tx.id = nConnectId;
	tx.length = 8;
	OVERLAPPED ov;
	memset(&ov, 0, sizeof(OVERLAPPED));
	ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	cs.Lock();
	ulWritten = m_Watch.GetTimeSpan()*0.001 + ZERO_FL;
	if (ulWritten < m_nMinSendIntervalTime)
		::WaitForSingleObject(m_hShutdownEvent, m_nMinSendIntervalTime - ulWritten);
	int ret = acCanWrite(m_hDevice, &tx, 1, &ulWritten, &ov);
	CloseHandle(ov.hEvent);
	cs.Unlock();
	if (ret == SUCCESS || ret == TIME_OUT)
	{
		if (ret == TIME_OUT)
			m_nSendTimeOut++;
		m_nSendNum += ulWritten;
	}
	return ret;
}

BOOL CMyCan::Send(UINT nConnectId, LPBYTE buffer, int len)
{
	IcanMsg tx;
	ULONG   uldelay;
	ULONG   ulWritten;
	ZeroMemory(tx.data, 8);
	memcpy(tx.data, buffer, 8);

	tx.flags = 0;
	tx.id = nConnectId;
	tx.length = 8;
	OVERLAPPED ov;
	memset(&ov, 0, sizeof(OVERLAPPED));
	ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	cs.Lock();
	uldelay = m_Watch.GetTimeSpan()*0.001+ZERO_FL;
	if (uldelay<m_nMinSendIntervalTime)
		::WaitForSingleObject(m_hShutdownEvent, m_nMinSendIntervalTime - uldelay);
	int ret = acCanWrite(m_hDevice, &tx, 1, &ulWritten, &ov);
	uldelay += m_Watch.GetTimeSpan()*0.001 + ZERO_FL;
	CloseHandle(ov.hEvent);
	cs.Unlock();
	if (ret == SUCCESS || ret == TIME_OUT)
	{
		if (ret == TIME_OUT)
			m_nSendTimeOut++;
		m_nSendNum += ulWritten;
		if (ShowMessage)
		{
			CString str;
			str.Format(_T("第%d次发送间隔%dms:%d"), m_nSendNum, uldelay, tx.data[1]);
			ShowMessage(str, TRUE, 5);
		}
	}
	return ret ;
}

BOOL CMyCan::SendAndWait(UINT nConnectId, LPBYTE buffer, int len, USHORT nOvertime)
{
	IcanMsg tx;
	ULONG   uldelay;
	ULONG   ulWritten;
	ZeroMemory(tx.data, 8);
	memcpy(tx.data, buffer, 8);

	tx.flags = 0;
	tx.id = nConnectId;
	tx.length = 8;
	OVERLAPPED ov;
	memset(&ov, 0, sizeof(OVERLAPPED));
	ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

	cs.Lock();
	uldelay = m_Watch.GetTimeSpan()*0.001 + ZERO_FL;
	if (uldelay < m_nMinSendIntervalTime)
		::WaitForSingleObject(m_hShutdownEvent, m_nMinSendIntervalTime - uldelay);
	ResetEvent(m_hCanRecvEvent);
	TraceMsg(_T("SendAndWait:%d ResetEvent\r\n"), tx.data[1]);
	int ret = acCanWrite(m_hDevice, &tx, 1, &ulWritten, &ov);
	CloseHandle(ov.hEvent);
	if (ret == SUCCESS || ret == TIME_OUT)
	{
		if (ret == TIME_OUT)
			m_nSendTimeOut++;
		else	if (WAIT_TIMEOUT == ::WaitForSingleObject(m_hCanRecvEvent, nOvertime > m_nMinSendIntervalTime ? nOvertime : m_nMinSendIntervalTime))
		{
			TraceMsg(_T("SendAndWait:%d TIMEOUT%d\r\n"), tx.data[1], nOvertime);
			ret = -3;
		}
		m_nSendNum += ulWritten;
	}
	cs.Unlock();
	return ret;
}

BOOL CMyCan::WaitAndSend(UINT nConnectId, LPBYTE buffer, int len, USHORT nOvertime)
{
	IcanMsg tx;
	ULONG   uldelay;
	ULONG   ulWritten;
	ZeroMemory(tx.data, 8);
	memcpy(tx.data, buffer, 8);

	tx.flags = 0;
	tx.id = nConnectId;
	tx.length = 8;
	OVERLAPPED ov;
	memset(&ov, 0, sizeof(OVERLAPPED));
	ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

	cs.Lock();
	TraceMsg(_T("WaitAndSend:%d wait\r\n"), tx.data[1]);
	if (WAIT_TIMEOUT == ::WaitForSingleObject(m_hCanRecvEvent, nOvertime>m_nMinSendIntervalTime ? nOvertime : m_nMinSendIntervalTime))
	{
		TraceMsg(_T("WaitAndSend:%d TIMEOUT\r\n"), tx.data[1]);
		cs.Unlock();
		return -3;
	}
	int ret = acCanWrite(m_hDevice, &tx, 1, &ulWritten, &ov);
	CloseHandle(ov.hEvent);
	if (ret == SUCCESS || ret == TIME_OUT)
	{
		if (ret == TIME_OUT)
			m_nSendTimeOut++;
		else
		{
			m_Watch.GetTimeSpan();
			ResetEvent(m_hCanRecvEvent);
			TraceMsg(_T("WaitAndSend:%d ResetEvent\r\n"), tx.data[1]);
		}
		m_nSendNum += ulWritten;
	}
	cs.Unlock();
	return ret;
}
