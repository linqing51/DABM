
// DABM.h : DABM 应用程序的主头文件
//
#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含“stdafx.h”以生成 PCH 文件"
#endif

#include "resource.h"       // 主符号
#include "MyCamera.h"
#include "LoginDlg.h"
#include "ErrorInfoDlg.h"
#include "IOStatusDlg.h"
#include "StopWatch.h"
#include "MachineParam.h"
#include "StartUpDlg.h"
#include "ProcessingDlg.h"
#include "GgMotion.h"
#include "HomeSettingDlg.h"
#include "JLLightCtroller.h"
#include "LaserCtrl.h"
#include "NetBGClient.h"
#include "NetBGServer.h"
#include "TrackerEx.h"
#include "MvIOInterfaceBox.h"

// CMainApp:
// 有关此类的实现，请参阅 DABM.cpp
//
#define  MY_VERSION				25091500
#define  MAX_VAR_COUNT			1024		//变量数目
#define  FIXED_EVENT_COUNT		6		//系统固定事件数目
#define  FIXED_VAR_COUNT		32		//系统固定变量数目
#define  FIXED_VAR_RESERVE_0	0		//系统固定保留
#define  CURRENT_SNAP			1		//当前处理拍照位置序号
#define  CURRENT_LASER			2		//当前加工对象序号
#define  CUR_VISION_STS			3		//当前视觉结果状态
#define	 CUR_VISION_RES_X		4		//当前视觉结果X坐标
#define	 CUR_VISION_RES_Y		5		//当前视觉结果Y坐标
#define	 CUR_VISION_RES_R		6		//当前视觉结果R角度
#define	 CUR_VISION_POS_X		7		//当前图像中心X坐标
#define	 CUR_VISION_POS_Y		8		//当前图像中心Y坐标
#define	CURRENT_TRIGGER			9		//当前触发计数
#define	CURRENT_OKCOUNT			10		//当前加工计数

// #define	GG_CRD_CHN			0		//当前默认坐标系号
#define	GG_LASER_CHN			0		//当前固高激光控制口:0-第一路；1-第二路
#define  X1_AXIS_NO		0		//X1轴号
#define  X2_AXIS_NO		1		//X2轴号
#define  Y1_AXIS_NO		2		//Y1轴号
#define  Y2_AXIS_NO		3		//Y2轴号
#define  Z1_AXIS_NO		4		//Z1轴号
#define  Z2_AXIS_NO		5		//Z2轴号
#define  DISC_AXIS_NO		7		//碟片轴号
#define  DISC_AXIS		(DISC_AXIS_NO-1)		//碟片轴号
#define  DISC_AXIS_INDIC		(1<<DISC_AXIS)		//碟片轴标识
#define  MAX_AXIS_NO		(DISC_AXIS_NO>5 ? DISC_AXIS_NO:5)	//最大轴号
#define  FLIP_LAXIS_INDIC		(0x100)		//左虚拟翻转轴标识
#define  FLIP_RAXIS_INDIC		(0x200)		//右虚拟翻转轴标识
#define MAX_DATABUFFER   550

class CMainApp : public CWinAppEx
{
	CLoginDlg*					m_pLoginDlg;
	CIOStatusDlg*				m_pIODlg;
	CErrorInfoDlg*				m_pErrorInfoDlg;
	CStartUpDlg*				m_pStartupDlg;
	CProcessingDlg*				m_pProcessingDlg;
	CStopWatch					m_CircleWatch[2];
	CDialogEx*					m_pLaserSettingDlg;
public:
	enum { WP_LEFT = 0, WP_RIGHT = 1, };
	enum { TAKE_CAM = 0, TAKE_NOZZLE = 1, };
	enum {
		STANDBY = 0, XY_HOMING, R_HOMING, FLIP_LHOMING = 4, FLIP_RHOMING = 8, AUTORUN = 0x10
		, DEBUGRUN = 0x20
	};
	enum OBS_TAG{
		TAG_IDLE = 0, TAG_BALL_SUPPLY, TAG_BALL_INCHECK, TAG_BALL_INCHECK_DONE, TAG_LASER_TRI, TAG_BALL_OUTCHECK, TAG_BALL_OUTCHECK_DONE
		, TAG_ENDCHECK_DONE
	};
	enum { Z1STANDBY_POS = 0, Z2STANDBY_POS,LOAD_POS
		,NOZZLE_CLEAN_POS, NOZZLE_CHECK_POS, TRY_LASER_POS, TRY_CHECK_POS, X1_MID_POS, X2_MID_POS, POLISH_POS,SCAN_POS
	};
	enum { START_CMD = 0, PROCESSING_READY, PROCESSING_START, CLEAN_PROCESSING_START,WAIT_BTN_START	};
	enum { START_DONE, PROCESSING_READY_DONE, PROCESSING_DONE, CLEAN_DONE, RESUME_MOVE_DONE, RESUME_DONE };
	enum {
		 BALL_PROCESSING_START=1,LASER_PROCESSING_START ,  LASER_CLEAN, BALL_READY, NOZZLE_CHECK, TRY_LASER, TRY_CHECK, DISC_HOME, DISC_ONEMOVE, BALL_TEST,BALL_END
	};
	enum { BALL_PROCESSING_DONE, LASER_PROCESSING_DONE, LASER_CLEAN_DONE, BALL_READY_DONE, NOZZLE_CHECK_DONE, TRY_LASER_DONE, TRY_CHECK_DONE
	};
	enum { SLAVE_TASK_CLEANUP , SLAVE_TASK_POLLING , SLAVE_MOVE_Z, SLAVE_MOVE_XY, SLAVE_ACT_GATE, SLAVE_TASK_SEMI, SLAVE_TASK_TEST, SLAVE_IMG_MOVE, SLAVE_CAM_CALI, SLAVE_TASK_ACT, SLAVE_PP_ACT, SLAVE_RESUME, SLAVE_DEBUG, SLAVE_TASK_UNDIFIN=15  };//
	CMainApp();
	CMachineParam		m_cParam;
	std::map<UINT, std::shared_ptr<CMyCamera>>		m_mapCamera;
	std::map<UINT, std::shared_ptr<CNetBGServer>>		m_mapNetServer;
	std::map<UINT, std::shared_ptr<CNetBGClient>>		m_mapNetClient;
	CameraList					m_stMyDevList;
	CJLLightCtroller    m_LightCtrol;
	MyDataExchange		m_ExchangeData;

	CGgMotion			m_GgMotion;
	ClientNetData		m_NetCmd;
//	CLaserCtrl          m_LaserCtrl;
	SprayBallDataPackage    m_Curlaserdata;
	Use_Camera			m_UsedCamera;
	CString				m_szUserName = _T("操作员");
	CString				m_strCurPrj;
	CString             m_szWorkerName = _T("左右");
	CStopWatch			m_TunWatch;
	VisionDataMap		m_VisionData;
	VisionDataMap		m_VisionData2;
	uintmap<UINT>       m_mapProceRowNum[2];
	map<long, short> g_N2DataMap;
	map < CString, MyLabel > g_ttickMap;
	vector<double>			m_DisX;
	vector<double>			m_DisY;
	vector<ImagePixData> m_ImageDrawData;//
	moodycamel::ReaderWriterQueue<MyLabel>          m_DebugObsData;
	moodycamel::ReaderWriterQueue<MyLabel>          m_ObsData;
	ULARGE_INTEGER    m_StartTime;
	atomic_short				m_nTick=0;
	std::chrono::steady_clock::time_point m_tAutoHome[2];

	std::mutex m_mutex[2];

	UINT				m_nUserType;
	UINT					m_nCurrentWP[2];//当前操作工位
	BYTE                        m_bMyDebug = 0;
	BYTE                        m_bDebugObs = 0;
	BYTE                        m_bChangeSet = 0;
	BYTE                        m_bManualCtrl = 0;
	BYTE						m_bSavedPrj;
	BYTE						m_bFirstBall=1;
	BYTE						m_nSemiRun[2];
	BYTE						m_nSemiBallRun = 0;
	BYTE						m_nCurBallChn = 0xff;
	BYTE						m_nLastBallChn = 0xff;
	BYTE						m_nTunBallChn = 0xff;
	BYTE						m_bCanClose;
	BYTE						m_bNeedClose=0;
	BYTE					     m_bSaftyDevice = 0;
	BYTE						m_nCurrentCameraID;
	BYTE						m_bWaitforTrigger[2];
	BYTE						m_bRowClimb[2];//换行标识
	BYTE						m_bOneCycle[2];//有效标识
	BYTE						m_bLoose[2];//
	atomic_short				m_nForceLaserOff;
	atomic_ushort						m_nCurrentRunMode;//0:待机；1:XY回零模式；2:R回零模式;4:左旋转回零模式中；8:右旋转回零模式中0x10:自动模式中；0x20:测试模式中
	atomic_short						m_sN2Value = 0 ;//氮气压差
	atomic_int						m_nIsHomeEnd;
	atomic_int						m_bHomeThreadAlive;
	atomic_int						m_bAutoThreadAlive;
	UINT						m_nBallAlarm = 0;//0-正常;//1-无球;2-碟片;4-堵球;8-氮气;0x10-激光;0x20-运行;0x40-不洁净;
	UINT						m_nCurVisGrp;		//视觉定位组
	UINT						m_nCurrentSnap;
	UINT						m_nCurTaskObj[2];//当前任务点
	UINT						m_nCurProcessObj[2];//当前加工点
	UINT						m_nCurProcAction[2];
	UINT						m_nCurProcessPackage=0;
	UINT						m_nHwReady;//硬件状态
	UINT						m_nKq = 0;//空缺位
	UINT						m_nAutoCleanTimes = 0;//清洗耐久
	UINT						m_nAutoCleanExTimes = 0;//擦拭耐久
	UINT						nlQuantity[3];
	UINT						m_nPlatformAutoRzero = 0;//加工物料数平台自动回零
	BOOL						m_nIsLaserReady;
	BOOL						m_nIsCaliReady;
	BOOL						m_bIsEmergencyStop;
	BOOL						m_bIsNormalStop;
	BOOL						m_bIdling;
	BOOL						m_bDebugNum;

	BOOL						m_bVisionAlive;
	BOOL						m_bPollingAlive;
	BOOL						m_bVisionFailed[2];
	BOOL						m_bSubThreadAlive[2];
	BOOL						m_bIsHikLoading=FALSE;
	BOOL						m_bManualDraw = FALSE;//

	BOOL						m_bGateAction;
	BOOL						m_bForceStop;
	BOOL						m_bAutoDeleteFiles;
	double                        m_dCostTime[2][2];
	double                        m_dResumePos[2][3];

	HANDLE						m_hHKLightCtrol = NULL;
	HANDLE						m_hPollingStop;
	HANDLE					m_hCanRecvEvent=nullptr;
	HANDLE					m_hAggressiveEvent = nullptr;//
	HANDLE					m_hBallProcStartEvent;//
	HANDLE					m_hBallProcDoneEvent[BALL_END];//
//	HANDLE					m_hSubProcEvent[2][5];//
	HANDLE					m_hSubProcDoneEvent[2][5];//
	HANDLE						m_hSlaveEvent;//
	HANDLE						m_hVisonEvent[2];//0-启动;1-结束
	HANDLE						m_hOneCycleStart[2];
	HANDLE								m_hStopRun;
	HANDLE								m_hCloseRun;//
	HANDLE								m_hNetEvent;//
	HANDLE								m_hStartUpEvent;//
	HANDLE						m_hSubEvent[2];//
	HANDLE						m_hFlipHomeEvent[2];//
	HANDLE					m_hCamFree;
	HANDLE					m_hNozzleFree;
	HANDLE								m_hManualDrawDoneEvent;//图像手动绘制操作完成

	static CLIPFORMAT m_cfTaskObjectFile;
	static CLIPFORMAT m_cfActObjectFile;

	static CLIPFORMAT m_cfTask; // custom clipboard format
	static CLIPFORMAT m_cfAct; // custom clipboard format
	static CBitmap  m_LeftBitmap;
	static CBitmap  m_RightBitmap;

	// 重写
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	void	InitialDefine();
	void	InitEvent();
	BOOL	Init_Check();
	BOOL	LoadPrj(CString Info = _T(""));
	BOOL RunHik(CString Info = _T(""), BOOL bShow = FALSE);
	BOOL SaveHik(CString info = _T(""));
	void ShowHikWnd(BOOL bShow=1);
	void WriteCsv();
	BOOL SetHikLight(BYTE nindex, BYTE nvalue);
	void SetBallAlarm(BOOL bEnable = TRUE);

	BOOL	CreateErrorDlg();
	void	CloseErrorMsgDlg();
	void	AddedErrorMsg(CString Info);
	void	AddedProcessMsg(BYTE nType, CString Info, BOOL bClear = FALSE);
	void ShowProcessDlg(BOOL bShow = 1, UINT nCmd = 0);
	void CreateProcessDlg(BOOL bShow = 1, UINT nCmd = 0);
	int		StartUpProcess();
	BOOL	SetHardWareRun();
	BOOL AddBuffImage(int camid, BYTE * pData, MV_FRAME_OUT_INFO_EX * pFrameInfo);
	BOOL	InitHardware();
	int		InitializeCamera(BOOL bNonVision= TRUE);
	int		InitializeMotionCard(UINT nID = 0);
	int		InitializeNet();
	void	SetUserType(BYTE nId);
	BYTE	GetUserType();
	void	UserLogin();
	void	UserLogOut();
	void EnableUpdate(short bEn);
	void EnableSaftyDev(BYTE nIndex, BOOL bOn);
	void   CallCostTime(USHORT nCallID,BYTE bEnd=1);
	BOOL OpenGate(BOOL bOpen = 1);
	void	ResetSts();
	void	ResetProcess();
	void	SetStop(BOOL bState, BOOL bNeedReset = 0);
	BOOL	StartAuto(BOOL bEnable = FALSE);//
	BOOL	StartReturnHome(UINT nMode=0);
	void	HomeProcess();
	void	AutoHomeProcess();
	void	XYHomeProcess();
	void	DiscHomeProcess();
	BOOL	FlipHomeProcess(BYTE nWp, BYTE bType = 0);
	BOOL	StopAutoRun(BOOL bEStop = FALSE);
	int	 MhWaitFor(UINT nCmd, BYTE nHandleWp, DWORD nTime = INFINITE);
	int	 MhWaitForSafe(UINT nCmd, BYTE nWp);

	long Observe(short& sN2Value,BYTE nTag=0);
	void	OnViewLaserParamDlg();
	void	OnViewIODlg();
	void	OnViewHomeDlg();
	void		ResetVisionSts();
	BOOL		OpenFileDlg(BOOL bOpen = TRUE, BYTE bType = 0);
	BOOL		ClearOverlayInfo(UINT nScreen = 0, UINT nIndex = 0);
	BOOL		ClearUserOverlayInfo(UINT nScreen = 0, UINT nIndex = 0);
	void		ReflashDisplay(BYTE nWnd=1);
	void		OnUpdateSts(BYTE nWp, UINT nNum = 0, BYTE nSts = 0);
	BOOL VisionDataParse(USHORT nIndex,CString szData);
	void VisionBaseDataChange(VisionDataMap&MapVD, USHORT nIndex);

	BOOL		ScannerHandle();
	BOOL		GoLoadPosition(BYTE nWp);
	BOOL		GoPosition(UINT nPos, BOOL bWait = TRUE);
	BOOL		ZGoPosition(UINT nPos, BOOL bCheck, BOOL bWait = TRUE);
	BOOL		ZGoPositionAbs(BYTE nAx_Z, double dPos, BOOL bCheck, BOOL bWait = TRUE);
	BOOL		IsZSafe(BYTE nWp, BYTE nAx);
	BOOL		IsZAllSafe();
	BOOL		IsYLoadPos(BYTE nWp=0);
	BOOL		IsCamSafe() ;
	BOOL		AddedPointMove(BYTE nCrd, std::vector<TrackPoint> &tPoints, BOOL bStart = FALSE, BOOL bWaitDone = FALSE, BOOL bForce = FALSE);
	BOOL		AddedTrackMove(BYTE nCrd, CTrackLine tTracks);
	int		WaitMotionDone(BYTE nCrd, DWORD dwMilliseconds = 5000,BYTE bIgnorNormalStop=FALSE);

	UINT		VisionResultProcess();
	int MasterEndWaitFor(DWORD nTime = INFINITE);
	UINT		DispatchProcess(BYTE nWp, UINT nStep);
	UINT AutoBallProcess();
	UINT AutoCleanProcess(BYTE nWp, BYTE bBack = 1);
	UINT AutoCleanExProcess(BYTE nWp);
	UINT AutoReballProcess(BYTE nWp);
	UINT AutoTuningProcess(BYTE nChn = 0);
	UINT AutoTuningProcessEx(BYTE nChn = 0);
	UINT AutoResumeProcess(BYTE nWp);
	UINT AutoCalibProcess(BYTE nWp);
	UINT ModiyCalibFileProcess(float cx = 1224, float cy = 1024, CString strFileName = _T(""));
	UINT ModiyCalibProcess(float cx, float cy, std::vector<double>&	CalibMatrix);
	BOOL		MoveFromCCD(BYTE nCam,CPoint pt,BYTE nMode);
	BOOL		DbClickFromCCD(BYTE nCam, CPoint pt);
	SHORT GetN2PressLoop(BYTE bStart = 1);
	SHORT GetN2PressHs(BYTE bStart = 1);
	BOOL		BallGetReady(BYTE nMode);
	BOOL		BallCheckReady();
	BOOL SetChnReady(BYTE nMode, BYTE nChn = 0);
	BOOL LaserOnByFollow(BYTE nChn = 0, BOOL bForceCreatCord = FALSE);
	void ForceLaserOff(USHORT utime);
	BOOL SetDockReady(USHORT nWp, BOOL bState, BOOL bComfirm = TRUE);//0:不翻；1：翻面；
	BOOL GetDockSts(USHORT nWp);//0:不翻；1：翻面；-1未知
	BOOL CheckGateSts();//
	BOOL ScanCode();

	BOOL OperateCylinder(BOOL bState, UINT nOutPort,
		UINT nInPort=0, UINT nInPort2=0, BYTE nCheckSensor = FALSE, UINT dwWaitTime = 1000, BYTE nAutoFlip = FALSE);

	UINT LaserTuningProcess();

	BOOL CheckBallBlocked(BYTE nMode);
	BOOL CheckNozzleInside();
	BOOL	OneCycleProcess(BYTE nMode);
	UINT	WorkProcess(USHORT nWp, UINT nStep);
	UINT	WorkProcess(USHORT nWp);
	BOOL DropOut(USHORT nWp);
	BOOL TaskPointGetReady(USHORT nWp, TaskNode tn,BOOL bTrigger=TRUE, BOOL bBase=FALSE);
	BOOL TaskPointGetAction(USHORT nWp, TaskNode tn, USHORT nStartAct = 0, USHORT nStopAct = 0, BOOL bTrigger = TRUE, BOOL bBase = FALSE);
	BOOL ProcessAction(USHORT nWp, CProcessAction& vAct);
	BOOL VProcessAction(USHORT nWp, CProcessAction& vAct, BOOL bTrigger, BOOL bBase);

	BOOL	SnapImage();
	BOOL	TransformTrack(CProcessAction_NODE &tdst, const CProcessAction_NODE &tTracks, TransformCoordinate &trans);
	BOOL	TransformAction(CProcessAction &tdst, const CProcessAction &tTracks, TransformCoordinate &trans);
	void SetExchangeData(IVA_Result& ed, IVA_Result ndata);
	void SetExchangeData(IVA_Result& ed, int ndata);
	void SetExchangeData(IVA_Result& ed, double fdata);
	void SetExchangeData(IVA_Result& ed, CString str);
	void GetExchangeData(IVA_Result& ed, IVA_Result &ndata);
	void GetExchangeData(IVA_Result& ed, int &ndata);
	void GetExchangeData(IVA_Result& ed, UINT &ndata);
	void GetExchangeData(IVA_Result& ed, double &fdata);
	void GetExchangeData(IVA_Result& ed, CString &str);



	BOOL				StartPolling();
	BOOL				StartBallingWork();
	BOOL				StartSubWork(UINT nIndex);
	BOOL				PollingHandle();
	static UINT _cdecl  PollingThread(LPVOID lpParam);
	BOOL	StartSlaveThread(UINT nType, UINT nIndex );
	BOOL	StartVision();//
	static void	ShowMessage(CString str, BOOL bAutoClose, UINT nTime);
	static UINT _cdecl	StartUpThread(LPVOID lpParam);
protected:
	static UINT _cdecl	AutoThread(LPVOID lpParam);
	static UINT _cdecl	BallThread(LPVOID lpParam);
	static UINT _cdecl	HomeThread(LPVOID lpParam);
	static UINT _cdecl	VisionThread(LPVOID lpParam);
	static UINT _cdecl	SlaveThread(LPVOID lpParam);
	static UINT _cdecl	SubThread(LPVOID lpParam);

// 实现
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
public:
};

extern CMainApp theApp;
