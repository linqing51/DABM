
// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"
//#include <vld.h>

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 某些 CString 构造函数将是显式的

// 关闭 MFC 对某些常见但经常可放心忽略的警告消息的隐藏
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 核心组件和标准组件
#include <afxext.h>         // MFC 扩展


#include <afxdisp.h>        // MFC 自动化类



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // 功能区和控件条的 MFC 支持

#include <memory>
#include <VersionHelpers.h>
#include <vector>
#include <queue>
#include <map>
#include <setupapi.h>
#include <devguid.h>
#include <math.h>
#include <functional>
#include <future>
#include<numeric>
#include "TraceMsg.h"
// #include "LogHelper.h"
#include "Logger.h"
#include "json/json.h"
#include "HPSocket/HPSocket.h"
#include "BufferPtr.h"
#include <tlhelp32.h>//声明快照函数头文件
#include "Flags.h"
#include "VTypeDef.h"
#include "blockingconcurrentqueue.h"
#include "readerwriterqueue.h"
#include "readerwritercircularbuffer.h"

extern CLogger& g_Logger;

typedef struct _MYSCALE_Struct :public tagPOINT
{
	double nIndex;//刻度
}MySacle, *pMySacle;
#define TODO( x )  message( x )

#ifndef SAFE_DELETE
#define SAFE_DELETE(p)		if(p){delete p; p = NULL;}
#endif

#ifndef SAFE_DELETEARRAY
#define SAFE_DELETEARRAY(p)		if(p){delete[] p; p = NULL;}
#endif

#ifndef SAFE_DELETEDLG
#define SAFE_DELETEDLG(p)		if(p){if(p->GetSafeHwnd())p->DestroyWindow();delete p; p = NULL;}
#endif

#ifndef SAFE_DELETEOBJ
#define SAFE_DELETEOBJ(p)		if(p){DeleteObject(p); p = NULL;}
#endif
#define ARRSIZE(x)	(sizeof(x)/sizeof(x[0]))

#define STR_DOUBLE(x) (_tstof((LPCTSTR)(x)))
#define STR_INT(x)    (_tstoi((LPCTSTR)(x)))
#define STR_UINT(x)    (_tstoi((LPCTSTR)(x)))
static inline CString DOUBLE_STR(double x) { CString str; str.Format(_T("%.3f"), x); return str; }
static inline CString DOUBLE_STR07(double x) { CString str; str.Format(_T("%07.3f"), x); return str; }

/* The major version, (1, if %DOC_VERSION is 1.2.3) */
#define DOC_VERSION_MAJOR (0)

/* The minor version (2, if %DOC_VERSION is 1.2.3) */
#define DOC_VERSION_MINOR (0)

/* The micro version (3, if %DOC_VERSION is 1.2.3) */
#define DOC_VERSION_MICRO (1)

/* The full version, like 1.2.3 */
#define DOC_VERSION        0.0.1

/* The full version, in string form (suited for string concatenation)
*/
#define DOC_VERSION_STRING _T("0.0.1")
/* Numerically encoded version, like 0x010203 */
#define DOC_VERSION_HEX ((DOC_VERSION_MAJOR << 24) |  \
                               (DOC_VERSION_MINOR << 16) |  \
                               (DOC_VERSION_MICRO << 8))

#define FIX_LAYOUT_DATA int m_ow=0;int m_oh=0; std::map<HWND, CRect> m_OriginLayout;


inline int GetCenter(double(&pt)[3][2], double(&cp)[2])
{
	double t1 = pt[1][0] - pt[0][0];
	double t2 = pt[1][1] - pt[0][1];
	double t3 = pt[1][0] - pt[2][0];
	double temp = pt[1][1] - pt[2][1];
	temp = abs(t1*temp - t2*t3);
	if (temp < 0.001)
	{
		if ((abs(pt[0][0] - pt[2][0]) < 0.001) && (abs(pt[0][1] - pt[2][1]) < 0.001))
		{
			cp[0] = pt[1][0] - pt[0][0];
			cp[1] = pt[1][1] - pt[0][1];
			return 0;
		}
		else
			return 2;
	}
	t1 = pt[0][0] * pt[0][0] + pt[0][1] * pt[0][1];
	t2 = pt[1][0] * pt[1][0] + pt[1][1] * pt[1][1];
	t3 = pt[2][0] * pt[2][0] + pt[2][1] * pt[2][1];
	temp = pt[0][0] * pt[1][1] + pt[1][0] * pt[2][1] + pt[2][0] * pt[0][1] - pt[0][0] * pt[2][1] - pt[1][0] * pt[0][1] - pt[2][0] * pt[1][1];
	cp[0] = (t2*pt[2][1] + t1*pt[1][1] + t3*pt[0][1] - t2*pt[0][1] - t3*pt[1][1] - t1*pt[2][1]) / temp / 2 - pt[0][0];
	cp[1] = (t3*pt[1][0] + t2*pt[0][0] + t1*pt[2][0] - t1*pt[1][0] - t2*pt[2][0] - t3*pt[0][0]) / temp / 2 - pt[0][1];

	return 1;
}

inline POINT GetCenter(POINT* points, UINT numPoints)
{
	POINT pt;
	double area = 0.0;//多边形面积
	double Gx = 0.0, Gy = 0.0;// 重心的x、y
	for (UINT i = 1; i <= numPoints; i++) {
		double dx = points[i%numPoints].x;
		double dy = points[i%numPoints].y;
		double dx1 = points[i - 1].x;
		double dy1 = points[i - 1].y;
		double temp = (dx *dy1 - dy *dx1)*0.5;
		area += temp;
		Gx += temp * (dx + dx1) *0.333333;
		Gy += temp * (dy + dy1) *0.333333;
	}
	pt.x = Gx / area + 0.5;
	pt.y = Gy / area + 0.5;
	return pt;
}

inline uint32_t sqrt2box(uint32_t n) {
	uint32_t remainder = 0, root = 0;
	int org = n;
	for (size_t i = 0; i < 16; i++) {
		root <<= 1;
		++root;
		remainder <<= 2;
		remainder |= n >> 30;   n <<= 2; // Extract 2 MSB from n
		if (root <= remainder) {
			remainder -= root;
			++root;
		}
		else
			--root;
	}
	root >>= 1;
	int m = root*(root + 1);
	if ((m - org) <= 0)
		root++;
	return root;
}

typedef struct _UI_IMGWND_ZOOM {
	BYTE nZoomType;//0-自由;1-自动;2-固定;
	CSize			offset;
	float			fZoom;
	float			fZoomlimit[2];
}ImgViewZoom;

typedef struct COMMUNI_CFG
{
	CString strAddres;//地址 IP
	CString strEnd;//结束符
	UINT nType;//通讯类型；0：串口；1:pack网口服务端2:常规网口服务端；3:pack网口客户端;4:常规网口客户端
	UINT  nPortnr;	// portnumber端口号
	UINT  nID;	// 设备标识号
	UINT nStopbits;// stopbits
	UINT  nBaud;			// baudrate
	UINT nParity;		// parity
	UINT  nDatabits;		// databits
	UINT nCheckOut;//校验起始位；0~N:第N位起
	UINT nCheckOutType;//校验类型；0：不校验；1~N:
	UINT nHandShakeType;//类型；0：直连；1:身份协议；2~N:
	UINT HeadChar;//类型；#$:
}Comuni_Cfg;
typedef std::map<CString, Comuni_Cfg> Use_CommDev;

typedef struct CAMERA_CFG
{
	//	CString name_str;
	BYTE nIndex;//硬件列表序号
	BYTE nCameraID;//连接序号
	BYTE bAcqMode;//bit 0：连续/触发采集，bit 5:手动取图/回调取图
	BYTE bAutoExp;
	BYTE nFps;
	UINT nExposure;
	UINT nMirror;
	UINT nBufferCounter;//相机缓存图像帧数0:不缓存，取下一帧；1~n:最近n帧
	float upxu;//系统x像素精度um
	float upyu;//系统y像素精度um
	float fAngle;//相位角
	std::vector<double>			CalibMatrix;//校正矩阵
}Camera_Cfg;
typedef std::map<CString, Camera_Cfg> Use_Camera;

typedef struct IVA_Results4ExchangeStruct
{
	UINT        nExchangeIndex;  // 共享区序号
	UINT		nResultIndex;   // 结果序号
	UINT		nDataIndex;   // 数据序号
} IVA_Results4Exchange;

typedef union IVA_ResultValue_Struct    // A result in Vision Assistant can be of type double, BOOL or string.
{
	double dVal;
	int    intVal;
	TCHAR  strVal[512];
} IVA_ResultValue;

typedef struct IVA_Result_Struct
{
	//	TCHAR resultName[256];            // Result order
	CString resultName;            // Result order
	BYTE  type;           // Result type 0:double;1:int;2:string
	IVA_ResultValue resultVal;      // Result value
} IVA_Result;

typedef struct MyParam_Struct :public IVA_Result
{
	UINT nID;
}MyParamData;
typedef std::vector<MyParamData>	vMyParamMapData;

typedef struct _VAR_MANAGE_Struct
{
	BYTE bType;//类型：0：赋值；1：比较；2:运算
	BYTE nDir;//== != >< >= <=;+-*/
	vMyParamMapData		m_Data;
}VarManage, *pVarManage;

typedef struct _MOTION_MANAGE_Struct
{
	BYTE bType;//类型：0：振镜；1：扩展轴;2:平台
	BYTE nDir;//停止；绝对；相对
	BYTE bWaitDone;
	UINT nWaitTime;
	double dSpeed;
	vMyParamMapData		m_Data;//位置坐标
}MotionParam, *pMotionParam;

typedef struct _MARK_OBJ_Struct
{
	BYTE bMark;//启用
//	CString	strObjName;//对象
	vMyParamMapData		vContent;//内容
	vMyParamMapData		vPos;//位置
}MarkObj, *pMarkObj;

typedef struct _MARK_LAYER_Struct
{
	BYTE nLayer;//图层号
	BYTE bNotAll;//弃用 0：全部同步；1:部分单独；
	MarkObj	layerMark;//图层整体加工
	std::map<CString,MarkObj> vMarkOrder;//图层内各对象加工配置
}MarkLayer, *pMarkLayer;

typedef struct _MARK_MANAGE_Struct
{
	BYTE bType;//类型：0：红光；1：激光;2:红光-多目标;3:激光-多目标;
	MyParamData		sFilepath;//文件路径
	std::vector<MarkLayer> vMarkTask;//各图层需加工配置
}MarkParam, *pMarkParam;

struct GearData
{
	BYTE nEnable;
	BYTE nAx;
	BYTE nFactor;
	BYTE nEStop;
	BYTE nExIO;
	double dPos;
};

struct NetBody
{
	int nId=-1;
	UINT nIndex=0;
	UINT nDevType=0;//
	UINT bEnableRev=0;
	HANDLE evt=0;
	CString name;
// 	CString buffer;
	moodycamel::ConcurrentQueue<CString> buffer;
};

struct SendBody:public NetBody
{
	double pos[3];
};

// 
typedef struct _RESULT_NODE_Struct
{
	BYTE  nType;//类型:像素;现实;
	BYTE  nResultFrom;//
	BYTE  nResultIndex;//
	BYTE  nSubIndex;//
}PointFrom, *pPointFrom;
// 
typedef struct _COORDBUILDER_Struct
{
	USHORT	 nType;//类型:XY坐标R角度;XY坐标;角度
	USHORT  nPointFrom;//
	USHORT  nResultIndex4Point;//
	USHORT  nPointIndex;//
	USHORT  nAngleFrom;//
	USHORT  nResultIndex4Angle;//
	USHORT  nAngleIndex;//
}CoordBuilder, *pCoordBuilder;

typedef struct _MYLABEL_Struct
{
	long x;//
	long y;//
	UINT nOrder;//点序
	BYTE nMark;//自定義標記
}MyLabel, *pMyLabel;

typedef struct _MYNODE_Struct
{
	int nRoot;//根点号
	int nIndex;//节点号
	int nMark;//自定義標記:bit0:disable;1:NG;2:OK;3:NG Pass
	BYTE nDir;//方向(保留)
}MyNode, *pMyNode;

typedef struct _IMG_HOLDER_Struct
{
	BYTE bType;//存储缓存；硬盘-自动时间；硬盘-固定路径；
	BYTE nIndex;//指定校正文件编号：0-忽略
	USHORT 	nTime;//保存(时间)
	TCHAR ImgFilepath[256];
}ImagePack, *pImagePack;

typedef struct _Vision_TaskNode_Struct :public MyNode
{
	//nMark使能
	BYTE uVisionType;//处理类型分类
	BYTE uSubType;//处理类型子分类
	BYTE uImageIndex;//图像从相机;步骤;缓存索引
	BYTE uCoordType;//座标系：0-绝对；1~N相对变换
	USHORT uHeight;//界面：行高
	TCHAR stepName[256];//步骤名
	TCHAR stepInfo[256];//步骤简介
}VisionTaskNode, *pVisionTaskNode;

typedef struct _MYCHAIN_Struct :public MyNode
{
	std::vector<pMyNode> OrderMyNode;
	double dCenterX;//旋转参考点
	double dCenterY;//旋转参考点
}MyChain, *pMyChain;

typedef struct _MYBOARD_Struct
{
	UINT nIndex;//board号
	BYTE nDir;//流进流出
	UINT nMark;//自定義標記
	std::vector<MyChain> OrderByArea;
}MyBoard, *pMyBoard;

typedef struct _MASKBOARD_Struct
{
	UINT nIndex;//board号
	BYTE nDir;//0:(来料)流进1:（加工）流出2:全部
	UINT nMark;//自定義標記
	std::vector<BYTE> MaskData;
}MaskBoard, *pMaskBoard;

typedef struct _RUNSTATUS_Struct
{
	UINT nBoardIn;//来料board号
	UINT nBoardOut;//加工board号
	UINT nIndex;//起始子码
}CurrentProcess, *pCurrentProcess;

typedef struct TransformCoordinate_struct {
	PointDouble      origin;          //The origin of the coordinate system.
	PointDouble      dOffset;          //The offset of x and y.
	double           angle;           //The angle, in degrees
	BYTE			 bType;				// 0:Cartesian;1:Image
} TransformCoordinate;

typedef struct _IMAGEPIXDATA
{
	POINT  imge_xy; //像素;
	stPointT<double>  wd_xy;// 现实;
}ImagePixData, *pImagePixData;

typedef struct _ImageProcessBinder_Struct
{
	BYTE nSearchNum;
	BYTE nProcessNum;
}ImageProcessBinder, *pImageProcessBinder;

typedef struct _MotionPoint_Struct{
	double EndPoint[4];
}MotionPoint, *lpMoPoint;

typedef struct _VISION_GROUP_Struct {
	USHORT			 nIndex;		  //前置基准数据源组号-0：无
	USHORT			 nVisionStatus;		  //视觉状态
	int			 nExtStatus;		  //附加视觉状态
	TransformCoordinate      VisionData;          //视觉数据
	double           angle;           //基准角
}VisionGrp, *lpVisionGrp;

typedef struct _CFG_NODE_Struct {
	UINT nIndex;//
	UINT  RefMark;//关联的定位组或序号
	BYTE  bOn;//bit0-是否点锡;bit1-是否激光;
	BYTE  ChnT_No;//点锡通道号
	BYTE  ChnL_No;//激光通道号
	BYTE  nReseve;//保留
}CfgNode, *lpCfgNode;

typedef struct _CFGEX_NODE_Struct :public CfgNode {
	PointDouble      origin;          //基准点
	double           angle;           //基准角
}CfgExNode, *lpCfgExNode;

typedef struct _PRODUCT_POINT_Struct :public MotionPoint
{
	CfgExNode       cCfg;
}ProductPoint, *pProductPoint;

typedef struct _PRODUCT_CELL_Struct {
	CfgExNode       cCfg;
	std::vector <ProductPoint>		vRelPos;//焊点相对位置
}ProductCell, *lpProductCell;

typedef struct _PRODUCT_GROUP_Struct {
	CfgExNode       cCfg;
	std::vector <ProductCell>		vLaRelPos;//产品相对治具位置
	std::vector <VisionGrp>		vTiGrpVision;//视觉
}ProductsGrp, *lpProductsGrp;

typedef struct _PenParameter_Struct 
{
	BYTE Laser_Mode;//波形\跟随\温控；
	BYTE PtWaveNum;//功率波形方案号
	BYTE PFollowNum;//功率跟随号
	BYTE TCWaveNum;//恒温方案号
	USHORT DelayOnTime;//开光延时
	USHORT DelayOffTime;//关光延时
	double Vel;
	double ACC;
	UINT  color;
}Pen_Parameters;

typedef struct _TC_Parameter_Struct
{
	UINT TC_TIME[16];//温控加工总时间
	UINT P_TIME[16];//功率波形加工总时间
	USHORT PEAK_POWER[16];//温控功率限制1~100%
	USHORT TC_SEGMENT[16];//温控时间段数1~16
	USHORT PWAVE_TIME[16][16];
	USHORT PWAVE_POWER[16][16];//功率1~1000
	USHORT TCWAVE_TIME[16][16];
	USHORT TCWAVE_TEMPER[16][16];//温度0~600
	USHORT PEAK_LIMIT[16];//跟随功率限制1~100%
	float PEAK_RATIO[16];
}TC_Parameters;

typedef struct _TC_Seg_Parm_Struct
{
	USHORT TCWAVE_TEMPER;//温度100~600
	USHORT TCWAVE_TIME[2];
	USHORT TCWAVE_MODE;//模式
}TCSeg_Parm;

typedef struct _LASER_Parm_Struct
{
	USHORT PWAVE_TIME[16];
	USHORT PWAVE_POWER[16];//功率1~1000
}LASER_Parameters;

typedef struct _TrackPoint_Struct :public MotionPoint
{
	BYTE  bOn;
	BYTE uType;//0点1线2弧
	BYTE nDir;
	double CenterPt[3];
	double Vel;
	double ACC;

}TrackPoint, *pTrackPoint;

struct _CALIBRACTION_NODE
{
	BYTE uActionType;//0-开始SC；1-触发C，，，；2-结束EC；
	USHORT  nDelayTime;
};

struct CALIBRACTION_NODE :public _CALIBRACTION_NODE
{
	std::vector<TrackPoint> vActionPoint;
};

struct _CLEANACTION_NODE
{
	SHORT uActionType;//0-清洗激光；1-判定状态；2-送球；3-延时；4-测试打球
	SHORT  nActValue;
};

typedef	std::vector<_CLEANACTION_NODE> CCleanAction;

struct _ProcessAction_NODE
{
	BYTE  bOn;//
	BYTE uActionType;//0-IO；1-DA；2-相对运动；3-延时；4-锡球焊；5-加工工艺包;6-光源操作;7-视觉操作;8-视觉工艺包;
	USHORT  nPort;
	USHORT  nRunsts;
	SHORT  nActValue;
	USHORT  nDelayTime;
};

struct CProcessAction_NODE:public _ProcessAction_NODE
{
	std::vector<TrackPoint> vActionPoint;
	std::vector<int> vExtParam;
};

struct CProcessAction
{
	UINT nCount;
	UINT nOverTime;
	std::vector<CProcessAction_NODE> vAction;
};

typedef struct _LaserPoint :public TrackPoint
{
	BYTE  bLaserOn;
	BYTE  Pen_No;
}LPnode, *pLPnode;

struct CTrackLine
{
	BYTE  bOn;//bit0-是否点锡;bit1-是否激光;
	BYTE  ChnT_No;//点锡通道号
	BYTE  ChnL_No;//激光通道号
	UINT nCount;
	UINT  RefMark;//关联的定位组或序号
	std::vector<TrackPoint> Tlline;
};

struct CContourTrack
{
	UINT nCount;
	std::vector<CTrackLine> Ctline;
};

struct _TaskNode :public TrackPoint
{
	BYTE  bTaskType;//0-视觉拍照;1-锡球加工；2-翻面视觉拍照;3-翻面锡球加工；
	BYTE  ChnB_No;//打锡球通道号
	BYTE  ChnT_No;//视觉类型
	BYTE  ChnL_No;//激光通道号
	USHORT  nRefMarkIn;//关联获取的定位组或序号
	USHORT  nRefMarkOut;//关联设置的定位组或序号
	int     nRunSts;
	TCHAR stepName[256];//步骤名
	TCHAR stepInfo[256];//步骤简介
};

struct TaskNode :public _TaskNode
{
	CProcessAction cAction;//加工动作
	CProcessAction cPreAction;//前置动作，主要目的适配光源等操作
};

//任务点
struct CTaskPoint
{
	UINT nCount;
	std::vector<TaskNode> vTaskList;
};

struct ProcessPackage_BASE
{
	TCHAR stepName[256];//工艺名
	TCHAR stepInfo[512];//工艺描述
};

struct ProcessPackage:public ProcessPackage_BASE
{
	CProcessAction cAction;//加工动作
};


typedef struct _SPCNODE_Struct :public TrackPoint, public ImageProcessBinder
{
	BYTE uVisionIndex;//
	BYTE uActionType;//
	BYTE uTimes;
	USHORT DelayOffTime;
}SPCnode, *pSPCnode;

typedef struct _LuckyBag_Struct
{
	LPVOID pOwner;
	DWORD Data;
	int* nIndex;
}LuckyBag, *pLuckyBag;

#ifdef _TC_ONLY
typedef struct _LASER_PACKAGE_Struct
{
	BYTE nIndex;
	BYTE nLaser_Mode;//波形\跟随\温控；
	BYTE nLaserEmiting;//出光状态
	BYTE nError[10];
	USHORT nWaveNum;//方案号
	USHORT nCurrentTemper;
	float nCurrentPower;//功率
	float nCurrentPower2;//电流
}LaserDataPackage, *pLaserDataPackage;
#else
typedef struct _LASER_PACKAGE_Struct
{
	BYTE nEnable;
	BYTE nStatus;//状态；
	BYTE nVersion;//版本
	BYTE nLaser;//
	BYTE nRedLight;//红光
	USHORT nPower[3];//0~4095:0~10V
	USHORT nTime[3];//0~32767:0~3246.7ms
}LaserDataPackage, *pLaserDataPackage;
#endif // DEBUG

typedef struct _SPRAYBALL_PACKAGE_Struct_V1
{
	BYTE nIndex;
	//	BYTE nStatus;//
	USHORT nPressureVolt;//供气压模拟量；
	short nPressure[2];//堵球气压；打球气压//26214
	USHORT nPower[3];//0~4095:0~10V
	USHORT nTime[3];//0~32767:0~3246.7ms
}SprayBallDataPackage_V1, *pSprayDataPackage_V1;

typedef struct _SPRAYBALL_PACKAGE_Struct:public SprayBallDataPackage_V1
{
	short nPressureExt;//有球气压//26214
	short nReserve[3];
}SprayBallDataPackage, *pSprayDataPackage;

typedef struct _SPRAYTIN_PACKAGE_Struct
{
	BYTE nIndex;
	BYTE nMode;//0-单点；1-画线；
	BYTE nEmiting;//出胶状态
	USHORT nPressure;//气压
	USHORT nCW;
	USHORT nCCW;
	USHORT nVel;//正转速
	USHORT nVel_R;//反转速
}SprayTinDataPackage, *pSprayTinDataPackage;

typedef struct VC_Result_Struct :public TransformCoordinate
{
	BYTE  resultIndex;           // Result
	BYTE  resultType;           // Result
	PointDouble  resultData;           // Result
	double resultExt;      // Result value
} VC_Result;

typedef struct _FLOWJUMP_Struct
{
	BYTE bType;//类型：0：任一成立；1：全部成立；2：任一不成立；3：全部不成立；4：无条件；
	UINT nStep;//目标步骤
	std::vector<UINT> vContext;//条件
}JumpParam, *pJumpParam;

typedef struct _TaskMessage_Struct
{
	BYTE bType;//消息类型：内部事件；通讯消息；IO（保留）；
	BYTE nDir;//传入；传出
	BYTE bStatus;//消息状态；OFF-ON-PULSE
	BYTE nEvent;//事件ID
	int  nPort;//io端口
	UINT nTime;//信号时间
	CString msg;
}TaskMessage, *pTaskMessage;

typedef struct _Light_Data_Struct
{
	UINT nDevID;//设备编号
	UINT bAction;//类型:0-打开；1:关闭；2-设置；3:读取
	UINT nChn;//通道
	UINT nValue;//亮度
	UINT nReserve;//保留
}LightData;

typedef enum IVA_ResultType_Enum { IVA_NUMERIC, IVA_BOOLEAN, IVA_STRING } IVA_ResultType;

typedef struct IVA_StepResultsStruct
{
	BYTE		stepIndex;             // Step order
	int         numResults;         // number of results created by the step
	IVA_Result* results;            // array of results
} IVA_StepResults;

template <class LockObject>
class ScopedLocker
{
public:
	ScopedLocker(LockObject& lockObject) : m_lockObject(lockObject) { m_lockObject.Lock(); }
	~ScopedLocker() { m_lockObject.Unlock(); }
protected:
	LockObject& m_lockObject;
};

template <typename T>
using intmap = std::map<int, T>;
template <typename T>
using uintmap = std::map<UINT, T>;

typedef std::map<UINT, IVA_Result> MyDataExchange;
typedef std::map<int, NetBody > ClientNetData;
typedef std::map<UINT, VisionGrp > VisionDataMap;
typedef std::map<CStringA, CStringA> param_xml_path;
typedef std::map<UINT, ProcessPackage> PpMap;

#define WM_USER_USBLMC_REMOVE					(WM_USER + 0x011)       //表示有一个设备掉了
#define WM_USER_USBLMC_ARRIVE					(WM_USER + 0x012)      // 表示有找到一个新设备
#define WM_USER_SHOWTRACKER						WM_USER + 0x100
#define WM_USER_INVALIDATE						WM_USER + 0x101
#define WM_USER_SHOWIMAGE						WM_USER + 0x102
#define WM_USER_PROCESS_MESSAGE					WM_USER + 0x103
#define WM_USER_IOCHANGE						WM_USER + 0x104
#define WM_USER_MOTIONPOS						WM_USER + 0x105
#define WM_USER_HOMING							WM_USER + 0x106
#define WM_USER_HOMED							WM_USER + 0x107
#define WM_USER_MOTIONSTATUS					WM_USER + 0x108
#define WM_USER_SHOWERRORINFO					WM_USER + 0x109
#define WM_USER_UPDATEUI						WM_USER + 0x10A
#define WM_USER_ROI								WM_USER + 0x10B
#define WM_USER_TIPS							WM_USER + 0x10C
#define WM_USER_SHOWPROCESS 					WM_USER + 0x10D
#define WM_USER_CLOSEWND						WM_USER + 0x10E
#define AFTER_ITEM_CHECK_CHANGE					(WM_USER + 0x10F)
#define WM_USER_USBLMC2_REMOVE					(WM_USER + 0x1F4)       //表示有一个设备掉了
#define WM_USER_USBLMC2_ARRIVE					(WM_USER + 0x1F5)      // 表示有找到一个新设备

#define NETWORK_EVENT							(WM_USER + 0x200)//定义网络事件












#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif


