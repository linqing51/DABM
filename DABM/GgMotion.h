// CGgMotion.h: implementation of the CGgMotion class.
//
//////////////////////////////////////////////////////////////////////

#pragma once
#include "gts.h"
#include "LookAheadEx.h"
#pragma comment(lib, "gts.lib")

#ifndef SUCCESS
#define SUCCESS		0
#endif
#define MAX_INPUT_PORT			16
#define MAX_OUTPUT_PORT			16

#define	 MAX_AXIS_NUM			8
#define  ALL_AXES				0
#define  ALL_CH					0
#define  AXIS_X					1
#define  AXIS_Y					2
#define  AXIS_Z 				3
#define  AXIS_A					4
#define  AXIS_U					5
#define  AXIS_V					6
#define  AXIS_W					7
#define  AXIS_R					8

#define  DISABLE				0
#define  ENABLE					1

#define  IO_LOW_LEVEL				0
#define  IO_HIGH_LEVEL				1

#define SIGN_OF_DOUBLE(f) ((DWORD)(((*(unsigned __int64*)&f)>>63)&0x1))


enum
{
	PosSensor=0,
	NegSensor,
	HomeSensor,

};

typedef struct SAxisCoordinate
{
	double AxCoor[4];
}AxCoordinate;

typedef struct SAxisSpeed
{
	double AxSpd[4];
}AxisSpeed;

class CGgMotion 
{
	enum MyEnum
	{
		USING_NEWLOOKAHEAD=1,
	};
	std::shared_ptr<std::mutex> _mutex;
	std::shared_ptr<std::mutex> crd_mutex[2];
	CStringArray m_strAxName;
public:
	CGgMotion(int nID=0);
	virtual ~CGgMotion(void);
// 特性
public:
	int			m_nCardID;
	BOOL		m_bEStop;
	USHORT		m_ulAxisCount;			//轴数
										/*signal*/
	USHORT		m_ulAxisIndependent;			//独立轴标识
	UINT		m_nAlarm;
	UINT		m_nLimPostive;
	UINT		m_nLimNegative;
	UINT		m_nHome;

	TCrdPrm		m_nCrdPrm[2];
	BYTE		m_nCrdAxis[2][4];
	BOOL		m_bIsRuninMode[2];
	BOOL		m_bAxisMotionDone[MAX_AXIS_NUM];
	BOOL		m_bCrdDone[2];
	double		m_dAxisCurPos[MAX_AXIS_NUM];		//各轴位置存储
	double		m_dAxisResolution[MAX_AXIS_NUM];	//PPU  :mm or μ单位脉冲数>=1
	double		m_dHomeVel[MAX_AXIS_NUM];
	double      m_dHomeAcc[MAX_AXIS_NUM];
	double		m_dLimitVel[MAX_AXIS_NUM];
	double      m_dLimitAcc[MAX_AXIS_NUM];
	double		m_dCrdVel[2];//预设速度
	double		m_dCrdAcc[2];//
	TCrdData	m_tForeData[2][200];//前瞻缓冲数据
	CString		m_sErrorMsg;
	//I/O
public:
	HANDLE m_hShutDown;
	HANDLE m_hCrdMotionDone[2];
	HANDLE (*m_hEventInput)[2];

	BOOL m_bThreadAlive;
	std::function<void(LPCTSTR, BOOL, UINT)> ShowMessage;

	ULONG m_Input;
	ULONG *m_pOutput;
	BOOL	m_bInput[32];
	BOOL EnableInputCounter(UINT nIndex,BYTE nCount=1, int nType = MC_GPI);//zero for all
	BOOL GetInputCounter(UINT nIndex, ULONG &uValue, int nType = MC_GPI);
	BOOL CheckInputCounter(UINT nIndex, ULONG uValue, int nType, UINT nWaitTime);
	BOOL CheckInput(UINT nIndex, int nType = MC_GPI);
	//zero for all
	BOOL GetGPInput(int nIndex);//
	BOOL GetInput(UINT nIndex, LONG &uValue, int nType = MC_GPI);//zero for all
	BOOL SetOutput(UINT nIndex, BOOL bOnoff, int nType = MC_GPO);//起始位为1
	BOOL SetOutput(USHORT nIndex, BOOL bOnoff, USHORT nHoldTime, int nType,BYTE bQuarter=0);//250us
	BOOL GetAD(UINT nIndex, double &dValue, BOOL bInOut = TRUE);
	BOOL GetAD(UINT nIndex, short & sGetValue);
	BOOL GetAD(BYTE iStart, short* sGetValue,BYTE nCount = 1);
	//起始位为1;0---输出；1---输入
	BOOL GetDAC(UINT nIndex, short &dValue);//起始位为1;
	BOOL GetDA(UINT nIndex, double& dValue);
	BOOL SetDA(UINT nIndex, double dVol);//起始位为1
	//激光控制
	BOOL GetLaserOutput(UINT nIndex);//
	void SetIndependentAxis(USHORT nIndex, BOOL bOnoff);

	void LockPort(USHORT nIndex,USHORT nHoldTime);

	void SetInputEvent(int nBit, int nValue);
	void InitEvent();
	BOOL WaitInputSignal(int nPortNum, int nFlag = 1, DWORD dwMilliseconds = 2000,BYTE bTips=FALSE);
private:
	CWinThread*			m_Thread;
	CWnd*				m_pWnd;
	BYTE					m_bIsDebug;
	std::vector<BYTE>	m_lockport;
protected:
	BOOL				m_bInit;
	CCriticalSection	m_CriticalCard;	
// 操作
public:
public:
	BOOL InitDevice(USHORT AxisUsedNum,CString CfgPath=_T(""));//devicenum:激活轴数
	BOOL LoadConfig(CString CfgPath);
	BOOL CloseDevice();
	double UnitToPulse(USHORT AxisNum, double dValue);
	double PulseToUnit(USHORT AxisNum, double dValue);
	double UnitToCrd(USHORT AxisNum, double dValue);
	BOOL GetInitSts();
	void SetEStop(BOOL Estop=TRUE);
	void AxStop(USHORT AxisNum = 0, BOOL bEmg = FALSE);//AxisNum is zero for all Axis
	void iAxStop(USHORT AxisNum = 0, BOOL bEmg = FALSE);//AxisNum is zero for all Axis
	void AxCrdStop(USHORT Crd, BOOL bEmg = FALSE);//AxisNum is zero for all Axis
	BOOL AxVelMove(USHORT AxisNum,double dVel,double dAcc,USHORT Direction);
	BOOL AxMoveEx(USHORT AxisNum, double dVel, double dAcc, double EndPoint, BOOL bAbsOrRel = TRUE);
	BOOL AxMovePtp(USHORT AxisNum, double dVel, double dAcc, double EndPoint, BOOL bAbsOrRel = TRUE);
	BOOL AxMoveP(USHORT AxisNum, double dVel, double dAcc, long EndPoint, BOOL bAbsOrRel = TRUE);
	BOOL AddInpTo(BYTE Crd, const TrackPoint& tPoint, BOOL bNotEnd = FALSE);//添加直线插补段
	BOOL AddInpTo2D(BYTE Crd, const TrackPoint& tPoint, BOOL bNotEnd = FALSE);//添加直线插补段
	BOOL AddInpTo4D(BYTE Crd, const TrackPoint& tPoint, BOOL bNotEnd = FALSE);//添加直线插补段
	BOOL AddArcInpTo(BYTE Crd, const TrackPoint& tPoint, double dRad);
	BOOL AddArcInpTo(BYTE Crd,const TrackPoint& tPoint  );
	BOOL RuninMove(BYTE Crd, BOOL bStart=TRUE);
	void ResetRuninMoveDoneFlag(BYTE Crd);
	BOOL GetRuninMoveDone(BYTE Crd,USHORT nBuffer=0);
	BOOL SetLaserMode(short laserPowerMode, double maxValue, double	minValue, short channel,short delaymode=0);//0占空比 1频率 2模拟量电压
	BOOL SetDirectLaserDAOut(UINT nIndex, BOOL bOnoff, double dPower);//起始位为1
	BOOL SetDirectLaserFreqOut(UINT nIndex, BOOL bOnoff, double dPower);//起始位为1
	BOOL SetBufLaserFreqMode(BYTE Crd, UINT nIndex, double dRatio);//起始位为1
	BOOL SetBufLaserFollowMode(BYTE Crd, BYTE bOn,UINT nIndex, double dRatio, double dValmax, double dValmin = 0);//起始位为1
	BOOL Buf_LaserOut(BYTE Crd, UINT nIndex, BOOL bOnoff, BYTE bMode = 0, double dPower = 0);//起始位为1
	BOOL Buf_SetOutput(BYTE Crd, UINT nIndex, BOOL bOnoff);//起始位为1
	BOOL Buf_SetDelay(BYTE Crd, USHORT nTime, BYTE bComfirm = TRUE);//起始位为1
	BOOL Buf_SetDA(BYTE Crd, BYTE nIndex, double dVol);//起始位为1~12
	BOOL GearConfig(USHORT masterIndex, USHORT slaveIndex, BYTE nFactor=1);//起始为1
	BOOL GearMove(USHORT slaveIndex, BYTE nFactor = 0);
	BOOL HomeConfig(USHORT AxisNum, ULONG HighLow);//起始为1
	BOOL CheckRuninConfig(BYTE nCrd = 0);//复核插补配置
	BOOL RuninConfig(BYTE nCrd = 0, BYTE AxisNum = 3, BYTE X = 0, BYTE Y = 1, BYTE Z = 2, BYTE A = 0);//插补配置
	BOOL RuninConfigRel(BYTE nCrd = 0, BYTE AxisNum = 3, BYTE X = 0, BYTE Y = 1, BYTE Z = 2, BYTE A = 0);//插补配置
	BOOL BreakRunin(USHORT AxisNum);
	BOOL ConfigForAssessTime(BYTE Crd, BYTE bOn = TRUE, TPreStartPos* pPreStartPos = NULL);
	BOOL GetAssessTime(BYTE Crd, double& dCostTime, USHORT nSegment=0);
	BOOL HardLimitConfig(USHORT AxisNum=0,ULONG OnOff=1,ULONG HighLow=1);//起始为1
	BOOL SoftLimitConfig(USHORT AxisNum,ULONG OnOff,double PosLimit=0,double NegLimit=0);//起始为1
	BOOL SetAxSvOn(BOOL OnOff = TRUE, USHORT AxisNum = ALL_AXES, USHORT			nDrvDelayTime = 1000);
	BOOL SetAxDelaySvOn(USHORT AxisNum = ALL_AXES, USHORT			nDrvDelayTime = 1000);
	BOOL SetAxVelLimit(USHORT AxisNum, double dvel = 400, double dAcc = 9800);
	void SetCrdOrigin(BYTE Crd, AxCoordinate Axcoor);
	void SetAxOrigin(USHORT AxisNum, double Axcoor);
	BOOL GetCurCrdPos(BYTE Crd, double *pdPosition);//
	double GetMpgPos();
	BOOL SetMpgPos(double dPosition);
	BOOL GetCurPos(USHORT AxisNum, double *pdPosition, int nCount = 1);//AxisNum is zero for all Axis
	BOOL GetMotionDone(USHORT AxisNum,BOOL *pbDone,int nCount=1);//AxisNum is zero for all Axis
	BOOL CheckMotionDone(BYTE AxisNum, UINT nWaitTime, double dAxisErr=5);
	BOOL CheckCrdMotionDone(BYTE nCrd, UINT nWaitTime, double dAxisErr = 50);
	BOOL ResetAxisErr();
	BOOL GetAxisStatus(USHORT AxisNum, LONG *plAxStatus, int nCount);
	LONG GetAxisMode();
	BOOL GetSensorState(USHORT AxisNum,UINT sensor,UINT &nOnoff);//AxisNum is zero for all Axis
	CString GetAxName(USHORT AxisNum);
	BOOL SetAxName(USHORT AxisNum,CString str);
	void Debug_CrdInfo(BYTE nCrd);
	int AxisGoLimit(USHORT AxisNum, USHORT nDireFlag);
	int AxisComplexHome(USHORT AxisNum, USHORT nDireFlag, BYTE nMode= HOME_MODE_HOME_INDEX);
	int AxisComplexHomeByLimit(USHORT AxisNum, USHORT nDireFlag);
	int AxisHomeMid(USHORT AxisNum, USHORT nDireFlag, BYTE nNextOrgMode = 0);
/*
	回原点模式宏定义：
		HOME_MODE_LIMIT(10)：限位回原点
		HOME_MODE_LIMIT_HOME(11)：限位 + Home回原点
		HOME_MODE_LIMIT_INDEX(12)：限位 + Index回原点
		HOME_MODE_LIMIT_HOME_INDEX(13)：限位 + Home + Index回原点
		HOME_MODE_HOME(20)：Home回原点
		HOME_MODE_HOME_INDEX(22)：Home + Index回原点
		HOME_MODE_INDEX(30)：Index回原点
		HOME_MODE_FORCED_HOME(40)：强制Home回原点
		HOME_MODE_FORCED_HOME_INDEX(41)：强制Home + Index回原点
*/
	int AxisHome(USHORT AxisNum, USHORT nDireFlag, BYTE bedge, BYTE nMode);

	BOOL StartMotionCardMonitor(CWnd* pWnd);
	BOOL StopThread();

protected:
	static UINT _cdecl  MotionThread(LPVOID pParam);
	static CString			GetErrorCodeText(int error,CString info=_T(""));
	void ErrorInfo();
	BOOL GetMotionStatus(ULONG &lChangeAxis);
};

