#include "stdafx.h"
#include "LaserCtrl.h"


CLaserCtrl::CLaserCtrl()
{
	ZeroMemory(&m_ldpCur,sizeof(m_ldpCur));
	m_hRecvEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
	DealPacket = std::bind(&DealPacketCall, std::placeholders::_1,this);
}


CLaserCtrl::~CLaserCtrl()
{
}

BOOL CLaserCtrl::GetVersion(BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x0A;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetStatus(BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x09;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetlaserEnable(BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x00;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::SetlaserEnable(BYTE bEnable, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'W';
	data[1] = 0x00;
	data[7] = 0x5A;
	if (bEnable)
	{
		data[2] = 0xAA;
		data[3] = 0x55;

	}
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet=Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet==-3)&&(nSendMode==3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetlaserOn(BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x01;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::SetlaserOn(BYTE bEnable, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'W';
	data[1] = 0x01;
	data[7] = 0x5A;
	if (bEnable)
	{
		data[2] = 0x5A;
		data[3] = 0x5A;

	}
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetRedEnable(BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x02;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::SetRedEnable(BYTE bEnable, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'W';
	data[1] = 0x02;
	data[7] = 0x5A;
	if (bEnable)
	{
		data[2] = 0xA5;
		data[3] = 0xA5;

	}
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetlaserPowerParam(BYTE nIndex, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x03 + nIndex;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::SetlaserPowerParam(BYTE nIndex, USHORT nValue, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'W';
	data[1] = 0x03+ nIndex;
	data[2] = nValue&0xff;
	data[3] = nValue>>8;
	data[7] = 0x5A;

	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::GetlaserTimeParam(BYTE nIndex, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'R';
	data[1] = 0x06 + nIndex;
	data[7] = 0x5A;
	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::SetlaserTimeParam(BYTE nIndex, USHORT nValue, BYTE nSendMode, DWORD nWaitTime)
{
	UCHAR                   data[DATALENGTH];
	ZeroMemory(data, 8);
	data[0] = 'W';
	data[1] = 0x06 + nIndex;
	data[2] = nValue & 0xff;
	data[3] = nValue >> 8;
	data[7] = 0x5A;

	int nRet(-10);
	switch (nSendMode)
	{
	case 0:
	default:
		nRet = Send(1, data, 8);
		break;
	case 1:
		nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	case 2:
	case 3:
		nRet = WaitAndSend(1, data, 8, nWaitTime);
		if ((nRet == -3) && (nSendMode == 3))
			nRet = SendAndWait(1, data, 8, nWaitTime);
		break;
	}
	return nRet;
}

BOOL CLaserCtrl::DealCanPacket(IcanMsg * pBuf)
{
	if (pBuf->data[7] != 0x5a)
		return 0;
	switch (pBuf->data[0])
	{
	case 'R':
		switch (pBuf->data[1])
		{
		case 0:
			m_ldpCur.nEnable = pBuf->data[2];
			break;
		case 1:
			m_ldpCur.nLaser = pBuf->data[2];
			break;
		case 2:
			m_ldpCur.nRedLight = pBuf->data[2];
			break;
		case 3:
		case 4:
		case 5:
			m_ldpCur.nPower[pBuf->data[1]-3] = pBuf->data[2]|(pBuf->data[3]<<8);
			break;
		case 6:
		case 7:
		case 8:
			m_ldpCur.nTime[pBuf->data[1] - 6] = pBuf->data[2] | (pBuf->data[3] << 8);
			break;
		case 9:
			m_ldpCur.nStatus = pBuf->data[2];
			break;
		case 10:
			m_ldpCur.nVersion = pBuf->data[2];
			break;
		}
		break;
	case 'W':
		if (ShowMessage)
		{
			CString str;
			int nResult(0);
			nResult = pBuf->data[2];
			nResult = (nResult<<8)| pBuf->data[3];
			nResult = (nResult << 8) | pBuf->data[4];
			switch (pBuf->data[1])
			{
			case 0:
				if (nResult^0x6f6b21)
					str = _T("激光使能失败");
				else
					str = _T("激光使能成功");
//				str.Format(_T("使能:%X"), nResult);
				break;
			case 1:
				if (nResult ^ 0x6f6b21)
					str = _T("激光触发失败");
				else
					str = _T("激光触发成功");
//				str.Format(_T("激光:%X"), nResult);

				break;
			case 2:
				if (nResult ^ 0x6f6b21)
					str = _T("红光使能失败");
				else
					str = _T("红光使能成功");
//			str.Format(_T("红光:%X"), nResult);
				break;
			case 3:
			case 4:
			case 5:
				if (nResult ^ 0x6f6b21)
					str.Format(_T("功率P%d写入失败"), pBuf->data[1]-2);
				else
					str.Format(_T("功率P%d写入成功"), pBuf->data[1] - 2);
	//			str.Format(_T("功率P%d:%X"), pBuf->data[1] - 2, nResult);
				break;
			case 6:
			case 7:
			case 8:
				if (nResult ^ 0x6f6b21)
					str.Format(_T("时间T%d写入失败"), pBuf->data[1] - 5);
				else
					str.Format(_T("时间T%d写入成功"), pBuf->data[1] - 5);
		//		str.Format(_T("时间T%d:%X"), pBuf->data[1] - 5, nResult);
				break;
			default:
				str.Format(_T("反馈未知命令%d的写入,状态：%#X"), pBuf->data[1], nResult);
				break;
			}
			ShowMessage(str, TRUE, 5);
		}

		break;
	default:
		return 0;
		break;
	}
	SetEvent(m_hRecvEvent);
	return 1;
}

BOOL CLaserCtrl::DealPacketCall(void * pBuf, void * pCall)
{
	CLaserCtrl* p = (CLaserCtrl*)pCall;
	p->DealCanPacket((IcanMsg *)pBuf);
	return 0;
}






