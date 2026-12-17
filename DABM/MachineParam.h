// CMachineParam.h: interface for the CProjectParam class.
//
//////////////////////////////////////////////////////////////////////

#pragma once
#include "StdAfx.h"
#include "pugixml.hpp"
// using namespace std;

#ifndef MAX_PRODUCTNUMBER
#define MAX_PRODUCTNUMBER		0xffff
#endif
#ifndef MAX_LASERPARAM
#define MAX_LASERPARAM		    64
#endif
#ifndef MAX_SPRAYPARAM
#define MAX_SPRAYPARAM		    64
#endif

typedef struct _FIXEDPOS {
	double			dZPosition[2];//待机安全高度；
	double			dTryLaser[2][3];//试光；
	double			dLaserCheck[2][3];//试光检查；
//	double			dZSafePos[2];//高度
	double			dScanCheck[2][3];//扫码检查；
	double			dNozzlePolish[2][3];//擦拭位；
//	double			fReserve[6];//占位保留
};

typedef struct _AppCfg{
	int				nModeSupport;//视觉\打标\固高平台模块
	UINT			nDurability;//耐久度
	BYTE			bReserve[60];//占位保留
	//X_Y_Z_Axis	
	double			dLCCDOffset[2][3];//激光相机偏移；
	float			dNozzleClean[2][3];//
	_FIXEDPOS         Pos_Data;

	float			dNozzleCheck[3];//
	float			dLCCDOffsetFixed[2][3];//激光相机偏移额外补偿；
	float			fReserve[27];//占位保留
	UINT			nReserve[18];//占位保留
}AppCfg, *lpAppCfg;

typedef struct _ProjectCfg{
	UINT			Magic[2];
	USHORT			uGridCol;//表-列数
	SIZE          szGridCell;//表格-大小
//	UINT			MaxGlobalVar[2];//0:事件；1:变量
	TC_Parameters   TcParameters;//激光能量参数表
//	LASER_Parameters   LaserParameters;//内控激光参数表
	TCHAR			EzFileUsepath[256];
	BYTE			bAutoClean;//自动清洁
	BYTE			bFixedPosMode;//系统位置模式：全局、项目
	BYTE			bFixedN2Mode;//供气阀模式：全局、项目
	USHORT			nSupplyN2;//独立供气压 
	BYTE			nLocErrorMode = 0;//异常模式:0:跳过；1：人工接入;2:退料
	BYTE			bAutoCleanEx;//自动擦拭
	BYTE			bReserve[22];//占位保留
						   //X_Y_Z_Axis	
	double			dYPosition[2];//0-左上料;1-右上料;
	_FIXEDPOS         Pos_Data;
	float			fClimbHeight[3];//0：相机；1：喷嘴；2 换行
	float			dFixedOffset;//治具高度差补偿；
	float			dMidX[2];//前后左右边界；
	float			fReserve[15];//占位保留

	//product
	UINT			nReserve[19];//占位保留
	UINT			nVersion;//版本						 
}ProjectCfg,*lpProjectCfg;

class CMachineParam  
{
	UINT nPrjNum;
public:
	BOOL SaveDocumentAtomic(const pugi::xml_document& doc, const CString& finalPath, const TCHAR* indent, unsigned int flags);
	CMachineParam();
	virtual ~CMachineParam();
	enum FILES_OP_TYPE {
		FOT_COPYFOLDER = 0,//执行文件夹复制操作;
		FOT_COPYFILE = 4,//执行文件复制操作;
		FOT_RENAME = 1,
		FOT_DELETE = 2,
		FOT_MOVE = 3,
	};

	AppCfg				m_BaseCfg;
	ProjectCfg			m_PrjCfg;
	BOOL Get(CString str_Name, CString& str_value);
	BOOL Set(CString str_Name, CString& str_value);

	BOOL PrjFilesOP(CString lpPrjName, CString lpNewPrjName, BYTE nMode);
	BOOL IsFileExisted(LPCWSTR lpszFileName);
	BOOL IsFileExisted(LPCSTR lpszFileName);
	BOOL GetCurrentPath(void);
	UINT GetCurrentPrjNo(void){ return nPrjNum; };
	BOOL CreateLocalDataStoragePath(CString strDir);
	BOOL CreatePrjFolders(LPCTSTR lpPrjName);
	void FindPrjFolders();
	void AutoDeleteRecordFiles(CString strFolderName);

	BOOL TaskNodeRW(CFile* pfile, CTaskPoint& tp, BYTE ReadorWrite = 0);
	BOOL ActNodeRW(CFile* pfile, CProcessAction& tp, BYTE ReadorWrite = 0);
	BOOL LoadParameter(BOOL bLoadSave);
	BOOL LoadXmlParameter(CString strFileName, BOOL bLoadSave);
	BOOL LoadHikXml(CString strFileName= _T(""), BOOL bLoadSave = TRUE);
	BOOL LoadCfgData(BOOL bIn_Out = TRUE);
	BOOL LoadPrjData(LPCTSTR lpszFileName, BOOL bIn_Out = TRUE);
	BOOL LoadCleanData(BOOL bIn_Out = TRUE);

	int	 ChangePrj(UINT nTarget);
	BOOL CreateNewPrj(LPCTSTR lpPrjName);
	BOOL PrjMng(LPCTSTR lpPrjName, LPCTSTR lpNewPrjName, BOOL nMode = FALSE);
	BOOL InitializeContext();
	void InitializePrjParam();
	void InitializeCaliParam();
	BOOL AutoSaveParam();
	BOOL FixedParamSave();
	// 	CList<CString, CString&>		m_cListPrjName;
	CString			DefaultProjectFolder;
	CString			DefaultProjectName;
	CString			m_szCurrentFolder;
	CString			m_szCurrentSol;
	Use_Camera		m_UseCamera;
	Use_CommDev         m_UseCommDev;
	//IO Port
	//Common Input

	BYTE			In_SafetyInterLock = 16;// 0安全连锁
	BYTE			In_SafetyAlarm = 16;// 0安全光幕1
	BYTE			In_SafetyBackGate[4] ;// 后门
	BYTE			In_N2=0;//2  氮气
	BYTE			In_GateLimitP = 16;//
	BYTE			In_GateLimitN = 16;//
	BYTE			In_LaserReady = 6;//  
	BYTE			In_LaserAlarm = 5;//  
	BYTE			In_ExtStop = 1;//
	BYTE			In_ExtStart[2];//7 外控启动
	BYTE			In_Sensor[2][2];//感应
	BYTE			In_Cylinder[2][2];//
	BYTE			In_ClampCylinder[2][2];//放松/夹持
	BYTE			In_Home[2];//载台回零复位

//	BYTE			In_ExtClose = 16;//外部关闭
	BYTE			In_AD_N2 = 2;//外部模拟量输入口
	BYTE			In_AD_N2Diff = 1;//外部模拟量输入口
	BYTE			In_AD_LaserReady = 8;//7
 	BYTE			In_AD_LaserAlarm = 7;//8


	//0--Output
	//Common Output
	BYTE			Ou_ZBreaker[2];// -Z轴刹车
	BYTE			Ou_GateBreaker = 16;//1门刹车
 	BYTE			Ou_OpenGate=16;//1 前门升
	BYTE			Ou_CloseGate = 16;// 前门降
	BYTE			Ou_TowerRed = 16;// 灯塔红灯运行
	BYTE			Ou_TowerYellow = 16;// 灯塔黄灯运行
	BYTE			Ou_TowerGreen = 16;// 灯塔绿灯运行
	BYTE			Ou_TowerAlarm = 16;// 灯塔报警
	BYTE			Ou_Emv_N2 = 2;//7 氮气电磁阀
	BYTE			Ou_Emv_Air = 16;//8 空气
	BYTE			Ou_LaserRed = 3;// 激光器红光
	BYTE			Ou_LaserEmg = 16;// 激光器急停
	BYTE			Ou_LaserEnable = 16;// 激光器使能
	BYTE			Ou_LaserOn = 4;// 激光器出光
	BYTE			Ou_LaserReset = 16;// 激光器复位
	BYTE			Ou_Cylinder[2][2];//5678
	BYTE			Ou_ClampCylinder[2][2];//松紧9101112
	BYTE			Ou_Home[2];//载台回零复位

	BYTE			Ou_DA_Laser = 0;//模拟量输出口
	BYTE			Ou_DA_N2 = 1;//模拟量输出口

// 	BYTE			Ou_PanelGreen;//6 面板绿灯 启动
// 	BYTE			Ou_PanelRed;//7 面板红灯 停止
// 	BYTE			Ou_GateBreaker;//14门刹车

//	BYTE			Ou_LaserOn;//7 触发激光加工
//	BYTE			Ou_ClearError;//13 清除报警
	//
	BYTE			nCameraViewStyle = 1;
	BYTE			nBuzzerTime = 0;//蜂鸣时长模式
	BYTE			nFollowLaser = 0;//追光模式
// 	BYTE			nDiscAxis = 0;//碟片轴
	BYTE			nSkipBond=0;
	BYTE			bSaveEnable = 1;//是否保存
	BYTE			nAutoCloseBox = 0;//是否自动关闭
	BYTE			bRedlight = 0;//红光可用
	BYTE			nDefaultFontSize;
	BYTE			nDisksolderMode = 0;//送球模式：0-触发时送球；1-完成后立即送球；
	BYTE			nDiskHomeMode = 0;
	BYTE			nDemoMode;
	BYTE			nLaserType=2;//激光器类型0：-常规；1-QCW；2-QCW阉割；
	BYTE			nImgMoveMode;
	BYTE			bSaveLog = 1;//保存日志
	BYTE			bSafetyHeight;//启用移动安全高度
	BYTE			nEnableSafetyDev;//启用安全检测
	BYTE			nShowGlobalData = 0;//显示全局数据
	BYTE			nStopMode = 0;//异常停止进度模式:0:当前；1下一点
	BYTE			nDbOffset = 0;//左右独立偏移
	BYTE			nCheckSensor = 0;//检查对射传感器
	BYTE			nEnableCylinder = 0;//启用翻转气缸
	BYTE			nAxDirType = 1;//轴方向类型0：-左下；1-右上；
	BYTE			nEnableHikLight = 1;//启用海康光源
	BYTE			nKqMode = 0;//空缺模式:0:不启用；1~15个NG算跳过；bit 4 :不跳时强制焊接
	BYTE			nKqSkip = 0;//空缺保留量
	BYTE			nActVision = 0;//动作支持触发视觉
	BYTE			nEnableMulitVision = 0;//支持多重视觉
	BYTE			nFlipHomeOverTime = 30;//翻转回零超时
	BYTE			nStagesHomeMode = 0;//0:ORG&&Z;1:LMT&&Z;2:LMT;3:ORG
	BYTE			nHomeDir = 0;//回零方向	  
	BYTE			nCrdWaitDone = 5;//等待运动完成
	BYTE			nVisionFailedDropOutMode = 0;//识别失败退料重新上料任务继续or重新开始

	USHORT			uCylinderTime=1000;//气缸动作时间
	USHORT			uGateDelayTime;//门动作时间
	USHORT			nEmptyBall;//无球阈值
	USHORT			nSupplyN2Low;//供气低压 
	USHORT			nValLow;//低压
	USHORT			nSupplyN2;//供气压 
	USHORT			nFallOverTime;//落球超时
	USHORT			nFallMinTime;//落球最低延时
	USHORT			nLaserOnDelay;//出光延时
	USHORT			nLaserOnDelay2;//出光延时
	USHORT			nSnapDelay = 150;//拍照延时
	USHORT			nSnapAfterDelay = 120;//拍照后延时
	USHORT			nDoneDelay = 0;//完成延时
	USHORT			nOutMinTime = 0;//喷球最低延时
	USHORT			nTestDelay=50;//测试打球间隔
	USHORT			nDrvDelayTime=500;//驱动延时 
	USHORT			nCleanTime;//清洗激光时间ms 
	USHORT			nCleanPower;//清洗激光能量
	USHORT			nModifyRecord;//记录配置修改版本深度
	USHORT			nTunRecord = 648;//调试数据记录深度
	USHORT			nDisplayRecord = 648;//调试数据显示深度
	USHORT			nAutoHome = 360;//旋转机构定时回零时间/分钟
	UINT			nDebugMode = 0;//
	UINT			nAutoCleanTimes = 5000;//焊接头定期清洗
	UINT			nAutoCleanExTimes = 500;//焊接头定期清洗
	UINT			nTaskOverTime=30000;//任务点默认超时时间
	UINT			nTestBall;//测试球量
	UINT			nTimelimit=5000;//出光时长设定限制
	UINT			nPlatformAutoRzero = 0;//加工物料数平台自动回零
	atomic_uint			nlQuantity[2];
	UINT			nMaxDurability=500000;//耐久度
	float			fLaserMaxPower;//激光额定功率
	float			fLaserMaxVolt;//激光控制电压
	float			fLaserMaxCurrent;//激光反馈电流
	float			fAngle=0;//默认座标系相位角
	float			fupxu = 0.001;//默认x像素精度
	float			fupyu = 0.001;//默认y像素精度
	float			fPosError = 10;//脉冲到位误差
	float			fTolerance = 0.1;//安全位容差	
	float			fCleanRang[2];//擦拭范围
	int				nPPU;//脉冲分辨率
	int				rPPU;//脉冲分辨率
	UINT			nCrossSize;
	UINT			nVersion;//版本
	UINT			nFilesKeepDays=7;
	double			dSoftLimit[6][2];
	double			HOME_VEL[4];
	double			HOME_ACC[4];
	double			Run_VEL[3];//0:空跑;1:加工;2:碟片旋转;3:;
	double			Run_ACC[3];
	double			SingleAx_VEL[3];//0:X;1:Y;2:Z;
	double			SingleAx_ACC[3];//0:X;1:Y;2:Z;
	double			dTolerance_zUp = 0.1;//Z轴向上安全位容差
	double			dTolerance_zAbs = 0.1;//Z1轴移动目标位安全位容差
	double			dVisionOffsetX = 0;
	double			dVisionOffsetY = 0;
	double			dVisionAngle = 0;
	std::vector<double>			m_CalibMatrix;
	std::map<short, COLORREF> cfg_RunColor;//0-禁用；-1-待加工；2-加工中；3-成功；4-异常；5-视觉异常
	CStringArray  mapInputName;
	CStringArray  mapOutputName;
	CStringList		m_cListPrjName;
	std::vector <SprayBallDataPackage>  vSprayChanel;//提供64套加工参数
	std::vector<ImgViewZoom>			vImgViewZoom;
	std::map<UINT, Obj_Cfg>						vMark;//界面图形标记
	CTaskPoint               vTaskPoint[2];
	CALIBRACTION_NODE               vClibration;
	std::map<BYTE, USHORT>			vLightValue;//光源亮度
	PpMap               UserPP;
//	PpMap               UserVPP;
	PpMap               UserCPP;
	std::map<UINT, CString>		vEnableUseIO;//可控IO
	CCleanAction   		vCleanAction;//清洗动作
};

