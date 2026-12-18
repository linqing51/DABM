// CGgMotion.cpp: implementation of the CGgMotion class.
//
//////////////////////////////////////////////////////////////////////

// #include "StdAfx.h"
#include "stdafx.h"
#include "GgMotion.h"
//#include "StopWatch.h"


CGgMotion::CGgMotion(int nID)
{
	int i = 0;
	m_bIsDebug = 0;
	m_nCardID=nID;
	m_bEStop=FALSE;
	m_ulAxisCount = MAX_AXIS_NUM;
	i = sizeof(m_tForeData[0]);
	ZeroMemory(m_tForeData,i );
	/************************************************************************/
	m_Thread =NULL;
	m_pWnd = NULL;
	m_hShutDown=NULL;
	m_hCrdMotionDone[0] = NULL;
	m_hCrdMotionDone[1] = NULL;
	m_hEventInput=NULL;
	m_bThreadAlive=FALSE;
	ZeroMemory(m_dAxisCurPos,sizeof(m_dAxisCurPos));
	ZeroMemory(m_dHomeAcc,sizeof(m_dHomeAcc));
	ZeroMemory(m_dHomeVel,sizeof(m_dHomeVel));
	ZeroMemory(m_bAxisMotionDone,sizeof(m_bAxisMotionDone));
	ZeroMemory(m_nCrdPrm, sizeof(m_nCrdPrm));
	ZeroMemory(m_nCrdAxis, sizeof(m_nCrdAxis));
	ZeroMemory(m_bInput, sizeof(m_bInput));
	m_strAxName.SetSize(MAX_AXIS_NUM);
	m_strAxName.SetAt(0, _T("X"));
	m_strAxName.SetAt(1, _T("Y"));
	m_strAxName.SetAt(2, _T("Z"));
	m_strAxName.SetAt(3, _T("A"));
	m_strAxName.SetAt(4, _T("U"));
	m_strAxName.SetAt(5, _T("V"));
	m_strAxName.SetAt(6, _T("W"));
	m_strAxName.SetAt(7, _T("R"));

	m_dAxisResolution[0] = 1;
	m_dAxisResolution[1] = 1;
	m_dAxisResolution[2] = 1;
	m_dAxisResolution[3] = 1;
	for (int i = 0; i < MAX_AXIS_NUM; i++)
	{
		m_dLimitVel[i] = i==3?400:800;
		m_dLimitAcc[i] = 9800;
	}
	m_nAlarm = 0;
	m_nLimPostive = 0;
	m_nLimNegative = 0;
	m_nHome = 0;
	m_bInit = FALSE;
	InitEvent();
#ifdef _DEBUG
	m_bIsDebug = 1;
#endif
	for (i = 0; i < 2; i++)
	{
		m_bIsRuninMode[i] = FALSE;
		m_bCrdDone[i] = TRUE;
		m_nCrdPrm[i].synVelMax = 2500;                      // 坐标系的最大合成速度(0-32767)pulse/ms
		m_nCrdPrm[i].synAccMax = 1000;                        // 坐标系的最大合成加速度(0-32767)pulse/ms^2
		m_nCrdPrm[i].evenTime = 25;                         // 坐标系的最小匀速时间(0-32767)ms
		m_nCrdPrm[i].setOriginFlag = 1;                    // 需要设置加工坐标系原点位置
	}
	m_ulAxisIndependent = 0;
	_mutex = std::make_shared<std::mutex>();
	crd_mutex[0] = std::make_shared<std::mutex>();
	crd_mutex[1] = std::make_shared<std::mutex>();
	m_lockport.assign(32,0);
}


CGgMotion::~CGgMotion(void)
{
	CloseDevice();
	SAFE_DELETEARRAY(m_hEventInput);
	TRACE("------------->GG Motion ended\n");
}

BOOL CGgMotion::CloseDevice()
{ 
	StopThread();
	ShowMessage = [](LPCTSTR, BOOL, UINT)->void {};
	AxStop(ALL_AXES);
	SetOutput(ALL_CH,FALSE);
	SetAxSvOn(FALSE);
 	InitEvent();
	m_bInit = FALSE;
	GT_Reset(m_nCardID);
	GT_Close(m_nCardID);
	return TRUE;
}

BOOL CGgMotion::InitDevice(USHORT AxisUsedNum,CString CfgPath)
{ 
	int bResult(1);
	CT2A p(CfgPath);
	/*
	char* CfgFile;
#ifdef UNICODE
	USES_CONVERSION;
	CfgFile = T2A(CfgPath);
#else
	CfgFile = CfgPath;
#endif
*/
	bResult = GT_Open((short)m_nCardID);
//	bResult = bResult? bResult:GT_Reset(DeviceNumber);
		
	if(bResult)
	{
		m_sErrorMsg.Format(_T("%d号运动控制器打开失败!"),m_nCardID);
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	else
	{
		bResult = CfgPath == _T("") ? bResult : GT_LoadConfig(m_nCardID, p);
		if (bResult)
		{
			m_sErrorMsg.Format(_T("读取运动控制器配置文件失败，请检查文件：%s!"), CfgPath);
			if (ShowMessage)
			{
				ShowMessage(m_sErrorMsg, TRUE, 5);
				m_sErrorMsg = _T("");
			}
			return FALSE;
		}

	}
	m_ulAxisCount=AxisUsedNum;
// 	SetOutput(ALL_CH,FALSE);
	GT_ClrSts(m_nCardID, 1, AxisUsedNum);
	GT_ZeroPos(m_nCardID, 1, AxisUsedNum);
	for(int i =1;i<(m_ulAxisCount+1);i++)
	{
		GT_AxisOn(m_nCardID,i);
// 		GT_EncOff(m_nCardID,i);
 		GT_SetStopDec(m_nCardID,i,10,150);
// 		GT_SetStopIo(m_nCardID,i,0,MC_GPI,i);//5--急停IO端口号
// 		GT_SetStopIo(m_nCardID,i,1,MC_ARRIVE,i);
// 		GT_SetAdcFilter(m_nCardID,i,25);//2--模拟量IO端口号
		GT_SetAxisBand(m_nCardID,i,10,10);//设置轴到位误差带。 
// 		GT_SetPosErr(m_nCardID,i,100);//?
		GT_SetSoftLimit(m_nCardID, i, 0x7fffffff, 0x80000000);
	}
	GT_SynchAxisPos(m_nCardID, (1 << m_ulAxisCount) - 1);

	/********************I/O Control*********************/
	GT_SetLaserMode(m_nCardID,0);
	m_bInit = TRUE;
	return TRUE;
}

BOOL CGgMotion::LoadConfig(CString CfgPath)
{
	int nSuccess(-1);
	CT2A p(CfgPath);
/*	char* pCfgFile;

#ifdef UNICODE
	USES_CONVERSION;
	pCfgFile = T2A(CfgPath);
#else
	CfgFile = CfgPath;
#endif*/
	nSuccess = GT_LoadConfig(m_nCardID,p);
	return !nSuccess;
}
#pragma warning (disable : 4244)

void CGgMotion::SetCrdOrigin(BYTE nCrd, AxCoordinate Axcoor)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return ;
	}
	for (int i =0;i<m_nCrdPrm[nCrd].dimension;i++)
	{
		double pos=UnitToPulse(m_nCrdAxis[nCrd][i], Axcoor.AxCoor[i]);
		GT_ZeroPos(m_nCardID, m_nCrdAxis[nCrd][i],1);
		GT_SetPrfPos(m_nCardID, m_nCrdAxis[nCrd][i],pos);
		GT_SetEncPos(m_nCardID, m_nCrdAxis[nCrd][i],pos);
	}
	GT_SynchAxisPos(m_nCardID,(1<<m_ulAxisCount)-1);
}

void CGgMotion::SetAxOrigin(USHORT AxisNum, double Axcoor)
{
	if (AxisNum > m_ulAxisCount || AxisNum == 0) return;

	double pos = UnitToPulse(AxisNum, Axcoor);
	GT_ZeroPos(m_nCardID, AxisNum, 1);
	GT_SetPrfPos(m_nCardID, AxisNum, pos);
	GT_SetEncPos(m_nCardID, AxisNum, pos);
	GT_SynchAxisPos(m_nCardID,1 <<(AxisNum - 1));
}

double CGgMotion::UnitToPulse(USHORT AxisNum,double dValue)
{
	double dReturnValue(0.0);
	dReturnValue=dValue*m_dAxisResolution[abs((int)AxisNum-1)];
	return dReturnValue;
}
double CGgMotion::PulseToUnit(USHORT AxisNum,double dValue)
{
	double dReturnValue(0.0);
	dReturnValue=dValue/m_dAxisResolution[abs((int)AxisNum-1)];
// 	LONGLONG vl = dReturnValue * 10000;
// 	dReturnValue = vl *0.0001;
	return dReturnValue;
}

double CGgMotion::UnitToCrd(USHORT AxisNum, double dValue)
{
	if (SIGN_OF_DOUBLE(m_dAxisResolution[abs((int)AxisNum - 1)]))
		return -dValue;
	return dValue;
}

void CGgMotion::SetEStop(BOOL Estop)
{ 
	m_bEStop = Estop;
	if (m_bEStop)
	{
		AxStop(ALL_AXES, TRUE);
//		GT_ZeroPos(m_nCardID, 1, m_ulAxisCount);
	}
	else
		GT_ClrSts(m_nCardID, 1, MAX_AXIS_NUM);
	return;
}

void CGgMotion::AxStop(USHORT AxisNum,BOOL bEmg)//AxisNum is zero for all Axis
{ 
	if (AxisNum>m_ulAxisCount)
		AxisNum = 0;
	long mask = AxisNum ? 1<<(AxisNum-1) : (0x3ff&~m_ulAxisIndependent);
	if (!mask)
		return;
	long opt = bEmg ? mask & 0x3ff : 0;
	GT_Stop(m_nCardID,mask,opt);
	if (AxisNum == 0)
	{
		for (BYTE i = 1; i < 3; i++)
		{
			//双清
			GT_CrdClear(m_nCardID, i, 0);
			if (USING_NEWLOOKAHEAD)
				GT_CrdDataEx(m_nCardID, i, NULL);
			else
				GT_CrdData(m_nCardID, i, NULL);
			GT_CrdClear(m_nCardID, i, 0);
		}
	}
	return;

}

void CGgMotion::iAxStop(USHORT AxisNum /*= 0*/, BOOL bEmg /*= FALSE*/)
{
	if (AxisNum > m_ulAxisCount)
		AxisNum = 0;
	long mask = AxisNum ? 1 << (AxisNum - 1) : 0x3ff;
	mask &=m_ulAxisIndependent ;
	if (!mask)
		return;
	long opt = bEmg ? mask & 0x3ff : 0;
	GT_Stop(m_nCardID, mask, opt);
	return;
}

void CGgMotion::AxCrdStop(USHORT nCrd, BOOL bEmg)
{
	long mask = nCrd << 8;
	long opt = bEmg ? (mask & 0x3ff) : 0;
	GT_Stop(m_nCardID, mask, opt);
	for (BYTE i = 1; i < 3; i++)
	{
		if (nCrd&i)
		{
			//双清
			GT_CrdClear(m_nCardID, i, 0);
			if (USING_NEWLOOKAHEAD)
				GT_CrdDataEx(m_nCardID, i, NULL);
			else
				GT_CrdData(m_nCardID, i, NULL);
			GT_CrdClear(m_nCardID, i, 0);
		}
	}
	return;
}

BOOL CGgMotion::GetCurCrdPos(BYTE nCrd, double * pdPosition)
{
	if (!m_bInit || m_nCrdPrm[nCrd].dimension<2 || m_nCrdPrm[nCrd].dimension>4)
		return 0;
	BOOL bResult;
	bResult = GT_GetCrdPos(m_nCardID, nCrd + 1, pdPosition);
	if (bResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(bResult, _T("获取坐标系坐标:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	for (short i = 0; i < m_nCrdPrm[nCrd].dimension; i++)
		pdPosition[i] = PulseToUnit(m_nCrdAxis[nCrd][i], pdPosition[i]);
	return TRUE;
}

double CGgMotion::GetMpgPos()
{
	BOOL bResult;
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	double dPosition;
	bResult = GT_GetEncPos(m_nCardID, 11, &dPosition, 1);
	return dPosition;
}

BOOL CGgMotion::SetMpgPos(double dPosition)
{
	BOOL bResult;
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	bResult = GT_SetEncPos(m_nCardID, 11, dPosition);
	if (bResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(bResult, _T("设置手轮编码器值:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	return TRUE;
}

BOOL CGgMotion::GetCurPos(USHORT AxisNum,double *pdPosition,int nCount)//AxisNum is zero for all Axis
{ 
    BOOL bResult;
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	if (AxisNum>m_ulAxisCount || AxisNum == 0)
		AxisNum = 1;
	m_CriticalCard.Lock();
	
// 	bResult = GT_GetPrfPos(m_nCardID, AxisNum, pdPosition, nCount);
	bResult = GT_GetAxisEncPos(m_nCardID, AxisNum, pdPosition, nCount);
	m_CriticalCard.Unlock();
	for (int i=0; i<nCount; i++)
	{
		pdPosition[AxisNum + i - 1] = PulseToUnit(AxisNum+i, pdPosition[AxisNum + i - 1]);
	}
	
	return bResult? FALSE:TRUE;
}

BOOL CGgMotion::GetMotionStatus(ULONG &lChangeAxis)
{
	USHORT i(0);
	BOOL bSuccess(TRUE);
	BOOL bAxisDone[MAX_AXIS_NUM] = { 0 };
	double Readpositon[MAX_AXIS_NUM] = { 0 };
	LONG lAxisSts[MAX_AXIS_NUM] = { 0 };
	LONG lSignal(0);
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	if (!GetAxisStatus(ALL_AXES, lAxisSts, m_ulAxisCount))
		bSuccess = FALSE;
	if (!GetCurPos(ALL_AXES, Readpositon, m_ulAxisCount))
		bSuccess = FALSE;
	if (!GetMotionDone(ALL_AXES, bAxisDone, m_ulAxisCount))
		bSuccess = FALSE;
	for (int j = MC_LIMIT_POSITIVE; j < 4; j++)
	{
		LONG nChange(0);
		if (GetInput(ALL_CH, lSignal, j))
		{
			switch (j)
			{
			case MC_LIMIT_POSITIVE:
				if (lSignal ^ m_nLimPostive)
				{
					m_nLimPostive = lSignal;
					lChangeAxis |= 0x10000;
				}

				break;
			case MC_LIMIT_NEGATIVE:
				if (lSignal ^ m_nLimNegative)
				{
					m_nLimNegative = lSignal;
					lChangeAxis |= 0x20000;
				}
				break;
			case MC_ALARM:
				if (lSignal ^ m_nAlarm)
				{
					m_nAlarm = lSignal;
					lChangeAxis |= 0x40000;
				}
				break;
			case MC_HOME:
				if (lSignal ^ m_nHome)
					m_nHome = lSignal;

				break;
			}
// 			Sleep(1);
		}
	}

	for (i = 0; i<m_ulAxisCount; i++)
	{
		if (fabs(m_dAxisCurPos[i] - Readpositon[i])>0.001)
		{
			m_dAxisCurPos[i] = Readpositon[i];
			lChangeAxis |= (1 << i);
		}
		lSignal = (~lAxisSts[i] >> 10)&bAxisDone[i]&0x01;
		if (m_bAxisMotionDone[i] ^ (lSignal))
		{
			m_bAxisMotionDone[i] = lSignal;
			lChangeAxis |= 0x100 << i;
		}

		if ((lAxisSts[i] & 0x1f2) && ((~(m_nAlarm|m_nLimPostive|m_nLimNegative))&(1 << i)))
		{
			if (lChangeAxis&(0x070000 | (0x100 << i)))
			{
				GT_ClrSts(m_nCardID, i + 1, 1);
				if ((lAxisSts[i] & 0x060) && bAxisDone[i])
				{
					if ((lAxisSts[i] & 0x020))
					{
						lChangeAxis |= 0x100000;
					}
					if ((lAxisSts[i] & 0x040))
					{
						lChangeAxis |= 0x200000;
					}
				}
				Sleep(1);
			}
		}
	}
	for (i = 0; i < 2; i++)
	{
		if (m_bIsRuninMode[i])
			GetRuninMoveDone(i);
	}
	return bSuccess;
}

BOOL CGgMotion::AxMovePtp(USHORT AxisNum,double Vel,double dAcc,double EndPoint,BOOL bAbsOrRel)//AxisNum could not be zero,jerk:0-T,1-S; mode:0-MoveAbsolute,1-MoveRelative
{ 
	TTrapPrm trap; 
	long MotionMod(0);
	ULONG uInitValue(0);
	double dPrfPos;
	int bResult(1);
	if (AxisNum>m_ulAxisCount || AxisNum == 0 || m_bEStop || !m_bAxisMotionDone[AxisNum - 1] || !m_bInit)
	{
		m_sErrorMsg.Format(_T("%d号控制器%d号轴启动运动失败:状态不满足"), m_nCardID, AxisNum);
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}

	Vel = abs(UnitToPulse(AxisNum,Vel)*0.001);//pulse/ms
	dAcc = abs(UnitToPulse(AxisNum, dAcc) *0.000001);//pulse/ms^2
	if (Vel<0.0001) {
		Vel = 0.0001;
	}
	if (dAcc<0.00025) {
		dAcc = 0.00025;
	}

	m_CriticalCard.Lock();
	GT_SetDiReverseCount(m_nCardID, MC_ARRIVE, AxisNum,&uInitValue);

	GT_GetPrfMode(m_nCardID,AxisNum,&MotionMod);
	if(MotionMod)
		GT_PrfTrap(m_nCardID,AxisNum);
	for (BYTE i=0;i<2;i++)
	{
		if (m_bIsRuninMode[i]&&m_nCrdPrm[i].profile[AxisNum-1])
			m_bIsRuninMode[i] = FALSE;
	}
	trap.acc = dAcc;
	trap.dec = dAcc;
	trap.smoothTime = 50;
	trap.velStart = 0;
	bResult = GT_SetTrapPrm(m_nCardID, AxisNum, &trap);
	dPrfPos = bAbsOrRel?EndPoint:(EndPoint+m_dAxisCurPos[AxisNum-1]);
	dPrfPos = UnitToPulse(AxisNum,dPrfPos);
	bResult = GT_SetPos(m_nCardID, AxisNum, dPrfPos);
	bResult = GT_SetVel(m_nCardID, AxisNum, Vel);
	int  m_nErrorID	=GT_Update(m_nCardID, 1 << (AxisNum - 1));
	m_CriticalCard.Unlock();
	if (m_nErrorID != SUCCESS)
	{
		m_sErrorMsg.Format(_T("%d号控制器%d号轴启动运动失败"), m_nCardID, AxisNum);
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}


	return TRUE;
}

BOOL CGgMotion::AxMoveP(USHORT AxisNum, double dVel, double dAcc, long EndPoint, BOOL bAbsOrRel)
{
	TTrapPrm trap;
	long MotionMod(0);
	ULONG uInitValue(0);
	double dPrfPos(0.0);
	int bResult(1);
	if (AxisNum>m_ulAxisCount || AxisNum == 0 || m_bEStop || !m_bAxisMotionDone[AxisNum - 1] || !m_bInit)
		return FALSE;

	m_CriticalCard.Lock();
	GT_SetDiReverseCount(m_nCardID, MC_ARRIVE, AxisNum, &uInitValue);

	GT_GetPrfMode(m_nCardID, AxisNum, &MotionMod);
	if (MotionMod)
		GT_PrfTrap(m_nCardID, AxisNum);
	for (BYTE i = 0; i<2; i++)
	{
		if (m_bIsRuninMode[i] && m_nCrdPrm[i].profile[AxisNum - 1])
			m_bIsRuninMode[i] = FALSE;
	}
	if (dVel<0.0001) {
		dVel = 0.0001;
	}
	if (dAcc<0.00025) {
		dAcc = 0.00025;
	}

	trap.acc = dAcc;
	trap.dec = dAcc;
	trap.smoothTime = 10;
	trap.velStart = 0;
	bResult = GT_SetTrapPrm(m_nCardID, AxisNum, &trap);
	GT_GetAxisPrfPos(m_nCardID, AxisNum, &dPrfPos);
	dPrfPos = bAbsOrRel ? EndPoint : (EndPoint + dPrfPos);
	bResult = GT_SetPos(m_nCardID, AxisNum, dPrfPos);
	bResult = GT_SetVel(m_nCardID, AxisNum, dVel);
	bResult = GT_Update(m_nCardID, 1 << (AxisNum - 1));
	m_CriticalCard.Unlock();

	return TRUE;
}

BOOL CGgMotion::AxVelMove(USHORT AxisNum,double Vel,double dAcc,USHORT Direction)//AxisNum could not be zero
{ 
	TJogPrm jog; 
	double dVel;
	long MotionMod(0);
	if (AxisNum>m_ulAxisCount||AxisNum==0||m_bEStop||!m_bInit)
	{
		return FALSE;
	}
	Vel = abs(UnitToPulse(AxisNum, Vel) *0.001);
	dAcc = abs(UnitToPulse(AxisNum, dAcc) *0.000001);
	if (Vel<0.0001) {
		Vel = 0.0001;
	}
	if (dAcc<0.00025) {
		dAcc = 0.00025;
	}
	dVel = Direction ? Vel:-Vel;
	// 将AXIS轴设为Jog模式
	GT_GetPrfMode(m_nCardID,AxisNum,&MotionMod);
	if(MotionMod!=1)
		GT_PrfJog(m_nCardID,AxisNum);
	for (BYTE i = 0; i < 2; i++)
	{
		if (m_bIsRuninMode[i] && m_nCrdPrm[i].profile[AxisNum - 1])
			m_bIsRuninMode[i] = FALSE;
	}
	// 读取Jog运动参数
	GT_GetJogPrm(m_nCardID,AxisNum, &jog);
	jog.acc = dAcc;
	jog.dec = dAcc;
	// 设置Jog运动参数
	GT_SetJogPrm(m_nCardID,AxisNum, &jog);
	// 设置AXIS轴的目标速度
	GT_SetVel(m_nCardID,AxisNum, dVel);
	// 启动AXIS轴的运动
	int  m_nErrorID=GT_Update(m_nCardID,1<<(AxisNum-1));
	if (m_nErrorID!=SUCCESS)
	{
		m_sErrorMsg.Format(_T("%d号控制器%d号轴启动jog运动失败"),m_nCardID, AxisNum);
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	return TRUE;

}

BOOL CGgMotion::AxMoveEx(USHORT AxisNum, double dVel, double dAcc, double EndPoint, BOOL bAbsOrRel)
{
	TTrapPrm trap;
	long MotionMod(0);
	ULONG uInitValue(0);
	double dPrfPos;
	long nPrfPos;
	int bResult(1);
	if (AxisNum > m_ulAxisCount || AxisNum == 0 || m_bEStop || !m_bAxisMotionDone[AxisNum - 1] || !m_bInit)
		return FALSE;
	if (dVel < 5) {
		dVel = 5;
	}
	else if (dVel > 25)
	{
		dVel = 25;
	}

	if (dAcc < 10) {
		dAcc = 10;
	}
	else if (dAcc > 200)
	{
		dAcc = 200;
	}
	dVel = abs(UnitToPulse(AxisNum, dVel)*0.001);//pulse/ms
	dAcc = abs(UnitToPulse(AxisNum, dAcc) *0.000001);//pulse/ms^2
	/*if (dVel<0.0001) {
		dVel = 0.0001;
	}
	if (dAcc<0.00025) {
		dAcc = 0.00025;
	}*/
	m_CriticalCard.Lock();
	GT_SetDiReverseCount(m_nCardID, MC_ARRIVE, AxisNum, &uInitValue);

	GT_GetPrfMode(m_nCardID, AxisNum, &MotionMod);
	if (MotionMod)
		GT_PrfTrap(m_nCardID, AxisNum);
	for (BYTE i = 0; i < 2; i++)
	{
		if (m_bIsRuninMode[i] && m_nCrdPrm[i].profile[AxisNum - 1])
			m_bIsRuninMode[i] = FALSE;
	}
	trap.acc = dAcc;
	trap.dec = dAcc;
	trap.smoothTime = 5;
	trap.velStart = 0;
	bResult = GT_SetTrapPrm(m_nCardID, AxisNum, &trap);
	GT_GetAxisPrfPos(m_nCardID, AxisNum,&dPrfPos);
	nPrfPos = UnitToPulse(AxisNum, EndPoint);
	dPrfPos = bAbsOrRel ? nPrfPos : (nPrfPos + dPrfPos);
	bResult = GT_SetPos(m_nCardID, AxisNum, dPrfPos);
	bResult = GT_SetVel(m_nCardID, AxisNum, dVel);
	bResult = GT_Update(m_nCardID, 1 << (AxisNum - 1));
	m_CriticalCard.Unlock();

	return TRUE;
}

BOOL CGgMotion::GetMotionDone(USHORT AxisNum,BOOL *pbDone,int nCount)
{ 
	USHORT i(0);
	ULONG nChange(0);
	long lAxisStatus[MAX_AXIS_NUM]={0};
	long lInp(0);
	if (AxisNum>m_ulAxisCount)
		AxisNum = 1;
	if(!m_bInit||(nCount + AxisNum-1)>m_ulAxisCount ||
		/*GT_GetSts(m_nCardID,1,lAxisStatus,m_ulAxisCount) ||*/
		GT_GetDi(m_nCardID,MC_ARRIVE,&lInp))
		return FALSE;
	AxisNum = AxisNum? AxisNum-1:0;
	for (;i<nCount;i++)
		pbDone[i] =/* ((lAxisStatus[AxisNum+i]>>11) & 0x1) &&*/ ((lInp>>i)& 0x01);
	return TRUE;
	 
}

BOOL CGgMotion::CheckCrdMotionDone(BYTE nCrd, UINT nWaitTime, double dAxisErr)
{
	BOOL bSuccess(1);
	UINT j(0);
	nWaitTime = (nWaitTime + 5) / 10;
	double dPrfPos(0.0);
	double dEncPos(0.0);
	CString str(_T(""));
	for (int i = 0; i < m_nCrdPrm[nCrd].dimension; i++)
	{
		double derr(10000.0);
		USHORT AxisNum = m_nCrdAxis[nCrd][i];
		if (m_bEStop || (AxisNum == 0 || AxisNum > MAX_AXIS_NUM))
		{
			bSuccess = 0;
			str.Format(_T("%d号控制器，%d号轴到位检查:异常终止"), m_nCardID, AxisNum);
			break;
		}
		do
		{
			GT_GetAxisError(m_nCardID, AxisNum, &derr);
			if (derr > dAxisErr)
				continue;
			break;
		} while ((++j <= nWaitTime) && (WAIT_TIMEOUT == ::WaitForSingleObject(m_hShutDown, 10)));
		if (derr > dAxisErr)
		{
			bSuccess = 0;
			GT_GetAxisPrfPos(m_nCardID, AxisNum, &dPrfPos, 1);
			GT_GetAxisEncPos(m_nCardID, AxisNum, &dEncPos, 1);
			str.Format(_T("%d号轴->到位检查:异常,目标=%.1f,当前=%.1f"), AxisNum, dPrfPos, dEncPos);
			break;
		}
	}
	if (ShowMessage && !str.IsEmpty())
		ShowMessage(str, TRUE, 2);
	return bSuccess;
}

BOOL CGgMotion::CheckMotionDone(BYTE AxisNum, UINT nWaitTime, double dAxisErr)
{
	UINT j(0);
	nWaitTime = (nWaitTime + 5)/10;
	double derr(10000.0);
	do 
	{
		if (m_bEStop)
			break;
		if (m_bAxisMotionDone[AxisNum - 1])
		{
			GT_GetAxisError(m_nCardID, AxisNum,&derr);
			if (derr> dAxisErr)
				continue;
			return TRUE;
		}
	} while ((++j <= nWaitTime)&&(WAIT_TIMEOUT==::WaitForSingleObject(m_hShutDown, 10)));
	return FALSE;
}

BOOL CGgMotion::GetAxisStatus(USHORT AxisNum,LONG *plAxStatus,int nCount)
{
	if (AxisNum>m_ulAxisCount || AxisNum==0)
		AxisNum = 1;
	if(!m_bInit||((nCount + AxisNum-1)>m_ulAxisCount) || GT_GetSts(m_nCardID,AxisNum,plAxStatus,nCount))
		return FALSE;
	return TRUE;
}

LONG CGgMotion::GetAxisMode( )
{
	LONG lAxStatus=0;
	long Mod[MAX_AXIS_NUM];
	ZeroMemory(Mod, sizeof(Mod));
	for (USHORT i = 0; i < m_ulAxisCount; i++)
	{
		GT_GetPrfMode(m_nCardID, i+1, &Mod[i]);
		lAxStatus |=( Mod[i]&0xf)<<(i*4);
	}
	return lAxStatus;
}

BOOL CGgMotion::GetSensorState(USHORT AxisNum,UINT sensor,UINT &nOnoff)
{
	BOOL bResult(FALSE);
	LONG lValue(0);
	int nType;
	if (AxisNum>m_ulAxisCount||!m_bInit)
		AxisNum = ALL_AXES;
	switch (sensor)
	{
	case PosSensor:
	case NegSensor:
		nType = sensor;
		break;
	case HomeSensor:
		nType = MC_HOME;
		break;
	default:
		return FALSE;
	}
	bResult = GetInput(AxisNum,lValue,nType);
	nOnoff = lValue;
	return bResult;
}

CString CGgMotion::GetAxName(USHORT AxisNum)
{
	if (AxisNum<MAX_AXIS_NUM)
		return	m_strAxName.GetAt(AxisNum);
	return _T("");
}

BOOL CGgMotion::SetAxName(USHORT AxisNum, CString str)
{
	if (AxisNum >=MAX_AXIS_NUM)
		return 0;
	m_strAxName.SetAt(AxisNum, str);
	return 1;
}

void CGgMotion::Debug_CrdInfo(BYTE nCrd)
{
	if (m_nCrdPrm[nCrd].dimension < 2 || m_nCrdPrm[nCrd].dimension>4)
		return ;
	long space;
	long lSegment(0);
	long lSegment2(0);
	short sRun(0);
	double dPosition[4] = {0};
	CString str;
	GT_CrdStatus(m_nCardID, nCrd + 1, &sRun, &lSegment, 0);// 查询坐标系的FIFO的插补运动状态  
	GT_GetRemainderSegNum(m_nCardID, nCrd + 1, &lSegment2, 0);
	GT_CrdSpace(m_nCardID, nCrd + 1, &space);
	GT_GetCrdPos(m_nCardID, nCrd + 1, dPosition);
	for (short i = 0; i < m_nCrdPrm[nCrd].dimension; i++)
		dPosition[i] = PulseToUnit(m_nCrdAxis[nCrd][i], dPosition[i]);
	str.Format(_T("Crd%d:sp=%d,IsRun=%d,dSegment=%d,wSegment=%d;X=%.3f,Y=%.3f,Z=%.3f"), nCrd + 1, space,sRun, lSegment, lSegment2, dPosition[0], dPosition[1], dPosition[2]);
	if (ShowMessage)
	{
		ShowMessage(str, TRUE, 5);
	}
}

int CGgMotion::AxisGoLimit(USHORT AxisNum, USHORT nDireFlag)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return -1;
	}
	UINT nFind(0), nSucces(0);
	USHORT i(1), j(0);
	BOOL bPosLimit(FALSE);
	BOOL bNegLimit(FALSE);
	int nNumber(0);
	int nResult(0);
	int nDir = nDireFlag;
	long lGpiValue;
	nSucces = AxisNum;
	//***************set param and move************
	for (i = 1; i<m_ulAxisCount + 1; i++)
	{
		j = 1 << (i - 1);
		if (AxisNum & j)
		{
			GT_LmtsOff(m_nCardID,i, (nDir & j) ? MC_LIMIT_POSITIVE :MC_LIMIT_NEGATIVE);
			GT_ClrSts(m_nCardID, i);
			if (m_bEStop || m_nAlarm&j)
			{
				m_sErrorMsg.Format(_T("%d号控制器%d轴报警状态"), m_nCardID, i);
				AxStop(0, TRUE);
				return -1;
			}
			GT_GetDi(m_nCardID, MC_LIMIT_POSITIVE, &lGpiValue);
			bPosLimit = lGpiValue & j;
			GT_GetDi(m_nCardID, MC_LIMIT_NEGATIVE, &lGpiValue);
			bNegLimit = lGpiValue & j;

			if ((bPosLimit && (nDir&j)) || (bNegLimit && !(nDir&j))) {
				nFind |= j;
				continue;
			}
			nResult = AxVelMove(i, m_dHomeVel[i - 1], m_dHomeAcc[i - 1], nDireFlag & j);
			if (!nResult)
			{
				m_sErrorMsg.Format(_T("%d号控制器%d轴走极限位运动启动失败"), m_nCardID, i);
				return -2;
			}
			nNumber++;//同时运动轴数;
		}
	}

	//*****************check home and stop************
	long pos[MAX_AXIS_NUM];
	ZeroMemory(pos, sizeof(pos));
	std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now() + std::chrono::seconds(20);
	while (AxisNum^nFind)
	{
		for (i = 1; i<m_ulAxisCount + 1; i++)
		{
			if (m_bEStop)
			{
				AxStop(0, TRUE);
				return -1;
			}
			j = 1 << (i - 1);
			if ((AxisNum & j) && !(nFind & j))
			{
				GT_GetDi(m_nCardID, MC_LIMIT_POSITIVE, &lGpiValue);
				bPosLimit = lGpiValue & j;
				GT_GetDi(m_nCardID, MC_LIMIT_NEGATIVE, &lGpiValue);
				bNegLimit = lGpiValue & j;

				long Axstatus(0);
				GT_GetSts(m_nCardID, i, &Axstatus);
				if (Axstatus & 0x400)//运动中
				{
					if ((bPosLimit && (nDir&j)) || (bNegLimit && !(nDir&j)))//停止
						AxStop(i);
				}
				else
				{
					if ( m_nAlarm&j)
					{
						GT_ClrSts(m_nCardID, i);
						GT_AxisOn(m_nCardID, i);
					}
					if ((bPosLimit && (nDir&j)) || (bNegLimit && !(nDir&j))) {
						nFind |= j;
					}
					else if (std::chrono::steady_clock::now() >t)
					{
						AxStop(0, TRUE);
						return -1;
					}

				}
			}
		}
	}
	return nFind == AxisNum?0: nFind;
}

BOOL CGgMotion::ResetAxisErr()
{ 
	SetOutput(ALL_AXES,TRUE,200, MC_CLEAR);
	Sleep(250);
// 	GT_ClrSts(m_nCardID, 1, m_ulAxisCount);
	SetEStop(FALSE);
	if (0)
	{
		long lAxisStatus[MAX_AXIS_NUM] = { 0 };
		GT_GetSts(m_nCardID, 1, lAxisStatus, m_ulAxisCount);
		for(USHORT i=0;i<m_ulAxisCount;i++)	
		{
			if (((lAxisStatus[i]>>9)&0x07)==1)
			{
				double dPosition(0.0);
				GT_GetAxisEncPos(m_nCardID, i + 1, &dPosition, 1);
				GT_GetPrfPos(m_nCardID, i + 1, &dPosition, 1);
				GT_GetEncPos(m_nCardID, i + 1, &dPosition, 1);
				GT_SetPrfPos(m_nCardID, i+1,dPosition);
			}
		}
		GT_SynchAxisPos(m_nCardID, (1 << m_ulAxisCount) - 1);
	}
	GT_ClrSts(m_nCardID, 1, m_ulAxisCount);
//	SetAxSvOn(TRUE);
	return TRUE;

}

BOOL CGgMotion::SetAxSvOn(BOOL OnOff, USHORT AxisNum, USHORT			nDrvDelayTime)
{ 
	USHORT i(1);
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	if (AxisNum>m_ulAxisCount)
		AxisNum = 0;
	i=AxisNum ? AxisNum:1;
	do
	{
		OnOff ? GT_AxisOn(m_nCardID,i):GT_AxisOff(m_nCardID,i);
		i++;
		if ((i < (m_ulAxisCount + 1)) && (AxisNum == 0))
		{
			Sleep(nDrvDelayTime);
			continue;
		}
		break;
	} while (1);
	return TRUE;
}

BOOL CGgMotion::SetAxDelaySvOn(USHORT AxisNum, USHORT	nDrvDelayTime)
{
	USHORT i(1);
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	if (AxisNum > m_ulAxisCount)
		AxisNum = 0;
	i = AxisNum ? AxisNum : 1;
	nDrvDelayTime= nDrvDelayTime >8100? 32400: (nDrvDelayTime *4);
	USHORT nHoldTime = nDrvDelayTime ;
	do
	{
		GT_SetDoBitReverse(m_nCardID, MC_ENABLE, i, 1, nHoldTime);
		i++;
		if ((i < (m_ulAxisCount + 1)) && (AxisNum == 0))
		{
			nHoldTime += nDrvDelayTime;
			if (nHoldTime > 32760)
				nHoldTime = 32760;
			continue;
		}
		break;
	} while (1);
	return TRUE;
}

BOOL CGgMotion::SetAxVelLimit(USHORT AxisNum, double dvel /*= 400*/ , double dAcc)
{
	if (AxisNum >= MAX_AXIS_NUM)
		return FALSE;
	if(dvel>0.01)
		m_dLimitVel[AxisNum] = dvel;
	if (dAcc>0.01)
		m_dLimitAcc[AxisNum] = dAcc;
	return TRUE;
}

BOOL CGgMotion:: HardLimitConfig(USHORT AxisNum,ULONG OnOff,ULONG HighLow)
{ 
	if(!AxisNum||!m_bInit)
		return FALSE;
	if (OnOff)
	{
		 GT_LmtsOn(m_nCardID,AxisNum);//返回值检测？
		if (!HighLow)
		{
			GT_LmtSns(m_nCardID,1<<(AxisNum-1));
		}
		return TRUE;
	}
	GT_LmtsOff(m_nCardID,AxisNum);
	return TRUE;
}

BOOL CGgMotion:: SoftLimitConfig(USHORT AxisNum,ULONG OnOff,double PosLimit,double NegLimit)
{ 
	if(!AxisNum||!m_bInit)
		return FALSE;
	PosLimit = UnitToPulse(AxisNum,PosLimit);
	NegLimit = UnitToPulse(AxisNum,NegLimit);
	OnOff ? GT_SetSoftLimit(m_nCardID,AxisNum,PosLimit,NegLimit):GT_SetSoftLimit(m_nCardID,AxisNum,0x7fffffff,0x80000000);
	return TRUE;
}

BOOL CGgMotion::HomeConfig(USHORT AxisNum,ULONG HighLow)
{ 
	if(!AxisNum||!m_bInit)
		return FALSE;
	return 0;
}

BOOL CGgMotion::CheckRuninConfig(BYTE nCrd)
{
	if (!m_bInit || nCrd > 1)
		return FALSE;
	int nResult(0);
	TCrdPrm		crdPrm;
	nResult = GT_GetCrdPrm(m_nCardID, nCrd + 1, &crdPrm);
	if (nResult == 0)
	{
		if ((m_nCrdPrm[nCrd].dimension == crdPrm.dimension))
			return 1;
	}
	return 0;
}

BOOL CGgMotion::RuninConfig(BYTE nCrd, BYTE AxisNum , BYTE X , BYTE Y , BYTE Z , BYTE A )
{
	if (!m_bInit||AxisNum>4|| nCrd>1)
		return FALSE;
	int axisLimitMode[8]={0};
	long Mod[4];
	int nResult(0);
	ZeroMemory(Mod, sizeof(Mod));
	ZeroMemory(axisLimitMode, sizeof(axisLimitMode));
	m_nCrdPrm[nCrd].dimension = AxisNum;  // 建立N维的坐标系
	m_nCrdPrm[nCrd].setOriginFlag = 1;                    // 需要设置加工坐标系原点位置
	ZeroMemory(&m_nCrdPrm[nCrd].originPos, sizeof(m_nCrdPrm[nCrd].originPos));
	ZeroMemory(&m_nCrdPrm[nCrd].profile, sizeof(m_nCrdPrm[nCrd].profile));
	ZeroMemory(&m_nCrdAxis[nCrd], sizeof(m_nCrdAxis[nCrd]));
	AxCrdStop(nCrd+1);
	long mask = 0;
	switch (AxisNum)
	{
	case 4:
		m_nCrdAxis[nCrd][3] = A+1;
		m_nCrdPrm[nCrd].profile[A] = 4;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][3]);
		mask |= 1 << A;
		axisLimitMode[3] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//a轴限制速度和加速度
	case 3:
	default:
		m_nCrdAxis[nCrd][2] = Z+1;
		m_nCrdPrm[nCrd].profile[Z] = 3;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][2]);
		mask |= 1 << Z;
		axisLimitMode[2] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//z轴限制速度和加速度
	case 2:
		m_nCrdAxis[nCrd][0] = X+1;
		m_nCrdAxis[nCrd][1] = Y+1;
		m_nCrdPrm[nCrd].profile[X] = 1;
		m_nCrdPrm[nCrd].profile[Y] = 2;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][0]);
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][1]);
		mask |= 1 << X;
		mask |= 1 << Y;
		axisLimitMode[0] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//x轴限制速度和加速度
		axisLimitMode[1] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//y轴限制速度和加速度
		break;
	}
	GT_Stop(m_nCardID, mask, 0);
	Sleep(25);
	nResult = GT_SetCrdPrm(m_nCardID, nCrd+1, &m_nCrdPrm[nCrd]);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("配置座标系:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	nResult = GT_SetCrdStopDec(m_nCardID, nCrd + 1, 10, 100);
	if (USING_NEWLOOKAHEAD){
		EMachineMode machineMode = NORMAL_THREE_AXIS;// 机床类型
		TLookAheadParameter lookAheadPara = {0};     // 前瞻参数
		lookAheadPara.lookAheadNum= 200;// 前瞻缓冲区大小段
		lookAheadPara.time= 0.05;// 时间常数-通过调节时间常数可以调节尖角处的减速幅度，一般设置为0.01，时间常数越小，插补合成终点速度降的越低，时间常数越大，插补合成终点速度越高
		lookAheadPara.radiusRatio= 0.1;//曲率参数-通过调节参数可以调节曲率的限制幅度，初始可设置成1，比率越大，允许速度越高。
		for (BYTE i = 0; i < 8; ++i){
			lookAheadPara.vMax[i] = m_dLimitVel[i];//轴最大速度限制
			lookAheadPara.aMax[i] = m_dLimitAcc[i];//轴最大加速度限制
			lookAheadPara.DVMax[i] = 5000;//轴速度跳变限制
			lookAheadPara.axisRelation[i] = i + 1;//<4?m_nCrdAxis[nCrd][i]:0;//坐标系轴与前瞻轴映射
			lookAheadPara.scale[i] = m_dAxisResolution[X];//脉冲当量
			axisLimitMode[i] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//y轴限制速度和加速度
		}
		nResult = GT_SetupLookAheadCrd(m_nCardID, nCrd + 1, machineMode);//加载前瞻，设置机床模型
		if (nResult == 0)
		{
 			nResult = GT_SetAxisLimitModeLa(m_nCardID, nCrd + 1, axisLimitMode);         //  设置轴限制
			nResult = GT_SetAxisVelValidModeLa(m_nCardID, nCrd + 1, ((1<< AxisNum)-1)&0x07);
			nResult = GT_InitLookAheadEx(m_nCardID, nCrd + 1, &lookAheadPara, 0, 0);//初始化前瞻
		}
		else
		{
			m_sErrorMsg = GetErrorCodeText(nResult, _T("配置前瞻:"));
			if (ShowMessage)
			{
				ShowMessage(m_sErrorMsg, TRUE, 5);
				m_sErrorMsg = _T("");
			}
			return FALSE;
		}

	}
	else
	{
		nResult = GT_InitLookAhead(m_nCardID, nCrd + 1, 0, 5, 50, 100, m_tForeData[nCrd]);//初始化插补前瞻缓存区。 
		nResult = GT_InitLookAhead(m_nCardID, nCrd + 1, 1, 5, 50, 100, &m_tForeData[nCrd][100]);

	}
	GT_CrdClear(m_nCardID, nCrd + 1, 0);// 清除fifo数据
	GT_CrdClear(m_nCardID, nCrd + 1, 1);
	m_bIsRuninMode[nCrd] = FALSE;
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("初始化前瞻:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return 0;
	}
	for (int i = 0; i < AxisNum; i++)
	{
		nResult = GT_GetPrfMode(m_nCardID, m_nCrdAxis[nCrd][i], &Mod[i]);
		if (Mod[i] != 5)
		{
			m_sErrorMsg.Format(_T("坐标系%d轴%d模式%d!=5不正确"), nCrd+1, m_nCrdAxis[nCrd][i], Mod[i]);
			if (ShowMessage)
			{
				ShowMessage(m_sErrorMsg, TRUE, 5);
				m_sErrorMsg = _T("");
			}
			return FALSE;
		}
	}
	m_bIsRuninMode[nCrd] = nCrd+1;
	return TRUE;
}

BOOL CGgMotion::RuninConfigRel(BYTE nCrd, BYTE AxisNum, BYTE X, BYTE Y, BYTE Z, BYTE A)
{
	if (!m_bInit || AxisNum > 4 || nCrd > 1)
		return FALSE;
	long Mod[4];
	int nResult(0);
	ZeroMemory(Mod, sizeof(Mod));
	int axisLimitMode[8] = { 0 };
	ZeroMemory(axisLimitMode, sizeof(axisLimitMode));
	m_nCrdPrm[nCrd].dimension = AxisNum;  // 建立N维的坐标系
	m_nCrdPrm[nCrd].setOriginFlag = 0;                    // 需要设置加工坐标系原点位置
	ZeroMemory(&m_nCrdPrm[nCrd].profile, sizeof(m_nCrdPrm[nCrd].profile));
	ZeroMemory(&m_nCrdAxis[nCrd], sizeof(m_nCrdAxis[nCrd]));
	long mask = 0;
	switch (AxisNum)
	{
	case 4:
		m_nCrdAxis[nCrd][3] = A + 1;
		m_nCrdPrm[nCrd].profile[A] = 4;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][3]);
		mask |= 1 << A;
	case 3:
	default:
		m_nCrdAxis[nCrd][2] = Z + 1;
		m_nCrdPrm[nCrd].profile[Z] = 3;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][2]);
		mask |= 1 << Z;
	case 2:
		m_nCrdAxis[nCrd][0] = X + 1;
		m_nCrdAxis[nCrd][1] = Y + 1;
		m_nCrdPrm[nCrd].profile[X] = 1;
		m_nCrdPrm[nCrd].profile[Y] = 2;
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][0]);
		GT_PrfTrap(m_nCardID, m_nCrdAxis[nCrd][1]);
		mask |= 1 << X;
		mask |= 1 << Y;
		break;
	}
	GT_Stop(m_nCardID, mask, 0);
	Sleep(25);
	nResult = GT_SetCrdPrm(m_nCardID, nCrd + 1, &m_nCrdPrm[nCrd]);
	nResult = GT_SetCrdStopDec(m_nCardID, nCrd + 1, 10, 100);
	if (USING_NEWLOOKAHEAD) {
		EMachineMode machineMode = NORMAL_THREE_AXIS;// 机床类型
		TLookAheadParameter lookAheadPara = {0};     // 前瞻参数
		lookAheadPara.lookAheadNum = 1024;// 前瞻缓冲区大小段
		lookAheadPara.time = 0.1;// 时间常数-通过调节时间常数可以调节尖角处的减速幅度，一般设置为0.01，时间常数越小，插补合成终点速度降的越低，时间常数越大，插补合成终点速度越高
		lookAheadPara.radiusRatio = 0.01;//曲率参数-通过调节参数可以调节曲率的限制幅度，初始可设置成1，比率越大，允许速度越高。
		for (BYTE i = 0; i < 8; ++i) {
			lookAheadPara.vMax[i] = 1000;//轴最大速度限制
			lookAheadPara.aMax[i] = 98000;//轴最大加速度限制
			lookAheadPara.DVMax[i] = 5000;//轴速度跳变限制
			lookAheadPara.axisRelation[i] = i+1;//< 4 ? m_nCrdAxis[nCrd][i] : 0;//坐标系轴与前瞻轴映射
			lookAheadPara.scale[i] = m_dAxisResolution[X];//脉冲当量
			axisLimitMode[i] = AXIS_LIMIT_MAX_VEL | AXIS_LIMIT_MAX_ACC;//y轴限制速度和加速度
		}
		nResult = GT_SetupLookAheadCrd(m_nCardID, nCrd + 1, machineMode);//加载前瞻，设置机床模型
		if (nResult == 0)
		{
			nResult = GT_SetAxisLimitModeLa(m_nCardID, nCrd + 1, axisLimitMode);         //  设置轴限制
			nResult = GT_SetAxisVelValidModeLa(m_nCardID, nCrd + 1, (1 << AxisNum) - 1);
			nResult = GT_InitLookAheadEx(m_nCardID, nCrd + 1, &lookAheadPara, 0, 0);//初始化前瞻
		}
		else
		{
			m_sErrorMsg = GetErrorCodeText(nResult, _T("配置前瞻:"));
			if (ShowMessage)
			{
				ShowMessage(m_sErrorMsg, TRUE, 5);
				m_sErrorMsg = _T("");
			}
			return FALSE;
		}
	}
	else
	{
		nResult = GT_InitLookAhead(m_nCardID, nCrd + 1, 0, 5, 50, 100, m_tForeData[nCrd]);//初始化插补前瞻缓存区。 
		nResult = GT_InitLookAhead(m_nCardID, nCrd + 1, 1, 5, 50, 100, &m_tForeData[nCrd][100]);

	}
	GT_CrdClear(m_nCardID, nCrd + 1, 0);// 清除fifo数据
	GT_CrdClear(m_nCardID, nCrd + 1, 1);
	m_bIsRuninMode[nCrd] = FALSE;
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("初始化前瞻:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return 0;
	}
	for (int i = 0; i < AxisNum; i++)
	{
		nResult = GT_GetPrfMode(m_nCardID, m_nCrdAxis[nCrd][i], &Mod[i]);
		if (Mod[i] != 5)
			return FALSE;
	}
	m_bIsRuninMode[nCrd] = (nCrd + 1)|0x10;
	return TRUE;
}

BOOL CGgMotion::BreakRunin(USHORT AxisNum)
{
	int nResult(0);
	nResult = GT_PrfTrap(m_nCardID, AxisNum);
	return !nResult;
}

BOOL CGgMotion::ConfigForAssessTime(BYTE nCrd, BYTE bOn, TPreStartPos* pPreStartPos)
{
	if (!m_bInit || m_nCrdPrm[nCrd].dimension<2 || USING_NEWLOOKAHEAD==0)
		return FALSE;
	long Mod[8];
	int nResult(0);
	ZeroMemory(Mod, sizeof(Mod));
	nResult = GT_SetCrdPrm(m_nCardID, nCrd+1, &m_nCrdPrm[nCrd]);
	nResult = GT_SetCrdStopDec(m_nCardID, nCrd+1, 1, 100);
	m_bIsRuninMode[nCrd] = FALSE;

	EMachineMode machineMode = NORMAL_THREE_AXIS;// 机床类型
	TLookAheadParameter lookAheadPara;     // 前瞻参数
	lookAheadPara.lookAheadNum = 1024;// 前瞻缓冲区大小段
	lookAheadPara.time = 0.1;// 时间常数-通过调节时间常数可以调节尖角处的减速幅度，一般设置为0.01，时间常数越小，插补合成终点速度降的越低，时间常数越大，插补合成终点速度越高
	lookAheadPara.radiusRatio = 0.01;//曲率参数-通过调节参数可以调节曲率的限制幅度，初始可设置成1，比率越大，允许速度越高。
	for (int i = 0; i < 8; ++i){
		lookAheadPara.vMax[i] = 500;//轴最大速度限制
		lookAheadPara.aMax[i] = 10000;//轴最大加速度限制
		lookAheadPara.DVMax[i] = 500;//轴速度跳变限制
		lookAheadPara.axisRelation[i] = i + 1;//<4 ? m_nCrdAxis[nCrd][i] : 0;//坐标系轴与前瞻轴映射
		lookAheadPara.scale[i] = m_dAxisResolution[m_nCrdAxis[nCrd][0]];//脉冲当量
	}
	nResult = GT_SetupLookAheadCrd(m_nCardID, nCrd+1, machineMode);//加载前瞻，设置机床模型
	if (bOn)
	{
		nResult = GT_InitLookAheadEx(m_nCardID, nCrd+1, &lookAheadPara, 0, 1, pPreStartPos);//初始化前瞻
	}
	else
	{
		nResult = GT_InitLookAheadEx(m_nCardID, nCrd+1, &lookAheadPara, 0, 0);//初始化前瞻
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("配置评估运动时间:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	GT_CrdClear(m_nCardID, nCrd+1, 0);// 清除fifo数据
	GT_CrdClear(m_nCardID, nCrd+1, 1);
	for (int i = 0; i < m_nCrdPrm[nCrd].dimension; i++)
	{
		nResult = GT_GetPrfMode(m_nCardID, m_nCrdAxis[nCrd][i], &Mod[i]);
		if (Mod[i] != 5)
			return FALSE;
	}
	m_bIsRuninMode[nCrd] = nCrd+1;
	return TRUE;
}

BOOL CGgMotion::GetAssessTime(BYTE nCrd, double& dCostTime, USHORT nSegment)
{
	int nResult(0);
	if (m_bIsRuninMode == 0)
		return FALSE;
	if (nSegment)
	{
		nResult = GT_GetCrdSegmentTime(m_nCardID, nCrd+1, nSegment, &dCostTime,0,0);
	}
	else{
		if (!USING_NEWLOOKAHEAD || m_bIsRuninMode[nCrd] == (nCrd + 1)){
			TCrdTime tt;
			ZeroMemory(&tt,sizeof(tt));
			if (USING_NEWLOOKAHEAD)
				nResult = GT_CrdDataEx(m_nCardID, nCrd+1, NULL);
			else
				nResult = GT_CrdData(m_nCardID, nCrd+1, NULL);
			nResult=GT_GetCrdTime(m_nCardID, nCrd+1, &tt, 0);
			dCostTime = tt.time;
		}else
			nResult = GT_GetMotionTimeEx(m_nCardID, nCrd+1, &dCostTime, 0);
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("获取预估时间指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::AddInpTo(BYTE nCrd, const TrackPoint& tPoint, BOOL bNotEnd)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	if (m_nCrdPrm[nCrd].dimension==2)
		return AddInpTo2D(nCrd, tPoint, bNotEnd);
	else if (m_nCrdPrm[nCrd].dimension == 4)
		return AddInpTo4D(nCrd, tPoint, bNotEnd);
	int nResult(0);
	long lSpace(0);
	
	double Vel = tPoint.Vel>0.0001  ? tPoint.Vel:(tPoint.Vel>ZERO_FL ? 0.001:m_dCrdVel[nCrd]);
	double Acc ;
	double PosX;
	double PosY;
	double PosZ;
	if (USING_NEWLOOKAHEAD)
	{
		Acc = tPoint.ACC > 0.25 ? tPoint.ACC  :(tPoint.ACC > ZERO_FL ? 0.25:m_dCrdAcc[nCrd]);
		PosX = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		PosZ = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
		if (!bNotEnd)
			nResult = GT_LnXYZG0Ex(m_nCardID, nCrd+1, PosX, PosY, PosZ, Vel, Acc,0,0);
		else
			nResult = GT_LnXYZEx(m_nCardID, nCrd+1, PosX, PosY, PosZ, Vel, Acc, 0, 0);
	}
	else{
		Acc = tPoint.ACC>ZERO_FL ? tPoint.ACC *0.001 : m_dCrdAcc[nCrd] *0.001;
		PosX = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		PosZ = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
		Vel = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Vel) *0.001);
		Acc = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Acc) *0.001);
		if (!bNotEnd)
			nResult = GT_LnXYZG0(m_nCardID, nCrd+1, PosX, PosY, PosZ, Vel, Acc);
		else
			nResult = GT_LnXYZ(m_nCardID, nCrd+1, PosX, PosY, PosZ, Vel, Acc);
	}

	if (nResult != 0&&nResult!=102)
	{
		GT_CrdSpace(m_nCardID, nCrd + 1,&lSpace);
		if (lSpace == 0)
			m_sErrorMsg.Format(_T("%d号控制器运动缓冲区不足,错误码%d"), m_nCardID,nResult);
		else 
			m_sErrorMsg = GetErrorCodeText(nResult,_T("添加三维直线:"));
		TRACE1("---->After Space:%d\n", lSpace);
		return FALSE;
	}

	return TRUE;
}


BOOL CGgMotion::AddInpTo2D(BYTE nCrd, const TrackPoint& tPoint, BOOL bNotEnd)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	int nResult(0);
	long lSpace(0);

	double Vel = tPoint.Vel > 0.0001 ? tPoint.Vel : (tPoint.Vel > ZERO_FL ? 0.001 : m_dCrdVel[nCrd]);
	double Acc ;
	double PosX ;
	double PosY ;
	if (USING_NEWLOOKAHEAD)
	{
		Acc = tPoint.ACC > 0.25 ? tPoint.ACC : (tPoint.ACC > ZERO_FL ? 0.25 : m_dCrdAcc[nCrd]);
		PosX = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		if (!bNotEnd)
			nResult = GT_LnXYG0Ex(m_nCardID, nCrd+1, PosX, PosY, Vel, Acc, 0, 0);
		else
			nResult = GT_LnXYEx(m_nCardID, nCrd+1, PosX, PosY, Vel, Acc, 0, 0);
	}
	else{
		Acc = tPoint.ACC > 0.1 ? tPoint.ACC *0.001 : m_dCrdAcc[nCrd] *0.001;
		PosX = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		Vel = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Vel) *0.001);
		Acc = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Acc) *0.001);
		if (!bNotEnd)
			nResult = GT_LnXYG0(m_nCardID, nCrd+1, PosX, PosY, Vel, Acc);
		else
			nResult = GT_LnXY(m_nCardID, nCrd+1, PosX, PosY, Vel, Acc);
	}
	if (nResult != 0 && nResult != 102)
	{
		GT_CrdSpace(m_nCardID, nCrd + 1, &lSpace);
		if (lSpace == 0)
			m_sErrorMsg.Format(_T("%d号控制器运动缓冲区不足"), m_nCardID);
		else
			m_sErrorMsg = GetErrorCodeText(nResult, _T("添加二维直线:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}

	return TRUE;
}

BOOL CGgMotion::AddInpTo4D(BYTE nCrd, const TrackPoint& tPoint, BOOL bNotEnd)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	int nResult(0);
	long lSpace(0);

	double Vel = tPoint.Vel > 0.0001 ? tPoint.Vel : (tPoint.Vel > ZERO_FL ? 0.001 : m_dCrdVel[nCrd]);
	double Acc;
	double PosX;
	double PosY;
	double PosZ;
	double PosA;
	if (USING_NEWLOOKAHEAD)
	{
		Acc = tPoint.ACC > 0.25 ? tPoint.ACC : (tPoint.ACC > ZERO_FL ? 0.25 : m_dCrdAcc[nCrd]);
		PosX = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		PosZ = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
		PosA = UnitToCrd(m_nCrdAxis[nCrd][3], tPoint.EndPoint[3]);
		if (!bNotEnd)
			nResult = GT_LnXYZAG0Ex(m_nCardID, nCrd + 1, PosX, PosY, PosZ, PosA, Vel, Acc, 0, 0);
		else
			nResult = GT_LnXYZAEx(m_nCardID, nCrd + 1, PosX, PosY, PosZ, PosA, Vel, Acc, 0, 0);
	}
	else {
		Acc = tPoint.ACC > ZERO_FL ? tPoint.ACC *0.001 : m_dCrdAcc[nCrd] * 0.001;
		PosX = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		PosZ = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
		PosA = UnitToPulse(m_nCrdAxis[nCrd][3], tPoint.EndPoint[3]);
		Vel = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Vel) *0.001);
		Acc = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Acc) *0.001);
		if (!bNotEnd)
			nResult = GT_LnXYZAG0(m_nCardID, nCrd + 1, PosX, PosY, PosZ, PosA, Vel, Acc);
		else
			nResult = GT_LnXYZA(m_nCardID, nCrd + 1, PosX, PosY, PosZ, PosA, Vel, Acc);
	}

	if (nResult != 0 && nResult != 102)
	{
		GT_CrdSpace(m_nCardID, nCrd + 1, &lSpace);
		if (lSpace == 0)
			m_sErrorMsg.Format(_T("%d号控制器运动缓冲区不足"), m_nCardID);
		else
			m_sErrorMsg = GetErrorCodeText(nResult, _T("添加四维直线:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}

	return TRUE;
}

BOOL CGgMotion::AddArcInpTo(BYTE nCrd, const TrackPoint& tPoint, double dRad)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return FALSE;
	}
	int nResult(0);
	long lSpace(0);
	double Vel = tPoint.Vel>0.01 ? tPoint.Vel:m_dCrdVel[nCrd];
	double Acc = tPoint.ACC>0.05 ? tPoint.ACC:m_dCrdAcc[nCrd];
	double PosX ;
	double PosY ;

	if (USING_NEWLOOKAHEAD)
	{
		PosX = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
		nResult = GT_ArcXYREx(m_nCardID, nCrd + 1, PosX, PosY, dRad, tPoint.nDir&0x01, Vel, Acc, 0, 0);
	}
	else
	{
		PosX = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
		PosY = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);

		Vel = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Vel) *0.001);
		Acc = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Acc) *0.000001);
		dRad = abs(UnitToPulse(m_nCrdAxis[nCrd][0], dRad));
		nResult = GT_ArcXYR(m_nCardID, nCrd + 1, PosX, PosY, dRad, tPoint.nDir & 0x01, Vel, Acc);
	}

	if (nResult != 0 && nResult != 102)
	{
		GT_CrdSpace(m_nCardID, nCrd + 1,&lSpace);
		TRACE1("---->Space:%d", lSpace);
		if (lSpace==0)
			m_sErrorMsg.Format(_T("%d号卡运动缓冲区不足"),m_nCardID);
		else
			m_sErrorMsg = GetErrorCodeText(nResult, _T("添加二维圆弧:"));
		return FALSE;
	}
	return TRUE;
}

BOOL CGgMotion::AddArcInpTo(BYTE nCrd, const TrackPoint& tPoint)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return FALSE;
	}
	int nResult(0);
	long lSpace(0);
	USHORT i = (tPoint.nDir&0xf) >> 1;
	double Vel = tPoint.Vel>0.01 ? tPoint.Vel:m_dCrdVel[nCrd];
	double Acc = tPoint.ACC>0.05 ? tPoint.ACC:m_dCrdAcc[nCrd];
	double Pos0,Pos1,CPos0, CPos1;
	if (USING_NEWLOOKAHEAD)
	{
		switch (i)
		{
		case 0://xy平面
			Pos0 = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
			Pos1 = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
			CPos0 = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.CenterPt[0]);
			CPos1 = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.CenterPt[1]);
			nResult = GT_ArcXYC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		case 1://zx平面
			Pos0 = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
			Pos1 = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
			CPos0 = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.CenterPt[2]);
			CPos1 = UnitToCrd(m_nCrdAxis[nCrd][0], tPoint.CenterPt[0]);
			nResult = GT_ArcZXC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		case 2://yz平面
			Pos0 = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
			Pos1 = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
			CPos0 = UnitToCrd(m_nCrdAxis[nCrd][1], tPoint.CenterPt[1]);
			CPos1 = UnitToCrd(m_nCrdAxis[nCrd][2], tPoint.CenterPt[2]);
			nResult = GT_ArcYZC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		}
	}
	else
	{
		Vel = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Vel) *0.001);
		Acc = abs(UnitToPulse(m_nCrdAxis[nCrd][0], Acc) *0.000001);

		switch (i)
		{
		case 0://xy平面
			Pos0 = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
			Pos1 = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
			CPos0 = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.CenterPt[0]);
			CPos1 = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.CenterPt[1]);
			nResult = GT_ArcXYC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		case 1://zx平面
			Pos0 = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
			Pos1 = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.EndPoint[0]);
			CPos0 = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.CenterPt[2]);
			CPos1 = UnitToPulse(m_nCrdAxis[nCrd][0], tPoint.CenterPt[0]);
			nResult = GT_ArcZXC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		case 2://yz平面
			Pos0 = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.EndPoint[1]);
			Pos1 = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.EndPoint[2]);
			CPos0 = UnitToPulse(m_nCrdAxis[nCrd][1], tPoint.CenterPt[1]);
			CPos1 = UnitToPulse(m_nCrdAxis[nCrd][2], tPoint.CenterPt[2]);
			nResult = GT_ArcYZC(m_nCardID, nCrd + 1, Pos0, Pos1, CPos0, CPos1, tPoint.nDir & 0x01, Vel, Acc);
			break;
		}
	}
	if (nResult != 0 && nResult != 102)
	{
		GT_CrdSpace(m_nCardID, nCrd + 1,&lSpace);
		if (lSpace==0)
			m_sErrorMsg.Format(_T("%d号卡运动缓冲区不足"),m_nCardID);
		else
			m_sErrorMsg = GetErrorCodeText(nResult, _T("添加二维圆弧:"));
		TRACE1("---->Space:%d\n", lSpace);
		return FALSE;
	}
	return TRUE;
}

BOOL CGgMotion::RuninMove( BYTE nCrd,BOOL bStart/* =TRUE */)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	long lSpace(0);
	BOOL bRun(0);
	int nResult(1);

	GT_CrdSpace(m_nCardID, nCrd + 1, &lSpace);
	TRACE1("---->Start Space:%d\n", lSpace);

	if (USING_NEWLOOKAHEAD)
		nResult = GT_CrdDataEx(m_nCardID, nCrd+1, NULL);
	else
		nResult = GT_CrdData(m_nCardID, nCrd+1, NULL);
	// 启动运动
	if (bStart)
	{
		nResult = nResult ? nResult : GT_CrdStart(m_nCardID, nCrd+1, 0);
		ResetRuninMoveDoneFlag(nCrd);
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("启动插补指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

void CGgMotion::ResetRuninMoveDoneFlag(BYTE nCrd)
{
	std::unique_lock<std::mutex> _lock(*(crd_mutex[nCrd]));
	m_bCrdDone[nCrd] = FALSE;
	ResetEvent(m_hCrdMotionDone[nCrd]);
}

BOOL CGgMotion::GetRuninMoveDone(BYTE nCrd, USHORT nBuffer/*=0*/)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	long lSegment(0);
	short sRun(0);		
	GT_CrdStatus (m_nCardID,nCrd+1, &sRun, &lSegment, nBuffer);// 查询坐标系的FIFO的插补运动状态  

	std::unique_lock<std::mutex> _lock(*(crd_mutex[nCrd]));
	if (!(m_bCrdDone[nCrd]^sRun))
	{
		m_bCrdDone[nCrd] = !sRun;
		if (!sRun)
		{
			SetEvent(m_hCrdMotionDone[nCrd]);
			TRACE1("---------------->%dDone\n",lSegment);
//			GT_CrdClear(m_nCardID,nCrd+1,nBuffer);
		}
		else
		{
			ResetEvent(m_hCrdMotionDone[nCrd]);
			TRACE("---------------->Reset m_hCrdMotionDone\n");

		}
	}	
	return !sRun;
}

BOOL CGgMotion::Buf_SetOutput(BYTE nCrd, UINT nIndex, BOOL bOnoff)
{
	if (!m_bInit||nIndex>16)
		return FALSE;
	int nResult(1);
	USHORT uMask = nIndex ? 0x01 << (nIndex - 1) : 0xffff;
	if (bOnoff)
		bOnoff = ~uMask;
	else
		bOnoff = uMask;
	if (USING_NEWLOOKAHEAD)
		nResult = GT_BufIOEx(m_nCardID, nCrd+1, MC_GPO, uMask, bOnoff);
	else
		nResult = GT_BufIO(m_nCardID, nCrd+1, MC_GPO, uMask, bOnoff);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("插入IO输出指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::Buf_SetDelay(BYTE nCrd, USHORT nTime, BYTE bComfirm /*= TRUE*/)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	int nResult(1);
	if (USING_NEWLOOKAHEAD)
	{
		nResult = GT_BufDelayEx(m_nCardID, nCrd + 1, nTime);
		if (bComfirm) GT_BufDAEx(m_nCardID, nCrd + 1, 1, 0.0);
	}
	else
		nResult = GT_BufDelay(m_nCardID, nCrd+1, nTime);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("插入延时指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::Buf_SetDA(BYTE nCrd, BYTE nIndex, double dVol)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	short sSetValue(0);
	sSetValue = 3276.7 * dVol;
	int nResult(1);
	if (USING_NEWLOOKAHEAD)
		nResult = GT_BufDAEx(m_nCardID, nCrd+1, 9 + nIndex, sSetValue);
	else
		nResult = GT_BufDA(m_nCardID, nCrd+1, 9 + nIndex, sSetValue);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("插入缓存模拟输出指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::GearConfig(USHORT masterIndex, USHORT slaveIndex, BYTE nFactor)
{
	if (!m_bInit || !masterIndex || !slaveIndex||!nFactor)
		return FALSE;
	int nResult(1);
	GT_PrfGear(m_nCardID, slaveIndex);
	nResult = GT_SetGearMaster(m_nCardID, slaveIndex, masterIndex, GEAR_MASTER_ENCODER);
	for (BYTE i = 0; i < 2; i++)
	{
		if (m_bIsRuninMode[i] && m_nCrdPrm[i].profile[slaveIndex - 1])
			m_bIsRuninMode[i] = FALSE;
	}

	GT_SetGearRatio(m_nCardID, slaveIndex, 4, nFactor, 2);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("配置电子齿轮失败"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::GearMove(USHORT slaveIndex, BYTE nFactor)
{
	if (!m_bInit|| !slaveIndex)
		return FALSE;
	int nResult(1);
	if (nFactor)
		GT_SetGearRatio(m_nCardID, slaveIndex, 4, nFactor, 2);

	nResult = GT_GearStart(m_nCardID, 1<<(slaveIndex-1));
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("启动从轴失败"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

int CGgMotion::AxisComplexHome(USHORT AxisNum, USHORT nDireFlag, BYTE nMode)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return -1;
	}
	UINT nFind(0), nSucces(0);
	USHORT i(1),j(0);
	BOOL bPosLimit(FALSE);
	BOOL bNegLimit(FALSE);
	int nDir = nDireFlag;
	int nNumber(0);
	int nResult(0);
	long lGpiValue;
	nSucces = AxisNum;
	//***************set param and move************
	for(i=1;i<m_ulAxisCount+1;i++)
	{
		j=1<<(i-1);
		if(AxisNum & j)
		{
		//	GT_LmtsOff(m_nCardID,i);
			GT_ClrSts(m_nCardID,i);
			if (m_bEStop||m_nAlarm&j)
			{
				m_sErrorMsg.Format(_T("%d号控制器%d轴报警状态"), m_nCardID, i);
				AxStop(0,TRUE);
				return -1;
			}
			GT_GetDi(m_nCardID, MC_LIMIT_POSITIVE, &lGpiValue);
			bPosLimit = lGpiValue & j;
			GT_GetDi(m_nCardID, MC_LIMIT_NEGATIVE, &lGpiValue);
			bNegLimit = lGpiValue & j;
			if ((bPosLimit && (nDir&j)) || (bNegLimit && !(nDir&j))) {
				continue;
			}
			nResult = AxVelMove(i, m_dHomeVel[i - 1], m_dHomeAcc[i - 1], nDireFlag & j);
			if (!nResult)
			{
				m_sErrorMsg.Format(_T("%d号控制器%d轴复位运动启动失败"),m_nCardID,i);
				return -1;
			}
			nNumber++;//同时运动轴数;
		}
	}

	//*****************check home and stop************
	BOOL bHomeSensor(FALSE);
	UINT bHomeTra(FALSE);
	long pos[MAX_AXIS_NUM];
	ZeroMemory(pos,sizeof (pos));
	while(AxisNum^nFind)
	{
		for (i=1;i<m_ulAxisCount+1;i++)
		{
			if (m_bEStop)
			{
				AxStop(0,TRUE);
				return -1;
			}
			j=1<<(i-1);
			if((AxisNum & j) && !(nFind & j))
			{
				lGpiValue=0;
				short capture(0);
				GT_GetDi(m_nCardID,MC_LIMIT_POSITIVE,&lGpiValue);
				bPosLimit = lGpiValue & j;
				GT_GetDi(m_nCardID,MC_LIMIT_NEGATIVE,&lGpiValue);
				bNegLimit = lGpiValue & j;
				GT_GetDi(m_nCardID,MC_HOME,&lGpiValue);
				bHomeSensor = lGpiValue & j;
				
				long Axstatus(0);
				GT_GetSts(m_nCardID,i,&Axstatus);
				if (Axstatus&0x400)//运动中
				{
					if (bHomeSensor||(bPosLimit&&(nDir&j))||(bNegLimit && !(nDir&j)))//方向不对，停止
						AxStop(i);
				}else
				{
					if(!bHomeSensor||m_nAlarm&j)
					{
						if (bPosLimit && nDir&j)
							nDir &= ~j;//
						if (bNegLimit && !(nDir&j))
							nDir |=j;
						GT_ClrSts(m_nCardID,i);
						GT_AxisOn(m_nCardID,i);
						nResult = AxVelMove(i,m_dHomeVel[i-1],m_dHomeAcc[i-1],nDir & j);
						if (!nResult)
						{
							AxStop(0,TRUE);
							return -2;
						}
					}else{ 
						nFind |=j;
					}
				}
			}
		}
	}
	for (i=1;i<m_ulAxisCount+1;i++)
	{
		Sleep(1);
		j=1<<(i-1);

		if(AxisNum & j)
		{
			if (m_bEStop||m_nAlarm&j)
			{
				AxStop(0,TRUE);
				return -3;
			}
			long lGpiValue(0);
			long Axstatus(0);
			GT_ClrSts(m_nCardID,i);
			GT_AxisOn(m_nCardID,i);
			::WaitForSingleObject(m_hShutDown, 10);
			nResult = AxVelMove(i,m_dHomeVel[i-1]/2,m_dHomeAcc[i-1]/2,~nDireFlag & j);//反向
			if (!nResult)
			{
				AxStop(0,TRUE);
				return -4;
			}
			Sleep(200);
			do 
			{
				GT_GetSts(m_nCardID,i,&Axstatus);
				GT_GetDi(m_nCardID,MC_HOME,&lGpiValue);
				bHomeSensor = lGpiValue & j;
				if (!bHomeSensor && Axstatus&0x400)
				{
					AxStop(i);
					::WaitForSingleObject(m_hShutDown, 10);
				}
				if (m_bEStop)
				{
					AxStop(0,TRUE);
					return -1;
				}
			} while (bHomeSensor || (Axstatus&0x400));

		}
	}
/*
	::WaitForSingleObject(m_hShutDown, 10);
	GT_HomeInit(m_nCardID);
	for (i=1;i<m_ulAxisCount+1;i++)
	{
		Sleep(1);
		if (m_bEStop)
		{
			AxStop(0,TRUE);
			return -1;
		}
		j=1<<(i-1);
		if(AxisNum & j)
		{
			nDir = ((~nDireFlag>>(i-1) & 0x01)<<1) -1;
			GT_Index(m_nCardID,i,10000*nDir,0);
			GT_Home(m_nCardID,i,100000*nDir,1,0.1,0);
		}
	}
	while(nNumber)
	{
		for (i=1;i<(m_ulAxisCount+1);i++)
		{
			if (m_bEStop)
			{
				AxStop(0,TRUE);
				return -1;
			}
			j=1<<(i-1);
			if(AxisNum & j &nSucces)
			{
				USHORT uHomeSts(0);
				long Axstatus(0);
				::WaitForSingleObject(m_hShutDown, 100);
				GT_HomeSts(m_nCardID,i,&uHomeSts);
				if (uHomeSts)//运动执行完
				{
					if (uHomeSts==2)
					{
						AxStop(0,TRUE);
						return nSucces;
					}
					for (size_t de = 0; de < 4; de++)
					{
						GT_GetSts(m_nCardID, i, &Axstatus);
						if (((Axstatus>>9)&0x07)^0x05)
						{
							::WaitForSingleObject(m_hShutDown, 500);
							continue;
						}
						break;
					}
					nNumber--;
					nSucces &= ~j;
					::WaitForSingleObject(m_hShutDown, 500);
					GT_ZeroPos(m_nCardID,i);
				}
			}
		}
	}*/

	return AxisHome(AxisNum, nDireFlag, 0xff, nMode);
}

int CGgMotion::AxisComplexHomeByLimit(USHORT AxisNum, USHORT nDireFlag)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return -1;
	}
	USHORT i(1), j(0);
	BOOL bPosLimit(FALSE);
	BOOL bNegLimit(FALSE);
	int nDir = nDireFlag;
	int nNumber(0);
	int nResult(0);
	long lGpiValue;
	for (i = 1; i < m_ulAxisCount + 1; i++)
	{
		Sleep(1);
		j = 1 << (i - 1);

		if (AxisNum & j)
		{
			if (m_bEStop || m_nAlarm & j)
			{
				m_sErrorMsg.Format(_T("%d号控制器%d轴报警状态"), m_nCardID, i);
				AxStop(0, TRUE);
				return -2;
			}
			long Axstatus(0);
			GT_ClrSts(m_nCardID, i);
			GT_AxisOn(m_nCardID, i);
			GT_GetDi(m_nCardID, MC_LIMIT_POSITIVE, &lGpiValue);
			bPosLimit = lGpiValue & j;
			GT_GetDi(m_nCardID, MC_LIMIT_NEGATIVE, &lGpiValue);
			bNegLimit = lGpiValue & j;
			if ((!bPosLimit && (nDir & j)) || (!bNegLimit && !(nDir & j))) {
				continue;
			}

			::WaitForSingleObject(m_hShutDown, 5);
			nResult = AxVelMove(i, m_dHomeVel[i - 1] / 2, m_dHomeAcc[i - 1] / 2, (~nDireFlag) & j);//反向
			if (!nResult)
			{
				AxStop(0, TRUE);
				return -3;
			}
			Sleep(100);
			do
			{
				GT_GetSts(m_nCardID, i, &Axstatus);
				GT_GetDi(m_nCardID, (nDireFlag & j) ? MC_LIMIT_POSITIVE : MC_LIMIT_NEGATIVE, &lGpiValue);
				nNumber = lGpiValue & j;
				if (!nNumber && (Axstatus & 0x400))
				{
					AxStop(i);
					::WaitForSingleObject(m_hShutDown, 10);
				}
				if (m_bEStop)
				{
					AxStop(0, TRUE);
					return -1;
				}
			} while (nNumber || (Axstatus & 0x400));
		}
	}
	return AxisHome(AxisNum, nDireFlag, 0xff, HOME_MODE_LIMIT_INDEX);
}

int CGgMotion::AxisHomeMid(USHORT AxisNum, USHORT nDireFlag, BYTE nNextOrgMode)
{
	if (!m_bInit||AxisNum<1)
		return -1;
	int nFind(0), nSucces(-1);
	USHORT j(1 << (AxisNum - 1));
	int nNumber(0);
	int nResult(0);
	short status(0);
	long lGpiValue(0);
	long Axstatus(0);
	long AxisResolution = m_dAxisResolution[AxisNum - 1] + ZERO_FL;
	double dPos[2];
	double dtemp[2];
	THomeStatus tHomeSts = {0};
	THomePrm tHomePrm;
	m_sErrorMsg = _T("");
	GT_ZeroPos(m_nCardID, AxisNum);
	//	GT_LmtsOff(m_nCardID,i);
	GT_ClrSts(m_nCardID, AxisNum);
	tHomeSts.error = 11;
	if (m_bEStop || m_nAlarm&j)
	{
		AxStop(0, TRUE);
		m_sErrorMsg.Format(_T("%d号控制器%s轴处于紧急状态"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		goto End;
	}
	GT_GetDi(m_nCardID, MC_HOME, &lGpiValue);
	dPos[0] = nDireFlag ? 0.5 : -0.5;
	dPos[1] = dPos[0]*1.25;
	//
	if (lGpiValue & j)
	{
		dPos[0] = nDireFlag?0.5:-0.5;
		if (m_pWnd != NULL)
			::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)HOME_STAGE_ON_HOME_LIMIT_ESCAPE);
		do
		{
			nResult = AxMoveEx(AxisNum, m_dHomeVel[AxisNum - 1] *2, m_dHomeAcc[AxisNum - 1] *5, dPos[0], 0);
			if (!nResult)
			{
				m_sErrorMsg.Format(_T("%d号控制器%s轴脱离原点信号运动启动失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
				goto End;
			}
			do 
			{
				::WaitForSingleObject(m_hShutDown, 50);
				Axstatus = 0;
				GT_GetSts(m_nCardID, AxisNum, &Axstatus);
			} while ((Axstatus & 0x400));
			GT_GetDi(m_nCardID, MC_HOME, &lGpiValue);
		} while ((lGpiValue & j)&&((++nNumber)<2));
		if (nNumber>1)
		{
			m_sErrorMsg.Format(_T("%d号控制器%s轴脱离原点信号失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
			goto End;
		}
	}

	//
	nResult = GT_GetHomePrm(m_nCardID, AxisNum, &tHomePrm);
	tHomePrm.mode = HOME_MODE_HOME;
	tHomePrm.edge = nFind;
	tHomePrm.searchHomeDistance = AxisResolution * 5;
	tHomePrm.searchIndexDistance = tHomePrm.searchHomeDistance;
	tHomePrm.escapeStep = AxisResolution * 0.5;
	tHomePrm.homeOffset = 0;
	tHomePrm.pad1[0] = 0;
	tHomePrm.pad2[1] = 0;
	tHomePrm.smoothTime = 5;
	tHomePrm.velHigh = AxisResolution* m_dHomeVel[AxisNum - 1] * 0.001;
	tHomePrm.acc = AxisResolution * m_dHomeAcc[AxisNum - 1] * 0.000001;
	tHomePrm.indexDir = nDireFlag ? 1 : -1;
	tHomePrm.moveDir = tHomePrm.indexDir;
	if (tHomePrm.velHigh<0.0001) {
		tHomePrm.velHigh = 0.0001;
	}
	if (tHomePrm.acc<0.00025) {
		tHomePrm.acc = 0.00025;
	}
	tHomePrm.velLow = tHomePrm.velHigh;
	tHomePrm.dec = tHomePrm.acc;

	nResult = GT_GoHome(m_nCardID, AxisNum, &tHomePrm);

	//启动Smart Home 回原点
	if (nResult != SUCCESS)
	{
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		goto End;
	}
	do {
		nResult = GT_GetHomeStatus(m_nCardID, AxisNum, &tHomeSts);    //获取回原点状态
		/*
		switch (tHomeSts.stage)
		{
		case HOME_STAGE_IDLE:
			break;
		case HOME_STAGE_START:
			break;
		case HOME_STAGE_ON_HOME_LIMIT_ESCAPE:
			break;
		case HOME_STAGE_SEARCH_LIMIT:
			break;
		case HOME_STAGE_SEARCH_LIMIT_STOP:
			break;
		case HOME_STAGE_SEARCH_LIMIT_ESCAPE:
			break;
		case HOME_STAGE_SEARCH_LIMIT_RETURN:
			break;
		case HOME_STAGE_SEARCH_LIMIT_RETURN_STOP:
			break;
		case HOME_STAGE_SEARCH_HOME:
			break;
		case HOME_STAGE_SEARCH_HOME_STOP:
			break;
		case HOME_STAGE_SEARCH_HOME_RETURN:
			break;
		case HOME_STAGE_SEARCH_INDEX:
			break;
		case HOME_STAGE_SEARCH_GPI_RETURN:
			break;
		case HOME_STAGE_GO_HOME:
			break;
		case HOME_STAGE_END:
			break;
		}
		*/
		if (status^tHomeSts.stage)
		{
			if (tHomeSts.stage==100)
				tHomeSts.stage = 90;
			if (m_pWnd != NULL)
				::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)tHomeSts.stage);
			status = tHomeSts.stage;
		}
		::WaitForSingleObject(m_hShutDown, 50);
	} while (tHomeSts.run);
	if (tHomeSts.error != HOME_ERROR_NONE) goto End;
	::WaitForSingleObject(m_hShutDown, 550);
	dPos[0] = tHomeSts.capturePos;
	m_sErrorMsg.Format(_T("回零过程数据1：%d"), tHomeSts.capturePos);
	if (ShowMessage)
	{
		ShowMessage(m_sErrorMsg, TRUE, 5);
		m_sErrorMsg = _T("");
	}
	//  启动Home捕获 
	GT_ClearCaptureStatus(m_nCardID, AxisNum);
	GT_SetCaptureSense(m_nCardID, AxisNum, CAPTURE_HOME, nFind^0x01);
	nResult = GT_SetCaptureMode(m_nCardID, AxisNum, CAPTURE_HOME);
	nResult = AxMoveEx(AxisNum, m_dHomeVel[AxisNum - 1], m_dHomeAcc[AxisNum - 1], dPos[1], 0);
	if (!nResult)
	{
		m_sErrorMsg.Format(_T("%d号控制器%s轴捕获原点信号运动启动失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		goto End;
	}
	if (m_pWnd != NULL)
		::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)91);

	do
	{
		::WaitForSingleObject(m_hShutDown, 50);
		Axstatus = 0;
		GT_GetSts(m_nCardID, AxisNum, &Axstatus);
	} while ((Axstatus & 0x400));
	::WaitForSingleObject(m_hShutDown, 550);
	//  查询捕获状态
	nResult = GT_GetCaptureStatus(m_nCardID, AxisNum, &status, &tHomeSts.capturePos);
	if( 0 == status )
	{
		m_sErrorMsg.Format(_T("%d号控制器%s轴捕获原点信号失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		goto End;
	}
	if (nNextOrgMode)
	{
		nResult = GT_GetPrfPos(m_nCardID, AxisNum, &dtemp[0]);
		nResult = GT_GetEncPos(m_nCardID, AxisNum, &dtemp[1]);
		dPos[1] = tHomeSts.capturePos;
		dPos[0] = (dPos[1] + dPos[0])*0.5 + ZERO_FL;

		nResult = GT_GetPrfPos(m_nCardID, AxisNum, &dPos[1]);
		for (; dPos[0] < dPos[1];)
			dPos[0] += AxisResolution;
		m_sErrorMsg.Format(_T("回零过程数据2：%d,%.0f->原点：%.0f"), tHomeSts.capturePos, dPos[1], dPos[0]);
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}

		nResult = AxMoveP(AxisNum, AxisResolution * 0.01, AxisResolution * 0.01, dPos[0]);
		if (!nResult)
		{
			m_sErrorMsg.Format(_T("%d号控制器%s轴移动至下一原点位置运动启动失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
			goto End;
		}
		if (m_pWnd != NULL)
			::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)95);
		do
		{
			::WaitForSingleObject(m_hShutDown, 50);
			Axstatus = 0;
			GT_GetSts(m_nCardID, AxisNum, &Axstatus);
		} while ((Axstatus & 0x400));
		::WaitForSingleObject(m_hShutDown, 550);
		GT_GetDi(m_nCardID, MC_HOME, &lGpiValue);
		if (0 == (lGpiValue & j))
		{
			m_sErrorMsg = _T("原点位置无原点信号");
			nSucces = -1;
		}
		else {
			nSucces = 0;
			::WaitForSingleObject(m_hShutDown, 2500);
			GT_ZeroPos(m_nCardID, AxisNum);
		}
	}
	else
	{
		nResult = GT_GetEncPos(m_nCardID, AxisNum, &dtemp[1]);
		dPos[1] = tHomeSts.capturePos;
		dPos[0] = (dPos[1] + dPos[0])*0.5 + ZERO_FL;
		dPos[1] = dtemp[1]-dPos[0];

		GT_SetPrfPos(m_nCardID, AxisNum, dPos[1]);
		GT_SetEncPos(m_nCardID, AxisNum, dPos[1]);
		GT_SynchAxisPos(m_nCardID, (1 << m_ulAxisCount) - 1);
		nSucces = 0;
	}

	if (m_pWnd != NULL)
		::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)nSucces+100);

End:
	switch (tHomeSts.error)
	{
	case HOME_ERROR_NOT_TRAP_MODE:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:轴不是处于点位运动模式 "), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_DISABLE:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:执行Smart Home回原点的轴未使能 "), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_ALARM:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:执行Smart Home回原点的轴驱动报警"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_STOP:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未完成回原点，轴停止运动"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_STAGE:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:回原点阶段错误"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_HOME_MODE:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:模式错误（例，轴已经启动Smart Home，再重复调用回原点指令，则报错）"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_SET_CAPTURE_HOME:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:设置Home捕获模式失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_NO_HOME:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未找到Home"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_SET_CAPTURE_INDEX:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:设置Index捕获模式失败"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	case HOME_ERROR_NO_INDEX:
		m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未找到Index"), m_nCardID, m_strAxName.GetAt(AxisNum - 1));
		break;
	}
	if (m_pWnd != NULL)
		::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMED, (WPARAM)((m_nCardID << 8) | AxisNum), (LPARAM)tHomeSts.error);
	if (ShowMessage)
		ShowMessage(m_sErrorMsg, TRUE, 5);

	return nSucces;
}

int CGgMotion::AxisHome(USHORT AxisNum, USHORT nDireFlag, BYTE bedge, BYTE nMode)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return -1;
	}
	UINT nFind(bedge), nSucces(0xff);
	USHORT i(1), j(0);
	short status(0);
	vector<BYTE> vNumber;
	int nResult(0);
	THomeStatus tHomeSts = { 0 };
	THomePrm tHomePrm;
	m_sErrorMsg = _T("");
	tHomeSts.error = 11;
	//***************set param and move************
	for (i = 0; i<m_ulAxisCount ; i++)
	{
		j = 1 << i;
		if (AxisNum & j)
		{
			GT_ZeroPos(m_nCardID, i+1);
			GT_ClrSts(m_nCardID, i+1);
			if (m_bEStop || m_nAlarm&j)
			{
				AxStop();
				m_sErrorMsg.Format(_T("%d号控制器%s轴处于紧急状态"), m_nCardID, m_strAxName.GetAt(i));
				goto End;
			}
			long AxisResolution = m_dAxisResolution[i] + ZERO_FL;
			nResult = GT_GetHomePrm(m_nCardID, i+1, &tHomePrm);
			tHomePrm.mode = nMode/*HOME_MODE_HOME*/;
			tHomePrm.edge =( nFind& j)?1:0;
			tHomePrm.searchHomeDistance = 0;
			tHomePrm.searchIndexDistance = 0;
			tHomePrm.escapeStep = AxisResolution * 5;
			tHomePrm.homeOffset = 0;
			tHomePrm.pad1[0] = 1;
			tHomePrm.pad2[1] = 1;
			tHomePrm.smoothTime = 5;
			tHomePrm.velHigh = AxisResolution* m_dHomeVel[i] * 0.001;
			tHomePrm.acc = AxisResolution * m_dHomeAcc[i] * 0.000001;
			tHomePrm.moveDir = (nDireFlag & j) ? 1 : -1;
			switch (nMode)
			{
			default:
			case HOME_MODE_HOME:
			case HOME_MODE_INDEX:
				tHomePrm.indexDir = tHomePrm.moveDir;
				break;
			case HOME_MODE_LIMIT:
				tHomePrm.homeOffset = (nDireFlag & j) ? -2000 : 2000;
			case HOME_MODE_LIMIT_HOME:
			case HOME_MODE_LIMIT_HOME_INDEX:
			case HOME_MODE_LIMIT_INDEX:
				tHomePrm.indexDir = (nDireFlag & j) ? -1 : 1;
				break;
			}
			if (tHomePrm.velHigh < 0.0001) {
				tHomePrm.velHigh = 0.0001;
			}
			if (tHomePrm.acc < 0.00025) {
				tHomePrm.acc = 0.00025;
			}
			tHomePrm.velLow = tHomePrm.velHigh*0.5;
			tHomePrm.dec = tHomePrm.acc;

			nResult = GT_GoHome(m_nCardID, i+1, &tHomePrm);

			//启动Smart Home 回原点
			if (nResult != SUCCESS)
			{
				m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败"), m_nCardID, m_strAxName.GetAt(i));
				goto End;
			}
			vNumber.push_back(i+1);//同时运动轴数;
		}
	}
	nSucces = vNumber.size();
	for (i = 0; i < vNumber.size(); i++)
	{
		j = vNumber.at(i);
		do {
			nResult = GT_GetHomeStatus(m_nCardID, j, &tHomeSts);
			//获取回原点状态
			if (status^tHomeSts.stage)
			{
				if (m_pWnd != NULL)
					::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMING, (WPARAM)((m_nCardID << 8) | j), (LPARAM)tHomeSts.stage);
				status = tHomeSts.stage;
			}
			::WaitForSingleObject(m_hShutDown, 50);
		} while (tHomeSts.run);
		switch (tHomeSts.error)
		{
		case HOME_ERROR_NOT_TRAP_MODE:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:轴不是处于点位运动模式 "), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_DISABLE:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:执行Smart Home回原点的轴未使能 "), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_ALARM:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:执行Smart Home回原点的轴驱动报警"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_STOP:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未完成回原点，轴停止运动"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_STAGE:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:回原点阶段错误"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_HOME_MODE:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:模式错误（例，轴已经启动Smart Home，再重复调用回原点指令，则报错）"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_SET_CAPTURE_HOME:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:设置Home捕获模式失败"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_NO_HOME:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未找到Home"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_SET_CAPTURE_INDEX:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:设置Index捕获模式失败"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		case HOME_ERROR_NO_INDEX:
			m_sErrorMsg.Format(_T("%d号控制器%s轴启动回零失败:未找到Index"), m_nCardID, m_strAxName.GetAt(j - 1));
			break;
		}
		if (m_pWnd != NULL)
			::PostMessage(m_pWnd->m_hWnd, WM_USER_HOMED, (WPARAM)((m_nCardID << 8) | j), (LPARAM)tHomeSts.error);
		if (tHomeSts.error != HOME_ERROR_NONE) goto End;
		nSucces--;
	}
	::WaitForSingleObject(m_hShutDown, 1550);
End:
	if (ShowMessage)
		ShowMessage(m_sErrorMsg, TRUE, 5);
	if (!nSucces)
	{
		for (i = 0; i < vNumber.size(); i++)
		{
			GT_ZeroPos(m_nCardID, vNumber.at(i), 1);
			GT_ClrSts(m_nCardID, vNumber.at(i));
		}
	}else
		AxStop();
	return nSucces;
}

void CGgMotion:: ErrorInfo()
{ 
	
	
	return ;

}

/***************I/O*****************/

BOOL CGgMotion::GetInput(UINT nIndex,LONG &uValue,int nType)
{
	short nResult(FALSE);
	long lGpiValue(0);
	if (!m_bInit||nIndex>MAX_INPUT_PORT ||((nIndex>m_ulAxisCount)&&(nType!=MC_GPI && nType !=MC_GPO)))
		return nResult;
	m_CriticalCard.Lock();
	switch (nType)
	{
	case MC_LIMIT_POSITIVE://正极限
	case MC_LIMIT_NEGATIVE://负极限
	case MC_ALARM://报警
	case MC_HOME://Home
	case MC_GPI://通用输入
	case MC_ARRIVE://电机到位
	case MC_MPG:
		nResult = !GT_GetDi(m_nCardID,nType,&lGpiValue);
		break;
	case MC_ENABLE://伺服输出
	case MC_CLEAR://报警清除
	case MC_GPO://通用输出
		nResult = !GT_GetDo(m_nCardID,nType,&lGpiValue);
		break;
	default:
		break;
	}
	m_CriticalCard.Unlock();
	if (nResult)
		uValue = nIndex ? (lGpiValue>>(nIndex-1))&0x01:(lGpiValue&0xffff);
	return nResult;
}

BOOL CGgMotion::SetOutput(UINT nIndex,BOOL bOnoff,int nType)//起始位为1
{
	short nResult(FALSE);
	LONG lValue(0);
	int i= 32;
	if (!m_bInit||nIndex>MAX_OUTPUT_PORT ||((nIndex>m_ulAxisCount)&&nType<MC_GPO))
		return nResult;
	switch (nType)
	{
	case MC_ENABLE://伺服输出
		i -= 8;
	case MC_CLEAR://报警清除
		i -= 8;
	case MC_GPO://通用输出
		i -= 16-nIndex;
		lValue = !bOnoff ? (nType<MC_GPO ? (1<<m_ulAxisCount)-1:0xffff):0;
		break;
	default:
		return nResult;
		break;
	}
	m_CriticalCard.Lock();
	if(nIndex)
	{
		i -= 1;
		std::unique_lock<std::mutex> _lock(*_mutex);
		if(!m_lockport.at(i))
			nResult = !GT_SetDoBit(m_nCardID,nType,nIndex,!bOnoff);
	}
	else
		nResult = !GT_SetDo(m_nCardID,nType,lValue);	
	m_CriticalCard.Unlock();
	return nResult;
}

BOOL CGgMotion::SetOutput(USHORT nIndex, BOOL bOnoff, USHORT nHoldTime, int nType, BYTE bQuarter)
{
	short nResult(FALSE);
	if (!m_bInit || !nHoldTime||(nIndex > MAX_OUTPUT_PORT) ||((nIndex > m_ulAxisCount) && nType < MC_GPO))
		return nResult;
	if(!bQuarter)
	  nHoldTime *= 4;
	int i = 32;
	USHORT nMax = MAX_OUTPUT_PORT;
	switch (nType)
	{
	case MC_ENABLE://伺服输出
		i -= 8;
	case MC_CLEAR://报警清除
		i -= 24;
		nMax = m_ulAxisCount;
		break;
	case MC_GPO://通用输出
		i = 16;
		break;
	default:
		return nResult;
		break;
	}
	USHORT j= nIndex ? nIndex : 1;
	m_CriticalCard.Lock();
	std::unique_lock<std::mutex> _lock(*_mutex);
	do
	{
		int m = i + j - 1;
		if (!m_lockport.at(m))
		{
			m_lockport.at(m) = 1;
			nResult = !GT_SetDoBitReverse(m_nCardID, nType, j, !bOnoff, nHoldTime);
			LockPort(m, (nHoldTime * 0.25) + 1);
		}
		j++;
	} while ((j < nMax + 1) && (nIndex == 0));
	m_CriticalCard.Unlock();
	return nResult;
}

BOOL  CGgMotion::GetDAC(UINT nIndex,short &dValue)//起始位为1
{
	short nResult(0);
	if (!nIndex||!m_bInit)
		return FALSE;
	m_CriticalCard.Lock();
	nResult = GT_GetDac(m_nCardID, nIndex, &dValue);
	m_CriticalCard.Unlock();
	return nResult ? FALSE:TRUE;
}

BOOL  CGgMotion::GetAD(UINT nIndex, double &dValue, BOOL bInOut)//起始位为1
{
	short nResult(0);
	short sGetValue;
	if (!nIndex || !m_bInit)
		return FALSE;
	m_CriticalCard.Lock();
	if (!bInOut)//0-读取输出；1-读取输入
	{
		nResult = GT_GetDac(m_nCardID, nIndex, &sGetValue);
		dValue = sGetValue;
	}
	else
		nResult = GT_GetAdc(m_nCardID, nIndex, &dValue);
	m_CriticalCard.Unlock();
	return nResult ? FALSE : TRUE;
}

BOOL  CGgMotion::GetAD(UINT nIndex, short& sGetValue)//起始位为1
{
	short nResult(0);
	if (!nIndex || !m_bInit)
		return FALSE;
// 	m_CriticalCard.Lock();
	nResult = GT_GetAdcValue(m_nCardID, nIndex, &sGetValue);
	if(nResult==-8)
		nResult = GT_GetAdcValue(m_nCardID, nIndex, &sGetValue);
	// 	m_CriticalCard.Unlock();
	return nResult ? FALSE : TRUE;
}

BOOL CGgMotion::GetAD(BYTE iStart, short * sGetValue, BYTE nCount)
{
	short nResult(0);
	if (!iStart || !m_bInit)
		return FALSE;
	m_CriticalCard.Lock();
	nResult = GT_GetAdcValue(m_nCardID, iStart, sGetValue, nCount);
	m_CriticalCard.Unlock();
	return nResult ? FALSE : TRUE;
}

BOOL  CGgMotion::GetDA(UINT nIndex, double& dValue)//起始位为1
{
	short nResult(0);
	short sSetValue(0);
	if (nIndex > 3 || !m_bInit)
		return FALSE;
	nResult = GT_GetDac(m_nCardID, 9 + nIndex, &sSetValue);
	if (!nResult)
		dValue = sSetValue / 3276.7;
	return nResult ? FALSE : TRUE;
}

BOOL CGgMotion::SetDA(UINT nIndex,double dVol)//起始位为1
{
	short nResult(1);
	short sSetValue; 
	if(nIndex>3||dVol>10 || dVol<0||!m_bInit)
		return FALSE;
	sSetValue = 3276.7*dVol;
	m_CriticalCard.Lock();
	nResult = GT_SetDac(m_nCardID,9+nIndex,&sSetValue);
	m_CriticalCard.Unlock();

	return nResult? FALSE:TRUE;
}

BOOL CGgMotion::GetLaserOutput(UINT nIndex)
{
	USHORT nBuffer(0);
	GT_GetHSIOOpt(m_nCardID,&nBuffer, nIndex);
	return nBuffer;
}

void CGgMotion::LockPort(USHORT nIndex, USHORT nHoldTime)
{
	thread x([&](USHORT n, USHORT tm) {
		std::chrono::steady_clock::time_point t(std::chrono::steady_clock::now());
		std::this_thread::sleep_until(std::chrono::milliseconds(tm) + t);
		std::unique_lock<std::mutex> _lock(*_mutex);
		m_lockport.at(n) = 0;
		}, nIndex,nHoldTime);
	x.detach();
}

void CGgMotion::SetIndependentAxis(USHORT nIndex, BOOL bOnoff)
{
	if (bOnoff)
	{
		m_ulAxisIndependent |= nIndex;

	} 
	else
	{
		m_ulAxisIndependent &= ~nIndex;
	}
}

BOOL CGgMotion::StartMotionCardMonitor(CWnd * pWnd)
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
		return FALSE;
	}
	m_pWnd = pWnd;
	ResetEvent(m_hShutDown);
	if (!m_bThreadAlive)
	{
		m_Thread = AfxBeginThread(MotionThread, this);
		if (!m_Thread)
			return FALSE;
	}
	TRACE("------------->Motion Monitoring Thread start\n");
	return TRUE;
}
BOOL CGgMotion::StopThread()
{
	if (!m_bInit)
	{
		m_sErrorMsg = _T("未初始化");
		return FALSE;
	}
	do
	{
		SetEvent(m_hShutDown);
	} while (m_bThreadAlive);
	TRACE("------------->Motion Monitoring Thread over …………\n");
	return TRUE;	
}

UINT CGgMotion::MotionThread(LPVOID pParam)
{
	CGgMotion *pGM=(CGgMotion *)pParam;
	LONG iValue;
	LONG temp;
	DWORD Event = 0;
	pGM->m_bThreadAlive=TRUE;
	DWORD dlast = 0;
	DWORD dlast2 = 0;
	DWORD dCur = 0;
	BOOL bChangeIO(FALSE);
	ULONG bChangeSts(FALSE);
	while (pGM->m_bThreadAlive)
	{
		Event=::WaitForSingleObject(pGM->m_hShutDown,10);
		switch(Event)
		{
		case WAIT_OBJECT_0:
			{
				pGM->m_bThreadAlive = FALSE;
				TRACE(_T("---------------->pGM Monitoring Thread\n"));
				AfxEndThread(20211001);
				break;
			}
		case WAIT_TIMEOUT:
			{
				BOOL bEnablePostChange(FALSE);
				if(pGM->GetInput(ALL_CH,iValue,MC_GPI))
				{
					temp=pGM->m_Input ^ iValue;
					if(temp)
					{
						pGM->m_Input=iValue;
						for(int bit=0;bit<16;bit++)
						{
							if((temp>>bit) & 0x01)
							{
								iValue =(pGM->m_Input>> bit) & 0x1;
								pGM->m_bInput[bit]=iValue;
								pGM->SetInputEvent(bit,iValue);
							}
						}
						bChangeIO |= temp;
					}
					Sleep(1);
				}
				dCur = ::GetTickCount64();
				if ((dCur - dlast) > 100)
					bEnablePostChange = 1;
				if (bEnablePostChange&&bChangeIO&& pGM->m_pWnd != NULL)
				{
					::PostMessage(pGM->m_pWnd->m_hWnd, WM_USER_IOCHANGE, (WPARAM)pGM->m_nCardID, (LPARAM)bChangeIO);
					bChangeIO = 0;
					dlast = dCur;
				}
				//读取运动卡状态
				ULONG lChange(0);
				pGM->GetMotionStatus(lChange);
				bChangeSts |= lChange;
				dCur = ::GetTickCount64();
				if ((bChangeSts>>20)||((dCur - dlast2) > 100))
					bEnablePostChange = 1;
				else
					bEnablePostChange = 0;
				if (bEnablePostChange&&bChangeSts&& pGM->m_pWnd != NULL)
				{
					::PostMessage(pGM->m_pWnd->m_hWnd, WM_USER_MOTIONPOS, (WPARAM)pGM->m_nCardID, (LPARAM)bChangeSts);
					bChangeSts = 0;
					dlast2 = dCur;
				}
				break;
			}
		}
	}
	TRACE("---------------->pGM Monitoring Thread Stop\n");
	return 0;
}

void CGgMotion::InitEvent()
{
	int i;
	if (m_hEventInput == NULL)
	{
		m_hEventInput = new HANDLE[16][2];
		i = sizeof(HANDLE);
		ZeroMemory(m_hEventInput, 32*i);
	}
	for(i=0;i<2;++i)
	{
		for(int j=0;j<16;++j)
		{
			if((m_hEventInput[j][i]==0)|| (m_hEventInput[j][i]==INVALID_HANDLE_VALUE))
				m_hEventInput[j][i] = CreateEventW(NULL, TRUE, FALSE, NULL);
			if(i)
				ResetEvent(m_hEventInput[j][i]);
			else
				SetEvent(m_hEventInput[j][i]);
		}
		if (m_hCrdMotionDone[i] != NULL)
			ResetEvent(m_hCrdMotionDone[i]);
		else
			m_hCrdMotionDone[i] = CreateEventW(NULL, TRUE, FALSE, NULL);
	}
	if (m_hShutDown != NULL)
		ResetEvent(m_hShutDown);
	else
		m_hShutDown = CreateEventW(NULL, TRUE, FALSE, NULL);
}

void CGgMotion::SetInputEvent(int nBit, int nValue)
{
	if (nBit >>4)
		return ;
	if(nValue)
	{
		ResetEvent(m_hEventInput[nBit][0]);
		SetEvent(m_hEventInput[nBit][1]);
	}
	else
	{
		ResetEvent(m_hEventInput[nBit][1]);
		SetEvent(m_hEventInput[nBit][0]);
	}
}
BOOL CGgMotion::WaitInputSignal(int nPortNum, int nFlag, DWORD dwMilliseconds, BYTE bTips)
{
	DWORD dwResult;
	if(nPortNum >= MAX_INPUT_PORT || nPortNum < 0)
		return FALSE;
	if(nFlag)
		dwResult=::WaitForSingleObject(m_hEventInput[nPortNum][1],dwMilliseconds);
	else
		dwResult=::WaitForSingleObject(m_hEventInput[nPortNum][0],dwMilliseconds);
	switch(dwResult)
	{
	case WAIT_OBJECT_0:
		return TRUE;
		break;
	case WAIT_TIMEOUT:
	default:
		if (bTips)
		{
			m_sErrorMsg.Format(_T("%d号控制器等待第%d端口号信号超时！"), m_nCardID, nPortNum);
			if (ShowMessage)
			{
				ShowMessage(m_sErrorMsg, TRUE, 5);
				m_sErrorMsg = _T("");
			}
		}
		break;
	}
	return FALSE;	
}

BOOL CGgMotion::GetInitSts()
{
	return m_bInit;
}

BOOL CGgMotion::EnableInputCounter(UINT nIndex, BYTE nCount, int nType /*= 4*/)
{
	short nResult(0);
	ULONG uInitValue[MAX_INPUT_PORT] = {0,0,0,0};
	if (!nIndex||!m_bInit || nIndex > MAX_INPUT_PORT || ((nIndex > m_ulAxisCount) && nType != MC_GPI ))
		return nResult;
	if (nCount > MAX_AXIS_NUM||!nCount)
		nCount = MAX_AXIS_NUM;
	switch (nType)
	{
	case MC_LIMIT_POSITIVE://正极限
	case MC_LIMIT_NEGATIVE://负极限
	case MC_ALARM://报警
	case MC_HOME://Home
	case MC_ARRIVE://电机到位
	case MC_GPI://通用输入
		nResult = !GT_SetDiReverseCount(m_nCardID, nType, nIndex, uInitValue,nCount);
		break;
	default:
		break;
	}
	return nResult ;
}

BOOL CGgMotion::GetInputCounter(UINT nIndex, ULONG &uValue, int nType /*= 4*/)
{
	short nResult(0);
	uValue = 0;
	if (!nIndex || !m_bInit || nIndex > MAX_INPUT_PORT || ((nIndex > m_ulAxisCount) && nType != MC_GPI))
		return nResult;
	switch (nType)
	{
	case MC_LIMIT_POSITIVE://正极限
	case MC_LIMIT_NEGATIVE://负极限
	case MC_ALARM://报警
	case MC_HOME://Home
	case MC_ARRIVE://电机到位
	case MC_GPI://通用输入

//		m_CriticalCard.Lock();
		nResult = !GT_GetDiReverseCount(m_nCardID, nType, nIndex, &uValue);
//		m_CriticalCard.Unlock();
		break;
	default:
		break;
	}
	return nResult ;
}

BOOL CGgMotion::CheckInputCounter(UINT nIndex, ULONG uValue, int nType, UINT nWaitTime)
{
	UINT j(0);
	ULONG uNewValue(0);
	nWaitTime /= 10;
	do 
	{
		::WaitForSingleObject(m_hShutDown, nWaitTime?10:0);
		if (m_bEStop)
			break;
		GT_GetDiReverseCount(m_nCardID, nType, nIndex, &uNewValue);
		if (uNewValue >=uValue)
			break;
	} while (++j < nWaitTime);
	return uNewValue;
}

BOOL CGgMotion::CheckInput(UINT nIndex, int nType)
{
	short nResult(FALSE);
	long lGpiValue(0);
	if (!m_bInit || nIndex >= MAX_INPUT_PORT || ((nIndex > m_ulAxisCount) && (nType != MC_GPI && nType != MC_GPO)))
		return nResult;
// 	m_CriticalCard.Lock();
	switch (nType)
	{
	case MC_LIMIT_POSITIVE://正极限
	case MC_LIMIT_NEGATIVE://负极限
	case MC_ALARM://报警
	case MC_HOME://Home
	case MC_GPI://通用输入
	case MC_ARRIVE://电机到位
	case MC_MPG:
		nResult = !GT_GetDi(m_nCardID, nType, &lGpiValue);
		break;
	case MC_ENABLE://伺服输出
	case MC_CLEAR://报警清除
	case MC_GPO://通用输出
		nResult = !GT_GetDo(m_nCardID, nType, &lGpiValue);
		break;
	default:
		break;
	}
// 	m_CriticalCard.Unlock();
	if (nResult)
		return (lGpiValue >>nIndex ) & 0x01;
	return 0;
}

BOOL CGgMotion::GetGPInput(int nIndex)
{
	if ( nIndex >= MAX_INPUT_PORT|| nIndex<0)
		return 0;
	return m_bInput[nIndex];
}

BOOL CGgMotion::SetDirectLaserFreqOut(UINT nIndex, BOOL bOnoff, double dPower)
{
	short nResult(0);
	if (bOnoff)
	{
		GT_LaserPowerMode(m_nCardID, LASER_CTRL_FREQUENCY, 24, 0, nIndex, 0); // 设置激光能量控制方式为频率输出,高分辨模式
		// 最高 96kHz，最小 0kHz
		GT_SetPulseWidth(m_nCardID, 35, nIndex); // 设置脉宽为：6μs
		GT_LaserPrfCmd(m_nCardID, dPower, nIndex); // 设置输出频率为 20KHz
	}
	nResult = GT_SetHSIOOpt(m_nCardID, bOnoff, nIndex);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("直接输出频率指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::SetBufLaserFreqMode(BYTE nCrd, UINT nIndex, double dRatio)
{
	short nResult(0);
	if (USING_NEWLOOKAHEAD)
	{
		GT_BufLaserFollowModeEx(m_nCardID, nCrd+1, 1, 0, nIndex); //设置能量跟随编码器实际速度
		nResult = GT_BufLaserFollowRatioEx(m_nCardID, nCrd+1, dRatio, 0, 24, 0, nIndex); // 设置跟随的比率
	}
	else{
		GT_BufLaserFollowMode(m_nCardID, nCrd+1, 1, 0, nIndex); //设置能量跟随编码器实际速度
		nResult = GT_BufLaserFollowRatio(m_nCardID, nCrd+1, dRatio, 0, 24, 0, nIndex); // 设置跟随的比率
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("设置缓冲频率输出模式指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::SetDirectLaserDAOut(UINT nIndex, BOOL bOnoff, double dPower)
{
	short nResult(0);
	if (bOnoff)
	{
		GT_LaserPowerMode(m_nCardID, 2, 10, 0, nIndex, 0); // 设置激光能量控制方式为模拟量输出
		GT_LaserPrfCmd(m_nCardID, dPower, nIndex); // 设置输出电压
	}else
		GT_LaserPrfCmd(m_nCardID, 0, nIndex); // 设置输出电压
	nResult = GT_SetHSIOOpt(m_nCardID, bOnoff, nIndex);
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("直接模拟量输出指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::SetBufLaserFollowMode(BYTE nCrd, BYTE bOn,UINT nIndex, double dRatio, double dValmax, double dValmin)
{
	short nResult(0);
	if (!bOn)
	{
		GT_BufLaserFollowOff(m_nCardID, nCrd+1, 0, nIndex);
		return TRUE;
	}
	if (USING_NEWLOOKAHEAD)
	{
		GT_BufLaserFollowModeEx(m_nCardID, nCrd+1, 1, 0, nIndex); //设置能量跟随编码器实际速度
		nResult = GT_BufLaserFollowRatioEx(m_nCardID, nCrd+1, dRatio, dValmin, dValmax, 0, nIndex); // 设置跟随的比率
	}
	else{
		GT_BufLaserFollowMode(m_nCardID, nCrd+1, 1, 0, nIndex); //设置能量跟随编码器实际速度
		nResult = GT_BufLaserFollowRatio(m_nCardID, nCrd+1, dRatio, dValmin, dValmax, 0, nIndex); // 设置跟随的比率
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("设置缓冲激光跟随输出模式指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::SetLaserMode(short laserPowerMode, double maxValue, double	minValue, short channel, short delaymode)
{
	short nResult(0);
	nResult = GT_LaserPowerMode(m_nCardID, laserPowerMode, maxValue, minValue, channel, delaymode); // 设置激光能量控制方式为模拟量输出
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("设置激光能量控制方式:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

BOOL CGgMotion::Buf_LaserOut(BYTE nCrd, UINT nIndex, BOOL bOnoff, BYTE bMode, double dPower)
{
	short nResult(0);
	if (bMode)
	{
		if (USING_NEWLOOKAHEAD)
			nResult = GT_BufLaserPrfCmdEx(m_nCardID, nCrd+1, dPower, 0, nIndex); // 
		else
			nResult = GT_BufLaserPrfCmd(m_nCardID, nCrd+1, dPower, 0, nIndex); // 
	}
	if (USING_NEWLOOKAHEAD)
	{
		if (bOnoff)
			nResult = GT_BufLaserOnEx(m_nCardID, nCrd+1, 0, nIndex);
		else
			nResult = GT_BufLaserOffEx(m_nCardID, nCrd+1, 0, nIndex);
	}
	else
	{
		if (bOnoff)
			nResult = GT_BufLaserOn(m_nCardID, nCrd+1, 0, nIndex);
		else
			nResult = GT_BufLaserOff(m_nCardID, nCrd+1, 0, nIndex);
	}
	if (nResult != 0)
	{
		m_sErrorMsg = GetErrorCodeText(nResult, _T("插入缓冲激光开关指令:"));
		if (ShowMessage)
		{
			ShowMessage(m_sErrorMsg, TRUE, 5);
			m_sErrorMsg = _T("");
		}
	}
	return !nResult;
}

#pragma warning (default : 4244)

CString CGgMotion::GetErrorCodeText(int error, CString info)
{
	CString errorMsg(_T(""));
	switch (error)
	{
	case 0: return errorMsg; break;
	case 1:           errorMsg = _T("指令执行错误-检查当前指令的执行条件是否满足 "); break;
	case 2:          errorMsg = _T("不支持的功能 ");                 break;
	case 7:          errorMsg = _T("指令参数错误-检查当前指令输入参数的取值 ");   break;
	case 8:          errorMsg = _T("不支持该指令-DSP固件不支持该指令对应的功能 ");   break;
	case 102:          errorMsg = _T("指令压入的坐标系前3个轴的位置点数据与前一条指令的对应位置点完全一样 ");   break;
	case 103:          errorMsg = _T("前瞻坐标系未建立 ");   break;
	case 104:          errorMsg = _T("初始化前瞻函数没被调用或者调用失败时 ");   break;
	case 107:          errorMsg = _T("前瞻坐标系号不在范围内或圆弧参数不合理 ");   break;
	case 110:          errorMsg = _T("平台校验出错 ");   break; 
	case -1:
	case -2:
	case -3:
	case -4:
	case -5:
		errorMsg = _T("指令执行错误-检查当前指令的执行条件是否满足 "); 
		break;
	case -6:          errorMsg = _T("打开控制器失败 "); break;
	case -7:          errorMsg = _T("运动控制器没有响应-更换运动控制器 "); break;
	case -8:          errorMsg = _T("多线程资源忙-指令在线程里执行超时才返回，有可能是PCI通信异常，导致指令无法及时返回 "); break;
	default:					errorMsg.Format(_T("其他的错误:%d "), error); break;

	}

	return info+errorMsg;
}