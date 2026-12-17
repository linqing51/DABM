#pragma once
#include "modbus.h"
class CPLCModbus
{
	modbus_t *m_mb;
	int m_nID;
	LONG m_nDataAddress[2];
	CCriticalSection m_CriticalObj;
	BOOL CoilRW(UINT nIndex, UCHAR* pSetvalue, UINT nCount = 1, UINT nMode = 0);
	BOOL RegisterRW(UINT nIndex, USHORT* pSetvalue, UINT nCount = 1, UINT nMode = 0);
	enum { READ = 0, ONLY_READ, WRIT };
public:
	CPLCModbus();
	~CPLCModbus();
	BOOL m_bInitOk;
	BOOL m_bConnectOk;
	BOOL Initport(UINT nPort, int baud, char parity,int data_bit);
	int Openport();
	void Closeport();
	void SetDeviceID(UINT nId = 1);
	void SetDataAddress(BYTE bType,LONG lAddress);
	/*状态 线圈*/
	BOOL SetStop();
	BOOL ResetStatus();
	BOOL StopMove();
	BOOL SetHome();
	BOOL IsHoming();
	BOOL IsHomed();
	BOOL IsNeedStop();

	BOOL IsMarkTriggerSts();
	BOOL ResetMarkTriggerSts();

	BOOL SetMarkOKSts(BYTE nIndex = 0);
	BOOL SetMarkNGSts(BYTE nIndex = 0);

	BOOL AxisMove(UINT nAxis, BYTE nDir);
	BOOL MoveToMarkCheckPos(UINT nIndex);
	BOOL MoveToMarkCaliPos(UINT nIndex);
	BOOL MoveToArea(UINT nIndex);
	/*参数 寄存器*/

	BYTE GetDetectTriggerSts();
	BOOL ResetDetectTriggerSts();
	BOOL SetDetectOvertTime(float fTime);

	//定位点位置操作
	BOOL SetMarkCheckPos(UINT nIndex, double dPos[2]);
	BOOL SetMarkCaliPos(UINT nIndex, double dPos[2]);

	//项目
	BOOL SetCurrentPrj(BYTE nIndex);
	UINT GetCurrentPrj();
	BOOL GetAreaInfo(UINT& nRow, UINT& nCol);
	BOOL SetAreaInfo(UINT nRow, UINT nCol);
	UINT GetCurrentArea();

	//产品区域位置操作

	/*平台操作*/
	BOOL GetCurrentPos(double dPos[3]);// 获取当前坐标
	BOOL GetVel(float fVel[2]);
	BOOL SetVel(BYTE  bType, float fVel);
	BOOL SetZ(double dPos);
	BOOL SetProductPos(UINT nIndex, double dPos[2]);
	BOOL SetPace(float fPace);//设置步进长度

protected:
};

