#pragma once
#include "MyCan.h"
class CLaserCtrl :
	public CMyCan
{
public:
	HANDLE					m_hRecvEvent;
	LaserDataPackage m_ldpCur;
	CLaserCtrl();
	~CLaserCtrl();
	BOOL GetVersion(BYTE nSendMode=0,DWORD nWaitTime=500);
	BOOL GetStatus(BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL GetlaserEnable(BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL SetlaserEnable(BYTE bEnable=0,BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL GetlaserOn(BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL SetlaserOn(BYTE bEnable = 0, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL GetRedEnable(BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL SetRedEnable(BYTE bEnable = 0, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL GetlaserPowerParam(BYTE nIndex, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL SetlaserPowerParam(BYTE nIndex,USHORT nValue, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL GetlaserTimeParam(BYTE nIndex, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL SetlaserTimeParam(BYTE nIndex, USHORT nValue, BYTE nSendMode = 0, DWORD nWaitTime = 500);
	BOOL DealCanPacket(IcanMsg *pBuf);
	static BOOL	DealPacketCall(void *pBuf, void *pCall);

};

