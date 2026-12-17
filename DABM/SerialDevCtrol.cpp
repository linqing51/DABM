#include "stdafx.h"
#include "SerialDevCtrol.h"


CSerialDevCtrol::CSerialDevCtrol()
{
}


CSerialDevCtrol::~CSerialDevCtrol()
{
	Close();
}

BOOL CSerialDevCtrol::Close()
{
	m_Comm.ClosePort();
	return TRUE;
}

BOOL CSerialDevCtrol::Init(HWND pPortOwner, CString Connect_str)
{
	UINT  portnr = 1;		// portnumber
	UINT  baud = 9600;			// baudrate
	char  parity = 'N';		// parity
	UINT  databits = 8;		// databits
	UINT  stopbits = 1;		// stopbits
	CString str;
	if (AfxExtractSubString(str, Connect_str, 0, ','))//','
	{
		if (!str.IsEmpty())
			portnr = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 1, ','))//','
	{
		if (!str.IsEmpty())
			baud = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 2, ','))//','
	{
		if (!str.IsEmpty())
		{
			TCHAR c = str.GetAt(0);
			switch (c)
			{
			case 'N':
			case 'n':
			case 'O':
			case 'o':
			case 'E':
			case 'e':
			case 'M':
			case 'm':
			case 'S':
			case 's':
				parity = c;
				break;
			default:
				parity = STR_INT(str);
			}
		}
	}
	if (AfxExtractSubString(str, Connect_str, 3, ','))//','
	{
		if (!str.IsEmpty())
			databits = STR_INT(str);
	}
	if (AfxExtractSubString(str, Connect_str, 4, ','))//','
	{
		if (!str.IsEmpty())
			stopbits = STR_INT(str);
	}
	return m_Comm.InitPort(pPortOwner, portnr, baud, parity, databits, stopbits, EV_RXFLAG | EV_RXCHAR | EV_DSR | EV_CTS);
}

BOOL CSerialDevCtrol::Init(HWND pPortOwner, UINT portnr, UINT baud, UINT parity, UINT databits, UINT stopbits)
{
	if (baud == 0)
		baud = 9600;
	if (parity == 0)
		parity = 'N';
	if (databits == 0)
		databits = 8;
	if (stopbits != 2&& stopbits != 1)
		stopbits = 1;

	return m_Comm.InitPort(pPortOwner, portnr, baud, parity, databits, stopbits, EV_RXFLAG | EV_RXCHAR | EV_DSR | EV_CTS);
}

BOOL CSerialDevCtrol::Start()
{
	if (m_Comm.IsOpened())
	{
		m_Comm.StartMonitoring();
		return 1;
	}
	return 0;
}

BOOL CSerialDevCtrol::Send(UINT nConnectId, CString Connect_str)
{
	CW2A pszA(Connect_str);
	return m_Comm.WriteToPort(pszA);
}

BOOL CSerialDevCtrol::Send(UINT nConnectId, LPBYTE buffer, int len)
{
	return m_Comm.WriteToPort(buffer,len);
}

BOOL CSerialDevCtrol::CloseConect(UINT nConnectId)
{
	m_Comm.ClosePort();
	return TRUE;
}

BOOL CSerialDevCtrol::IsConect(UINT nConnectId)
{
	return m_Comm.IsOpened()&&m_Comm.IsMonitoring();
}

int CSerialDevCtrol::GetConectID()
{
	if (m_Comm.IsOpened())
		return m_Comm.GetPortNum();
	else
		return -1;
}
