#include "stdafx.h"
#include "PLCModbus.h"


CPLCModbus::CPLCModbus()
{
	m_nDataAddress[0] =2000;
	m_nDataAddress[1] = 6000;
	m_nID = 0x01;
	m_mb = NULL;
	m_bInitOk = FALSE;
	m_bConnectOk = FALSE;
}


CPLCModbus::~CPLCModbus()
{
	Closeport();
}

BOOL CPLCModbus::Initport(UINT nPort, int baud, char parity, int data_bit)
{
	CStringA device;
	if (nPort < 10)
		device.Format("COM%d", nPort);
	else
		device.Format("\\\\.\\COM%d",nPort);
//	m_mb = modbus_new_ascii(device, baud, parity, data_bit, 1);   //相同的端口只能同时打开一个 
	m_mb = modbus_new_rtu(device, baud, parity, data_bit, 1);   //相同的端口只能同时打开一个 
	if (m_mb)
	{
		m_bInitOk = TRUE;
		struct timeval t;
		t.tv_sec = 0;
		t.tv_usec = 1000000;   //设置modbus超时时间为1000毫秒  
		modbus_set_response_timeout(m_mb, t.tv_sec, t.tv_usec);
		SetDeviceID();
	}
	return m_bInitOk;
}

int CPLCModbus::Openport()
{
	if (m_bInitOk&&!m_bConnectOk)
		m_bConnectOk = modbus_connect(m_mb)<0?0:1;
	return m_bConnectOk;
}

void CPLCModbus::Closeport()
{
	if (m_bConnectOk)
		modbus_close(m_mb);
	modbus_free(m_mb);
	m_mb = NULL;
	m_bConnectOk = FALSE;
	m_bInitOk = FALSE;
}

void CPLCModbus::SetDeviceID(UINT nId/*=1*/)
{
	if (m_mb&&m_bInitOk)
		modbus_set_slave(m_mb, nId);  //设置modbus从机地址  

}

void CPLCModbus::SetDataAddress(BYTE bType, LONG lAddress)
{
	m_nDataAddress[bType] = lAddress;
}

BOOL CPLCModbus::CoilRW(UINT nIndex, UCHAR* pSetvalue, UINT nCount, UINT nMode)
{
	int regs(0);
	if (!m_bConnectOk)
		return FALSE;
	m_CriticalObj.Lock();
	switch (nMode)
	{
	case 0:
		regs = modbus_read_bits(m_mb, nIndex, nCount, pSetvalue);
		break;
	case 1:
		regs = modbus_read_input_bits(m_mb, nIndex, nCount, pSetvalue);
		break;
	case 2:
		regs = modbus_write_bits(m_mb, nIndex, nCount, pSetvalue);
		break;
	}
	m_CriticalObj.Unlock();
	
	return regs<0 ? 0 : 1;
}

BOOL CPLCModbus::RegisterRW(UINT nIndex, USHORT* pSetvalue, UINT nCount /*= 1*/, UINT nMode /*= 0*/)
{
	int regs(0);
	if (!m_bConnectOk)
		return FALSE;
	m_CriticalObj.Lock();

	switch (nMode)
	{
	case 0:
		regs = modbus_read_registers(m_mb, nIndex, nCount, pSetvalue);
		break;
	case 1:
		regs = modbus_read_input_registers(m_mb, nIndex, nCount, pSetvalue);
		break;
	case 2:
		regs = modbus_write_registers(m_mb, nIndex, nCount, pSetvalue);
		break;
	}
	m_CriticalObj.Unlock();

	return regs < 0 ? 0 : 1;
}

BOOL CPLCModbus::ResetStatus()
{
	UCHAR arg (TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR210
		return FALSE;
	return TRUE;

}

BOOL CPLCModbus::IsHoming()
{
	UCHAR arg(0);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg))//MR211
		return FALSE;
	return arg;
}

BOOL CPLCModbus::IsHomed()
{
	UCHAR arg(0);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg))//MR212
		return FALSE;
	return arg;
}

BOOL CPLCModbus::IsNeedStop()
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR213
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetStop()
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR213
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::StopMove()
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR213
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetHome()
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR213
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::ResetMarkTriggerSts()
{
	UCHAR arg(FALSE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 46, &arg, 1, WRIT))//MR214
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::IsMarkTriggerSts()
{
	UCHAR arg(0);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg))//MR215
		return FALSE;
	return arg;
}

BOOL CPLCModbus::SetMarkOKSts(BYTE nIndex)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR215
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetMarkNGSts(BYTE nIndex)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR700
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::AxisMove(UINT nAxis, BYTE nDir)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR700
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::MoveToMarkCheckPos(UINT nIndex)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR700
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::MoveToMarkCaliPos(UINT nIndex)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR700
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::MoveToArea(UINT nIndex)
{
	UCHAR arg(TRUE);
	if (!m_mb || !CoilRW(m_nDataAddress[0] + 0, &arg, 1, WRIT))//MR700
		return FALSE;
	return TRUE;
}

//寄存器类型
BOOL CPLCModbus::SetDetectOvertTime(float fTime)//
{
	USHORT arg(0);
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg, 1, WRIT))//DM800
		return FALSE;
	return arg;
}

BOOL CPLCModbus::ResetDetectTriggerSts()
{
	USHORT arg(FALSE);
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg, 1, WRIT))//DM800
		return FALSE;
	return TRUE;
}

BYTE CPLCModbus::GetDetectTriggerSts()
{
	USHORT arg(0);
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg))//DM402
		return FALSE;
	return arg;
}

BOOL CPLCModbus::SetMarkCheckPos(UINT nIndex, double dPos[2])
{
	USHORT arg[] = { dPos[0] * 1000, dPos[1] * 1000 };
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, arg, 2, WRIT))//DM800
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetMarkCaliPos(UINT nIndex, double dPos[2])
{
	USHORT arg[] = { dPos[0] * 1000, dPos[1] * 1000 };
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, arg, 2, WRIT))//DM800
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetCurrentPrj(BYTE nIndex)
{
	USHORT arg = nIndex;
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg, 1, WRIT))//DM800
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetAreaInfo(UINT nRow, UINT nCol)
{
	USHORT arg[] = { nRow, nCol};
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, arg, 2, WRIT))//DM800
		return FALSE;
	return TRUE;
}

UINT CPLCModbus::GetCurrentPrj()
{
	USHORT arg(0);
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg))//DM402
		return FALSE;
	return arg;
}

BOOL CPLCModbus::GetAreaInfo(UINT& nRow, UINT& nCol)
{
	USHORT arg[2];
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0 , arg))//DM404
		return FALSE;
	nRow = arg[0];
	nCol = arg[1];
	return TRUE;
}

UINT CPLCModbus::GetCurrentArea()
{
	USHORT arg(0);
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0 , &arg))//DM410
		return FALSE;
	return arg;
}

BOOL CPLCModbus::GetCurrentPos(double dPos[3])
{
	USHORT arg[3] = {0};
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0 , arg,3))//DM1000
		return FALSE;

	return TRUE;
}

BOOL CPLCModbus::GetVel(float fVel[2])
{
	USHORT arg[2] = {0};
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0 , arg, 2))//DM411
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetVel(BYTE  bType, float fVel)
{
	USHORT arg=fVel*1000;
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0 , &arg))//DM412
		return FALSE;
	return arg;
}

BOOL CPLCModbus::SetZ(double dPos)
{
	USHORT arg=dPos*1000;
	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg, 1, WRIT))//DM412
		return FALSE;
	return TRUE;

}

BOOL CPLCModbus::SetProductPos(UINT nIndex, double dPos[2])
{
	USHORT arg[] = { dPos[0] * 1000, dPos[1] * 1000};

	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, arg, 2, WRIT))//DM410--DM413
		return FALSE;
	return TRUE;
}

BOOL CPLCModbus::SetPace(float fPace)
{
	USHORT arg = fPace*1000;

	if (!m_mb || !RegisterRW(m_nDataAddress[1] + 0, &arg, 1, WRIT))//DM418
		return FALSE;
	return TRUE;
}
