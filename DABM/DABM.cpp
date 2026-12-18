
// DABM.cpp : 定义应用程序的类行为。
//

#include "stdafx.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "DABM.h"
#include "mdump.h"
#include "MainFrm.h"

#include "DABMDoc.h"
#include "DABMView.h"
#include "Common.h"
#include "bit7z\include\bitextractor.hpp"
#include "bit7z\include\bitexception.hpp"
using namespace  bit7z;

#pragma comment(lib, "version.lib")
#pragma message("Automatic link to  MvIOInterfaceBox.lib")
#pragma comment(lib, "MvIOInterfaceBox.lib")
#ifdef _DEBUG
#define new DEBUG_NEW
#pragma comment(lib, "bit7z64_d.lib")
#else
#pragma comment(lib, "bit7z64.lib")
#endif

// 唯一的一个 CMainApp 对象

CMainApp theApp;
CLogger& g_Logger = _Singleton<CLogger>::Instance();

CLIPFORMAT CMainApp::m_cfTask = (CLIPFORMAT)
::RegisterClipboardFormat(_T("DABM-TaskObject"));
CLIPFORMAT CMainApp::m_cfTaskObjectFile = (CLIPFORMAT)::RegisterClipboardFormat(_T("DABM-DragTaskObject"));
CLIPFORMAT CMainApp::m_cfAct = (CLIPFORMAT)
::RegisterClipboardFormat(_T("DABM-ActObject"));

CBitmap CMainApp::m_LeftBitmap;

CBitmap CMainApp::m_RightBitmap;

CLIPFORMAT CMainApp::m_cfActObjectFile = (CLIPFORMAT)::RegisterClipboardFormat(_T("DABM-DragActObject"));

// CMainApp

BEGIN_MESSAGE_MAP(CMainApp, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CMainApp::OnAppAbout)
	// 基于文件的标准文档命令
	ON_COMMAND(ID_FILE_NEW, &CWinAppEx::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
END_MESSAGE_MAP()


// CMainApp 构造

CMainApp::CMainApp() :m_GgMotion(0), m_DebugObsData(MAX_DATABUFFER), m_ObsData(MAX_DATABUFFER)
{
	// TODO:  将以下应用程序 ID 字符串替换为唯一的 ID 字符串；建议的字符串格式
	//为 CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("DABM.AppID.NoVersion"));

	// TODO:  在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
	InitialDefine();
	m_pStartupDlg = NULL;
	m_pProcessingDlg = NULL;
	m_strCurPrj = _T("");
	FILETIME ft = { 0 };
	GetSystemTimeAsFileTime(&ft);
	m_StartTime.u.HighPart = ft.dwHighDateTime;
	m_StartTime.u.LowPart = ft.dwLowDateTime;
}



// CMainApp 初始化

BOOL CMainApp::InitInstance()
{
	HANDLE hMutex = CreateMutexW(NULL, TRUE, m_pszAppName);
	if (GetLastError() == ERROR_ALREADY_EXISTS) { ::AfxMessageBox(_T("只允许运行一个程序,不可重复启动")); return FALSE; }
	// 如果一个运行在 Windows XP 上的应用程序清单指定要
	// 使用 ComCtl32.dll 版本 6 或更高版本来启用可视化方式，
	//则需要 InitCommonControlsEx()。  否则，将无法创建窗口。
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 将它设置为包括所有要在应用程序中使用的
	// 公共控件类。
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();


	// 初始化 OLE 库
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	EnableTaskbarInteraction(FALSE);

	// 使用 RichEdit 控件需要  AfxInitRichEdit2()	
	AfxInitRichEdit2();

	// 标准初始化
	// 如果未使用这些功能并希望减小
	// 最终可执行文件的大小，则应移除下列
	// 不需要的特定初始化例程
	// 更改用于存储设置的注册表项
	// TODO:  应适当修改该字符串，
	// 例如修改为公司或组织名
	SetRegistryKey(_T("应用程序向导生成的本地应用程序"));
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
	LoadStdProfileSettings(4);  // 加载标准 INI 文件选项(包括 MRU)
	//项目文件初始化加载
	if (!Init_Check())
	{
		return FALSE;
	}
	m_cParam.m_BaseCfg.nDurability = CWinApp::GetProfileInt(_T("settings"), _T("喷嘴耐久度"), m_cParam.m_BaseCfg.nDurability);
	m_nAutoCleanExTimes = CWinApp::GetProfileInt(_T("settings"), _T("自擦拭"), m_cParam.nAutoCleanExTimes);
	nlQuantity[0] = CWinApp::GetProfileInt(_T("settings"), _T("总空缺数"), nlQuantity[0]);
	nlQuantity[1] = CWinApp::GetProfileInt(_T("settings"), _T("总空缺产品数"), nlQuantity[1]);
	nlQuantity[2] = CWinApp::GetProfileInt(_T("settings"), _T("总空缺NG数"), nlQuantity[2]);
	m_cParam.nlQuantity[1] = CWinApp::GetProfileInt(_T("settings"), _T("产量"), m_cParam.nlQuantity[1]);
	m_cParam.nlQuantity[0] = 0;
	m_strCurPrj = m_cParam.DefaultProjectName;

	InitContextMenuManager();

	InitKeyboardManager();

	InitTooltipManager();
	CMFCToolTipInfo ttParams;
	ttParams.m_bVislManagerTheme = TRUE;
	GetTooltipManager()->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,
		RUNTIME_CLASS(CMFCToolTipCtrl), &ttParams);

	m_LeftBitmap.LoadBitmapW(IDB_BITMAP1);
	m_RightBitmap.LoadBitmapW(IDB_BITMAP2);

	// 注册应用程序的文档模板。  文档模板
	// 将用作文档、框架窗口和视图之间的连接
	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CDABMDoc),
		RUNTIME_CLASS(CMainFrame),       // 主 SDI 框架窗口
		RUNTIME_CLASS(CDABMView));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);


	m_nCmdShow = SW_HIDE;
	// 分析标准 shell 命令、DDE、打开文件操作的命令行
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	cmdInfo.m_nShellCommand = CCommandLineInfo::FileOpen;
	if (GetFileAttributes(m_cParam.DefaultProjectFolder) == INVALID_FILE_ATTRIBUTES)
	{
		CString str = m_cParam.m_szCurrentFolder + m_cParam.DefaultProjectName + _T("\\");
		if (GetFileAttributes(str) != INVALID_FILE_ATTRIBUTES)
			m_cParam.DefaultProjectFolder = str;
		else
			cmdInfo.m_nShellCommand = CCommandLineInfo::FileNew;
	}
	cmdInfo.m_strFileName = m_cParam.DefaultProjectFolder + m_cParam.DefaultProjectName + _T(".mdata");
	// 调度在命令行中指定的命令。  如果
	// 用 /RegServer、/Register、/Unregserver 或 /Unregister 启动应用程序，则返回 FALSE。
	if (!ProcessShellCommand(cmdInfo))
	{
		cmdInfo.m_nShellCommand = CCommandLineInfo::FileNew;
		if (!ProcessShellCommand(cmdInfo))
			return FALSE;
	}
	theCrashDumper.Enable(m_pszAppName, false);

	// 唯一的一个窗口已初始化，因此显示它并对其进行更新
	/*启动初始化*/	
	BOOL bSuccess(TRUE);
	m_pStartupDlg = new CStartUpDlg;
	if (m_pStartupDlg->GetSafeHwnd() == NULL)
	{
		bSuccess = m_pStartupDlg->Create(CStartUpDlg::IDD);
	}
	m_pStartupDlg->ShowWindow(SW_SHOW);
	::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0xe0, 0);
	return TRUE;
}

int CMainApp::ExitInstance()
{
	m_GgMotion.CloseDevice();
	//TODO:  处理可能已添加的附加资源

	m_mapCamera.clear();
	AfxOleTerm(FALSE);
	SAFE_DELETEDLG(m_pLoginDlg);
	SAFE_DELETEDLG(m_pErrorInfoDlg);
	SAFE_DELETEDLG(m_pIODlg);
	SAFE_DELETEDLG(m_pLaserSettingDlg);
	SAFE_DELETEDLG(m_pProcessingDlg);
#ifdef _DEBUG
	CleanState();
#endif
	if (m_cParam.IsFileExisted(m_cParam.m_szCurrentFolder + _T("temp.7z")))
		m_cParam.PrjFilesOP(m_cParam.m_szCurrentFolder + _T("temp.7z"), _T(""), 2);
	//	Sleep(2000);
	g_Logger.Release();
	return CWinAppEx::ExitInstance();
}

// CMainApp 消息处理程序


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

	// 对话框数据
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// 用于运行对话框的应用程序命令
void CMainApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

void CMainApp::InitialDefine()
{
	int i = 0;
	m_bSavedPrj = 0;
	m_pLaserSettingDlg = NULL;
	m_pStartupDlg = NULL;
	m_pIODlg = NULL;
	m_pErrorInfoDlg = NULL;
	m_pLoginDlg = NULL;
	m_bForceStop = FALSE;
	m_nUserType = 0;
	m_nHwReady = FALSE;
	m_nIsHomeEnd = FALSE;
	m_bIsEmergencyStop = FALSE;
	m_bIsNormalStop = TRUE;
	m_bIdling = TRUE;
	m_bWaitforTrigger[0] = FALSE;
	m_bWaitforTrigger[1] = FALSE;
	m_bVisionAlive = FALSE;
	m_bAutoThreadAlive = FALSE;
	m_bPollingAlive = FALSE;
	m_bGateAction = FALSE;
	m_bAutoDeleteFiles = FALSE;
	m_nCurVisGrp = 0;
	m_nCurrentSnap = 0;
	m_nCurTaskObj[0] = 0;
	m_nCurTaskObj[1] = 0;
	m_nCurrentCameraID = 0x00;
	m_bCanClose = TRUE;
	m_nIsLaserReady = TRUE;
	m_nIsCaliReady = TRUE;

	ZeroMemory(m_dResumePos, sizeof(m_dResumePos));
	ZeroMemory(m_dCostTime, sizeof(m_dCostTime));
	ZeroMemory(m_nSemiRun, sizeof(m_nSemiRun));
	ZeroMemory(m_nCurProcAction, sizeof(m_nCurProcAction));
	ZeroMemory(m_bVisionFailed, sizeof(m_bVisionFailed));
	ZeroMemory(nlQuantity, sizeof(nlQuantity));
	ZeroMemory(m_bOneCycle, sizeof(m_bOneCycle));
	ZeroMemory(m_bLoose, sizeof(m_bLoose));

	ZeroMemory(&m_Curlaserdata, sizeof(m_Curlaserdata));
	m_Curlaserdata.nIndex = 0xff;

	m_hNetEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hStartUpEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hCloseRun = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hStopRun = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hPollingStop = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hSlaveEvent = CreateEventW(NULL, TRUE, TRUE, NULL);
	m_hOneCycleStart[0] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hOneCycleStart[1] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hVisonEvent[0] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hVisonEvent[1] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hCamFree = CreateEventW(NULL, FALSE, TRUE, NULL);
	m_hNozzleFree = CreateEventW(NULL, FALSE, TRUE, NULL);
	m_hAggressiveEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hManualDrawDoneEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
	for (BYTE j = 0; j < 2; j++)
	{
		m_bRowClimb[j] = 0;
		m_nCurProcessObj[j] = 0;
		m_nCurrentWP[j] = 0x03;
		m_hSubEvent[j] = CreateEventW(NULL, TRUE, TRUE, NULL);
		m_hFlipHomeEvent[j] = CreateEventW(NULL, TRUE, FALSE, NULL);
		for (i = 0; i < 5; i++)
		{
			//			m_hSubProcEvent[j][i] = CreateEventW(NULL, FALSE, FALSE, NULL);
			m_hSubProcDoneEvent[j][i] = CreateEventW(NULL, TRUE, FALSE, NULL);
		}
	}
	m_tAutoHome[0] = std::chrono::steady_clock::now();
	m_tAutoHome[1] = m_tAutoHome[0];
	m_hBallProcStartEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
	for (i = 0; i < BALL_END; i++)
	{
		m_hBallProcDoneEvent[i] = CreateEventW(NULL, TRUE, FALSE, NULL);
	}
	for (i = 0; i < MAX_VAR_COUNT; i++)
	{
		m_ExchangeData[i].resultName = _T("");
		m_ExchangeData[i].type = 1;
		m_ExchangeData[i].resultVal.intVal = 0;
	}
	m_nForceLaserOff.store(0);
	m_TunWatch.GetTimeSpan();
}

void CMainApp::InitEvent()
{
	UINT i(0);
	SetEvent(m_hNozzleFree);
	SetEvent(m_hCamFree);
	ResetEvent(m_hBallProcStartEvent);
	for (i = 0; i < BALL_END; i++)
	{
		ResetEvent(m_hBallProcDoneEvent[i]);
	}
	for (BYTE j = 0; j < 2; j++)
	{
		SetEvent(m_hSubEvent[j]);
		ResetEvent(m_hVisonEvent[j]);
		ResetEvent(m_hOneCycleStart[j]);
		for (i = 0; i < 5; i++)
		{
			ResetEvent(m_hSubProcDoneEvent[j][i]);
			//			ResetEvent(m_hSubProcEvent[j][i]);
		}
	}
	SetEvent(m_hSlaveEvent);
}


void CMainApp::SetUserType(BYTE nId)
{
	if (nId > 2)
		return;
	switch (nId)
	{
	case 1:
		m_szUserName = _T("技术员");
		break;
	case 2:
		m_szUserName = _T("工程师");
		break;
	case 0:
	default:
		m_szUserName = _T("操作员");
		break;
	}
	m_nUserType = nId;
	if (m_pMainWnd)
	{
		::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
	}
}

BYTE CMainApp::GetUserType()
{
	return m_nUserType;
}

BOOL CMainApp::InitHardware()
{
	BOOL bSucces(TRUE);
	UINT i(0);
	BYTE j(0);
	CString ErrMsg;
	if (m_cParam.m_BaseCfg.nModeSupport & 0x01)
	{
		if (!InitializeCamera(m_cParam.m_BaseCfg.nModeSupport & 0x08))
		{
			bSucces = FALSE;
			m_nHwReady = (m_nHwReady >> 1) << 1;
			ErrMsg = _T("相机初始化失败! ");
		}
		else
		{
			m_nHwReady |= 0x01;
		}
	}
	if (m_cParam.m_BaseCfg.nModeSupport & 0x010)
	{

	}
	if (m_cParam.m_BaseCfg.nModeSupport & 0x100)
	{
		if (InitializeMotionCard())
		{
			m_nHwReady |= 0x100;
		}
		else
		{
			bSucces = FALSE;
			m_nHwReady &= 0x0EFF;
		}
	}
	for (auto& c : theApp.m_cParam.m_UseCommDev)
	{
		if (c.second.nType == 0)
		{
			if (c.first == _T("通用光源控制器"))
			{
				if (!theApp.m_LightCtrol.IsConect())
				{
					m_LightCtrol.SetCmdHead(c.second.HeadChar);
					if (theApp.m_LightCtrol.Init(m_pMainWnd->m_hWnd, c.second.nPortnr, c.second.nBaud, c.second.nParity, c.second.nDatabits, c.second.nStopbits))
					{
						theApp.m_LightCtrol.Start();
						ErrMsg = _T("通用光源控制器打开成功");
						for (auto& p : m_cParam.vLightValue)
						{
							Sleep(500);
							j = 1;
							m_LightCtrol.Command((p.second >> 8) & 0x01, p.first, j);
							Sleep(100);
							j = p.second * 2.55;
							m_LightCtrol.Command(2, p.first, j);
						}
					}
					else
					{
						bSucces = FALSE;
						ErrMsg.Format(_T("通用光源控制器打开异常,端口号：%d"), c.second.nPortnr);
					}
					CStartUpDlg::AddMsg(ErrMsg);
				}
			}
			else if (c.first == _T("海康光源控制器"))
			{
				if (!m_hHKLightCtrol)
				{
					bSucces = MV_IO_CreateHandle(&m_hHKLightCtrol);
					if (bSucces != 0)
					{
						if (m_hHKLightCtrol)
						{
							MV_IO_DestroyHandle(m_hHKLightCtrol);
							m_hHKLightCtrol = NULL;
						}
						continue;
					}
					//2.通过打开串口设备,串口存在，才可以打开
					MV_IO_SERIAL stSerial;
					memset(&stSerial, 0, sizeof(MV_IO_SERIAL));
					CStringA DEVICE_COM;
					DEVICE_COM.Format("COM%d", c.second.nPortnr);
					strcpy_s(stSerial.strComName, DEVICE_COM.GetBuffer());//（用户根据实际情况配置）一半是com2
					DEVICE_COM.ReleaseBuffer();
					bSucces = MV_IO_Open(m_hHKLightCtrol, &stSerial);
					if (bSucces != 0)
					{
						MV_IO_DestroyHandle(m_hHKLightCtrol);
						m_hHKLightCtrol = NULL;
						ErrMsg.Format(_T("海康光源控制器连接失败,端口号：%d"), c.second.nPortnr);
						CStartUpDlg::AddMsg(ErrMsg);
						continue;
					}
					//3.获固件版本号，IO设备存在，才可以获取成功
					MV_IO_VERSION stVersion;
					memset(&stVersion, 0, sizeof(MV_IO_VERSION));
					bSucces = MV_IO_GetFirmwareVersion(m_hHKLightCtrol, &stVersion);
					if (bSucces != 0)
					{
						MV_IO_Close(m_hHKLightCtrol);
						MV_IO_DestroyHandle(m_hHKLightCtrol);
						m_hHKLightCtrol = NULL;
						bSucces = FALSE;
						ErrMsg.Format(_T("海康光源控制器打开异常,端口号：%d"), c.second.nPortnr);
					}
					else
					{
						ErrMsg = _T("HK光源控制器打开成功");
						MV_IO_LIGHT_PARAM stParam;
						memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
						stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
						stParam.nDurationTime = 0; //表示亮灯持续时间
						for (auto& p : m_cParam.vLightValue)
						{
							stParam.nPortNumber = 1 << (p.first);
							stParam.nLightValue = p.second & 0xff; //亮度值 0 -100
							stParam.nLightState = (p.second >> 8) ? 1 : 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，							
							MV_IO_SetLightParam(m_hHKLightCtrol, &stParam);
						}
					}
					CStartUpDlg::AddMsg(ErrMsg);
				}
			}

		}
	}
	InitializeNet();
	return bSucces;
}

/*视觉功能*/
int CMainApp::InitializeCamera(BOOL bNonVision)
{
	BOOL bSucces(FALSE);
	BYTE nid(0);
	CMyCamera::EnumDevices(m_stMyDevList);
	if (0 == m_stMyDevList.size())
	{
		AddedErrorMsg(_T("搜索相机为空,可能未接入"));
		return FALSE;
	}

	UINT i(0);
	for (; i < m_stMyDevList.size(); i++)
	{
		for (auto& c : m_cParam.m_UseCamera)
		{
			if (c.first == m_stMyDevList.at(i).strUserDefinedName && c.second.nCameraID == 0xff)
			{
				std::shared_ptr<CMyCamera> pcMyCamera = std::make_shared<CMyCamera>();
				pcMyCamera->fnShowMessage = ShowMessage;
				if (!pcMyCamera->Camera_Open(i))
				{
					break;
				}

				c.second.nIndex = i;
				c.second.nCameraID = m_mapCamera.size();
				pcMyCamera->SetConectID(c.second.nCameraID);
				m_mapCamera[c.second.nCameraID] = pcMyCamera;
				if (c.second.bAutoExp)
					pcMyCamera->Camera_SetAutoExposure(c.second.bAutoExp);
				else
					pcMyCamera->Camera_SetExposureTime(c.second.nExposure);
				pcMyCamera->Camera_SetFrameRate(c.second.nFps);
				pcMyCamera->Camera_SetMirror(c.second.nMirror);
				if (0 == (c.second.bAcqMode & 0x10))
					pcMyCamera->Camera_SetAcqStrategy(c.second.nBufferCounter);
				if (m_cParam.nDefaultFontSize == 0)
				{
					CSize cs = pcMyCamera->Camera_GetSize(nid);
					m_cParam.nDefaultFontSize = cs.cx * 0.005;
				}
				break;
			}
		}
	}
	if (m_cParam.m_UseCamera.size() && m_mapCamera.size() == 0)
	{
		AddedErrorMsg(_T("相机打开失败,可能未接入或者占用中"));
	}
	return m_mapCamera.size();
}

int CMainApp::InitializeMotionCard(UINT nID /*= 0*/)
{
	BOOL bSucces(FALSE);
	int i(0);
	m_GgMotion.ShowMessage = ShowMessage;
	bSucces = m_GgMotion.InitDevice(7, m_cParam.m_szCurrentFolder + _T("GTS_DABM.cfg"));
	if (!bSucces)
	{
		AddedProcessMsg(LOG_ERROR, m_GgMotion.m_sErrorMsg);
	}
	for (i = 0; (i < 6); i++)
		m_GgMotion.m_dAxisResolution[i] = m_cParam.nPPU;
	m_GgMotion.m_dAxisResolution[DISC_AXIS] = m_cParam.rPPU;

	m_GgMotion.SetAxName(0, _T("X1"));
	m_GgMotion.SetAxName(1, _T("X2"));
	m_GgMotion.SetAxName(2, _T("Y1"));
	m_GgMotion.SetAxName(3, _T("Y2"));
	m_GgMotion.SetAxName(4, _T("Z1"));
	m_GgMotion.SetAxName(5, _T("Z2"));
	m_GgMotion.SetAxName(6, _T("R"));
	m_GgMotion.SetLaserMode(LASER_CTRL_VOLTAGE, 10.0, 0, GG_LASER_CHN);//激光电压模拟量控制0~10V
	m_GgMotion.SetIndependentAxis(DISC_AXIS_INDIC, TRUE);
	for (i = 0; i < 2; i++)
	{
		m_GgMotion.m_dCrdVel[i] = m_cParam.Run_VEL[0];
		m_GgMotion.m_dCrdAcc[i] = m_cParam.Run_ACC[0];
	}
	m_GgMotion.m_dHomeVel[X1_AXIS_NO] = m_cParam.HOME_VEL[0];
	m_GgMotion.m_dHomeAcc[X1_AXIS_NO] = m_cParam.HOME_ACC[0];
	m_GgMotion.m_dHomeVel[X2_AXIS_NO] = m_cParam.HOME_VEL[0];
	m_GgMotion.m_dHomeAcc[X2_AXIS_NO] = m_cParam.HOME_ACC[0];
	m_GgMotion.m_dHomeVel[Y1_AXIS_NO] = m_cParam.HOME_VEL[1];
	m_GgMotion.m_dHomeAcc[Y1_AXIS_NO] = m_cParam.HOME_ACC[1];
	m_GgMotion.m_dHomeVel[Y2_AXIS_NO] = m_cParam.HOME_VEL[1];
	m_GgMotion.m_dHomeAcc[Y2_AXIS_NO] = m_cParam.HOME_ACC[1];
	m_GgMotion.m_dHomeVel[Z1_AXIS_NO] = m_cParam.HOME_VEL[2];
	m_GgMotion.m_dHomeAcc[Z1_AXIS_NO] = m_cParam.HOME_ACC[2];
	m_GgMotion.m_dHomeVel[Z2_AXIS_NO] = m_cParam.HOME_VEL[2];
	m_GgMotion.m_dHomeAcc[Z2_AXIS_NO] = m_cParam.HOME_ACC[2];
	m_GgMotion.m_dHomeVel[DISC_AXIS] = m_cParam.HOME_VEL[3];
	m_GgMotion.m_dHomeAcc[DISC_AXIS] = m_cParam.HOME_ACC[3];
	m_GgMotion.ResetAxisErr();
	m_GgMotion.SetAxSvOn(TRUE, 0, m_cParam.nDrvDelayTime);
	m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, 0);
	return bSucces;
}

int CMainApp::InitializeNet()
{
	BYTE iServerID = 0;
	BYTE iClientID = 0;
	for (auto& c : theApp.m_cParam.m_UseCommDev)
	{
		if (!c.second.nType)
			continue;
		if (c.second.nType < 3)
		{
			std::shared_ptr<CNetBGServer> pServer = std::make_shared<CNetBGServer>();
			pServer->fnShowMessage = ShowMessage;

			if (c.second.nType & 0x01)
				pServer->SetTcpPackHeadFlag(c.second.nCheckOutType);
			if (!pServer->Init(c.second.strAddres, c.second.nPortnr, c.second.nType & 0x01))
			{
				iServerID++;
				continue;
			}
			pServer->SetEndChar(c.second.strEnd);
			m_mapNetServer[iServerID++] = pServer;
		}
		else if (c.second.nType < 5)
		{
			std::shared_ptr<CNetBGClient> Client = std::make_shared<CNetBGClient>();
			Client->fnShowMessage = ShowMessage;
			if (c.second.nType & 0x01)
				Client->SetTcpPackHeadFlag(c.second.nCheckOutType);
			if (!Client->Init(c.second.strAddres, c.second.nPortnr, c.second.nID, c.second.nType & 0x01))
			{
				iClientID++;
				continue;
			}
			Client->SetEndChar(c.second.strEnd);
			m_mapNetClient[iClientID++] = Client;
		}
	}
	return 0;
}

BOOL CMainApp::ClearOverlayInfo(UINT nScreen /*= 0*/, UINT nIndex /*= 0*/)
{

	return TRUE;
}

BOOL CMainApp::ClearUserOverlayInfo(UINT nScreen /*= 0*/, UINT nIndex /*= 0*/)
{
	return TRUE;
}

BOOL CMainApp::CreateErrorDlg()
{
	BOOL bSuccess(TRUE);
	if (!m_pErrorInfoDlg)
		m_pErrorInfoDlg = new CErrorInfoDlg;
	if (m_pErrorInfoDlg && m_pErrorInfoDlg->GetSafeHwnd() == NULL)
		bSuccess = m_pErrorInfoDlg->Create(CErrorInfoDlg::IDD, theApp.m_pMainWnd);
	if (bSuccess)
	{
		::PostMessage(m_pErrorInfoDlg->m_hWnd, WM_USER_SHOWERRORINFO, 0, 0);
	}
	return bSuccess;
}

void CMainApp::CloseErrorMsgDlg()
{
	if (m_pErrorInfoDlg && m_pErrorInfoDlg->GetSafeHwnd())
		::PostMessage(m_pErrorInfoDlg->m_hWnd, WM_USER_SHOWERRORINFO, 1, 0);
}

void CMainApp::AddedErrorMsg(CString Info)
{
	AddedProcessMsg(LOG_ERROR, Info);
	CErrorInfoDlg::AddedErrorMsg(Info);
	::PostMessage(m_pMainWnd->m_hWnd, WM_USER_SHOWERRORINFO, 0, 0);
}

void CMainApp::AddedProcessMsg(BYTE nType, CString Info, BOOL bClear /*= FALSE*/)
{
	if (m_pMainWnd)
		((CMainFrame*)m_pMainWnd)->AddedProcessMsg(nType, Info, bClear);
}

void CMainApp::UserLogin()
{
	SAFE_DELETEDLG(m_pLoginDlg);
	m_pLoginDlg = new CLoginDlg;
	if (m_pLoginDlg->GetSafeHwnd() == NULL)
	{
		m_pLoginDlg->Create(CLoginDlg::IDD, m_pMainWnd);
	}
	m_pLoginDlg->ShowWindow(SW_SHOW);
}

void CMainApp::UserLogOut()
{
	SetUserType(0);
}

void CMainApp::EnableUpdate(short bEn)
{
	CMainFrame* pFrame = (CMainFrame*)(theApp.m_pMainWnd);
	if (pFrame)
		pFrame->EnableUpdate(0x01 ^ bEn);
	//	::PostMessage(((CMainFrame*)m_pMainWnd)->m_hWnd, WM_USER_UPDATEUI, 0x024, !bEn);
}

void CMainApp::EnableSaftyDev(BYTE nIndex, BOOL bOn)
{
	if (bOn)
	{
		if ((m_cParam.nEnableSafetyDev >> nIndex) & 0x01)
			m_bSaftyDevice |= 0x01 << nIndex;
	}
	else
		m_bSaftyDevice &= ~(0x01 << nIndex);
}

BOOL CMainApp::StartSlaveThread(UINT nType, UINT nIndex)
{
	static vector<MyNode> nSlaveTask;
	CString str;
	nSlaveTask.reserve(SLAVE_TASK_UNDIFIN);
	MyNode mn = { 0 };
	for (UINT i = nSlaveTask.size(); i < nSlaveTask.capacity(); i++)
	{
		mn.nRoot = i;
		nSlaveTask.push_back(mn);
	}
	if (nType >= nSlaveTask.size())
	{
		str.Format(_T("子任务标识%d不在预设范围%d内"), nType, nSlaveTask.size());
		AddedProcessMsg(LOG_WARN, str);
		return FALSE;
	}
	BOOL bEnable(FALSE);
	switch (nType)
	{
	case SLAVE_TASK_CLEANUP:
		if (m_cParam.nFilesKeepDays && m_cParam.nFilesKeepDays < 180)
			bEnable = !m_bAutoDeleteFiles;
		break;
	case SLAVE_TASK_POLLING:
		break;
	case SLAVE_RESUME:
		bEnable = (theApp.m_nIsHomeEnd & 0x01) && (m_nCurrentRunMode & AUTORUN);
		break;
	case SLAVE_MOVE_Z:
	case SLAVE_MOVE_XY:
	case SLAVE_TASK_SEMI:
	case SLAVE_TASK_TEST:
	case SLAVE_CAM_CALI:
	default:
		bEnable = !m_bAutoThreadAlive && (theApp.m_nIsHomeEnd & 0x01);
		break;
	case SLAVE_DEBUG:
		bEnable = !m_bAutoThreadAlive;
		break;
	case SLAVE_ACT_GATE:
		bEnable = !m_bGateAction;
		break;
	}
	if (bEnable)
	{
		nSlaveTask[nType].nIndex = nIndex;
		ResetEvent(m_hStopRun);
		AfxBeginThread(SlaveThread, &(nSlaveTask[nType]));
	}
	else {
		str.Format(_T("新子任务标识%d不可用"), nType);
		AddedProcessMsg(LOG_WARN, str);

	}
	return bEnable;
}

UINT _cdecl CMainApp::SlaveThread(LPVOID lpParam)
{
	MyNode nTask = *(MyNode*)lpParam;
	BOOL bSuccess(FALSE);
	USHORT nWp = (nTask.nIndex >> 8) & 0x01;
	switch (nTask.nRoot)
	{
	case SLAVE_TASK_CLEANUP:
		theApp.m_bAutoDeleteFiles = TRUE;
		theApp.AddedProcessMsg(LOG_INFO, _T("开始清理缓存记录文件..."));
		theApp.m_cParam.AutoDeleteRecordFiles(theApp.m_cParam.m_szCurrentFolder + _T("NG"));
		theApp.m_cParam.AutoDeleteRecordFiles(theApp.m_cParam.m_szCurrentFolder + _T("日志"));
		theApp.m_bAutoDeleteFiles = FALSE;
		theApp.AddedProcessMsg(LOG_INFO, _T("结束清理..."));
		break;
	case SLAVE_MOVE_XY:
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		switch (nTask.nIndex & 0xff)
		{
		case NOZZLE_CHECK_POS:
			if (!(theApp.IsYLoadPos(0) && theApp.IsYLoadPos(1)))
			{
				CMyMessageBox dlg(_T("请将Y1、Y2轴安全的移至上料位附近，再操作..."), _T("重要提示"), MB_OK, 5);
				dlg.DoModal();
				break;
			}
		case LOAD_POS:
		case NOZZLE_CLEAN_POS:
		case TRY_LASER_POS:
		case TRY_CHECK_POS:
		case POLISH_POS:
			if (!theApp.IsZSafe(nWp, Z2_AXIS_NO))
			{
				bSuccess = theApp.ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE);
				if (!bSuccess)
					break;
			}
			if (!theApp.IsZSafe(nWp, Z1_AXIS_NO))
			{
				bSuccess = theApp.ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE);
				if (!bSuccess)
					break;
			}
		case X1_MID_POS:
		case X2_MID_POS:
			if (LOAD_POS == (nTask.nIndex & 0xff))
				theApp.GoLoadPosition(nWp);
			else
				theApp.GoPosition(nTask.nIndex);
			break;
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
		break;
	case SLAVE_MOVE_Z:
		break;
	case SLAVE_ACT_GATE:
		bSuccess = theApp.OpenGate(nTask.nIndex);
		break;
	case SLAVE_TASK_TEST:
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		switch (nTask.nIndex & 0xff)
		{
		case CLEAN_PROCESSING_START:
			theApp.AutoCleanProcess(nWp);
			break;
		case CLEAN_PROCESSING_START + 1:
			theApp.AutoCleanExProcess(nWp);
			break;
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
		break;
	case SLAVE_IMG_MOVE:
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		switch (theApp.WaitMotionDone(nTask.nIndex, 30000))
		{
		case 3://超时
			theApp.AddedErrorMsg(_T("图像控制平台移动超时失败!"));
		case 1://急停
		case 2://停止
			theApp.m_GgMotion.AxStop(ALL_AXES);
		case 0://到位
		default://
			break;
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
		break;
	case SLAVE_CAM_CALI:
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		theApp.AutoCalibProcess(nWp);
		theApp.m_bAutoThreadAlive = FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
		break;
	case SLAVE_TASK_SEMI:
	{
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		if (!theApp.IsZAllSafe())
		{
			theApp.AddedProcessMsg(LOG_WARN, _T("有安全风险"));
			CMyMessageBox dlg(_T("当前位置并不高于安全高度，是否有意在此高度执行动作？\n选择否-将抬升到安全位置后执行\n选择是-直接执行，请确保动作安全性"), _T("重要提示"), MB_YESNO, 5);
			if (((nTask.nIndex & 0xff) != 5) || (dlg.DoModal() == IDNO))
			{
				if (!theApp.ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
				{
					theApp.AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
					theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
					break;
				}
				if (!theApp.ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
				{
					theApp.AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
					theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
					break;
				}
			}
		}

		auto& vtask = theApp.m_cParam.vTaskPoint[nWp].vTaskList;
		TaskNode tn = theApp.m_cParam.vTaskPoint[nWp].vTaskList.at(theApp.m_nCurTaskObj[nWp]);
		nTask.nIndex &= 0xff;

		switch (nTask.nIndex)
		{
		case 0:
			tn.nRefMarkOut = 0;
			tn.nRefMarkIn = 0;
		case 1:
			theApp.TaskPointGetReady(nWp, tn, FALSE);
			break;
		case 2:
			if (1 == theApp.TaskPointGetReady(nWp, tn))
			{
				if (tn.bTaskType & 0x01)
				{
					bSuccess = theApp.MhWaitForSafe(TAKE_CAM, nWp);
					if (!bSuccess)
						break;
					if (theApp.m_nCurrentWP[TAKE_NOZZLE] ^ nWp)
						bSuccess = theApp.MhWaitFor(TAKE_NOZZLE, nWp);
					if (1 != bSuccess)
						break;
				}
				theApp.m_nCurProcAction[nWp] = 0;
				theApp.TaskPointGetAction(nWp, tn);
				if ((tn.bTaskType & 0x01) && theApp.m_nCurrentWP[TAKE_NOZZLE] == nWp)
				{
					theApp.m_nCurrentWP[TAKE_NOZZLE] = 0x03;
					SetEvent(theApp.m_hNozzleFree);
				}

			}
			break;
		case 3:
			tn.bTaskType &= 0xfe;
			theApp.TaskPointGetReady(nWp, tn);
			break;
		case 4:
			theApp.TaskPointGetReady(nWp, tn, TRUE, TRUE);
			break;
		case 5:
			if (tn.bTaskType & 0x01)
			{
				bSuccess = theApp.MhWaitForSafe(TAKE_CAM, nWp);
				if (!bSuccess)
					break;
				if (theApp.m_nCurrentWP[TAKE_NOZZLE] ^ nWp)
					bSuccess = theApp.MhWaitFor(TAKE_NOZZLE, nWp);
				if (1 != bSuccess)
					break;
			}
			theApp.m_nCurProcAction[nWp] = 0;
			theApp.TaskPointGetAction(nWp, tn);
			if ((tn.bTaskType & 0x01) && theApp.m_nCurrentWP[TAKE_NOZZLE] == nWp)
			{
				theApp.m_nCurrentWP[TAKE_NOZZLE] = 0x03;
				SetEvent(theApp.m_hNozzleFree);
			}

			break;
		case 6:
		case 7:
			bSuccess = TRUE;
			theApp.m_nCurProcAction[nWp] = 0;
			for (USHORT i = 0; (bSuccess) && (i < theApp.m_cParam.vTaskPoint[nWp].vTaskList.size()); i++)
			{
				tn = theApp.m_cParam.vTaskPoint[nWp].vTaskList.at(i);
				if (tn.bOn && !(tn.bTaskType & 0x01) && tn.nRefMarkOut)
				{
					bSuccess = theApp.TaskPointGetReady(nWp, tn, TRUE, nTask.nIndex == 7);
					if (bSuccess)
						bSuccess = theApp.TaskPointGetAction(nWp, tn, 0, 0, TRUE, nTask.nIndex == 7);
				}
				Sleep(250);
			}
			break;
		case 8:
			if (tn.bTaskType & 0x01)
			{
				CString szMsg;
				if (tn.nRefMarkIn)//需视觉修正
				{
					PointDouble dpt[2];
					VisionDataMap* pMapVD;
					if (nWp)
						pMapVD = &theApp.m_VisionData2;
					else
						pMapVD = &theApp.m_VisionData;
					VisionDataMap& MapVD = *pMapVD;
					if (MapVD[tn.nRefMarkIn].nVisionStatus == VISION_PROCESSING)
					{
						//等待反馈视觉结束
						if (WAIT_OBJECT_0 != WaitForSingleObject(theApp.m_hVisonEvent[1], 1000))
							MapVD[tn.nRefMarkIn].nVisionStatus = VISION_STOP;
					}
					switch (MapVD[tn.nRefMarkIn].nVisionStatus)
					{
					case VISION_POS_OK:
						dpt[0].x = tn.EndPoint[0];
						dpt[0].y = tn.EndPoint[1];
						CCommon::TransformPaneEx(dpt[1], dpt[0], MapVD[tn.nRefMarkIn].VisionData);
						tn.EndPoint[0] = dpt[1].x;
						tn.EndPoint[1] = dpt[1].y;
						break;
					case VISION_CLASSIFY_OK:
						break;
					default:
						szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果状态不可用，已忽略"), theApp.m_szWorkerName[nWp], theApp.m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
						theApp.AddedProcessMsg(LOG_WARN, szMsg);
						break;
					}
				}
				tn.EndPoint[0] -= theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][0];
				tn.EndPoint[1] -= theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][1];
				tn.EndPoint[2] -= theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][2];

			}
			tn.bTaskType &= 0xfe;
			tn.nRefMarkIn = 0;
			tn.nRefMarkOut = 0;
			theApp.TaskPointGetReady(nWp, tn, FALSE);
			break;
		case 9:
			if (theApp.m_nBallAlarm & 0x33) {
				theApp.AddedErrorMsg(_T("请处理焊接头异常报警再操作!"));
				break;
			}
			bSuccess = TRUE;
			for (UINT i = theApp.m_nCurTaskObj[nWp]; (bSuccess) && (i < vtask.size()); )
			{
				theApp.m_nCurTaskObj[nWp] = i;
				tn = vtask.at(i);
				theApp.OnUpdateSts(nWp, i + 1, 2);
				bSuccess = theApp.TaskPointGetReady(nWp, tn);
				if (bSuccess == 1)
					bSuccess = theApp.TaskPointGetAction(nWp, tn);
				switch (tn.bTaskType)
				{
				case 0:
					theApp.OnUpdateSts(nWp, i + 1, bSuccess == 1 ? 2 : 5);
					break;
				case 1:
					theApp.OnUpdateSts(nWp, i + 1, bSuccess == 1 ? 3 : 4);
					break;
				}
				i += vtask.size() / 2;
				if (0 == ::WaitForSingleObject(theApp.m_hStopRun, 0))
					break;
			}

			break;
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
	}
	break;
	case SLAVE_TASK_ACT:
	{
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		if (!theApp.IsZAllSafe())
		{
			if (!theApp.ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
			{
				theApp.AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
				theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
				break;
			}
			if (!theApp.ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
			{
				theApp.AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
				theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
				break;
			}
		}
		TaskNode tn = theApp.m_cParam.vTaskPoint[nWp].vTaskList.at(theApp.m_nCurTaskObj[nWp]);
		if (1 == theApp.TaskPointGetReady(nWp, tn))
		{
			if (tn.bTaskType & 0x01)
			{
				bSuccess = theApp.MhWaitForSafe(TAKE_CAM, nWp);
				if (!bSuccess)
					break;
				if (theApp.m_nCurrentWP[TAKE_NOZZLE] ^ nWp)
					bSuccess = theApp.MhWaitFor(TAKE_NOZZLE, nWp);
				if (1 != bSuccess)
					break;
			}
			theApp.m_nCurProcAction[nWp] = 0;
			theApp.TaskPointGetAction(nWp, tn, 0, nTask.nIndex & 0xff);
			if ((tn.bTaskType & 0x01) && theApp.m_nCurrentWP[TAKE_NOZZLE] == nWp)
			{
				theApp.m_nCurrentWP[TAKE_NOZZLE] = 0x03;
				SetEvent(theApp.m_hNozzleFree);
			}

		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
	}
	break;
	case SLAVE_PP_ACT:
	{
		theApp.m_bAutoThreadAlive = TRUE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 0);
		if (!theApp.IsZSafe(0x03, Z2_AXIS_NO))
		{
			CMyMessageBox dlg(_T("当前位置并不高于安全高度，是否到跳转高度后再执行？\n选择否-将在当前位置处直接执行，请确保动作安全性"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				if (!theApp.ZGoPosition(Z2STANDBY_POS, FALSE))
				{
					theApp.AddedErrorMsg(_T("加工头移动至安全高度位置失败!"));
					theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
					break;
				}
			}
		}
		CProcessAction pa = theApp.m_cParam.UserPP[theApp.m_nCurProcessPackage].cAction;
		if (nTask.nIndex & 0xff)
		{
			if ((nTask.nIndex & 0xff) < (int)pa.vAction.size())
				pa.vAction.resize(nTask.nIndex & 0xff);
		}
		if (theApp.m_nCurrentWP[TAKE_NOZZLE] ^ nWp)
			bSuccess = theApp.MhWaitFor(TAKE_NOZZLE, nWp);
		if (1 != bSuccess)
			break;
		theApp.m_nCurProcAction[nWp] = 0;
		theApp.ProcessAction(nWp, pa);
		if (theApp.m_nCurrentWP[TAKE_NOZZLE] == nWp)
		{
			theApp.m_nCurrentWP[TAKE_NOZZLE] = 0x03;
			SetEvent(theApp.m_hNozzleFree);
		}

		if (!(nTask.nIndex & 0xff) && !theApp.IsZAllSafe())
		{
			if (!theApp.ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
			{
				theApp.AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
				theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
				break;
			}
			if (!theApp.ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
			{
				theApp.AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
				theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
				break;
			}
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x20, 1);
	}
	break;
	case SLAVE_RESUME:
		theApp.AutoResumeProcess(theApp.m_nCurrentWP[TAKE_NOZZLE]);
		break;
	case SLAVE_DEBUG:
		theApp.m_bAutoThreadAlive = TRUE;
#ifdef _DEBUG
		if (1)
#else
		if (theApp.GoPosition(NOZZLE_CLEAN_POS))
#endif
		{
			if (theApp.AutoTuningProcessEx(theApp.m_nTunBallChn))
				theApp.WriteCsv();
		}
		theApp.m_bAutoThreadAlive = theApp.m_nCurrentRunMode == AUTORUN ? 1 : FALSE;
		break;
	}
	return 1;
}

void CMainApp::GetExchangeData(IVA_Result& ed, IVA_Result& ndata)
{
	CString str;
	switch (ndata.type)
	{
	case 0:
		GetExchangeData(ed, ndata.resultVal.dVal);
		break;
	case 2:
		GetExchangeData(ed, str);
		_tcsncpy_s(ndata.resultVal.strVal, _countof(ndata.resultVal.strVal), str, _TRUNCATE);
		ndata.resultVal.strVal[511] = 0;
		break;
	case 1:
	default:
		GetExchangeData(ed, ndata.resultVal.intVal);
		break;
	}
}

void CMainApp::GetExchangeData(IVA_Result& ed, int& ndata)
{
	switch (ed.type)
	{
	case 0:
		ndata = ed.resultVal.dVal + 0.5;
		break;
	case 2:
		ndata = STR_INT(ed.resultVal.strVal);
		break;
	case 1:
	default:
		ndata = ed.resultVal.intVal;
		break;
	}
}

void CMainApp::GetExchangeData(IVA_Result& ed, UINT& ndata)
{
	switch (ed.type)
	{
	case 0:
		ndata = ed.resultVal.dVal + 0.5;
		break;
	case 2:
		ndata = STR_INT(ed.resultVal.strVal);
		break;
	case 1:
	default:
		ndata = ed.resultVal.intVal;
		break;
	}
}

void CMainApp::GetExchangeData(IVA_Result& ed, double& fdata)
{
	switch (ed.type)
	{
	case 0:
		fdata = ed.resultVal.dVal;
		break;
	case 2:
		fdata = STR_DOUBLE(ed.resultVal.strVal);
		break;
	case 1:
	default:
		fdata = ed.resultVal.intVal;
		break;
	}
}

void CMainApp::GetExchangeData(IVA_Result& ed, CString& str)
{
	switch (ed.type)
	{
	case 0:
		str.Format(_T("%.4f"), ed.resultVal.dVal);
		break;
	case 2:
		str = ed.resultVal.strVal;
		break;
	case 1:
	default:
		str.Format(_T("%d"), ed.resultVal.intVal);
		break;
	}
}

void CMainApp::SetExchangeData(IVA_Result& ed, IVA_Result ndata)
{
	switch (ndata.type)
	{
	case 0:
		SetExchangeData(ed, ndata.resultVal.dVal);
		break;
	case 2:
		SetExchangeData(ed, ndata.resultVal.strVal);
		break;
	case 1:
	default:
		SetExchangeData(ed, ndata.resultVal.intVal);
		break;
	}

}

void CMainApp::SetExchangeData(IVA_Result& ed, int ndata)
{
	CString str;
	switch (ed.type)
	{
	case 0:
		ed.resultVal.dVal = ndata;
		break;
	case 2:
		str.Format(_T("%d"), ndata);
		_tcsncpy_s(ed.resultVal.strVal, _countof(ed.resultVal.strVal), str, _TRUNCATE);
		break;
	case 1:
	default:
		ed.resultVal.intVal = ndata;
		break;
	}
}

void CMainApp::SetExchangeData(IVA_Result& ed, double fdata)
{
	CString str;
	switch (ed.type)
	{
	case 0:
		ed.resultVal.dVal = fdata;
		break;
	case 2:
		str.Format(_T("%.4f"), fdata);
		_tcsncpy_s(ed.resultVal.strVal, _countof(ed.resultVal.strVal), str, _TRUNCATE);
		break;
	case 1:
	default:
		ed.resultVal.intVal = fdata + 0.5;
		break;
	}
}

void CMainApp::SetExchangeData(IVA_Result& ed, CString str)
{
	switch (ed.type)
	{
	case 0:
		ed.resultVal.dVal = STR_DOUBLE(str);
		break;
	case 2:
		_tcsncpy_s(ed.resultVal.strVal, _countof(ed.resultVal.strVal), str, _TRUNCATE);
		ed.resultVal.strVal[511] = 0;
		break;
	case 1:
	default:
		ed.resultVal.intVal = STR_INT(str);
		break;
	}
}

BOOL CMainApp::OpenGate(BOOL bOpen)
{
	BYTE i = 0;
	if (bOpen == 1)//开
	{
		if (!m_GgMotion.GetGPInput(m_cParam.In_GateLimitP))
		{
			m_bGateAction = TRUE;
			m_GgMotion.SetOutput(m_cParam.Ou_CloseGate + 1, FALSE);
			m_GgMotion.SetOutput(m_cParam.Ou_OpenGate + 1, TRUE);
			m_GgMotion.SetOutput(m_cParam.Ou_GateBreaker + 1, TRUE);
		}
		else
			goto End;
	}
	else if (bOpen == 2)//关
	{
		if (!m_GgMotion.GetGPInput(m_cParam.In_GateLimitN))
		{
			m_bGateAction = TRUE;
			m_GgMotion.SetOutput(m_cParam.Ou_CloseGate + 1, TRUE);
			m_GgMotion.SetOutput(m_cParam.Ou_OpenGate + 1, FALSE);
			m_GgMotion.SetOutput(m_cParam.Ou_GateBreaker + 1, TRUE);
		}
		else
			goto End;
	}
	else//停
		goto End;
	for (i = 0; (i < 255) && m_bGateAction; i++)
	{
		if (bOpen == 1)
		{
			if (m_GgMotion.GetGPInput(m_cParam.In_GateLimitP))
				break;
		}
		else
		{
			if (m_GgMotion.GetGPInput(m_cParam.In_GateLimitN))
				break;
		}
		Sleep(75);
	}
End:
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_GateBreaker + 1, FALSE);
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_CloseGate + 1, FALSE);
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_OpenGate + 1, FALSE);
	m_bGateAction = FALSE;
	if (i == 255)
		AddedProcessMsg(LOG_WARN, _T("开关门动作超时"));
	return TRUE;
}

BOOL CMainApp::ScannerHandle()
{
	BOOL bSuccess(FALSE);
	CString strMsg;
	double dValue(0.0);
	AddedProcessMsg(LOG_INFO, _T("开始轮询状态..."));

	AddedProcessMsg(LOG_INFO, _T("退出轮询状态..."));
	return bSuccess;
}

BOOL CMainApp::GoLoadPosition(BYTE nWp)
{
	if (0x01 & ~m_nIsHomeEnd)
		return FALSE;
	if (nWp >> 1)
		return FALSE;
	BOOL bSuccess(FALSE);
	BOOL bInvasion(TRUE);
	BYTE nAx_Y = Y1_AXIS_NO + 1;
	double* pdPos(NULL);
	CString ErrMsg;

	if (nWp)
		nAx_Y = 1 + Y2_AXIS_NO;
	pdPos = &m_cParam.m_PrjCfg.dYPosition[nWp];
	if (!((m_bSaftyDevice & 0x01) && (m_cParam.In_SafetyAlarm < MAX_INPUT_PORT)))
		return GoPosition((nWp << 8) | LOAD_POS);
	do
	{
		if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Y - 1] - pdPos[0]) < m_cParam.fTolerance)
		{
			bSuccess = TRUE;
			break;
		}
		if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
		{
			Sleep(30);//延时滤波
			if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
			{
				m_GgMotion.AxStop(nAx_Y);
				bInvasion = TRUE;
				ErrMsg = _T("光幕区域侵入，请撤离!");
				theApp.AddedErrorMsg(ErrMsg);
				if (!m_GgMotion.WaitInputSignal(m_cParam.In_SafetyAlarm, TRUE, m_cParam.uGateDelayTime)) {
					ErrMsg.Format(_T("光幕区域撤离超时，退料任务失败终止！"));
					AddedErrorMsg(ErrMsg);
					break;
				}
				Sleep(130);//延时滤波
				continue;
			}
		}
		if (bInvasion) {
			CloseErrorMsgDlg();
			if (!m_GgMotion.AxMovePtp(nAx_Y, m_cParam.SingleAx_VEL[1], m_cParam.SingleAx_ACC[1], pdPos[0]))
			{
				AddedProcessMsg(LOG_WARN, _T("Y轴启动失败") + m_GgMotion.m_sErrorMsg);
				break;
			}
		}
		else {
			if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 5))
			{
				AddedProcessMsg(LOG_WARN, _T("停止事件终止了退料任务"));
				break;
			}
			m_GgMotion.WaitInputSignal(m_cParam.In_SafetyAlarm, FALSE, 200);
			if (m_GgMotion.m_bAxisMotionDone[nAx_Y - 1])
			{
				::WaitForSingleObject(m_hCloseRun, 100);
				if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Y - 1] - pdPos[0]) < m_cParam.fTolerance)
					bSuccess = TRUE;
				else
					AddedProcessMsg(LOG_WARN, _T("Y轴上料动作停止,但未正常到位"));
				break;
			}
		}
		bInvasion = FALSE;

	} while (!bSuccess);
	if (bSuccess)CloseErrorMsgDlg();
	return bSuccess;
}

UINT _cdecl CMainApp::AutoThread(LPVOID lpParam)
{
	LuckyBag* pOperateOrder = (LuckyBag*)lpParam;
	UINT nIndex = pOperateOrder->nIndex[0];
	// 	UINT nId = pOperateOrder->nIndex[1];
	SAFE_DELETE(pOperateOrder->nIndex);
	SAFE_DELETE(pOperateOrder);
	theApp.m_bAutoThreadAlive = TRUE;
	theApp.m_nCurrentRunMode |= AUTORUN;
	theApp.m_bManualCtrl = 0;
	BOOL bExit(FALSE);
	UINT nResult[2] = { 3,3 };
	CMainFrame* pFrame = (CMainFrame*)(theApp.m_pMainWnd);
	pFrame->UpdateHeadDlg(4, 1);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x0A0, 1);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x020, 0);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x07, 0);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x02);
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerGreen + 1, 0);//
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerYellow + 1, 1);//
	if (!theApp.IsZAllSafe())
	{
		if (!theApp.ZGoPosition(Z1STANDBY_POS, FALSE))
		{
			bExit = TRUE;
			theApp.AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
		}
		if (!theApp.ZGoPosition(Z2STANDBY_POS, FALSE))
		{
			bExit = TRUE;
			theApp.AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
		}
	}

	for (BYTE i = 0; (i < 2) && (!bExit); i++)
	{
		if (!theApp.m_bSubThreadAlive[i])
		{
			/*			bExit = TRUE;
						if (!theApp.IsZSafe(i, Z1_AXIS_NO))
						{
							if (!theApp.MhWaitForSafe(TAKE_CAM, i))
								break;
						}
						if (!theApp.IsZSafe(i, Z2_AXIS_NO))
						{
							if (!theApp.MhWaitForSafe(TAKE_NOZZLE, i))
								break;
						}
			*/
			bExit = !theApp.StartSubWork(i);
			if (bExit)
			{
				CString str;
				str.Format(_T("%c工位进入自动失败"), theApp.m_szWorkerName[i]);
				theApp.AddedProcessMsg(LOG_INFO, str);
				break;
			}
		}
	}
	if (!bExit)
		theApp.MasterEndWaitFor();
	theApp.WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), theApp.m_cParam.m_BaseCfg.nDurability); //写入
	theApp.WriteProfileInt(_T("settings"), _T("自擦拭"), theApp.m_nAutoCleanExTimes); //写入

	SetEvent(theApp.m_hStopRun);
	theApp.MasterEndWaitFor();

	/*
		if (theApp.m_cParam.nEnableSafetyDev&0x10)
		{
			theApp.OpenGate(1);
		}
	*/
	for (int i = 0; i < 2; i++)
	{
		theApp.m_GgMotion.m_dCrdVel[i] = theApp.m_cParam.Run_VEL[0];
		theApp.m_GgMotion.m_dCrdAcc[i] = theApp.m_cParam.Run_ACC[0];
	}

	theApp.m_bAutoThreadAlive = FALSE;
	theApp.m_nCurrentRunMode &= ~AUTORUN;
	// 	::PostMessage(pFrame->GetSafeHwnd(), WM_USER_UPDATEUI, 2, 1);
	theApp.AddedProcessMsg(LOG_INFO, _T("自动模式已退出！"));
	pFrame->UpdateHeadDlg(4, 0);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x020, 1);
	pFrame->PostMessage(WM_USER_UPDATEUI, 0x07, 1);
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerYellow + 1, 0);//
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerGreen + 1, 1);//
	return 0;
}

BOOL CMainApp::StartSubWork(UINT nIndex)
{
	nIndex &= 0x01;
	if (WAIT_OBJECT_0 != ::WaitForSingleObject(m_hSubEvent[nIndex], 10))
		return 2;
	ResetEvent(m_hSubEvent[nIndex]);
	CWinThread* pThread(NULL);
	UINT i(0), j(0);
	m_mapProceRowNum[nIndex].clear();
	for (auto& a : m_cParam.vTaskPoint[nIndex].vTaskList)
	{
		if (a.bTaskType & 0x01)
			m_mapProceRowNum[nIndex][i] = (j++) / m_cParam.m_PrjCfg.uGridCol;
		else
			m_mapProceRowNum[nIndex][i] = 0;
		i++;
	}
	if (!(pThread = AfxBeginThread(SubThread, (LPVOID)nIndex)))
	{
		SetEvent(m_hSubEvent[nIndex]);
		return FALSE;
	}
	OutputDebugString(_T("启动工位工作线程\n"));
	return TRUE;
}

UINT _cdecl CMainApp::SubThread(LPVOID lpParam)
{
	UINT nWp = (UINT)lpParam & 0x01;
	theApp.WorkProcess(nWp);
	return 0;
}

UINT CMainApp::BallThread(LPVOID lpParam)
{
	theApp.AutoBallProcess();
	return 0;
}

BOOL CMainApp::StartAuto(BOOL bEnable /*= FALSE*/)
{
	CString ErrorMsg;
	CWinThread* pThread(NULL);
	BOOL bResult(!bEnable);
	if (bEnable)
	{
		if (0x01 & ~m_nIsHomeEnd)
			return FALSE;

		ClearOverlayInfo(m_nCurrentCameraID);
		if (m_bIsHikLoading)
		{
			CMyMessageBox dlg(_T("视觉方案尚未加载完成，请稍后..."), _T("重要提示"), MB_OK, 5);
			dlg.DoModal();
			return FALSE;
		}
		if (0x02 & ~m_nIsHomeEnd)
		{
			CMyMessageBox dlg(_T("焊接头尚未回零完成，请检查后再试"), _T("重要提示"), MB_OK, 5);
			dlg.DoModal();
			return FALSE;
		}
		if (!m_bAutoThreadAlive)
		{
			ResetEvent(m_hStopRun);
			SetBallAlarm(FALSE);
			ErrorMsg = _T("启动自动模式...");
			AddedProcessMsg(LOG_INFO, ErrorMsg);
			m_bForceStop = FALSE;
			for (int i = 0; i < 2; i++)
			{
				m_GgMotion.m_dCrdVel[i] = m_cParam.Run_VEL[1];
				m_GgMotion.m_dCrdAcc[i] = m_cParam.Run_ACC[1];
				if (m_GgMotion.m_dCrdAcc[i] > 4500) {
					m_GgMotion.m_dCrdAcc[i] = 4500;
				}
			}

			pLuckyBag pOperateOrder = new LuckyBag;
			pOperateOrder->pOwner = m_pMainWnd;
			pOperateOrder->nIndex = new int;
			*pOperateOrder->nIndex = 0;
			pThread = AfxBeginThread(AutoThread, (LPVOID)pOperateOrder);
			if (!pThread)
			{
				SAFE_DELETE(pOperateOrder->nIndex);
				SAFE_DELETE(pOperateOrder);
				ErrorMsg = _T("警告：启动自动模式线程失败！");
				AddedErrorMsg(ErrorMsg);
				for (int i = 0; i < 2; i++)
				{
					m_GgMotion.m_dCrdVel[i] = m_cParam.Run_VEL[0];
					m_GgMotion.m_dCrdAcc[i] = m_cParam.Run_ACC[0];					
				}

			}
			else {
				bResult = TRUE;
				// 				::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 2, 0);			
			}
		}
		else
			bResult = m_bAutoThreadAlive;
	}
	else {
		StopAutoRun();
	}
	//	::PostMessage(((CMainFrame*)theApp.m_pMainWnd)->m_pLeftView->m_hWnd, WM_USER_UPDATEUI, 0x016, bEnable);
	return bResult;
}

BOOL CMainApp::StopAutoRun(BOOL bEStop)
{
	if (bEStop)
		m_bForceStop = bEStop;
	m_GgMotion.AxStop();
	SetEvent(m_hStopRun);
	ResetEvent(m_hOneCycleStart[0]);
	ResetEvent(m_hOneCycleStart[1]);
	m_GgMotion.SetOutput(m_cParam.Ou_TowerYellow + 1, FALSE);//
	m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, 0);
	m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, 0);
	return m_bForceStop;
}

int CMainApp::MhWaitFor(UINT nCmd, BYTE nHandleWp, DWORD nTime)
{
	UINT nResult(0);
	CString ErrorMsg;
	CString strMsg;
	HANDLE hEvent[3] = { m_hCloseRun, m_hStopRun, m_hCamFree };
	switch (nCmd)
	{
	case TAKE_CAM:
		strMsg = _T("相机状态");
		break;
	case TAKE_NOZZLE:
		hEvent[2] = m_hNozzleFree;
		strMsg = _T("焊接状态");
		break;
	default:
		return nResult;
	}
	ErrorMsg.Format(_T("%c工位等待%s空闲"), m_szWorkerName[nHandleWp], strMsg);
	AddedProcessMsg(LOG_INFO, ErrorMsg);
	DWORD dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, nTime);
	switch (dEvent)
	{
	case WAIT_TIMEOUT:
		break;
	case WAIT_OBJECT_0://急停
	case WAIT_OBJECT_0 + 1://停止
	default://
		nResult = 2;
		break;
	case WAIT_OBJECT_0 + 2://
		m_nCurrentWP[nCmd] = nHandleWp;
		nResult = 1;
		if (nHandleWp < 2)
		{
			ErrorMsg.Format(_T("%s:%c"), strMsg, m_szWorkerName[nHandleWp]);
			AddedProcessMsg(LOG_INFO, ErrorMsg);
		}
		break;
	}
	return nResult;
}
int CMainApp::MhWaitForSafe(UINT nCmd, BYTE nWp)
{
	UINT nSuccess(0);
	UINT nIndex(0);
	UINT nResult(0);
	CString ErrMsg = _T("");
	CString strMsg = _T("");
	do
	{
		if (nCmd)
		{
			if (m_nCurrentWP[TAKE_NOZZLE] == nWp)
			{
				if (!IsZSafe(nWp, Z2_AXIS_NO))
				{
					if (m_nSemiRun[1 >> nWp] > START_CMD)
					{
						if (!ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
						{
							ErrMsg.Format(_T("%c工位焊接头移动至待机安全高度失败!"), m_szWorkerName[nWp]);
							break;
						}
					}
					else
					{
						if (!GoPosition((nWp << 8) | X2_MID_POS, TRUE))
						{
							ErrMsg.Format(_T("%c工位焊接头移动至中间待机安全位置失败!"), m_szWorkerName[nWp]);
							break;
						}
					}
				}
				m_nCurrentWP[TAKE_NOZZLE] = 0x03;
				SetEvent(m_hNozzleFree);
			}
			else if (m_nCurrentWP[TAKE_NOZZLE] == 0x03) {
				nResult = MhWaitFor(TAKE_NOZZLE, nWp, 50);
				if (!nResult)
				{
					if (m_nCurrentWP[TAKE_NOZZLE] == 0x03) {
						strMsg.Format(_T("%c工位查询焊接头控制权异常，是否强制释放其控制权？"), m_szWorkerName[nWp]);
						AddedProcessMsg(LOG_WARN, strMsg);
						CMyMessageBox dlg(strMsg, _T("重要提示"), MB_YESNO, 5);
						if (dlg.DoModal() == IDNO)
							break;
						SetEvent(m_hNozzleFree);
					}
				}
				else if (nResult == 2)
				{
					break;
				}
				continue;
			}
			else if (!IsZSafe(nWp, Z2_AXIS_NO))
			{
				if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 250))
					break;
				if (nIndex > 10)
				{
					ErrMsg.Format(_T("%c工位等待焊接头安全失败，超时......"), m_szWorkerName[nWp]);
					break;
				}
				else if (nIndex == 0)
				{
					strMsg.Format(_T("%c工位等待焊接头安全，请稍后......"), m_szWorkerName[nWp]);
					AddedProcessMsg(LOG_WARN, strMsg);
				}
				nIndex++;
				continue;
			}
		}
		else
		{
			if (m_nCurrentWP[TAKE_CAM] == nWp)
			{
				if (!IsZSafe(nWp, Z1_AXIS_NO))
				{
					if (m_nSemiRun[1 >> nWp] > START_CMD)
					{
						if (!ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
						{
							ErrMsg.Format(_T("%c工位相机移动至待机安全高度失败!"), m_szWorkerName[nWp]);
							break;
						}
					}
					else
					{
						if (!GoPosition((nWp << 8) | X1_MID_POS, TRUE))
						{
							ErrMsg.Format(_T("%c工位相机移动至中间待机安全位置失败!"), m_szWorkerName[nWp]);
							break;
						}
					}
				}
				m_nCurrentWP[TAKE_CAM] = 0x03;
				SetEvent(m_hCamFree);
			}
			else if (m_nCurrentWP[TAKE_CAM] == 0x03) {
				nResult = MhWaitFor(TAKE_CAM, nWp, 50);
				if (!nResult)
				{
					if (m_nCurrentWP[TAKE_CAM] == 0x03) {
						strMsg.Format(_T("%c工位查询相机控制权异常，是否强制释放其控制权？"), m_szWorkerName[nWp]);
						AddedProcessMsg(LOG_WARN, strMsg);
						CMyMessageBox dlg(strMsg, _T("重要提示"), MB_YESNO, 5);
						if (dlg.DoModal() == IDNO)
							break;
						SetEvent(m_hCamFree);
					}
				}
				else if (nResult == 2)
				{
					break;
				}
				continue;
			}
			else if (!IsZSafe(nWp, Z1_AXIS_NO))
			{
				if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 250))
					break;
				if (nIndex > 10)
				{
					ErrMsg.Format(_T("%c工位等待相机安全失败，超时......"), m_szWorkerName[nWp]);
					break;
				}
				else if (nIndex == 0)
				{
					strMsg.Format(_T("%c工位等待相机安全，请稍后......"), m_szWorkerName[nWp]);
					AddedProcessMsg(LOG_WARN, strMsg);
				}
				nIndex++;
				continue;
			}
		}

		nSuccess = 1;
	} while (!nSuccess);
	if (!ErrMsg.IsEmpty())
		AddedErrorMsg(ErrMsg);
	return nSuccess;
}

long CMainApp::Observe(short& sN2Value, BYTE nTag)
{
	if (!m_bDebugObs)
		return 0;
	MyLabel ml;
	FILETIME ft = { 0 };
	ULARGE_INTEGER    _tTime;
	GetSystemTimeAsFileTime(&ft);
	_tTime.u.HighPart = ft.dwHighDateTime;
	_tTime.u.LowPart = ft.dwLowDateTime;
	if (!sN2Value)
	{
		m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
		sN2Value *= 0.381476;
	}
	ml.x = (_tTime.QuadPart - m_StartTime.QuadPart) * 0.0001;
	ml.y = sN2Value;
	ml.nMark = nTag;
	m_DebugObsData.try_enqueue(ml);
	while (m_ObsData.size_approx() >= m_cParam.nTunRecord)
		m_ObsData.pop();
	m_ObsData.enqueue(ml);
	return ml.x;
}

void CMainApp::ResetProcess()
{
	m_CircleWatch[0].Reset(true);
	m_CircleWatch[1].Reset(true);
	m_nSemiRun[0] = START_CMD;
	m_nSemiRun[1] = START_CMD;
	for (auto& c : m_VisionData)
	{
		c.second.nVisionStatus = 0;
		c.second.nExtStatus = 0;
		c.second.VisionData.angle = 0;
		c.second.VisionData.dOffset.x = 0;
		c.second.VisionData.dOffset.y = 0;
	}
	for (auto& c : m_VisionData2)
	{
		c.second.nVisionStatus = 0;
		c.second.nExtStatus = 0;
		c.second.VisionData.angle = 0;
		c.second.VisionData.dOffset.x = 0;
		c.second.VisionData.dOffset.y = 0;
	}
}

void CMainApp::ResetSts()
{
	m_GgMotion.ResetAxisErr();
	m_GgMotion.SetAxSvOn(TRUE, 0, m_cParam.nDrvDelayTime);
	InitEvent();
	Sleep(50);
	m_bForceStop = FALSE;
	SetBallAlarm(FALSE);
	SetStop(FALSE);
	m_GgMotion.SetOutput(m_cParam.Ou_LaserReset + 1, TRUE, 10, MC_GPO);//
	if (m_bManualCtrl && !(m_nCurrentRunMode & AUTORUN)) {
		CMainFrame* pFrame = (CMainFrame*)(theApp.m_pMainWnd);
		pFrame->UpdateHeadDlg(2, 0);
		m_bManualCtrl = 0;
	}
	m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, 0);
	m_bLoose[0] = 0;
	m_bLoose[1] = 0;
}

BOOL CMainApp::IsZSafe(BYTE nWp, BYTE nAxZ)
{
	if (0x01 & ~m_nIsHomeEnd)
		return FALSE;
	BYTE nIndex = (nAxZ == Z2_AXIS_NO) ? 1 : 0;
	BYTE nAxX = nIndex ? X2_AXIS_NO : X1_AXIS_NO;
	if ((m_cParam.m_PrjCfg.Pos_Data.dZPosition[nIndex] - m_GgMotion.m_dAxisCurPos[nAxZ]) > -0.01)
		return TRUE;
	switch (nWp)
	{
	case 0:
		if (m_cParam.nAxDirType)
		{
			if (m_GgMotion.m_dAxisCurPos[nAxX] > (m_cParam.m_PrjCfg.dMidX[nIndex] - 0.01))
				return TRUE;
		}
		else
		{
			if (m_GgMotion.m_dAxisCurPos[nAxX] < (m_cParam.m_PrjCfg.dMidX[nIndex] + 0.01))
				return TRUE;
		}
		break;
	case 1:
		if (m_cParam.nAxDirType)
		{
			if (m_GgMotion.m_dAxisCurPos[nAxX] > (m_cParam.m_PrjCfg.dMidX[nIndex] + 0.01))
				return FALSE;
		}
		else
		{
			if (m_GgMotion.m_dAxisCurPos[nAxX] < (m_cParam.m_PrjCfg.dMidX[nIndex] - 0.01))
				return FALSE;
		}
		break;
	default:
		return FALSE;
		break;
	}
	return nWp;
}

BOOL CMainApp::IsZAllSafe()
{
	if (m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] - m_cParam.m_PrjCfg.Pos_Data.dZPosition[0] > 0.01)
		return FALSE;
	if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] - m_cParam.m_PrjCfg.Pos_Data.dZPosition[1] > 0.01)
		return FALSE;
	return TRUE;
}

BOOL CMainApp::IsYLoadPos(BYTE nWp/*=0*/)
{
	if ((m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO + nWp] - m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][1]) > 0)
		return FALSE;

	/*if ((m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO + nWp]  - m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][1]) > 50.0)
		return FALSE;*/
	return TRUE;
}

BOOL CMainApp::IsCamSafe()
{
	if (abs(m_cParam.m_BaseCfg.dNozzleCheck[0] - m_GgMotion.m_dAxisCurPos[X2_AXIS_NO]) < 20.0)
		return FALSE;
	return TRUE;
}

void CMainApp::ShowMessage(CString str, BOOL bAutoClose, UINT nTime)
{
	theApp.AddedProcessMsg(LOG_WARN, str);
}

BOOL CMainApp::SnapImage()
{
	BOOL bSuccess(FALSE);
	AddedProcessMsg(LOG_INFO, _T("触发抓图"));
	Sleep(50);
	ClearOverlayInfo(m_nCurrentCameraID);
	if (bSuccess)
	{
	}
	else
		AddedProcessMsg(LOG_WARN, _T("抓图失败"));


	return bSuccess;
}

void CMainApp::ReflashDisplay(BYTE nWnd)
{
	//		::PostMessage(((CMainFrame*)m_pMainWnd)->m_pMidView->GetSafeHwnd(), WM_USER_SHOWIMAGE, m_nCurrentCameraID, 0);
}

void CMainApp::OnUpdateSts(BYTE nWp, UINT nNum, BYTE nSts)
{
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	if (nNum)
	{
		auto& t = m_cParam.vTaskPoint[nWp].vTaskList;
		UINT n = nNum - 1;
		if (n < t.size())
		{
			if (t.at(n).nRunSts > 0)
				t.at(n).nRunSts = nSts;
		}
		else
			return;
	}
	else
	{
		for (auto& t : m_cParam.vTaskPoint[nWp].vTaskList)
		{
			if (t.nRunSts > 1)
				t.nRunSts = 1;
		}
	}
	pFrame->OnUpdateMainDlgSts(nWp, nNum);
}

BOOL CMainApp::VisionDataParse(USHORT nIndex, CString szData)
{
	USHORT nWp = 0;
	CString str;
	CString substr;
	CString resToken;
	int iStart(0);
	VisionDataMap* pMapVD;
	if (!nIndex)
		return FALSE;
	if (nIndex & 0x8000)
	{
		pMapVD = &m_VisionData2;
		nIndex &= 0x7fff;
		nWp = 1;
	}
	else
		pMapVD = &m_VisionData;
	VisionDataMap& MapVD = *pMapVD;

	if (AfxExtractSubString(str, szData, 1, ':') && (!str.IsEmpty()))//':'
	{
		resToken = str.Tokenize(_T(","), iStart);
		while (!resToken.IsEmpty())
		{
			if (AfxExtractSubString(substr, resToken, 0, '=') && (!substr.IsEmpty()))//'='
			{
				CString strValue;
				if (AfxExtractSubString(strValue, resToken, 1, '=') && (!strValue.IsEmpty()))
				{
					if (substr == _T("sts"))
						MapVD[nIndex].nVisionStatus = STR_INT(strValue);
					else if (substr == _T("Dx"))
						MapVD[nIndex].VisionData.dOffset.x = STR_DOUBLE(strValue) - MapVD[nIndex].VisionData.origin.x;
					else if (substr == _T("Dy"))
						MapVD[nIndex].VisionData.dOffset.y = STR_DOUBLE(strValue) - MapVD[nIndex].VisionData.origin.y;
					else if (substr == _T("Dr"))
						MapVD[nIndex].VisionData.angle = STR_DOUBLE(strValue) - MapVD[nIndex].angle;
					else if (substr == _T("Kq"))
						MapVD[nIndex].nExtStatus = STR_INT(strValue);
					else if (substr == _T("kq"))
						MapVD[nIndex].nExtStatus = STR_INT(strValue);
				}
			}
			resToken = str.Tokenize(_T(","), iStart);
		}
	}

	if(MapVD[nIndex].nVisionStatus == VISION_POS_OK && ((m_cParam.dVisionOffsetX !=0 && fabs(MapVD[nIndex].VisionData.dOffset.x) >= fabs(m_cParam.dVisionOffsetX)) || (m_cParam.dVisionOffsetY !=0 && fabs(MapVD[nIndex].VisionData.dOffset.y) >= fabs(m_cParam.dVisionOffsetY)) || (m_cParam.dVisionAngle !=0 && fabs(MapVD[nIndex].VisionData.angle) >= fabs(m_cParam.dVisionAngle))))
	{
		CString strMsg;
		strMsg.Format(_T("识别偏移超阀值,%c工位组号:%d 偏移x:%.3f 偏移y:%.3f 偏移r:%.3f"), m_szWorkerName[nWp],nIndex, MapVD[nIndex].VisionData.dOffset.x, MapVD[nIndex].VisionData.dOffset.y, MapVD[nIndex].VisionData.angle);
		AddedProcessMsg(LOG_WARN, strMsg);
	}
	return iStart;
}

void CMainApp::VisionBaseDataChange(VisionDataMap& MapVD, USHORT nIndex)
{
	SHORT nFlag(1);

	VisionDataMap::iterator itlow, itup;
	vector<UINT>        vtarget;
	vector<UINT>::iterator it;
	vector<VisionDataMap::iterator>        vleft;
	vtarget.reserve(MapVD.size());
	vleft.reserve(MapVD.size());
	vtarget.push_back(nIndex);
	itup = MapVD.end();
	itlow = MapVD.begin();
	for (; itlow != itup; itlow++)
	{
		if (itlow->first == nIndex)
			continue;
		if (itlow->second.nIndex)
		{
			it = find(vtarget.begin(), vtarget.end(), itlow->second.nIndex);
			if (it != vtarget.end())
			{
				itlow->second.angle = MapVD[nIndex].angle;
				itlow->second.VisionData.origin = MapVD[nIndex].VisionData.origin;
				vtarget.push_back(itlow->first);

			}
			else
				vleft.push_back(itlow);
		}
	}
	for (USHORT n = 1; nFlag && (n < vtarget.size());)
	{
		nFlag = vtarget.size() - n;
		for (auto& i : vleft)
		{
			if (i == itup)
				continue;
			it = find(vtarget.begin() + n, vtarget.end(), i->second.nIndex);
			if (it != vtarget.end())
			{
				i->second.angle = MapVD[nIndex].angle;
				i->second.VisionData.origin = MapVD[nIndex].VisionData.origin;
				vtarget.push_back(i->first);
				i = itup;
			}
		}
		n += nFlag;
	}
}

BOOL CMainApp::OpenFileDlg(BOOL bOpen /*= TRUE*/, BYTE bType /*= 0*/)
{
	BOOL bSuccess(FALSE);
	CString Tip;
	CString FileName;
	CString PathName;
	CString Filetype;
	if (bType)
		Filetype = _T("(CAD File)*.DXF|*.dxf||");
	else
		Filetype = _T("(Image File)*.PNG,JPEG,TIFF,BMP|*.png;*.jpg;*.jpeg;*.tif;*.bmp||");
	CFileDialog dlg(bOpen, _T("*.*"), NULL, NULL, Filetype);
	dlg.m_ofn.lpstrInitialDir = m_cParam.m_szCurrentFolder;
	if (IDOK == dlg.DoModal())
	{
		FileName = dlg.GetFileName();
		Filetype = dlg.GetFileExt();
		PathName = dlg.GetPathName();
		if (bType)
		{
		}
		else
		{
			if (bOpen) {
				Tip = _T("即将读取新图像文件\n确认吗？\n");
				if (IDYES == AfxMessageBox(Tip, MB_YESNO))
				{
					if (m_nCurrentCameraID == 0xff)
						m_nCurrentCameraID = 0;
				}
			}
			else {
			}
		}
	}
	return bSuccess;
}

void CMainApp::ResetVisionSts()
{
	ClearOverlayInfo(m_nCurrentCameraID);
}

void CMainApp::CallCostTime(USHORT nCallID, BYTE bEnd)
{
	static CStopWatch		Watch;
	CString str_msg;
	double dCost = Watch.GetTimeSpan();
	if (bEnd)
	{
		str_msg.Format(_T("步骤%d耗时：%.1f毫秒"), nCallID, dCost * 0.001);
		AddedProcessMsg(LOG_DEBUG, str_msg);
	}
}

BOOL CMainApp::GoPosition(UINT nPos, BOOL bWait /*= TRUE*/)
{
	if (0x01 & ~m_nIsHomeEnd)
		return FALSE;
	UINT nWp = nPos >> 8;
	UINT nCmd = nPos & 0xff;
	if (nWp >> 1)
		return FALSE;
	BOOL bSuccess(FALSE);
	BYTE nAx_Y = 0;
	double* pdPos(NULL);

	std::vector<TrackPoint> list_pt;
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	nAx_Y = 1 + (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);

	switch (nCmd)
	{
	case LOAD_POS:
		pdPos = &m_cParam.m_PrjCfg.dYPosition[nWp];
		Sleep(20);
		bSuccess = m_GgMotion.AxMovePtp(nAx_Y, m_cParam.SingleAx_VEL[1], m_cParam.SingleAx_ACC[1], pdPos[0]);
		if (1 != bSuccess)
		{
			bSuccess = 0;
			AddedProcessMsg(LOG_WARN, _T("Y轴启动失败") + m_GgMotion.m_sErrorMsg);
			break;
		}
		if (bWait)
		{
			if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Y - 1] - pdPos[0]) < m_cParam.fTolerance)
				return TRUE;
			int nloop = 0;
		DELAY_CHECK:
			::WaitForSingleObject(m_hCloseRun, 100);
			if (m_GgMotion.CheckMotionDone(nAx_Y, 20000, m_cParam.fPosError))
			{
				if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Y - 1] - pdPos[0]) > m_cParam.fTolerance)
				{
					if (nloop++ < 5) goto DELAY_CHECK;
					AddedProcessMsg(LOG_WARN, _T("Y轴上料位到位偏差过大"));
				}
				else
					return TRUE;
			}
			AddedProcessMsg(LOG_WARN, _T("到位超时"));
			m_GgMotion.AxStop(nAx_Y);
			bSuccess = FALSE;
		}

		break;
	case NOZZLE_CLEAN_POS:
		if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y - 1];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
		else
		{
			tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
		}
		tempPoint.EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
		tempPoint.EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_cParam.m_BaseCfg.dNozzleClean[nWp][2];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_NOZZLE, 3, X2_AXIS_NO, nAx_Y - 1, Z2_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_NOZZLE, list_pt, TRUE, bWait);
		break;
	case POLISH_POS:
		if (m_GgMotion.m_dAxisCurPos[(Z2_AXIS_NO)] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y - 1];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
		else
		{
			tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[(Z2_AXIS_NO)];
		}
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][0];
		tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][2];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_NOZZLE, 3, (X2_AXIS_NO), nAx_Y - 1, (Z2_AXIS_NO));
		bSuccess = AddedPointMove(TAKE_NOZZLE, list_pt, TRUE, bWait ? 30000 : 0);
		break;
	case NOZZLE_CHECK_POS:
		if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[TAKE_NOZZLE])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[TAKE_NOZZLE];
			list_pt.push_back(tempPoint);
		}
		else
		{
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
		}
		tempPoint.EndPoint[0] = m_cParam.m_BaseCfg.dNozzleCheck[0];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[1] = m_cParam.m_BaseCfg.dNozzleCheck[2];
		list_pt.push_back(tempPoint);
		if (!m_GgMotion.RuninConfig(TAKE_NOZZLE, 2, X2_AXIS_NO, Z2_AXIS_NO))
		{
			AddedErrorMsg(m_GgMotion.m_sErrorMsg);
			return bSuccess;
		}
		bSuccess = AddedPointMove(TAKE_NOZZLE, list_pt, TRUE, bWait);
		break;
	case TRY_LASER_POS:
		if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y - 1];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
		else
			tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][0];
		tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][2];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_NOZZLE, 3, X2_AXIS_NO, nAx_Y - 1, Z2_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_NOZZLE, list_pt, TRUE, bWait);
		break;
	case TRY_CHECK_POS:
		if (m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[0])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y - 1];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[0];
			list_pt.push_back(tempPoint);
		}
		else
			tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][0];
		tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][2];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_CAM, 3, X1_AXIS_NO, nAx_Y - 1, Z1_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_CAM, list_pt, TRUE, bWait);
		break;
	case SCAN_POS:
		if (m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[0])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y - 1];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[0];
			list_pt.push_back(tempPoint);
		}
		else
			tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][0];
		tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][2];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_CAM, 3, X1_AXIS_NO, nAx_Y - 1, Z1_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_CAM, list_pt, TRUE, bWait);
		break;
	case X1_MID_POS:
		if (m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[0])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[0];
			list_pt.push_back(tempPoint);
		}
		else
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.dMidX[0];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_CAM, 2, X1_AXIS_NO, Z1_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_CAM, list_pt, TRUE, bWait);
		break;
	case X2_MID_POS:
		if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			tempPoint.EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
		else
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
		tempPoint.EndPoint[0] = m_cParam.m_PrjCfg.dMidX[1];
		list_pt.push_back(tempPoint);
		m_GgMotion.RuninConfig(TAKE_NOZZLE, 2, X2_AXIS_NO, Z2_AXIS_NO);
		bSuccess = AddedPointMove(TAKE_NOZZLE, list_pt, TRUE, bWait);
		break;
	default:
		return FALSE;
	}
	return bSuccess;
}

BOOL CMainApp::ZGoPosition(UINT nPos, BOOL bCheck, BOOL bWait /*= TRUE*/)
{
	if (0x01 & ~theApp.m_nIsHomeEnd)
		return FALSE;
	BOOL	bSuccess(FALSE);
	BYTE nAx_Z;
	// 	UINT nWp = nPos >> 8;
	UINT nCmd = nPos & 0xff;
	double dCampare;
	double tempPoint;
	UINT nOverTime(30000);
	CString str;
	switch (nCmd)
	{
	case Z1STANDBY_POS://待机高度
		nAx_Z = Z1_AXIS_NO;
		tempPoint = m_cParam.m_PrjCfg.Pos_Data.dZPosition[0];
		str = _T("(Z1)轴");
		break;
	case Z2STANDBY_POS://待机高度
		nAx_Z = Z2_AXIS_NO;
		tempPoint = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		str = _T("(Z2)轴");
		break;
	default:
		return FALSE;
	}
	nAx_Z++;
	switch (bCheck)
	{
	case FALSE:
		if (ZGoPosition(nPos, TRUE))
			return TRUE;
		if (!m_GgMotion.CheckMotionDone(nAx_Z, 2000, m_cParam.fPosError))
		{
			AddedProcessMsg(LOG_WARN, str + _T("前置动作到位超时"));
			return FALSE;
		}
		bSuccess = m_GgMotion.AxMovePtp(nAx_Z, m_cParam.SingleAx_VEL[2], m_cParam.SingleAx_ACC[2] > 1500 ? 1500 : m_cParam.SingleAx_ACC[2], tempPoint);
		if (bWait)
		{
			if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Z - 1] - tempPoint) < m_cParam.dTolerance_zUp)
				return TRUE;
			if (bSuccess)
			{
				int nloop = 0;
				CString str2;
			DELAY_CHECK:
				::WaitForSingleObject(m_hCloseRun, 100);
				if (!m_GgMotion.CheckMotionDone(nAx_Z, nOverTime, m_cParam.fPosError))
				{
					bSuccess = FALSE;
					str2.Format(_T(":%.3f/%.3f"), m_GgMotion.m_dAxisCurPos[nAx_Z - 1], tempPoint);
					AddedProcessMsg(LOG_WARN, str + _T("到位超时") + str2);
				}
				else
				{
					if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Z - 1] - tempPoint) > m_cParam.dTolerance_zUp)
					{
						if (nloop++ < 5) goto DELAY_CHECK;
						bSuccess = FALSE;
						str2.Format(_T(":%.3f/%.3f"), m_GgMotion.m_dAxisCurPos[nAx_Z - 1], tempPoint);
						AddedProcessMsg(LOG_WARN, str + _T("到位偏差过大") + str2);
					}
				}

			}
			else
				AddedProcessMsg(LOG_WARN, str + _T("启动失败"));
		}
		break;
	case TRUE:
		if (!m_GgMotion.CheckMotionDone(nAx_Z, 0, m_cParam.fPosError))
			return FALSE;
		dCampare = tempPoint - m_GgMotion.m_dAxisCurPos[nAx_Z - 1];
		if (abs(dCampare) > m_cParam.dTolerance_zUp)
			return FALSE;
		return TRUE;
		break;
	}
	return bSuccess;
}

BOOL CMainApp::ZGoPositionAbs(BYTE nAx_Z, double dPos, BOOL bCheck, BOOL bWait /*= TRUE*/)
{
	if (0x01 & ~theApp.m_nIsHomeEnd)
		return FALSE;
	BOOL	bSuccess(FALSE);
	double dCampare;
	UINT nOverTime(30000);
	//CString str = nAx_Z == Z2_AXIS_NO ? _T("Z2轴") : _T("Z1轴");
	CString str;
	double	dTolerance(0.1);
	if (nAx_Z == Z2_AXIS_NO) {
		str = _T("Z2轴");
		dTolerance = m_cParam.fTolerance;
	}
	else {
		str = _T("Z1轴");
		dTolerance = m_cParam.dTolerance_zAbs;
	}

	switch (bCheck)
	{
	case FALSE:
		if (ZGoPositionAbs(nAx_Z, dPos, TRUE))
			return TRUE;
		if (!m_GgMotion.CheckMotionDone(nAx_Z + 1, 2000, m_cParam.fPosError))
		{
			AddedProcessMsg(LOG_WARN, str + _T("前置动作到位超时"));
			return FALSE;
		}
		bSuccess = m_GgMotion.AxMovePtp(nAx_Z + 1, m_cParam.SingleAx_VEL[2], m_cParam.SingleAx_ACC[2] > 1500 ? 1500 : m_cParam.SingleAx_ACC[2], dPos);
		if (bWait)
		{
			if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Z] - dPos) < dTolerance)
				return TRUE;
			if (bSuccess)
			{
				int nloop = 0;
			DELAY_CHECK:
				::WaitForSingleObject(m_hCloseRun, 100);
				if (!m_GgMotion.CheckMotionDone(nAx_Z + 1, nOverTime, m_cParam.fPosError))
				{
					bSuccess = FALSE;
					str.Format(_T("%s:%.3f/%.3f"), nAx_Z == Z2_AXIS_NO ? _T("Z2轴") : _T("Z1轴"), m_GgMotion.m_dAxisCurPos[nAx_Z], dPos);
					AddedProcessMsg(LOG_WARN, str + _T("到位超时"));
				}
				else
				{
					if (fabs(m_GgMotion.m_dAxisCurPos[nAx_Z] - dPos) > dTolerance)
					{
						if (nloop++ < 5) goto DELAY_CHECK;
						bSuccess = FALSE;
						str.Format(_T("%s:%.3f/%.3f"), nAx_Z == Z2_AXIS_NO ? _T("Z2轴") : _T("Z1轴"), m_GgMotion.m_dAxisCurPos[nAx_Z], dPos);
						AddedProcessMsg(LOG_WARN, str + _T("到位偏差过大"));
					}
				}

			}
			else
				AddedProcessMsg(LOG_ERROR, str + _T("启动失败"));
		}
		break;
	case TRUE:
		if (!m_GgMotion.CheckMotionDone(nAx_Z + 1, 0, m_cParam.fPosError))
			return FALSE;
		dCampare = dPos - m_GgMotion.m_dAxisCurPos[nAx_Z];
		if (abs(dCampare) > dTolerance)
			return FALSE;
		return TRUE;
		break;
	}
	return bSuccess;
}

BOOL CMainApp::AddedPointMove(BYTE nCrd, std::vector<TrackPoint>& tPoints, BOOL bStart /*= FALSE*/, BOOL bWaitDone /*= FALSE*/, BOOL bForce /*= FALSE*/)
{
	CString ErrMsg;
	BOOL bSuccess(FALSE);
	ErrMsg = _T("出现异常！");
	BYTE nCount = tPoints.size();
	if (nCount == 0)
		return bSuccess;
	for (BYTE i = 0; i < nCount; i++)
	{
		if (tPoints[i].uType >> 1 && !bForce)
		{
			bSuccess = m_GgMotion.AddArcInpTo(nCrd, tPoints[i]);
			if (!bSuccess)
			{
				ErrMsg.Format(_T("错误：%s(%d/%d)"), m_GgMotion.m_sErrorMsg, i + 1, nCount);
				AddedErrorMsg(ErrMsg);
				break;
			}
		}
		else {
			bSuccess = m_GgMotion.AddInpTo(nCrd, tPoints.at(i), i ^ (nCount - 1));
			if (!bSuccess)
			{
				ErrMsg.Format(_T("错误：%s(%d/%d)"), m_GgMotion.m_sErrorMsg, i + 1, nCount);
				AddedErrorMsg(ErrMsg);
				break;
			}
		}
	}
	if (bStart && bSuccess)
	{
		bSuccess = m_GgMotion.RuninMove(nCrd, !bWaitDone);
		if (bSuccess)
		{
			if (!bWaitDone)
				return TRUE;
			double wTime = 30000;
			TrackPoint tempPoint;
			ZeroMemory(&tempPoint, sizeof(tempPoint));
			m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
			m_GgMotion.RuninMove(nCrd);
			bSuccess = FALSE;
			Sleep(50);
			m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
			switch (WaitMotionDone(nCrd, wTime + 1000))
			{
			case 0://到位
			{
				long lSegment(0);
				long lSegment2(0);
				short sRun(1);
				for (int i = 0; i < m_cParam.nCrdWaitDone; i++/*BYTE i : {0, 1, 2, 3, 4}*/)
				{
					if ((!GT_CrdStatus(0, nCrd + 1, &sRun, &lSegment)) && sRun == 0)// 查询坐标系1的FIFO的插补运动状态
					{
						if (GT_GetRemainderSegNum(0, nCrd + 1, &lSegment2, 0) == 0 && lSegment2 == 0)
						{
							bSuccess = TRUE;
							break;
						}
					}
					if (i == (m_cParam.nCrdWaitDone-1)/*4*/)
					{
						ErrMsg.Format(_T("S(%.3f,%.3f,%.3f)T(%.3f,%.3f,%.3f)%d-%d-%d/%d"), tempPoint.EndPoint[0], tempPoint.EndPoint[1], tempPoint.EndPoint[2], tPoints.back().EndPoint[0], tPoints.back().EndPoint[1], tPoints.back().EndPoint[2], sRun, lSegment, lSegment2, nCount);
						AddedProcessMsg(LOG_DEBUG, ErrMsg);
						ZeroMemory(&tempPoint, sizeof(tempPoint));
						m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
						ErrMsg.Format(_T("出现运动到位错误！C(%.3f,%.3f,%.3f)"), tempPoint.EndPoint[0], tempPoint.EndPoint[1], tempPoint.EndPoint[2]);
						AddedErrorMsg(ErrMsg);
					}
					Sleep(50);
				}
				if (!bSuccess)
				{
					ErrMsg = _T("启动指令发出，运动未得到响应！");
					AddedErrorMsg(ErrMsg);
				}
				m_GgMotion.AxCrdStop(nCrd + 1);
				return bSuccess;
			}
			break;
			case 1://停止
			case 2://
				break;
			case 3://
				ErrMsg = _T("运动到位超时！\n");
			default://
				AddedErrorMsg(ErrMsg);
				break;
			}
			m_GgMotion.AxCrdStop(nCrd + 1);

		}
		else {
			ErrMsg = _T("运动启动失败！\n");
			AddedErrorMsg(ErrMsg + m_GgMotion.m_sErrorMsg);
		}

	}
	return bSuccess;
}

BOOL CMainApp::AddedTrackMove(BYTE nCrd, CTrackLine tTracks)
{
	return 0;
}

int CMainApp::WaitMotionDone(BYTE nCrd, DWORD dwMilliseconds /*= 150000*/, BYTE bIgnorNormalStop)
{
	int nMotionDone(3);
	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun, m_GgMotion.m_hCrdMotionDone[nCrd] };
	if (bIgnorNormalStop)
		hEvent[1] = hEvent[0];
	DWORD dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, dwMilliseconds);
	switch (dEvent)
	{
	case WAIT_OBJECT_0://急停
		nMotionDone--;
	case WAIT_OBJECT_0 + 1://停止
		nMotionDone--;
		m_GgMotion.AxCrdStop(nCrd + 1, 0x01 >> (dEvent - WAIT_OBJECT_0));
		AddedProcessMsg(LOG_DEBUG, _T("因停止事件退出等待运动完成"));
		break;
	case WAIT_OBJECT_0 + 2://到位
		nMotionDone = 0;
		break;
	case WAIT_TIMEOUT:
	default://
		break;
	}
	return nMotionDone;
}

void CMainApp::SetStop(BOOL bState, BOOL bNeedReset /*= 0*/)
{
	if (bState)
	{
		if (!bNeedReset)
		{
			m_bIsNormalStop = TRUE;
			SetEvent(m_hStopRun);
		}
		if (bNeedReset && !m_bIsEmergencyStop)
		{
			m_nIsHomeEnd = 0;
			m_bIsNormalStop = FALSE;
			SetEvent(m_hStopRun);
			m_bIsEmergencyStop = TRUE;
			m_GgMotion.SetEStop();
			m_GgMotion.SetAxSvOn(FALSE);
			m_GgMotion.SetOutput(m_cParam.Ou_ZBreaker[0] + 1, FALSE);
			m_GgMotion.SetOutput(m_cParam.Ou_ZBreaker[1] + 1, FALSE);
			AddedErrorMsg(_T("驱动器警报\n(报警解除后请复位，如无法清除报警，请断电重启设备及程序！)"));
			if (m_cParam.nBuzzerTime)
				m_GgMotion.SetOutput(m_cParam.Ou_TowerAlarm + 1, TRUE, m_cParam.nBuzzerTime, MC_GPO);//
			else
				m_GgMotion.SetOutput(m_cParam.Ou_TowerAlarm + 1, TRUE);//
			m_GgMotion.SetOutput(m_cParam.Ou_TowerRed + 1, TRUE);//
			m_GgMotion.SetOutput(m_cParam.Ou_TowerGreen + 1, FALSE);//
			m_GgMotion.SetOutput(m_cParam.Ou_TowerYellow + 1, FALSE);//
			if (0x0f == (m_GgMotion.m_nAlarm & 0x0f))
			{
				m_bNeedClose = 1;
				AddedErrorMsg(_T("请断电重启设备及程序！\n请断电重启设备及程序！\n)"));
			}
		}
	}
	else
	{
		thread x([&]() {
			m_GgMotion.ResetAxisErr();
			m_GgMotion.SetAxSvOn(TRUE, 0, m_cParam.nDrvDelayTime);
			m_GgMotion.SetOutput(m_cParam.Ou_ZBreaker[0] + 1, TRUE);
			m_GgMotion.SetOutput(m_cParam.Ou_ZBreaker[1] + 1, TRUE);
			});
		x.detach();
		m_bIsEmergencyStop = FALSE;
		if (!m_bAutoThreadAlive)
			ResetEvent(m_hStopRun);
		m_GgMotion.SetOutput(m_cParam.Ou_TowerAlarm + 1, FALSE);//
		m_GgMotion.SetOutput(m_cParam.Ou_TowerRed + 1, FALSE);//
		m_GgMotion.SetOutput(m_cParam.Ou_TowerGreen + 1, TRUE);//
		m_GgMotion.SetOutput(m_cParam.Ou_TowerYellow + 1, FALSE);//
	}
}

void CMainApp::SetBallAlarm(BOOL bEnable)
{
	if (m_nBallAlarm && bEnable)
	{
		CString strMsg = _T("");
		for (BYTE i = 0; i < 7; i++)
		{
			if ((m_nBallAlarm >> i) & 0x01)
			{
				switch (i)
				{
				case 0:
					strMsg += _T("无球；");
					break;
				case 1:
					strMsg += _T("碟片动作异常；");
					break;
				case 2:
					strMsg += _T("堵球；");
					break;
				case 3:
					strMsg += _T("氮气异常；");
					break;
				case 4:
					strMsg += _T("激光异常；");
					break;
				case 5:
					strMsg += _T("指令运行异常；");
					break;
				case 6:
					strMsg += _T("喷嘴内壁不洁净；");
					break;
				default:
					strMsg += _T("未知异常；");
					break;
				}
			}
		}
		if (!strMsg.IsEmpty())
		{
			strMsg = _T("状态异常：") + strMsg;
			AddedErrorMsg(strMsg);
		}
	}
	else
	{
		m_nBallAlarm = 0;
	}
}

void CMainApp::OnViewLaserParamDlg()
{
	// 	if (m_pLaserSettingDlg == NULL)
	// 	{
	// 		m_pLaserSettingDlg = new CTCParamSettingView;
	// 	}
	// 	if (m_pLaserSettingDlg->GetSafeHwnd() == NULL)
	// 	{
	// 		m_pLaserSettingDlg->Create(CTCParamSettingView::IDD, m_pMainWnd);
	// 	}
	// 	m_pLaserSettingDlg->ShowWindow(SW_SHOW);
}

void CMainApp::OnViewIODlg()
{
	if (m_pIODlg == NULL)
	{
		m_pIODlg = new CIOStatusDlg;
	}
	if (m_pIODlg->GetSafeHwnd() == NULL)
	{
		m_pIODlg->Create(CIOStatusDlg::IDD, m_pMainWnd);
	}
	m_pIODlg->ShowWindow(SW_SHOW);
	m_pIODlg->PostMessage(WM_USER_UPDATEUI, 0);
	m_pIODlg->PostMessage(WM_USER_UPDATEUI, 1);
}

void CMainApp::OnViewHomeDlg()
{
	// 	if (m_pHomeDlg == NULL)
	// 	{
	// 		m_pHomeDlg = new CHomeSettingDlg;
	// 	}
	// 	if (m_pHomeDlg->GetSafeHwnd() == NULL)
	// 	{
	// 		m_pHomeDlg->Create(CHomeSettingDlg::IDD, m_pMainWnd);
	// 	}
	// 	m_pHomeDlg->ShowWindow(SW_SHOW);
}

//
/*VD-x:sts=xx,dx=xx,dy=xx,dr=xx,bx=xx,by=xx,br=xx*/
/*POS*/
UINT CMainApp::VisionResultProcess()
{
	CString strMsg;
	BOOL bSuccess(0);
	if (!m_mapNetServer[0])
		goto End;
	if (m_mapNetServer[0]->m_NetCmd[0].nId == -1)
		goto End;
	if (WAIT_OBJECT_0 == WaitForSingleObject(m_mapNetServer[0]->m_NetCmd[0].evt, 0))
	{
		CString str;
		UINT nIndex(0);
		for (; m_mapNetServer[0]->m_NetCmd[0].buffer.size_approx();)
		{
			if (!m_mapNetServer[0]->m_NetCmd[0].buffer.try_dequeue(strMsg))
				continue;
			if (strMsg.Left(3).CompareNoCase(_T("VD_")))
			{
				if (strMsg == _T("LoadDone"))
				{
					Sleep(500);
					//for (BYTE i = 0; i < m_cParam.vLightValue.size();i++) {
					//	SetHikLight(i, m_cParam.vLightValue[i]);
					//}
					m_bIsHikLoading = FALSE;
					m_mapNetServer[0]->SendDevMsg(0, _T("ContinueRun"));
					continue;
				}
				else if (strMsg.Find(_T("Busy")) != -1)
				{
					continue;
				}
				else if (strMsg.Find(_T("Idle")) != -1)
				{
					continue;

				}
				else if (strMsg.Find(_T("EC")) != -1)
				{
					m_nIsCaliReady = STR_INT(strMsg.Mid(3, 1));
					if (m_nIsCaliReady)
					{
						Sleep(500);
						float cx(640), cy(512);
						if (AfxExtractSubString(str, strMsg, 2, ',') && (!str.IsEmpty()))//','
						{
							cx = STR_DOUBLE(str);
							if (AfxExtractSubString(str, strMsg, 3, ',') && (!str.IsEmpty()))//','
								cy = STR_DOUBLE(str);
						}
						ModiyCalibFileProcess(cx, cy);
						m_mapNetServer[0]->SendDevMsg(0, _T("SetGlobalValue:标定完成=1"), CP_UTF8);
					}
					else
						AddedProcessMsg(LOG_ERROR, _T("标定失败"));
					m_mapNetServer[0]->SendDevMsg(0, _T("ContinueRun"));
					continue;
				}
			}
			else
			{
				if (AfxExtractSubString(str, strMsg, 0, ':') && (!str.IsEmpty()))//':'
				{
					str.Delete(0, 3);
					nIndex = STR_INT(str);
					bSuccess = VisionDataParse(nIndex, strMsg);
				}
			}
		}

		if (bSuccess)
			SetEvent(m_hVisonEvent[1]);
	}

End:
	return bSuccess;
}

int CMainApp::MasterEndWaitFor(DWORD nTime)
{
	UINT nResult(1);
	DWORD dEvent(0);
	CString strMsg;
	TRACE(" Wait Two slaveEvent ");
	dEvent = ::WaitForMultipleObjects(2, m_hSubEvent, TRUE, nTime);
	switch (dEvent)
	{
	case WAIT_OBJECT_0:
		break;
	default:
	case WAIT_TIMEOUT:
		AddedProcessMsg(LOG_WARN, _T("等待两工位停止超时!"));
		nResult = 0;
		break;
	}
	if (nResult && !IsZAllSafe())
	{
		if (!ZGoPosition(Z1STANDBY_POS, FALSE))
			AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
		if (!ZGoPosition(Z2STANDBY_POS, FALSE))
			AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
	}
	m_bDebugObs = FALSE;
	return nResult;
}

UINT CMainApp::DispatchProcess(BYTE nWp, UINT nStep)
{
	UINT nSuccess(0);
	UINT nIndex(0);
	CString ErrorMsg = _T("");
	CString strMsg = _T("");
	UINT nTotal = m_cParam.vTaskPoint[nWp].vTaskList.size();
	UINT nCurl = m_nCurTaskObj[nWp];
	UINT nTotalPin = 0;
	if (!m_bAutoThreadAlive)
		ResetEvent(m_hStopRun);
	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun,0 };
	DWORD dEvent(0);
	dEvent = ::WaitForMultipleObjects(2, hEvent, FALSE, 0);
	if (dEvent < 2)
		return nSuccess;
	switch (nStep)
	{
	case START_CMD:
		m_nCurTaskObj[nWp] = 0;
		m_nCurProcessObj[nWp] = 0;
		m_nCurProcAction[nWp] = 0;
		m_bRowClimb[nWp] = FALSE;
		m_bVisionFailed[nWp] = FALSE;
		nSuccess = WorkProcess(nWp, nStep);
		if (1 == nSuccess)
		{
			if (nWp)
			{
				for (auto& c : m_VisionData2)
				{
					c.second.nVisionStatus = 0;
					c.second.nExtStatus = 0;
					c.second.VisionData.angle = 0;
					c.second.VisionData.dOffset.x = 0;
					c.second.VisionData.dOffset.y = 0;
				}
			}
			else
			{
				for (auto& c : m_VisionData)
				{
					c.second.nVisionStatus = 0;
					c.second.nExtStatus = 0;
					c.second.VisionData.angle = 0;
					c.second.VisionData.dOffset.x = 0;
					c.second.VisionData.dOffset.y = 0;
				}
			}
			m_nSemiRun[nWp] = PROCESSING_READY;
		}
		else
		{
			if (nSuccess == 0)
				ErrorMsg.Format(_T("%c工位：开始任务失败"), m_szWorkerName[nWp]);
			else
				AddedProcessMsg(LOG_INFO, _T("触发停止"));
			m_CircleWatch[nWp].Stop(TRUE);
			nSuccess = 0;
		}
		ResetEvent(m_hOneCycleStart[nWp]);
		break;
	case PROCESSING_READY:
		if (!m_bAutoThreadAlive)
		{
			if (!IsZAllSafe())
			{
				if (!theApp.ZGoPosition(Z1STANDBY_POS, FALSE))
				{
					theApp.AddedErrorMsg(_T("相机头移动至待机安全高度位置失败!"));
					break;
				}
				if (!theApp.ZGoPosition(Z2STANDBY_POS, FALSE))
				{
					theApp.AddedErrorMsg(_T("加工头移动至待机安全高度位置失败!"));
					break;
				}
			}
		}
		if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
		{
			strMsg.Format(_T("%c工位治具感应丢料!"), m_szWorkerName[nWp]);
			m_nSemiRun[nWp] = START_CMD;
			m_bLoose[nWp] = 1;
			nSuccess = 2;
			break;
		}

		nSuccess = WorkProcess(nWp, nStep);
		if (nSuccess)
		{
			if (nSuccess != 1)
			{
				if (m_bLoose[nWp]) {
					nSuccess = 2;
					m_nSemiRun[nWp] = START_CMD;
					break;
				}
				if ((m_nCurTaskObj[nWp] + 1) < nTotal)
				{
					if ((m_mapProceRowNum[nWp][m_nCurTaskObj[nWp]]) ^ (m_mapProceRowNum[nWp][m_nCurTaskObj[nWp] + 1]))
						m_bRowClimb[nWp] = TRUE;
					m_nCurTaskObj[nWp]++;
					break;
				}
				else
					m_nSemiRun[nWp] = START_CMD;
			}
			else
				m_nSemiRun[nWp] = PROCESSING_START;
		}
		else if (m_bVisionFailed[nWp]) {
			if (!m_cParam.nVisionFailedDropOutMode) {
				nSuccess = DropOut(nWp);
			}
			else {
				nSuccess = 2;
				m_nSemiRun[nWp] = START_CMD;
				ErrorMsg.Format(_T("%c工位：视觉识别失败退料，重新开启任务!"), m_szWorkerName[nWp]);
			}			
		}
		else
			ErrorMsg.Format(_T("%c工位：任务点准备执行失败"), m_szWorkerName[nWp]);
		break;
	case PROCESSING_START:
		if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
		{
			strMsg.Format(_T("%c工位治具感应丢料!"), m_szWorkerName[nWp]);
			m_nSemiRun[nWp] = START_CMD;
			m_bLoose[nWp] = 1;
			nSuccess = 2;
			break;
		}
		nSuccess = WorkProcess(nWp, nStep);
		if (!nSuccess)
		{
			ErrorMsg.Format(_T("%c工位：任务点加工失败"), m_szWorkerName[nWp]);
			if (m_cParam.nStopMode == 0)
				break;
		}
		if (m_bLoose[nWp]) {
			m_nSemiRun[nWp] = START_CMD;
			nSuccess = 2;
			break;
		}
		if ((m_nCurTaskObj[nWp] + 1) < nTotal)
		{
			m_nSemiRun[nWp] = PROCESSING_READY;
			if ((m_mapProceRowNum[nWp][m_nCurTaskObj[nWp]]) ^ (m_mapProceRowNum[nWp][m_nCurTaskObj[nWp] + 1]))
				m_bRowClimb[nWp] = TRUE;
			m_nCurTaskObj[nWp]++;
		}
		else
			m_nSemiRun[nWp] = START_CMD;
		break;
	default:
		nSuccess = WorkProcess(nWp, WAIT_BTN_START);
		if (0 == nSuccess)
			ErrorMsg.Format(_T("%c工位：进入等待开始按钮失败"), m_szWorkerName[nWp]);
		else if (2 == nSuccess)
			AddedProcessMsg(LOG_INFO, _T("触发停止"));
		break;
	}
	if (!ErrorMsg.IsEmpty())
	{
		AddedErrorMsg(ErrorMsg);
	}
	return nSuccess;
}

UINT CMainApp::AutoBallProcess()
{
	UINT nSuccess(0);
	UINT i(0);
	BYTE nChn(0), nWp(0);
	CString strMsg = _T("");
	HANDLE hEvent[2] = { m_hCloseRun,m_hBallProcStartEvent };
	DWORD dEvent(0);
	//加载默认初始通道
	SetChnReady(0x01);
	while (1)
	{
		BYTE nResumeMax(5);
		dEvent = ::WaitForMultipleObjects(2, hEvent, FALSE, INFINITE);
		if (dEvent == (WAIT_OBJECT_0 + 1))
		{
			nSuccess = 0;
			GetN2PressHs(2);
			switch (m_nSemiBallRun)
			{
			case DISC_HOME:

				m_nSemiBallRun = STANDBY;
				break;
			case BALL_PROCESSING_START:
				nWp = m_nCurrentWP[TAKE_NOZZLE];
			LAB_RESUME:
				nSuccess = OneCycleProcess(m_nCurBallChn);
				if (!nSuccess)
				{
					if (m_cParam.m_PrjCfg.bAutoClean && (m_nBallAlarm & 0x44))
					{
						nSuccess = AutoCleanProcess(nWp);
						if (nSuccess && m_bLoose[nWp])
						{
							m_nSemiBallRun = BALL_READY;
							SetEvent(m_hBallProcDoneEvent[BALL_PROCESSING_DONE]);
							break;
						}
					}
					else if (m_nBallAlarm & 0x13)
					{
						AutoReballProcess(nWp);
					}
					if (nSuccess)
					{
						if (nResumeMax--)
							goto LAB_RESUME;
						AddedErrorMsg(_T("连续异常过多，请人工处理"));
						nSuccess = 0;
					}
				}
				if (nSuccess)
				{
					if (m_cParam.nDisksolderMode)
					{
						m_nSemiBallRun = BALL_READY;
						SetEvent(m_hBallProcStartEvent);
						ResetEvent(m_hBallProcDoneEvent[BALL_READY_DONE]);
						if (!m_bManualCtrl)
							SetEvent(m_hBallProcDoneEvent[BALL_PROCESSING_DONE]);
						continue;
					}
					else
					{
						if (!m_bManualCtrl)
							SetEvent(m_hBallProcDoneEvent[BALL_PROCESSING_DONE]);
					}
				}
				else if ((m_nBallAlarm && !(m_nBallAlarm & 0x20)) && (m_nCurrentRunMode & AUTORUN))
				{
					if (!m_bManualCtrl)
					{
						m_nLastBallChn = m_nCurBallChn;
						CMyMessageBox dlg(_T("人工处理结束后，请点击主界面顶部闪动的<处理完成>按钮"), _T("重要提示"), MB_OK, 15);
						m_bManualCtrl = 1;
						::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x10, 0);
						dlg.DoModal();
					}
				}
				else
				{
					SetEvent(m_hStopRun);

				}
				m_nSemiBallRun = STANDBY;
				break;
			case BALL_READY:
				for (USHORT i = 0; (i < m_cParam.nEmptyBall) && !nSuccess; i++)
				{
					nSuccess = BallGetReady(2);
					if ((m_nBallAlarm & 0x42) || 0 == ::WaitForSingleObject(m_hStopRun, 0))
						break;
				}
				m_nSemiBallRun = STANDBY;
				if (nSuccess)
				{
					m_nBallAlarm &= 0xFB;
				}
				else if (!m_nBallAlarm)
					m_nBallAlarm |= 0x01;
				SetEvent(m_hBallProcDoneEvent[BALL_READY_DONE]);
				break;
			case LASER_PROCESSING_START:
				nSuccess = SetChnReady(0x20);
				m_nSemiBallRun = STANDBY;
				if (nSuccess)
				{
					SetEvent(m_hBallProcDoneEvent[LASER_PROCESSING_DONE]);
				}
				break;
			case LASER_CLEAN:
				nSuccess = SetChnReady(0x32);
				m_nSemiBallRun = STANDBY;
				if (nSuccess)
				{
					SetEvent(m_hBallProcDoneEvent[LASER_CLEAN_DONE]);
					AddedProcessMsg(LOG_INFO, _T("清洗成功"));
				}
				else
					AddedProcessMsg(LOG_WARN, _T("清洗失败"));
				break;
			case BALL_TEST://
				nSuccess = SetChnReady(1, m_nCurBallChn);
				Sleep(200);//延时尽可能让界面先显示
				m_nTick = TAG_IDLE;
				{
					FILETIME ft = { 0 };
					GetSystemTimeAsFileTime(&ft);
					m_StartTime.u.HighPart = ft.dwHighDateTime;
					m_StartTime.u.LowPart = ft.dwLowDateTime;
				}
				m_bDebugObs = TRUE;
				for (i = 0; nSuccess && (i < m_cParam.nTestBall); i++)
				{
					nSuccess = OneCycleProcess(m_nCurBallChn);
					if (nSuccess && m_cParam.nDisksolderMode)
						nSuccess = BallGetReady(2);
					if (0 == ::WaitForSingleObject(m_hStopRun, m_cParam.nTestDelay))
						break;
				}
				m_bDebugObs = FALSE;

				WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), m_cParam.m_BaseCfg.nDurability); //写入
				WriteProfileInt(_T("settings"), _T("自擦拭"), m_nAutoCleanExTimes); //写
				m_nSemiBallRun = STANDBY;
				break;
			case DISC_ONEMOVE:
				nSuccess = BallGetReady(1);
				m_nSemiBallRun = STANDBY;
				break;

			default:
				m_nSemiBallRun = STANDBY;
				break;
			}
			SetBallAlarm();
			GetN2PressHs(FALSE);
		}
		else if (dEvent == (WAIT_OBJECT_0))
		{
			break;
		}
	}
	GetN2PressHs(FALSE);
	return nSuccess;
}

UINT CMainApp::AutoCleanProcess(BYTE nWp, BYTE bBack)
{
	BOOL bResult(FALSE);
	CString szMsg;
	BYTE nAx_X = X2_AXIS_NO;
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = Z2_AXIS_NO;
	BYTE nCrd = TAKE_NOZZLE;
	BYTE nCount(0);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	std::vector<TrackPoint> list_pt;
	if (nWp >> 1) {
		AddedErrorMsg(_T("未指定清洗工位"));
		goto Ending;
	}
	if (0 == ::WaitForSingleObject(m_hStopRun, 10))
	{
		AddedProcessMsg(LOG_INFO, _T("停止事件终止清洗位的移动"));
		goto Ending;
	}
	m_GgMotion.RuninConfig(nCrd, 3, nAx_X, nAx_Y, nAx_Z);
	m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
	list_pt.assign(3, tempPoint);
	if (tempPoint.EndPoint[2] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
	{
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		nCount++;
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
	}
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];

	nCount++;
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];
	list_pt.at(nCount).EndPoint[2] = m_cParam.m_BaseCfg.dNozzleClean[nWp][2];
	list_pt.resize(nCount + 1);
	bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);
	if (!bResult)
	{
		AddedErrorMsg(_T("清洗位移动失败"));
		m_nBallAlarm |= 0x20;
		goto Ending;
	}
	/*第一次清洗激光*/
	bResult = SetChnReady(0x12);
	if (!bResult)
		goto End;
	if (WAIT_TIMEOUT == WaitForSingleObject(m_hCloseRun, 500))
	{
		/*第二次清洗激光*/
		bResult = SetChnReady(0x32);
		if (!bResult)
			goto End;
		for (nCount = 0; nCount < 3; nCount++)
		{
			/*第N次测试打球*/
			bResult = 0;
			if (0 == ::WaitForSingleObject(m_hStopRun, 100))
				goto End;
			for (USHORT i = 0; (i < m_cParam.nEmptyBall) && !bResult; i++)
			{
				bResult = BallGetReady(2);
				if ((m_nBallAlarm & 0x42) || 0 == ::WaitForSingleObject(m_hStopRun, 0))
					break;
			}
			if (!bResult && !(m_nBallAlarm & 0x40))
			{
				if (!(m_nBallAlarm & 0x02))
					m_nBallAlarm |= 0x01;
				goto End;
			}
			else {
				if (0 == ::WaitForSingleObject(m_hStopRun, 100))
				{
					bResult = 0;
					goto End;
				}
				bResult = SetChnReady(0x22, m_nCurBallChn);
				if (!bResult)
					goto End;
			}
		}
	}
	if (bResult)
	{
		if (!m_nBallAlarm)
			CloseErrorMsgDlg();
		SetEvent(m_hBallProcDoneEvent[LASER_CLEAN_DONE]);
		AddedProcessMsg(LOG_INFO, _T("清洗执行成功"));
		if (m_cParam.nAutoCleanTimes)
			m_nAutoCleanTimes = m_cParam.nAutoCleanTimes;
		else
			m_nAutoCleanTimes = m_cParam.nMaxDurability;
		if (0 == bBack) goto Ending;
		if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
		{
			szMsg.Format(_T("%c工位治具感应丢料!"), m_szWorkerName[nWp]);
			AddedErrorMsg(szMsg);
			m_bLoose[nWp] = 1;
			goto Ending;
		}

		list_pt.pop_back();
		std::reverse(list_pt.begin(), list_pt.end());
		list_pt.push_back(tempPoint);
		bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);

		if (!bResult)
		{
			m_nBallAlarm |= 0x20;
			szMsg = _T("恢复中断位置失败");
			AddedErrorMsg(szMsg);
			goto Ending;
		}
	}
End:
	if ((1 != bResult))
	{
		AddedProcessMsg(LOG_WARN, _T("本次清洗执行失败"));
		if (!(m_nCurrentRunMode & AUTORUN)) {
		Ending:
			if (!IsZSafe(0x03, Z2_AXIS_NO))
			{
				if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
				{
					szMsg = _T("加工头移动至待机安全高度位置失败!");
					AddedErrorMsg(szMsg);
					bResult = 0;
				}
			}
		}
	}
	return bResult;
}

UINT CMainApp::AutoCleanExProcess(BYTE nWp)
{
	BOOL bResult(FALSE);
	CString szMsg;
	BYTE nAx_X = (X2_AXIS_NO);
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = (Z2_AXIS_NO);
	BYTE nCrd = TAKE_NOZZLE;
	BYTE nCount(0);
	float foffset[2] = { -0.001,0.001 };
	double dOld(0.0);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	std::vector<TrackPoint> list_pt;
	srand((unsigned)time(NULL));


	if (nWp >> 1) {
		AddedErrorMsg(_T("未指定擦拭工位"));
		goto End;
	}
	if (0 == ::WaitForSingleObject(m_hStopRun, 10))
	{
		AddedProcessMsg(LOG_INFO, _T("停止事件终止擦拭位的移动"));
		goto End;
	}
	m_GgMotion.RuninConfig(nCrd, 3, nAx_X, nAx_Y, nAx_Z);
	m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
	list_pt.assign(3, tempPoint);
	if (tempPoint.EndPoint[2] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
	{
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		nCount++;
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
	}
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][1];

	nCount++;
	for (BYTE i = 0; i < 2; i++)
	{
		foffset[i] = CCommon::randf(-m_cParam.fCleanRang[i], m_cParam.fCleanRang[i]);
		if (abs(foffset[i]) > m_cParam.fCleanRang[i])
		{
			foffset[i] = 0;
			AddedErrorMsg(_T("随机擦拭位超范围"));
		}
	}
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][0] + foffset[0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][1] + foffset[1];
	list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][2];
	list_pt.resize(nCount + 1);
	bResult = AddedPointMove(nCrd, list_pt, TRUE, 30000);
	if (!bResult)
	{
		AddedErrorMsg(_T("擦拭位移动失败"));
		m_nBallAlarm |= 0x20;
		goto End;
	}
	Sleep(50);

	if (bResult)
	{
		CProcessAction pa = m_cParam.UserCPP[0].cAction;
		bResult = ProcessAction(nWp, pa);
		if (bResult) {
			if (m_cParam.nAutoCleanExTimes)
				m_nAutoCleanExTimes = m_cParam.nAutoCleanExTimes;
			else
				m_nAutoCleanExTimes = m_cParam.nMaxDurability;
			WriteProfileInt(_T("settings"), _T("自擦拭"), m_nAutoCleanExTimes); //写入
		}
		if (bResult && (m_cParam.m_PrjCfg.bAutoCleanEx >> 1))
		{
			m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
			list_pt.assign(3, tempPoint);
			nCount = 0;
			if (tempPoint.EndPoint[2] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
			{
				list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
				nCount++;
				list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			}
			list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
			list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];

			nCount++;
			list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
			list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];
			list_pt.at(nCount).EndPoint[2] = m_cParam.m_BaseCfg.dNozzleClean[nWp][2];
			list_pt.resize(nCount + 1);
			bResult = AddedPointMove(nCrd, list_pt, TRUE, 30000);
			if (!bResult)
			{
				AddedErrorMsg(_T("擦拭后清洗位移动失败"));
				m_nBallAlarm |= 0x20;
				goto End;
			}
			bResult = SetChnReady(0x51, m_nCurBallChn);
			if (!bResult)
				goto End;
		}
	}
End:
	if ((1 != bResult))
	{
		AddedProcessMsg(LOG_WARN, _T("本次擦拭执行失败"));
	}
	if (!IsZSafe(0x03, (Z2_AXIS_NO)))
	{
		if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
		{
			szMsg = _T("加工头移动至待机安全高度位置失败!");
			AddedErrorMsg(szMsg);
			bResult = 0;
		}
	}
	return bResult;
}

UINT CMainApp::AutoReballProcess(BYTE nWp)
{
	BOOL bResult(FALSE);
	CString szMsg;
	BYTE nAx_X = X2_AXIS_NO;
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = Z2_AXIS_NO;
	BYTE nCrd = TAKE_NOZZLE;
	BYTE nCount(0);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	std::vector<TrackPoint> list_pt;
	if (nWp >> 1) {
		AddedErrorMsg(_T("未指定加球工位"));
		goto End;
	}
	szMsg.Format(_T("%c工位移动目标加球(清洁)位"), m_szWorkerName[nWp]);
	AddedProcessMsg(LOG_INFO, szMsg);
	if (0 == ::WaitForSingleObject(m_hStopRun, 10))
	{
		AddedProcessMsg(LOG_INFO, _T("停止事件终止加球位的移动"));
		goto End;
	}

	m_GgMotion.RuninConfig(nCrd, 3, nAx_X, nAx_Y, nAx_Z);
	m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
	list_pt.assign(3, tempPoint);
	if (tempPoint.EndPoint[2] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
	{
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		nCount++;
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
	}
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];
	nCount++;
	list_pt.at(nCount).EndPoint[0] = m_cParam.m_BaseCfg.dNozzleClean[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_cParam.m_BaseCfg.dNozzleClean[nWp][1];
	list_pt.at(nCount).EndPoint[2] = m_cParam.m_BaseCfg.dNozzleClean[nWp][2];
	list_pt.resize(nCount + 1);
	bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);
End:
	if ((1 != bResult))
	{
		m_nBallAlarm |= 0x20;
		AddedErrorMsg(_T("加球位移动失败"));
		if (!IsZSafe(0x03, Z2_AXIS_NO))
		{
			if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
			{
				szMsg = _T("加工头移动至待机安全高度位置失败!");
				AddedErrorMsg(szMsg);
			}
		}
	}
	return bResult;
}

UINT CMainApp::AutoTuningProcess(BYTE nChn)
{
	UINT nSuccess(0);
	UINT i(0);

	LONG keyTick(0);
	LONG lCostTime(0);
	short sN2Value(0);
	short sLaserTime(0);
	short sN2Org(0);
	short sN2Peak(0);
	CString strCmd = _T("出光");
	vector<short> vData1;
	vData1.assign(10, 0);
	m_mutex[1].lock();
	g_N2DataMap.clear();
	g_ttickMap.erase(strCmd);
	m_DisX.clear();
	m_DisY.clear();
	m_DisX.reserve(512);
	m_DisY.reserve(512);
	m_mutex[1].unlock();
	AddedProcessMsg(LOG_INFO, _T("调试动作开始"));

	for (auto& d : vData1)
	{
		::WaitForSingleObject(m_hCloseRun, 50);
		m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
#ifdef _DEBUG
		sN2Value = CCommon::randf(5000, 6214);
#endif
		d = sN2Value * 0.381476;
		//		d = GetN2PressHs();
	}
	sort(vData1.begin(), vData1.end());
	vData1.assign(vData1.begin() + 1, vData1.end() - 1);
	int sum = std::accumulate(vData1.begin(), vData1.end(), 0);
	sN2Org = sum / vData1.size();
	SetChnReady(1, nChn);
	sLaserTime = m_Curlaserdata.nTime[0] * 0.04;//时间换算
	nSuccess = BallGetReady(0);
	m_TunWatch.GetTimeSpan();
#ifdef _DEBUG
	if (1)
#else
	if (nSuccess)
#endif
	{
		for (; lCostTime < 1000; ::WaitForSingleObject(m_hCloseRun, 5))
		{
			m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);

#ifdef _DEBUG
			sN2Value = CCommon::randf(7000 + 50 * i, 7050 + 50 * i);
#endif
			sN2Value *= 0.381476;

			lCostTime += (m_TunWatch.GetTimeSpan() * 0.001);
			m_mutex[1].lock();
			g_N2DataMap[lCostTime] = sN2Value;
			m_DisX.push_back(lCostTime);
			m_DisY.push_back(sN2Value);
			m_mutex[1].unlock();
			i++;
		}
		//出激光
		nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sLaserTime, MC_GPO, TRUE);
		if (m_cParam.nMaxDurability && m_cParam.m_BaseCfg.nDurability)
			--m_cParam.m_BaseCfg.nDurability;
		lCostTime += (m_TunWatch.GetTimeSpan() * 0.001);
		keyTick = lCostTime;
		m_mutex[1].lock();
		g_N2DataMap[lCostTime] = sN2Value;
		g_ttickMap[strCmd].x = keyTick;
		g_ttickMap[strCmd].nMark = 2;
		g_ttickMap[strCmd].nOrder = i;
		m_mutex[1].unlock();
		for (LONG d = lCostTime + 1000; lCostTime < d; ::WaitForSingleObject(m_hCloseRun, 5))
		{
			m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
#ifdef _DEBUG
			sN2Value = CCommon::randf(8000 + 50 * i, 8050 + 50 * i);

#endif // _DEBUG
			lCostTime += (m_TunWatch.GetTimeSpan() * 0.001);
			sN2Value *= 0.381476;

			m_mutex[1].lock();
			g_N2DataMap[lCostTime] = sN2Value;
			m_DisX.push_back(lCostTime);
			m_DisY.push_back(sN2Value);
			m_mutex[1].unlock();
			if (i & 0x01)
				i--;
		}
	}
	AddedProcessMsg(LOG_INFO, _T("调试动作完成"));
#ifdef _DEBUG
	return 1;

#endif // _DEBUG

	return nSuccess;
}

UINT CMainApp::AutoTuningProcessEx(BYTE nChn)
{
	UINT nSuccess(0);
	UINT i(0);

	short sLaserTime(0);
	short sN2Org(0);
	short sN2Peak(0);
	vector<short> vData1;
	vData1.assign(10, 0);
	AddedProcessMsg(LOG_INFO, _T("调试动作开始"));
	while (m_ObsData.pop()) {};
	m_nTick = TAG_IDLE;
	FILETIME ft = { 0 };
	GetSystemTimeAsFileTime(&ft);
	m_StartTime.u.HighPart = ft.dwHighDateTime;
	m_StartTime.u.LowPart = ft.dwLowDateTime;
	m_bDebugObs = TRUE;
	GetN2PressHs(2);

	for (auto& d : vData1)
	{
		::WaitForSingleObject(m_hCloseRun, 50);
		d = GetN2PressHs();
	}
	sort(vData1.begin(), vData1.end());
	vData1.assign(vData1.begin() + 1, vData1.end() - 1);
	int sum = std::accumulate(vData1.begin(), vData1.end(), 0);
	sN2Org = sum / vData1.size();
	SetChnReady(1, nChn);
	sLaserTime = m_Curlaserdata.nTime[0] * 0.04;//时间换算
	nSuccess = BallGetReady(0);
	m_nTick = TAG_BALL_SUPPLY;
#ifdef _DEBUG
	if (1)
#else
	if (nSuccess)
#endif
	{
		::WaitForSingleObject(m_hCloseRun, 1000);

		//出激光
		nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sLaserTime, MC_GPO, TRUE);
		m_nTick = TAG_LASER_TRI;
		if (m_cParam.nMaxDurability && m_cParam.m_BaseCfg.nDurability)
			--m_cParam.m_BaseCfg.nDurability;
		::WaitForSingleObject(m_hCloseRun, 1000);
	}
	AddedProcessMsg(LOG_INFO, _T("调试动作完成"));
	m_bDebugObs = FALSE;
	Sleep(10);
	GetN2PressHs(FALSE);
#ifdef _DEBUG
	return TRUE;
#endif
	return nSuccess;
}

UINT CMainApp::AutoResumeProcess(BYTE nWp)
{
	BOOL bResult(FALSE);
	CString szMsg;
	BYTE nAx_X = X2_AXIS_NO;
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = Z2_AXIS_NO;
	BYTE nCrd = TAKE_NOZZLE;
	if (nWp >> 1)
	{
		AddedErrorMsg(_T("丢失焊接头所有权,恢复加工点移动失败"));
		SetEvent(m_hStopRun);
		return FALSE;
	}
	m_GgMotion.RuninConfig(nCrd, 3, nAx_X, nAx_Y, nAx_Z);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
	std::vector<TrackPoint> list_pt;
	list_pt.assign(3, tempPoint);
	BYTE nCount(0);
	if (tempPoint.EndPoint[2] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
	{
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		nCount++;
		list_pt.at(nCount).EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
	}
	list_pt.at(nCount).EndPoint[0] = m_dResumePos[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_dResumePos[nWp][1];
	nCount++;
	list_pt.at(nCount).EndPoint[0] = m_dResumePos[nWp][0];
	list_pt.at(nCount).EndPoint[1] = m_dResumePos[nWp][1];
	list_pt.at(nCount).EndPoint[2] = m_dResumePos[nWp][2];
	list_pt.resize(nCount + 1);
	bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);
	if ((1 != bResult))
	{
		AddedErrorMsg(_T("恢复加工点移动失败"));
		if (!IsZSafe(0x03, Z2_AXIS_NO))
		{
			if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
			{
				szMsg = _T("加工头移动至安全高度位置失败!");
				AddedErrorMsg(szMsg);
			}
		}
		SetEvent(m_hStopRun);
	}
	else if (m_nSemiBallRun == STANDBY)
	{
		m_nCurBallChn = m_nLastBallChn;
		m_nSemiBallRun = BALL_PROCESSING_START;
		SetEvent(m_hBallProcStartEvent);
	}
	return bResult;
}

UINT CMainApp::ModiyCalibFileProcess(float cx, float cy, CString strFileName)
{
	BOOL bResult(FALSE);
	BOOL bSuccess(FALSE);
	CString szMsg;
	bResult = m_cParam.LoadHikXml(strFileName);
	if (!bResult || m_cParam.m_CalibMatrix.size() < 6)
		return bResult;
	szMsg.Format(_T("当前-精度：%.4f,R=%.f,dx=%.4f,dy=%.4f"), m_cParam.fupxu, m_cParam.fAngle, m_cParam.m_CalibMatrix[2], m_cParam.m_CalibMatrix[5]);
	AddedProcessMsg(LOG_INFO, szMsg);

	stPointT<double> imgcenter = { cx,cy };
	stPointT<double> Worldcenter = { 0,0 };
	CCommon::TransformPaneEx<stPointT<double>>(Worldcenter, imgcenter, m_cParam.m_CalibMatrix);
	m_cParam.m_CalibMatrix[2] -= Worldcenter.x;
	m_cParam.m_CalibMatrix[5] -= Worldcenter.y;
	szMsg.Format(_T("修改后-R=%.f,dx=%.4f,dy=%.4f"), m_cParam.fAngle, m_cParam.m_CalibMatrix[2], m_cParam.m_CalibMatrix[5]);
	AddedProcessMsg(LOG_INFO, szMsg);
	bResult = m_cParam.LoadHikXml(strFileName, FALSE);
	for (auto& c : m_cParam.m_UseCamera)
	{
		if (c.second.nCameraID == 0x10)
		{
			c.second.CalibMatrix = m_cParam.m_CalibMatrix;
			bSuccess = TRUE;
			break;
		}
	}
	if (!bSuccess)
	{
		szMsg = _T("Remo_Cam");
		m_cParam.m_UseCamera[szMsg].nCameraID = 0x10;
		m_cParam.m_UseCamera[szMsg].CalibMatrix = m_cParam.m_CalibMatrix;
	}
	return bResult;
}

UINT CMainApp::ModiyCalibProcess(float cx, float cy, std::vector<double>& CalibMatrix)
{
	CString szMsg;
	if (CalibMatrix.size() < 6)
		return 0;

	stPointT<double> imgcenter = { cx,cy };
	stPointT<double> Worldcenter = { 0,0 };
	CCommon::TransformPaneEx<stPointT<double>>(Worldcenter, imgcenter, CalibMatrix);
	CalibMatrix[2] -= Worldcenter.x;
	CalibMatrix[5] -= Worldcenter.y;
	return 1;
}

UINT CMainApp::AutoCalibProcess(BYTE nWp)
{
	BOOL bResult(FALSE);
	CString szMsg;
	std::vector<TrackPoint> list_pt;
	szMsg = _T("视觉标定：开始准备");
	AddedProcessMsg(LOG_INFO, szMsg);
	m_nIsCaliReady = FALSE;
	if (m_mapNetServer[0])
	{
		//		m_mapNetServer[0]->SendDevMsg(0, _T("StopRun"));
		//		Sleep(250);
		m_mapNetServer[0]->SendDevMsg(0, _T("SC"));
	}
	Sleep(500);
	BYTE nCrd = TAKE_CAM;
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);

	m_GgMotion.RuninConfigRel(nCrd, 2, X1_AXIS_NO, nAx_Y);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	//	m_GgMotion.GetCurCrdPos(TAKE_NOZZLE, tempPoint.EndPoint);
	for (BYTE i = 0; i < m_cParam.vClibration.vActionPoint.size(); i++)
	{
		list_pt.clear();
		tempPoint.EndPoint[0] += m_cParam.vClibration.vActionPoint[i].EndPoint[0];
		tempPoint.EndPoint[1] += m_cParam.vClibration.vActionPoint[i].EndPoint[1];

		list_pt.push_back(tempPoint);
		bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);
		if (!bResult)
		{
			szMsg.Format(_T("视觉标定点%d：移动失败"), i + 1);
			AddedErrorMsg(szMsg);
			goto End;
		}
		Sleep(500);
		szMsg.Format(_T("C_%.3f_%.3f_0"), tempPoint.EndPoint[0], tempPoint.EndPoint[1]);
		if (m_mapNetServer[0])
			m_mapNetServer[0]->SendDevMsg(0, szMsg);
		Sleep(1000);
	}
End:
	if (m_mapNetServer[0])
	{
		m_mapNetServer[0]->SendDevMsg(0, _T("EC"));
	}
	szMsg = _T("视觉标定：执行结束");
	AddedProcessMsg(LOG_INFO, szMsg);
	return bResult;
}

BOOL CMainApp::MoveFromCCD(BYTE nCam, CPoint pt, BYTE nMode)
{
	UINT nSuccess(0);
	CString szMsg;
	stPointT<double> ptwd;
	TransformCoordinate tf = { 0 };
	if (m_nCurrentRunMode || m_bAutoThreadAlive)
		return nSuccess;
	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if ((c.second.nCameraID ^ nCam) == 0)
		{
			if (c.second.CalibMatrix.size() > 5)
			{
				ptwd.x = pt.x;
				ptwd.y = pt.y;
				nSuccess = CCommon::TransformPaneEx<stPointT<double>>(ptwd, ptwd, c.second.CalibMatrix);
			}
			break;
		}
	}
	if (!nSuccess)
	{
		if (m_cParam.m_CalibMatrix.size() > 5)
		{
			ptwd.x = pt.x;
			ptwd.y = pt.y;
			nSuccess = CCommon::TransformPaneEx<stPointT<double>>(ptwd, ptwd, m_cParam.m_CalibMatrix);
		}
	}
	if (!nSuccess)
	{
		szMsg = _T("无标定信息");
		AddedProcessMsg(LOG_INFO, szMsg);
		return nSuccess;
	}
	szMsg.Format(_T("目标:（%d,%d）像素,距离（%.3f,%.3f）mm"), pt.x, pt.y, ptwd.x, ptwd.y);
	AddedProcessMsg(LOG_INFO, szMsg);

	std::vector<TrackPoint> list_pt;
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(tempPoint));
	BYTE nWp(0);
	BYTE nCrd = TAKE_CAM;
	BYTE nAx_Y = Y1_AXIS_NO;
	if (m_cParam.nAxDirType ^ (m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] < m_cParam.m_PrjCfg.dMidX[0]))
	{
		nAx_Y = Y2_AXIS_NO;
		nWp = 1;
	}
	m_GgMotion.AxStop(ALL_AXES);

	if (nMode)
	{
		if (0 == (m_nIsHomeEnd & 0x01))
			return nSuccess;
		CMyMessageBox dlg(_T("确认移动焊接头至目标点？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDNO)
			return nSuccess;
		nCrd = TAKE_NOZZLE;
		m_GgMotion.RuninConfig(nCrd, 3, X2_AXIS_NO, nAx_Y, Z2_AXIS_NO);
		if (m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] > m_cParam.m_PrjCfg.Pos_Data.dZPosition[1])
		{
			tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y];
			tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
		tempPoint.EndPoint[0] = m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][0] + ptwd.x;
		tempPoint.EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][1] + ptwd.y;
		tempPoint.EndPoint[2] = m_cParam.m_PrjCfg.Pos_Data.dZPosition[1];
		list_pt.push_back(tempPoint);
		tempPoint.EndPoint[2] = m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[nWp][2];
		list_pt.push_back(tempPoint);
	}
	else
	{
		if ((abs(ptwd.x) < 0.001) && (abs(ptwd.y) < 0.001))
			return nSuccess;
		if (!IsZSafe(0x03, Z2_AXIS_NO))
		{
			if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
			{
				szMsg = _T("加工头移动至安全高度位置失败!");
				AddedErrorMsg(szMsg);
				return nSuccess;
			}
		}

		m_GgMotion.RuninConfigRel(nCrd, 2, X1_AXIS_NO, nAx_Y);
		tempPoint.EndPoint[0] = ptwd.x;
		tempPoint.EndPoint[1] = ptwd.y;
	}
	list_pt.push_back(tempPoint);
	nSuccess = AddedPointMove(nCrd, list_pt, TRUE);
	if (nSuccess)
		StartSlaveThread(SLAVE_IMG_MOVE, nCrd);
	return nSuccess;
}

BOOL CMainApp::DbClickFromCCD(BYTE nCam, CPoint pt)
{
	UINT nSuccess(0);
	CString szMsg;
	stPointT<double> ptwd;
	if (!(m_cParam.m_PrjCfg.nLocErrorMode == 1 && m_bManualDraw && nCam == 0x10))
		return nSuccess;
	BYTE nWp(0);
	BYTE nAx_Y = Y1_AXIS_NO;
	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if ((c.second.nCameraID ^ nCam) == 0)
		{
			if (c.second.CalibMatrix.size() > 5)
			{
				ptwd.x = pt.x;
				ptwd.y = pt.y;
				nSuccess = CCommon::TransformPaneEx<stPointT<double>>(ptwd, ptwd, c.second.CalibMatrix);
			}
			break;
		}
	}
	if (nSuccess)
	{
		if (m_cParam.nAxDirType ^ (m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] < m_cParam.m_PrjCfg.dMidX[0]))
		{
			nAx_Y = Y2_AXIS_NO;
			nWp = 1;
		}
		m_ImageDrawData.resize(1);
		m_ImageDrawData[0].imge_xy = pt;
		m_ImageDrawData[0].wd_xy.x = m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] + m_cParam.m_BaseCfg.dLCCDOffset[nWp][0] + ptwd.x;
		m_ImageDrawData[0].wd_xy.y = m_GgMotion.m_dAxisCurPos[nAx_Y] + m_cParam.m_BaseCfg.dLCCDOffset[nWp][1] + ptwd.y;
	}
	else
		AddedErrorMsg(_T("未读取到相机校正参数!"));

	m_bManualDraw = FALSE;
	SetEvent(m_hManualDrawDoneEvent);
	return nSuccess;
}

SHORT CMainApp::GetN2PressLoop(BYTE bStartFlag)
{
	static shared_ptr<std::mutex> _mutexFlag = make_shared<std::mutex>();
	static BYTE nFlag(1);
	static short sN2Value(0);
	const BYTE nInter(5);
	if (bStartFlag)
	{
		nFlag = bStartFlag;
		if (_mutexFlag->try_lock())
		{
			static atomic_int bAlive(1);
			if (bAlive.fetch_and(0))
			{
				thread x([&]() {
					std::unique_lock<std::mutex> _lock(*_mutexFlag, defer_lock);
					UINT ii = 0;
					short inValue(0);
					_lock.lock();
					while (nFlag && WAIT_TIMEOUT == ::WaitForSingleObject(m_hCloseRun, nInter))
					{
						if (nFlag == 2)
							continue;
#ifdef _DEBUG
						sN2Value = CCommon::randf(2500, 5214);
#else
						m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, inValue);
						sN2Value = inValue * 0.381476;
#endif
						Observe(sN2Value, m_nTick.fetch_and(0));
					}
					bAlive = 1;
					});
				x.detach();
			}
			_mutexFlag->unlock();
		}
	}
	else
	{
		nFlag = 0;
	}
	return sN2Value;
}

SHORT CMainApp::GetN2PressHs(BYTE bStartFlag)
{
	if (bStartFlag == 2)
	{
		SetEvent(m_hAggressiveEvent);
	}
	else if (bStartFlag == 0)
	{
		ResetEvent(m_hAggressiveEvent);
	}
	return m_sN2Value;
}

//0.3814755474174105
BOOL CMainApp::BallGetReady(BYTE nMode)
{
	UINT nSuccess(0);
	UINT i(0);
	UINT nTimeOut;
	short sN2Value(0);
	short nc(1);
	CString strMsg = _T("");
	if ((m_nIsHomeEnd & 0x02) || (nMode == 1))
	{
		m_GgMotion.EnableInputCounter(DISC_AXIS_NO, 1, MC_HOME);
		nSuccess = m_GgMotion.CheckMotionDone(DISC_AXIS_NO, 1000);
		if (nSuccess)
		{
			if (m_bFirstBall)
			{
				double dabs = ceil(m_GgMotion.m_dAxisCurPos[DISC_AXIS] + 0.002);
				strMsg.Format(_T("首次送球%.3f->%.3f"), m_GgMotion.m_dAxisCurPos[DISC_AXIS], dabs);
				AddedProcessMsg(LOG_INFO, strMsg);
				nSuccess = m_GgMotion.AxMoveEx(DISC_AXIS_NO, m_cParam.Run_VEL[2], m_cParam.Run_ACC[2], dabs);
			}
			else
			{
				if (m_cParam.nCheckSensor == 2)
				{
					nc = m_GgMotion.CheckInput(DISC_AXIS, MC_HOME);
					if (!nc)
					{
						strMsg.Format(_T("警告：对射传感器状态异常%d(%.3f)"), nc, m_GgMotion.m_dAxisCurPos[DISC_AXIS]);
						AddedProcessMsg(LOG_WARN, strMsg);
					}
				}
				LONG ndaru = m_cParam.nDoneDelay;
				ndaru -= (m_TunWatch.GetTimeSpan() * 0.001);
				if (ndaru > 0)
					::WaitForSingleObject(m_hStopRun, ndaru);

				if (!nc)
				{
					double dabs = ceil(m_GgMotion.m_dAxisCurPos[DISC_AXIS] + 0.002);
					nSuccess = m_GgMotion.AxMoveEx(DISC_AXIS_NO, m_cParam.Run_VEL[2], m_cParam.Run_ACC[2], dabs);
				}
				else
					nSuccess = m_GgMotion.AxMoveEx(DISC_AXIS_NO, m_cParam.Run_VEL[2], m_cParam.Run_ACC[2], 1, 0);
			}
		}
		else {
			strMsg.Format(_T("旋转电机未到位(%.3f)，前次动作未完成"), m_GgMotion.m_dAxisCurPos[DISC_AXIS]);
			AddedProcessMsg(LOG_WARN, strMsg);
		}
	}
	if (nSuccess)
	{
		m_nTick = TAG_BALL_SUPPLY;
		switch (nMode)
		{
		default:
		case 0:
			break;
		case 1://等电机到位
		case 2://等球到位
		case 3:
			::WaitForSingleObject(m_hCloseRun, 50);
			//			nSuccess = m_GgMotion.CheckInputCounter(m_cParam.nDiscAxis+1, 2, MC_ARRIVE, 1000);
			if (m_cParam.nCheckSensor == 1)
			{
				nSuccess = m_GgMotion.CheckInputCounter(DISC_AXIS_NO, 2, MC_HOME, 1000);
				if ((int)nSuccess < (2 >> m_bFirstBall))
				{
					nSuccess = 0;
					m_nBallAlarm |= 0x02;
					AddedProcessMsg(LOG_WARN, _T("对射传感器计数异常"));
					break;
				}
			}
			if (nMode & 0x01)
				break;

			nSuccess = 0;
			nTimeOut = m_cParam.nFallOverTime / 10;
			::WaitForSingleObject(m_hStopRun, m_cParam.nFallMinTime);
			m_nTick = TAG_BALL_INCHECK;

			while (WAIT_TIMEOUT == ::WaitForSingleObject(m_hStopRun, 10))
			{
				// 				m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
				// 				sN2Value *= 0.381476;//0.3814755474174105
				sN2Value = GetN2PressHs();
				if (sN2Value >= m_Curlaserdata.nPressure[1])
				{
					nSuccess = 1;
					// 					if (m_cParam.nCheckSensor==2)
					// 					{
					// 						nc= m_GgMotion.CheckInputCounter(DISC_AXIS_NO, 2, MC_HOME, 0);
					// 						if (nc ^ (2 >> m_bFirstBall))
					// 						{
					// 							strMsg.Format(_T("警告：对射传感器计数异常%d(%.3f)"),nc, m_GgMotion.m_dAxisCurPos[DISC_AXIS]);
					// 							AddedProcessMsg(strMsg);
					// 						}
					// 					}
					break;
				}
				i++;
				if (i >= nTimeOut)
				{
					break;
				}
			}
			m_nTick = TAG_BALL_INCHECK_DONE;

			if ((!nSuccess) && (sN2Value >= m_Curlaserdata.nPressureExt))
			{
				//		nSuccess = 1;
				m_nBallAlarm |= 0x40;
			}

			break;
		}
		m_bFirstBall = 0;
	}
	else
		m_nBallAlarm |= 0x02;
	return nSuccess;
}

BOOL CMainApp::BallCheckReady()
{
	UINT nSuccess(0);
	short sN2Value(0);
	m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
	sN2Value *= 0.381476;
	// 	sN2Value = GetN2PressHs();
	if (sN2Value >= m_Curlaserdata.nPressureExt)
		nSuccess = 2;
	if (sN2Value >= m_Curlaserdata.nPressure[1])
		nSuccess = 1;
	return nSuccess;
}

BOOL CMainApp::SetChnReady(BYTE nMode, BYTE nChn)
{
	short sN2Value(0);
	BOOL nSuccess(1);
	CString strMsg = _T("");
	switch (nMode & 0x0f)
	{
	case 1:
		if (nChn >= m_cParam.vSprayChanel.size())
		{
			m_nBallAlarm |= 0x20;
			return 0;
		}
		m_Curlaserdata = m_cParam.vSprayChanel.at(nChn);
		m_Curlaserdata.nPower[0] *=  m_cParam.fLaserMaxVolt * 0.1;
		m_Curlaserdata.nPower[1] *=  m_cParam.fLaserMaxVolt * 0.1;
		m_Curlaserdata.nPower[2] *=  m_cParam.fLaserMaxVolt * 0.1;
		m_Curlaserdata.nIndex = nChn;
		::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 9, nChn);
		strMsg.Format(_T("切换通道号：%d"), nChn + 1);
		AddedProcessMsg(LOG_INFO, strMsg);
		break;
	case 2:
		m_Curlaserdata.nPower[0] = m_cParam.nCleanPower* m_cParam.fLaserMaxVolt*0.1;
		m_Curlaserdata.nPower[1] = 0;
		m_Curlaserdata.nPower[2] = 0;
		m_Curlaserdata.nTime[0] = m_cParam.nCleanTime * 100;
		m_Curlaserdata.nTime[1] = 0;
		m_Curlaserdata.nTime[2] = 0;
		m_Curlaserdata.nIndex = 0xff;
		if (m_nCurBallChn == 0xff)
		{
			if (m_nTunBallChn ^ 0xff)
				nChn = m_nTunBallChn;
			m_Curlaserdata.nPressure[1] = m_cParam.vSprayChanel.at(nChn).nPressure[1];
			m_Curlaserdata.nPressure[0] = m_cParam.vSprayChanel.at(nChn).nPressure[0];
			m_nCurBallChn = nChn;
		}
		break;
	}
#ifdef USE_CAN
	for (BYTE i = 0; i < 3; i++)
	{
		nSuccess = !m_LaserCtrl.SetlaserPowerParam(i, m_Curlaserdata.nPower[i], CMyCan::WAIT_SEND);
		if (nSuccess)
			nSuccess = !m_LaserCtrl.SetlaserTimeParam(i, m_Curlaserdata.nTime[i], CMyCan::WAIT_SEND);
		if (!nSuccess)
		{
			strMsg.Format(_T("第%d段激光参数传送失败"), i + 1);
			AddedErrorMsg(strMsg);
			break;
		}
		else if (!m_cParam.nFollowLaser)
		{
			break;
		}
	}
#endif
	sN2Value = m_Curlaserdata.nTime[0] * 0.04;//时间换算
	if (nMode >> 4)
	{
		if (!(m_cParam.nFollowLaser & 0x01))
		{
			double dOld(0);
			m_GgMotion.SetOutput(m_cParam.Ou_LaserEnable + 1, 1);
			double dCur = m_Curlaserdata.nPower[0] * 0.00244;
			m_GgMotion.GetDA(m_cParam.Ou_DA_Laser, dOld);

			nSuccess = m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, dCur);
			if (nSuccess && (abs(dCur - dOld) > 0.5))
				::WaitForSingleObject(m_hStopRun, m_cParam.nLaserOnDelay2);
			::WaitForSingleObject(m_hStopRun, m_cParam.nLaserOnDelay);
			nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
			if (m_cParam.nFollowLaser == 2)
			{
				if (sN2Value && nSuccess)
					::WaitForSingleObject(m_hCloseRun, m_Curlaserdata.nTime[0] * 0.01);
				sN2Value = m_Curlaserdata.nTime[1] * 0.04;//时间换算
				if (sN2Value && nSuccess)
				{
					m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, m_Curlaserdata.nPower[1] * 0.00244);
					nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
					::WaitForSingleObject(m_hCloseRun, m_Curlaserdata.nTime[1] * 0.01);
				}
				sN2Value = m_Curlaserdata.nTime[2] * 0.04;//时间换算
				if (sN2Value && nSuccess)
				{
					m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, m_Curlaserdata.nPower[2] * 0.00244);
					nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
				}
			}
		}
		else if (m_cParam.nFollowLaser == 1) {
			nSuccess = LaserOnByFollow(nChn, TRUE);
		}
	}
	switch (nMode >> 4)
	{
	case 1:
		if (!nSuccess)
			m_nBallAlarm |= 0x20;
		if (m_cParam.nMaxDurability && m_cParam.m_BaseCfg.nDurability)
			--m_cParam.m_BaseCfg.nDurability;
		break;
	case 2://检测堵球
	case 3://检测内壁
		m_nTick = TAG_LASER_TRI;
		if (nSuccess)
			nSuccess = CheckBallBlocked((nMode >> 4) & 0x01);
		else
			m_nBallAlarm |= 0x20;
		if (m_cParam.nMaxDurability && m_cParam.m_BaseCfg.nDurability)
			--m_cParam.m_BaseCfg.nDurability;
		break;
	case 5://
		m_nTick = TAG_LASER_TRI;
		if (nSuccess)
			nSuccess = CheckBallBlocked((nMode >> 4) & 0x01);
		else
			m_nBallAlarm |= 0x20;
		break;
	default:
		break;
	}

	return nSuccess;
}

BOOL CMainApp::LaserOnByFollow(BYTE nChn, BOOL bForceCreatCord)
{
	BYTE nLimit(14);
	BYTE nLoop(0);
	BYTE nAx_X = X2_AXIS_NO;
	BYTE nAx_Z = (Z2_AXIS_NO);//(m_nCurrentWP[TAKE_NOZZLE]==1? Y2_AXIS_NO : Y1_AXIS_NO);
	USHORT bAccept = 0;
	USHORT nTimeOut = 100;
	BOOL bLastOn(0);
	BOOL bSuccess(1);
	float foffset[2] = { -0.001,0.001 };
	double dOld(0);
	TrackPoint pt;
	if (!bForceCreatCord)
		bForceCreatCord = !m_GgMotion.CheckRuninConfig(TAKE_NOZZLE);
	while (m_nForceLaserOff.load() && nTimeOut)
	{
		::WaitForSingleObject(m_hCloseRun, 1);
		nTimeOut--;
		if ((nTimeOut-- == 0) && m_nForceLaserOff.load())
		{
			AddedErrorMsg(_T("焊接动作间隔太快，请调整参数"));
			return 0;
		}
	}
	m_GgMotion.GetDA(m_cParam.Ou_DA_Laser, dOld);
	if (bForceCreatCord)
		bSuccess = m_GgMotion.RuninConfig(TAKE_NOZZLE, 2, nAx_X, nAx_Z);
	m_GgMotion.AxCrdStop(TAKE_NOZZLE + 1);
	pt.uType = 0;
	ZeroMemory(&pt, sizeof(pt));
	m_GgMotion.GetCurCrdPos(TAKE_NOZZLE, pt.EndPoint);
	pt.EndPoint[0] += foffset[0];
	bSuccess = m_GgMotion.AddInpTo2D(TAKE_NOZZLE, pt);
	if (m_cParam.nLaserOnDelay)
		m_GgMotion.Buf_SetDelay(TAKE_NOZZLE, m_cParam.nLaserOnDelay + 5, 0);
	nTimeOut = m_cParam.nLaserOnDelay;
	for (size_t i = 0; (i < 3) && bSuccess; i++)
	{
		USHORT nDelay = m_Curlaserdata.nTime[i] * 0.01;
		if (nDelay)
		{
			USHORT bOn;
			USHORT nDelay = m_Curlaserdata.nTime[i] * 0.01;
			double dCur = m_Curlaserdata.nPower[i] * 0.00244;
			bOn = (dCur < 0.05) ? 0 : 1;
			if (bOn)
			{
				bSuccess = m_GgMotion.Buf_SetDA(TAKE_NOZZLE, m_cParam.Ou_DA_Laser, dCur);
				if (!bSuccess) break;
				if (!bLastOn && (abs(dCur - dOld) > 0.1))
					m_GgMotion.Buf_SetDelay(TAKE_NOZZLE, m_cParam.nLaserOnDelay2, 0);
				bSuccess = m_GgMotion.Buf_SetOutput(TAKE_NOZZLE, m_cParam.Ou_LaserOn + 1, bOn);
				if (!bSuccess) break;
			}
			else
			{
				bSuccess = m_GgMotion.Buf_SetOutput(TAKE_NOZZLE, m_cParam.Ou_LaserOn + 1, 0);
				if (!bSuccess) break;
				if (i < 2)
					dCur = m_Curlaserdata.nPower[i + 1] * 0.00244;
				bSuccess = m_GgMotion.Buf_SetDA(TAKE_NOZZLE, m_cParam.Ou_DA_Laser, dCur);
				if (!bSuccess) break;

			}
			bLastOn = bOn;
			dOld = dCur;
			bSuccess = m_GgMotion.Buf_SetDelay(TAKE_NOZZLE, nDelay, 0/*, i == 2*/);
			nTimeOut += nDelay;
			if (!bSuccess) break;
			bAccept = 1;
		}
	}
	bSuccess &= bAccept;
	if (bSuccess)
		bSuccess = m_GgMotion.Buf_SetOutput(TAKE_NOZZLE, m_cParam.Ou_LaserOn + 1, 0);

	if (bSuccess)
	{
		AddedProcessMsg(LOG_DEBUG, _T("追光激光模式1开始！"));
		bSuccess = m_GgMotion.RuninMove(TAKE_NOZZLE);
		if (bSuccess)	ForceLaserOff(nTimeOut);
	}
	else
		AddedErrorMsg(_T("插入激光控制缓冲指令失败！"));
	return bSuccess;
}

void CMainApp::ForceLaserOff(USHORT utime)
{
	m_nForceLaserOff.store(1);
	thread x([&](USHORT n) {
		::WaitForSingleObject(m_hStopRun, n + 100);

		if (!m_GgMotion.CheckInput(m_cParam.Ou_LaserOn, MC_GPO))
		{
			m_GgMotion.AxCrdStop(TAKE_NOZZLE + 1);
			AddedProcessMsg(LOG_DEBUG, _T("追光激光模式1强制结束！"));
		}
		m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, 0);
		m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, 0);
		m_nForceLaserOff.store(0);
		}, utime);
	x.detach();
}

BOOL CMainApp::CheckBallBlocked(BYTE nMode)
{
	UINT nSuccess(0);
	UINT i(0);
	UINT nTimeOut;
	short sN2Value(0);
	nTimeOut = m_cParam.nFallOverTime / 10;
	::WaitForSingleObject(m_hCloseRun, 10);
	m_nTick = TAG_BALL_OUTCHECK;

	do
	{
		// 		m_GgMotion.GetAD(m_cParam.In_AD_N2Diff, sN2Value);
		// 		sN2Value *= 0.381476;
		sN2Value = GetN2PressHs();
		if (nMode)
		{
			if (sN2Value <= m_Curlaserdata.nPressureExt)
			{
				m_nBallAlarm &= 0xBB;
				nSuccess = 1;
				break;
			}
		}
		else
		{
			if (sN2Value <= m_Curlaserdata.nPressure[0])
			{
				m_nBallAlarm &= 0xFB;
				nSuccess = 1;
				break;
			}
		}
		i++;
		if (i >= nTimeOut)
		{
			break;
		}
	} while (WAIT_TIMEOUT == ::WaitForSingleObject(m_hStopRun, 10));
	m_nTick = TAG_BALL_OUTCHECK_DONE;
	if (!nSuccess)
		m_nBallAlarm |= (nMode ? 0x40 : 0x04);
	return nSuccess;
}

BOOL CMainApp::CheckNozzleInside()
{
	BOOL nSuccess = BallCheckReady();

	switch (nSuccess)
	{
	case 0:
		m_nBallAlarm &= 0xBF;
		break;
	case 1:
		break;
	case 2:
		m_nBallAlarm |= 0x40;
		break;
	}
	return 0 == nSuccess;
}

BOOL CMainApp::OneCycleProcess(BYTE nChn)
{
	short sN2Value(0);
	BOOL nSuccess(0);
	UINT nLaserTime(0);
	int nCostTime(0);
	int nlQ(0);
	double dOld(0);
	double dCur(0);
	CString strMsg = _T("");
	if (m_nBallAlarm || 0 == (m_nIsHomeEnd & 0x02))
	{
		return nSuccess;
	}
	GetExchangeData(m_ExchangeData[CURRENT_TRIGGER], nlQ);
	// 	if (m_GgMotion.CheckInput(m_cParam.In_LaserReady))
	// 	{
	// 		strMsg.Format(_T("第%d次触发加工前,激光状态未准备好"), ++nlQ);
	// 		AddedProcessMsg(strMsg);
	// 		goto End;
	// 	}
	strMsg.Format(_T("第%d次触发加工开始"), ++nlQ);
	AddedProcessMsg(LOG_DEBUG, strMsg);
	SetExchangeData(m_ExchangeData[CURRENT_TRIGGER], nlQ);

	//1-参数更新
	if (nChn ^ m_Curlaserdata.nIndex)
	{
		nSuccess = SetChnReady(1, nChn);
		if (!nSuccess)
			goto End;
		nSuccess = 0;
	}
	for (auto& t : m_Curlaserdata.nTime)
		nLaserTime += (t * 0.01);
	if (m_cParam.nDisksolderMode)
	{
		nSuccess = BallCheckReady();
		if (nSuccess == 2)
		{
			nSuccess = 0;
			m_nBallAlarm |= 0x40;
			goto End;
		}
		else if (nSuccess)
			goto BallReady;
	}
	//2-送球
	for (USHORT i = 0; (i < m_cParam.nEmptyBall) && !nSuccess; i++)
	{
		nSuccess = BallGetReady(2);
		if ((m_nBallAlarm & 0x42) || 0 == ::WaitForSingleObject(m_hStopRun, 0))
			break;
	}
	if (!nSuccess)
	{
		if (!m_nBallAlarm)
			m_nBallAlarm |= 0x01;
		goto End;
	}
BallReady:
	//3-出激光
	if (!(m_cParam.nFollowLaser & 0x01))
	{
		dCur = m_Curlaserdata.nPower[0] * 0.00244;
		m_GgMotion.GetDA(m_cParam.Ou_DA_Laser, dOld);

		nSuccess = m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, dCur);
		if (nSuccess && (abs(dCur - dOld) > 0.5))
			::WaitForSingleObject(m_hCloseRun, m_cParam.nLaserOnDelay2);
		if (0 == ::WaitForSingleObject(m_hStopRun, m_cParam.nLaserOnDelay))
		{
			nSuccess = 0;
			goto End;
		}
		sN2Value = m_Curlaserdata.nTime[0] * 0.04;//时间换算
		m_GgMotion.SetOutput(m_cParam.Ou_LaserEnable + 1, 1);
		nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
		if (m_cParam.nFollowLaser == 2)
		{
			if (sN2Value && nSuccess)
				::WaitForSingleObject(m_hCloseRun, m_Curlaserdata.nTime[0] * 0.01);
			sN2Value = m_Curlaserdata.nTime[1] * 0.04;//时间换算
			if (sN2Value && nSuccess)
			{
				m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, m_Curlaserdata.nPower[1] * 0.00244);
				nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
				::WaitForSingleObject(m_hCloseRun, m_Curlaserdata.nTime[1] * 0.01);
			}
			sN2Value = m_Curlaserdata.nTime[2] * 0.04;//时间换算
			if (sN2Value && nSuccess)
			{
				m_GgMotion.SetDA(m_cParam.Ou_DA_Laser, m_Curlaserdata.nPower[2] * 0.00244);
				nSuccess = m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, TRUE, sN2Value, MC_GPO, TRUE);
			}
		}
	}
	else if (m_cParam.nFollowLaser == 1) {
		nSuccess = LaserOnByFollow(nChn, TRUE);
		::WaitForSingleObject(m_hCloseRun, m_cParam.nLaserOnDelay2);
	}
	m_nTick = TAG_LASER_TRI;
	if (m_cParam.nMaxDurability && m_cParam.m_BaseCfg.nDurability)
		--m_cParam.m_BaseCfg.nDurability;
	if (m_cParam.nAutoCleanTimes && m_nAutoCleanTimes)
		m_nAutoCleanTimes--;
	if (m_cParam.nAutoCleanExTimes && m_nAutoCleanExTimes)
		m_nAutoCleanExTimes--;

	::WaitForSingleObject(m_hStopRun, nLaserTime + m_cParam.nOutMinTime);
	if (nSuccess)
	{
		nSuccess = CheckBallBlocked(0);
	}
	else
		m_nBallAlarm |= 0x20;
End:
	if (nSuccess)
	{
		strMsg.Format(_T("第%d次加工完成"), nlQ);
		GetExchangeData(m_ExchangeData[CURRENT_OKCOUNT], nlQ);
		SetExchangeData(m_ExchangeData[CURRENT_OKCOUNT], ++nlQ);
	}
	else
		strMsg.Format(_T("第%d次加工终止"), nlQ);
	m_nTick = TAG_ENDCHECK_DONE;
	AddedProcessMsg(LOG_DEBUG, strMsg);
	m_TunWatch.GetTimeSpan();
	return nSuccess;
}

UINT CMainApp::WorkProcess(USHORT nWp, UINT nStep)
{
	static int cleanCheck[2] = { 1,1 };
	UINT nSuccess(0);
	UINT nIndex(0);
	CString ErrMsg = _T("");
	CString strMsg = _T("");
	UINT nCurl = 0;
	// 	::PostMessage(pFrame->m_hWnd, WM_USER_SHOWSTATUS, MachineNo, 5);

	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun,m_hOneCycleStart[nWp] };
	DWORD dEvent(0);
	if (!m_bAutoThreadAlive)
		ResetEvent(m_hStopRun);
	if (nStep < WAIT_BTN_START)
		ResetEvent(m_hSubProcDoneEvent[nWp][nStep]);
	switch (nStep)
	{
	case WAIT_BTN_START:
		if (m_nSemiRun[nWp] == PROCESSING_START)
			m_nSemiRun[nWp] = PROCESSING_READY;
		m_bWaitforTrigger[nWp] |= 0x01;

	ReWAIT_BTN_START:
		ResetEvent(m_hOneCycleStart[nWp]);
		dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, INFINITE);
		switch (dEvent)
		{
		case WAIT_OBJECT_0://急停止
		case WAIT_OBJECT_0 + 1://停止
			nSuccess = 2;
			break;
		case WAIT_OBJECT_0 + 2://
			/*
						if ((m_bSaftyDevice & 0x01) && (m_cParam.In_SafetyAlarm < MAX_INPUT_PORT)) {
							if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
							{
								Sleep(100);//延时滤波
								if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
								{
									ErrMsg = _T("光幕区域异常!");
									SetEvent(m_hStopRun);
									break;
								}
							}
						}
						*/
			if (!CheckGateSts()) break;
			if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && (0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0])))
			{
				strMsg.Format(_T("%c工位无料!"), m_szWorkerName[nWp]);
				AddedErrorMsg(strMsg);
				m_bLoose[nWp] = TRUE;
				goto ReWAIT_BTN_START;
			}
			m_bLoose[nWp] = FALSE;
			cleanCheck[nWp] = 3;

			m_bWaitforTrigger[nWp] &= 0xFE;
			nSuccess = TRUE;
			break;
		default:
			break;
		}
		break;
	case START_CMD:
		/*
				if ((m_bSaftyDevice & 0x01) && (m_cParam.In_SafetyAlarm < MAX_INPUT_PORT)) {
			if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
			{
				Sleep(100);//延时滤波
				if (!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm))
				{
					ErrMsg = _T("光幕区域异常!");
					SetEvent(m_hStopRun);
					break;
				}
			}
		}
			*/

		nSuccess = MhWaitForSafe(TAKE_CAM, nWp);
		if (nSuccess)
			nSuccess = MhWaitForSafe(TAKE_NOZZLE, nWp);
		else
		{
			strMsg.Format(_T("%c工位回上料位前 解绑相机加工头失败!"), m_szWorkerName[nWp]);
			AddedProcessMsg(LOG_DEBUG, strMsg);
		}
		WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), m_cParam.m_BaseCfg.nDurability); //写入
		WriteProfileInt(_T("settings"), _T("总空缺数"), nlQuantity[0]); //写入
		WriteProfileInt(_T("settings"), _T("总空缺产品数"), nlQuantity[1]); //写入
		WriteProfileInt(_T("settings"), _T("总空缺NG数"), nlQuantity[2]); //写入

		if (!nSuccess)
		{
			ErrMsg.Format(_T("%c工位回上料位前 解绑加工头失败!"), m_szWorkerName[nWp]);
			break;
		}

		if (m_cParam.nPlatformAutoRzero > 0){
			if (m_nPlatformAutoRzero == m_cParam.nPlatformAutoRzero) {
				unsigned short nCurrentRunMode = m_nCurrentRunMode;
				theApp.AutoHomeProcess();
				m_nPlatformAutoRzero = 0;
				m_nCurrentRunMode = nCurrentRunMode;
			}
			else {
				m_nPlatformAutoRzero++;
			}
		}

		strMsg.Format(_T("%c工位回上料位"), m_szWorkerName[nWp]);
		AddedProcessMsg(LOG_DEBUG, strMsg);
		if (!CheckGateSts()) break;
		//翻回正面提前
		if (m_cParam.nEnableCylinder)
		{
			strMsg.Format(_T("%c工位治具归位"), m_szWorkerName[nWp]);
			AddedProcessMsg(LOG_DEBUG, strMsg);
			OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
			OperateCylinder(1, m_cParam.Ou_Cylinder[nWp][0]);
		}

		if (GoLoadPosition(nWp))
		{
			//翻回正面
			if (m_cParam.nEnableCylinder)
			{
				strMsg.Format(_T("%c工位治具归位检查"), m_szWorkerName[nWp]);
				AddedProcessMsg(LOG_DEBUG, strMsg);
				OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][0]);
				OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
				if (0 == OperateCylinder(1, m_cParam.Ou_Cylinder[nWp][0],
					m_cParam.In_Cylinder[nWp][0] + 1, m_cParam.In_Cylinder[nWp][1] + 1, 0x03, m_cParam.uCylinderTime, TRUE))
					AddedProcessMsg(LOG_WARN, _T("归位翻转超时..."));
			}
			strMsg.Format(_T("%c工位回上料位完成"), m_szWorkerName[nWp]);
			AddedProcessMsg(LOG_DEBUG, strMsg);

			if (m_CircleWatch[nWp].IsStart())
			{
				m_CircleWatch[nWp].Stop();
				m_dCostTime[nWp][0] = m_CircleWatch[nWp].GetTimeSpan() * 0.000001;
				m_dCostTime[nWp][1] = m_CircleWatch[nWp].GetAverageTime() * 0.000001;
				if (m_bOneCycle[nWp])
				{
					m_bOneCycle[nWp] = 0;
					m_cParam.nlQuantity[1]++;
					m_mutex[0].lock();
					theApp.WriteProfileInt(_T("settings"), _T("产量"), m_cParam.nlQuantity[1].load()); //写入
					m_mutex[0].unlock();
				}
				::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x06, nWp);
			}
			nSuccess = FALSE;
			m_bWaitforTrigger[nWp] |= 1;
		ReSTART_CMD:
			ResetEvent(m_hOneCycleStart[nWp]);
			dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, INFINITE);
			switch (dEvent)
			{
			case WAIT_OBJECT_0://急停止
			case WAIT_OBJECT_0 + 1://停止
				nSuccess = 2;
				break;
			case WAIT_OBJECT_0 + 2://触发
				OnUpdateSts(nWp);
				m_bOneCycle[nWp] = 0;
				if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
				{
					strMsg.Format(_T("%c工位无料!"), m_szWorkerName[nWp]);
					AddedErrorMsg(strMsg);
					m_bLoose[nWp] = 1;
					goto ReSTART_CMD;
				}
				m_bLoose[nWp] = 0;
				if (!CheckGateSts()) break;

				if (m_cParam.nEnableCylinder)
				{
					if (m_cParam.nAutoHome)
					{
						std::chrono::steady_clock::time_point t = m_tAutoHome[nWp] + std::chrono::minutes(m_cParam.nAutoHome);

						if ((std::chrono::steady_clock::now() > t) && (0 != FlipHomeProcess(1 << nWp)))
						{
							strMsg.Format(_T("%c工位翻转回零失败!请停机检查..."), m_szWorkerName[nWp]);
							AddedErrorMsg(strMsg);
							goto ReSTART_CMD;
						}
					}
				}
				cleanCheck[nWp] = 3;

				m_bWaitforTrigger[nWp] &= 0xFE;
				SetEvent(m_hSubProcDoneEvent[nWp][START_DONE]);
				m_CircleWatch[nWp].Start();
				m_CircleWatch[nWp].GetTimeSpan();
				m_dCostTime[nWp][0] = 0;

				::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x06, nWp);

				//安全检查
/*
				if (m_cParam.nEnableSafetyDev & 0x10)
				{
					if ((m_cParam.nEnableSafetyDev&0x01)&&!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm])
					{
						AddedProcessMsg(_T("安全门不可落下，请检查后重试！"));
						goto waitforgate;
					}
					theApp.OpenGate(2);
					for (int i = m_cParam.uGateDelayTime / 10; i; i--)
					{
						Sleep(10);
						if ((m_cParam.nEnableSafetyDev & 0x01) &&!m_GgMotion.GetGPInput(m_cParam.In_SafetyAlarm])
						{
							theApp.OpenGate(1);
							AddedProcessMsg(_T("安全门不可落下，请检查后重试！"));
							goto waitforgate;
						}
						if (i % 100 == 0)
						{
							strMsg.Format(_T("等待安全门落下，请稍后......%d秒"), i / 100);
							AddedProcessMsg(strMsg);
						}
					}
				}
*/
				nSuccess = TRUE;
			default:
				break;
			}
		}
		else
		{
			nSuccess = 0;
			ErrMsg.Format(_T("%c工位移动至上料位失败!"), m_szWorkerName[nWp]);
		}
		break;
	case PROCESSING_READY:
		if (m_nCurTaskObj[nWp] >= m_cParam.vTaskPoint[nWp].vTaskList.size())break;

		if (m_cParam.vTaskPoint[nWp].vTaskList.at(m_nCurTaskObj[nWp]).bTaskType & 0x01)
		{
			nSuccess = MhWaitForSafe(TAKE_CAM, nWp);
			if (!nSuccess)
				break;
			if (m_nCurrentWP[TAKE_NOZZLE] ^ nWp)
				if (1 != MhWaitFor(TAKE_NOZZLE, nWp))nSuccess = 0;
			if (1 != nSuccess)
				break;
			if ((cleanCheck[nWp] & 0x01) && (0 == m_nAutoCleanTimes) && m_cParam.m_PrjCfg.bAutoClean) {
				cleanCheck[nWp] &= 0x2;
				strMsg.Format(_T("%c工位开始例行清洗喷嘴流程"), m_szWorkerName[nWp]);
				AddedProcessMsg(LOG_INFO, strMsg);
				if (1 != AutoCleanProcess(nWp, FALSE))
				{
					nSuccess = 0;
					break;
				}
			}
			cleanCheck[nWp] &= 0x2;
			if ((cleanCheck[nWp] & 0x02) && (0 == m_nAutoCleanExTimes) && m_cParam.m_PrjCfg.bAutoCleanEx) {
				cleanCheck[nWp] &= 0x01;
				strMsg.Format(_T("%c工位开始例行擦拭喷嘴流程"), m_szWorkerName[nWp]);
				AddedProcessMsg(LOG_INFO, strMsg);
				if (1 != AutoCleanExProcess(nWp))
				{
					nSuccess = 0;
					break;
				}
			}
			cleanCheck[nWp] &= 0x01;

			if ((m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
			{
				strMsg.Format(_T("%c工位治具感应丢料!"), m_szWorkerName[nWp]);
				m_bLoose[nWp] = 1;
				nSuccess = 2;
				break;
			}
			OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 2);//
		}
		else
		{
			nSuccess = MhWaitForSafe(TAKE_NOZZLE, nWp);
			if (!nSuccess)
				break;
			if (m_nCurrentWP[TAKE_CAM] ^ nWp)
				if (1 != MhWaitFor(TAKE_CAM, nWp))nSuccess = 0;
			if (1 != nSuccess)
				break;
		}
		nSuccess = 0;
		if (!CheckGateSts()) break;
		if (m_cParam.vTaskPoint[nWp].vTaskList.at(m_nCurTaskObj[nWp]).bOn)
			nSuccess = TaskPointGetReady(nWp, m_cParam.vTaskPoint[nWp].vTaskList.at(m_nCurTaskObj[nWp]));
		else
			nSuccess = 2;
		if (nSuccess == 1)
			SetEvent(m_hSubProcDoneEvent[nWp][PROCESSING_READY_DONE]);
		else if (nSuccess == 2)
			OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 5);
		else
			OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 4);
		break;
	case PROCESSING_START:
		OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 2);
		nSuccess = TaskPointGetAction(nWp, m_cParam.vTaskPoint[nWp].vTaskList.at(m_nCurTaskObj[nWp]));
		if (nSuccess)
		{
			if (m_bLoose[nWp]) nSuccess = 2;
			SetEvent(m_hSubProcDoneEvent[nWp][PROCESSING_DONE]);
			if (nSuccess == 2)
				OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 5);
			else
				OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 3);
		}
		else
			OnUpdateSts(nWp, m_nCurTaskObj[nWp] + 1, 4);

		break;
	case CLEAN_PROCESSING_START:
		break;
	default:
		break;
	}
	if (!ErrMsg.IsEmpty())
	{
		AddedErrorMsg(ErrMsg);
	}
	return nSuccess;
}

UINT CMainApp::WorkProcess(USHORT nWp)
{
	CString str;
	m_bSubThreadAlive[nWp] = TRUE;
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	UINT nResult = 1;
	UINT nSafe = 3;
	if (m_cParam.nEnableCylinder)
	{
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][0]);
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
	}
	m_bVisionFailed[nWp] = 0;

	if (m_nSemiRun[nWp])
	{
		CString str;
		str.Format(_T("%c工位是否从任务点%d继续？\n否则任务将重置"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1);
		CMyMessageBox dlg(str, _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDNO)
			m_nSemiRun[nWp] = START_CMD;
		else
			nResult = DispatchProcess(nWp, WAIT_BTN_START);
	}
	while (nResult)
	{
		nResult = DispatchProcess(nWp, m_nSemiRun[nWp]);
	}
	if (m_CircleWatch[nWp].IsStart())
	{
		m_CircleWatch[nWp].Stop(TRUE);
		m_dCostTime[nWp][0] = 0;
		::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x06, nWp);
	}
	if (m_nCurrentWP[TAKE_CAM] == nWp)
	{
		if (!theApp.IsZSafe(nWp, Z1_AXIS_NO))
		{
			if (!theApp.ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
				nSafe = 2;
		}
		m_nCurrentWP[TAKE_CAM] = 0x03;
		SetEvent(m_hCamFree);
	}
	if (m_nCurrentWP[TAKE_NOZZLE] == nWp)
	{
		if (!theApp.IsZSafe(nWp, Z2_AXIS_NO))
		{
			if (!theApp.ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
				nSafe &= 1;
		}
		m_nCurrentWP[TAKE_NOZZLE] = 0x03;
		SetEvent(m_hNozzleFree);
	}
	if (nSafe != 3)
	{
		str.Format(_T("%c工位有Z轴无法回安全位失败!请稍后手动确认"), m_szWorkerName[nWp]);
		AddedErrorMsg(str);
	}
	if (m_cParam.nEnableCylinder)
	{
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][0]);
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
	}

	m_bSubThreadAlive[nWp] = FALSE;
	SetEvent(m_hSubEvent[nWp]);
	str.Format(_T("%c工位自动任务结束"), m_szWorkerName[nWp]);
	AddedProcessMsg(LOG_DEBUG, str);
	return 0;
}

BOOL CMainApp::DropOut(USHORT nWp)
{
	UINT nSuccess(0);
	CString ErrMsg = _T("");
	CString strMsg = _T("");
	m_bVisionFailed[nWp] = FALSE;

	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun,m_hOneCycleStart[nWp] };
	DWORD dEvent(0);
	if (!m_bAutoThreadAlive)
		return nSuccess;
	nSuccess = MhWaitForSafe(TAKE_CAM, nWp);
	if (nSuccess)
		nSuccess = MhWaitForSafe(TAKE_NOZZLE, nWp);
	else
	{
		strMsg.Format(_T("%c工位中途回上料位前 解绑相机加工头失败!"), m_szWorkerName[nWp]);
		AddedProcessMsg(LOG_DEBUG, strMsg);
	}

	if (!nSuccess)
	{
		ErrMsg.Format(_T("%c工位中途回上料位前 解绑加工头失败!"), m_szWorkerName[nWp]);
		AddedErrorMsg(ErrMsg);
		return nSuccess;
	}
	strMsg.Format(_T("%c工位中途回上料位"), m_szWorkerName[nWp]);
	AddedProcessMsg(LOG_DEBUG, strMsg);
	//翻回正面提前
	if (m_cParam.nEnableCylinder)
	{
		strMsg.Format(_T("%c工位中途治具归位"), m_szWorkerName[nWp]);
		AddedProcessMsg(LOG_DEBUG, strMsg);
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
		OperateCylinder(1, m_cParam.Ou_Cylinder[nWp][0]);
	}

	if (GoLoadPosition(nWp))
	{
		//翻回正面
		if (m_cParam.nEnableCylinder)
		{
			strMsg.Format(_T("%c工位中途治具归位检查"), m_szWorkerName[nWp]);
			AddedProcessMsg(LOG_DEBUG, strMsg);
			OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][0]);
			OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1]);
			if (0 == OperateCylinder(1, m_cParam.Ou_Cylinder[nWp][0],
				m_cParam.In_Cylinder[nWp][0] + 1, m_cParam.In_Cylinder[nWp][1] + 1, 0x03, m_cParam.uCylinderTime, TRUE))
				AddedProcessMsg(LOG_WARN, _T("归位翻转超时..."));
		}
		strMsg.Format(_T("%c工位中途回上料位完成"), m_szWorkerName[nWp]);
		AddedProcessMsg(LOG_DEBUG, strMsg);

		nSuccess = FALSE;
		ResetEvent(m_hOneCycleStart[nWp]);
		m_bWaitforTrigger[nWp] |= 1;

		dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, INFINITE);
		switch (dEvent)
		{
		case WAIT_OBJECT_0://急停止
		case WAIT_OBJECT_0 + 1://停止
			break;
		case WAIT_OBJECT_0 + 2://触发
			OnUpdateSts(nWp);

			m_bWaitforTrigger[nWp] &= 0xFE;
			nSuccess = TRUE;
		default:
			break;
		}
	}
	else
	{
		nSuccess = 0;
		ErrMsg.Format(_T("%c工位移动至上料位失败!"), m_szWorkerName[nWp]);
		AddedErrorMsg(ErrMsg);
	}
	return nSuccess;
}

BOOL CMainApp::TaskPointGetReady(USHORT nWp, TaskNode tn, BOOL bTrigger, BOOL bBase)
{
	BOOL bResult(FALSE);
	CString szMsg;
	PointDouble dpt[2];
	double dSafe;
	double dDistance[3];
	double dTemp;
	std::vector<TrackPoint> list_pt;
	BYTE nAx_X = X1_AXIS_NO;
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = Z1_AXIS_NO;
	BYTE nCrd = tn.bTaskType & 0x01;
	BYTE bInother(nWp);
	VisionDataMap* pMapVD;
	if (nWp)
		pMapVD = &m_VisionData2;
	else
		pMapVD = &m_VisionData;
	VisionDataMap& MapVD = *pMapVD;
	//	SetDockReady(nWp, tn.bTaskType&0x02,FALSE);
	switch (nCrd)
	{
	case 1://锡球
		nAx_X = X2_AXIS_NO;
		nAx_Z = Z2_AXIS_NO;
		break;
	case 0://视觉

		break;
	}
	switch (nWp)
	{
	case 0:
		if (m_cParam.nAxDirType)
		{
			if (m_GgMotion.m_dAxisCurPos[nAx_X] > (m_cParam.m_PrjCfg.dMidX[nCrd] - 10))
				bInother = TRUE;
		}
		else
		{
			if (m_GgMotion.m_dAxisCurPos[nAx_X] < (m_cParam.m_PrjCfg.dMidX[nCrd] + 5))
				bInother = TRUE;
		}
		break;
	case 1:
		if (m_cParam.nAxDirType)
		{
			if (m_GgMotion.m_dAxisCurPos[nAx_X] > (m_cParam.m_PrjCfg.dMidX[nCrd] + 10))
				bInother = FALSE;
		}
		else
		{
			if (m_GgMotion.m_dAxisCurPos[nAx_X] < (m_cParam.m_PrjCfg.dMidX[nCrd] - 5))
				bInother = FALSE;
		}
		break;
	default:
		goto End;
		break;
	}

	dSafe = m_cParam.m_PrjCfg.Pos_Data.dZPosition[nCrd];
	dTemp = m_GgMotion.m_dAxisCurPos[nAx_Z] - dSafe - 0.05;//低于安全高度

	list_pt.push_back(tn);

	if (tn.nRefMarkIn)//需视觉修正
	{
		if (bTrigger && MapVD[tn.nRefMarkIn].nVisionStatus == VISION_PROCESSING)
		{
			//等待反馈视觉结束
			if (WAIT_OBJECT_0 != WaitForSingleObject(m_hVisonEvent[1], 1000))
				MapVD[tn.nRefMarkIn].nVisionStatus = VISION_STOP;
		}
		switch (MapVD[tn.nRefMarkIn].nVisionStatus)
		{
		case VISION_POS_OK:
			dpt[0].x = tn.EndPoint[0];
			dpt[0].y = tn.EndPoint[1];
			CCommon::TransformPaneEx(dpt[1], dpt[0], MapVD[tn.nRefMarkIn].VisionData);
			tn.EndPoint[0] = dpt[1].x;
			tn.EndPoint[1] = dpt[1].y;
			list_pt.at(0).EndPoint[0] = tn.EndPoint[0];
			list_pt.at(0).EndPoint[1] = tn.EndPoint[1];
			if (m_cParam.nKqMode && MapVD[tn.nRefMarkIn].nExtStatus)
			{
				BYTE nk = _mm_popcnt_u32(MapVD[tn.nRefMarkIn].nExtStatus);//
				szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果判定%d个空缺"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn, nk);
				AddedProcessMsg(LOG_WARN, szMsg);
				nlQuantity[0] += nk;
				nlQuantity[1] += 1;
				if (nk >= m_cParam.nKqMode)
				{
					bResult = 2;
					nlQuantity[2] += 1;
					goto End;
				}
			}
			break;
		case VISION_CLASSIFY_OK:
			break;
		default:
			switch (MapVD[tn.nRefMarkIn].nVisionStatus)
			{
			case VISION_POS_FAIL:
				szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果定位失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			case VISION_CLASSIFY_FAIL:
				szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果判定异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			case VISION_STOP:
				szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果状态超时"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			default:
				szMsg.Format(_T("%c工位任务点%d前置视觉组%d结果状态异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			}
			AddedProcessMsg(LOG_WARN, szMsg);
			bResult = 2;
			goto End;
			break;
		}
	}
	dDistance[0] = tn.EndPoint[0] - m_GgMotion.m_dAxisCurPos[nAx_X];
	dDistance[1] = tn.EndPoint[1] - m_GgMotion.m_dAxisCurPos[nAx_Y];
	dDistance[2] = tn.EndPoint[2] - m_GgMotion.m_dAxisCurPos[nAx_Z];
	if (bInother)
	{
		szMsg.Format(_T("%c工位任务点%d：需走安全高度<%d>"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, nCrd);
		AddedProcessMsg(LOG_DEBUG, szMsg);
		if (dTemp > ZERO_FL)
		{
			list_pt.at(0).EndPoint[0] = m_GgMotion.m_dAxisCurPos[nAx_X];
			list_pt.at(0).EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y] + ((abs(dDistance[1]) > dTemp) ? (sign(dDistance[1]) * dTemp) : dDistance[1]);//轴坐标系方向影响此处运算。
			list_pt.at(0).EndPoint[2] = dSafe;
			list_pt.push_back(tn);
		}
		list_pt.back().EndPoint[2] = dSafe;
		list_pt.push_back(tn);
	}
	else
	{
		if ((tn.bTaskType & 0x01) && m_bRowClimb[nWp] && (dTemp > ZERO_FL))
		{
			list_pt.back().EndPoint[0] = m_GgMotion.m_dAxisCurPos[nAx_X];
			list_pt.back().EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y];
			list_pt.back().EndPoint[2] = m_GgMotion.m_dAxisCurPos[nAx_Z] - m_cParam.m_PrjCfg.fClimbHeight[2];
			list_pt.push_back(tn);
			list_pt.back().EndPoint[2] = list_pt.at(0).EndPoint[2];
		}
		else
		{
			if (dDistance[2] < ZERO_FL)//下步更高
			{
				list_pt.back().EndPoint[0] = m_GgMotion.m_dAxisCurPos[nAx_X];
				list_pt.back().EndPoint[1] = m_GgMotion.m_dAxisCurPos[nAx_Y];
			}
			else
				list_pt.back().EndPoint[2] = m_GgMotion.m_dAxisCurPos[nAx_Z];
		}
		list_pt.push_back(tn);
	}
	if (FALSE == SetDockReady(nWp, tn.bTaskType & 0x02))
	{
		szMsg.Format(_T("%c工位任务点%d：翻转失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1);
		AddedErrorMsg(szMsg);
		SetEvent(m_hStopRun);
		goto End;
	}

	m_GgMotion.RuninConfig(nCrd, 3, nAx_X, nAx_Y, nAx_Z);
	bResult = AddedPointMove(nCrd, list_pt, TRUE, TRUE);
	if (!bResult)
	{
		szMsg.Format(_T("%c工位任务点%d：移动失败;(%.3f,%.3f,%.3f)"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, m_GgMotion.m_dAxisCurPos[nAx_X], m_GgMotion.m_dAxisCurPos[nAx_Y], m_GgMotion.m_dAxisCurPos[nAx_Z]);
		AddedErrorMsg(szMsg);
		SetEvent(m_hStopRun);
		goto End;
	}
	//拍照点
	if ((tn.bTaskType & 0x01) == 0x00)
	{
		bResult = VProcessAction(nWp, tn.cPreAction, bTrigger, bBase);
		if (!bResult)
		{
			szMsg.Format(_T("%c工位任务点%d：预备动作执行失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1);
			AddedErrorMsg(szMsg);
			SetEvent(m_hStopRun);
			goto End;
		}
		tn.EndPoint[0] += m_cParam.m_BaseCfg.dLCCDOffset[nWp][0];
		tn.EndPoint[1] += m_cParam.m_BaseCfg.dLCCDOffset[nWp][1];
		tn.EndPoint[2] += m_cParam.m_BaseCfg.dLCCDOffset[nWp][2];
		if (bTrigger && tn.nRefMarkOut)
		{
			WaitForSingleObject(m_hStopRun, m_cParam.nSnapDelay);
			if (bBase)
			{
				MapVD[tn.nRefMarkOut].angle = 0;
				MapVD[tn.nRefMarkOut].VisionData.origin.x = 0;
				MapVD[tn.nRefMarkOut].VisionData.origin.y = 0;
			}

			szMsg.Format(_T("%d,%d,%.3f,%.3f"), tn.nRefMarkOut & 0x7fff | (nWp << 15), tn.ChnT_No, tn.EndPoint[0], tn.EndPoint[1]);
			//发送触发消息
			ResetEvent(m_hVisonEvent[1]);
			MapVD[tn.nRefMarkOut].nVisionStatus = VISION_PROCESSING;
			if (tn.ChnT_No != 2)
				MapVD[tn.nRefMarkOut].nExtStatus = 0;
			if (m_mapNetServer[0])
				m_mapNetServer[0]->SendDevMsg(0, szMsg);
			WaitForSingleObject(m_hStopRun, 50 + m_cParam.nSnapAfterDelay);
			if (bBase)
			{
				if (MapVD[tn.nRefMarkOut].nVisionStatus == VISION_PROCESSING)
				{
					//等待反馈视觉结束
					if (WAIT_OBJECT_0 != WaitForSingleObject(m_hVisonEvent[1], 1000))
						MapVD[tn.nRefMarkOut].nVisionStatus = VISION_STOP;
				}
				switch (MapVD[tn.nRefMarkOut].nVisionStatus)
				{
				case VISION_POS_OK:
					MapVD[tn.nRefMarkOut].angle += MapVD[tn.nRefMarkOut].VisionData.angle;
					MapVD[tn.nRefMarkOut].VisionData.origin.x += MapVD[tn.nRefMarkOut].VisionData.dOffset.x;
					MapVD[tn.nRefMarkOut].VisionData.origin.y += MapVD[tn.nRefMarkOut].VisionData.dOffset.y;

					MapVD[tn.nRefMarkOut].VisionData.angle = 0;
					MapVD[tn.nRefMarkOut].VisionData.dOffset = { 0,0 };
					VisionBaseDataChange(MapVD, tn.nRefMarkOut);

					break;
				case VISION_CLASSIFY_OK:
					break;
				default:
					switch (MapVD[tn.nRefMarkOut].nVisionStatus)
					{
					case VISION_POS_FAIL:
						szMsg.Format(_T("%c工位任务点%d视觉组%d基准设定结果定位失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkOut);
						break;
					case VISION_CLASSIFY_FAIL:
						szMsg.Format(_T("%c工位任务点%d视觉组%d基准设定结果判定异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkOut);
						break;
					case VISION_STOP:
						szMsg.Format(_T("%c工位任务点%d视觉组%d基准设定结果状态超时"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkOut);
						break;
					default:
						szMsg.Format(_T("%c工位任务点%d视觉组%d基准设定结果状态异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkOut);
						break;
					}
					AddedProcessMsg(LOG_WARN, szMsg);
					break;
				}
			}
			else if (m_cParam.m_PrjCfg.nLocErrorMode)
			{
				if (MapVD[tn.nRefMarkOut].nVisionStatus == VISION_PROCESSING)
				{
					//等待反馈视觉结束
					if (WAIT_OBJECT_0 != WaitForSingleObject(m_hVisonEvent[1], 2000))
						MapVD[tn.nRefMarkOut].nVisionStatus = VISION_POS_FAIL;
				}
				if (MapVD[tn.nRefMarkOut].nVisionStatus != VISION_POS_OK)
				{
					if (m_cParam.m_PrjCfg.nLocErrorMode == 2)
					{
						szMsg.Format(_T("%c工位任务点%d：视觉识别失败，中途退料"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1);
						AddedErrorMsg(szMsg);
						bResult = 0;
						m_bVisionFailed[nWp] = TRUE;
						goto End;
					}
					CMyMessageBox dlg2(_T("是否手动指定该位置产品的视觉识别点(不一定是焊点)？\n指定方法：请选择 <是>，然后鼠标左键双击图像目标点\n不操作请选择 <否>，跳过"), _T("重要提示"), MB_YESNO);
					if (dlg2.DoModal() == IDYES)
					{
						m_bManualDraw = 1;
						AddedProcessMsg(LOG_INFO, _T("进入等待手动图像指定：鼠标左键双击完成指定"));
						ResetEvent(m_hManualDrawDoneEvent);
						m_ImageDrawData.clear();
						HANDLE hEvent[2] = { m_hStopRun,m_hManualDrawDoneEvent };
						DWORD dEvent = ::WaitForMultipleObjects(2, hEvent, FALSE, INFINITE);
						AddedProcessMsg(LOG_INFO, _T("结束手动图像指定"));
						if (dEvent == (WAIT_OBJECT_0 + 1))
						{
							if (m_ImageDrawData.size())
							{
								szMsg.Format(_T("指定(%.3f,%.3f)\n是否确认？\n不更改请选择 <否>"), m_ImageDrawData[0].wd_xy.x, m_ImageDrawData[0].wd_xy.y);
								CMyMessageBox dlg(szMsg, _T("重要提示"), MB_YESNO);
								if (dlg.DoModal() == IDYES)
								{
									MapVD[tn.nRefMarkOut].VisionData.angle = 0;
									MapVD[tn.nRefMarkOut].VisionData.dOffset.x = m_ImageDrawData[0].wd_xy.x - MapVD[tn.nRefMarkOut].VisionData.origin.x;
									MapVD[tn.nRefMarkOut].VisionData.dOffset.y = m_ImageDrawData[0].wd_xy.y - MapVD[tn.nRefMarkOut].VisionData.origin.y;
									MapVD[tn.nRefMarkOut].nVisionStatus = VISION_POS_OK;
									MapVD[tn.nRefMarkOut].nExtStatus = 0;
								}
							}
						}
					}
				}
			}
		}
	}
	else if (m_bRowClimb[nWp])
	{
		m_bRowClimb[nWp] = FALSE;
	}
End:
	if (!bResult)
	{
		if ((tn.bTaskType & 0x01) == 0x00)
		{
			if (!IsZSafe(nWp, Z1_AXIS_NO))
			{
				if (!ZGoPosition((nWp << 8) | Z1STANDBY_POS, FALSE))
				{
					szMsg = _T("相机移动至待机安全高度位置失败!");
					AddedErrorMsg(szMsg);
					bResult = FALSE;
				}
			}
		}
		else {
			if (!IsZSafe(nWp, Z2_AXIS_NO))
			{
				if (!ZGoPosition((nWp << 8) | Z2STANDBY_POS, FALSE))
				{
					szMsg = _T("加工头移动至待机安全高度位置失败!");
					AddedErrorMsg(szMsg);
					bResult = FALSE;
				}
			}
		}
	}

	return bResult;
}

BOOL CMainApp::TaskPointGetAction(USHORT nWp, TaskNode tn, USHORT nStartAct, USHORT nStopAct, BOOL bTrigger, BOOL bBase)
{
	BOOL bResult(FALSE);
	CString szMsg;
	double dHop = tn.EndPoint[2];

	if (tn.nRefMarkIn)
	{
		VisionDataMap* pMapVD;
		if (nWp)
			pMapVD = &m_VisionData2;
		else
			pMapVD = &m_VisionData;
		VisionDataMap& MapVD = *pMapVD;
		if (MapVD[tn.nRefMarkIn].nVisionStatus == VISION_PROCESSING)
		{
			//等待反馈视觉结束
			if (WAIT_OBJECT_0 != WaitForSingleObject(m_hVisonEvent[1], 1000))
				MapVD[tn.nRefMarkIn].nVisionStatus = VISION_STOP;
		}

		switch (MapVD[tn.nRefMarkIn].nVisionStatus)
		{
		case VISION_POS_OK:
			TransformAction(tn.cAction, tn.cAction, MapVD[tn.nRefMarkIn].VisionData);
			if (tn.bTaskType & 0x01)
			{
				szMsg.Format(_T("模式=%d，组号=%d ，状态= %d"), m_cParam.nKqMode, tn.nRefMarkIn, MapVD[tn.nRefMarkIn].nExtStatus);
				AddedProcessMsg(LOG_DEBUG, szMsg);
				if (m_cParam.nKqMode && MapVD[tn.nRefMarkIn].nExtStatus)
				{
					m_nKq = MapVD[tn.nRefMarkIn].nExtStatus;//
				}
			}
			break;
		case VISION_CLASSIFY_OK:
			break;
		default:
			switch (MapVD[tn.nRefMarkIn].nVisionStatus)
			{
			case VISION_POS_FAIL:
				szMsg.Format(_T("%c工位任务点%d执行末端动作：视觉组%d结果定位失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			case VISION_CLASSIFY_FAIL:
				szMsg.Format(_T("%c工位任务点%d执行末端动作：视觉组%d结果判定异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			case VISION_STOP:
				szMsg.Format(_T("%c工位任务点%d执行末端动作：视觉组%d结果状态超时"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			default:
				szMsg.Format(_T("%c工位任务点%d执行末端动作：视觉组%d结果状态异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, tn.nRefMarkIn);
				break;
			}
			AddedProcessMsg(LOG_WARN, szMsg);
			bResult = 2;
			goto End;
			break;
		}
	}
	if (nStopAct && nStopAct < tn.cAction.vAction.size())
		tn.cAction.vAction.resize(nStopAct);
	if (tn.bTaskType & 0x01)
		bResult = ProcessAction(nWp, tn.cAction);
	else
		bResult = VProcessAction(nWp, tn.cAction, bTrigger, bBase);
End:
	if (!nStopAct)
	{
		dHop -= m_cParam.m_PrjCfg.fClimbHeight[tn.bTaskType & 0x01];
		if ((tn.bTaskType & 0x01) == 0x00)
		{
			if ((m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] - dHop) > 0.01)
			{
				if (!ZGoPositionAbs(Z1_AXIS_NO, dHop, FALSE))
				{
					szMsg = _T("相机移动至跳转高度位置失败!");
					AddedErrorMsg(szMsg);
					bResult = FALSE;
				}
			}
		}
		else {
			if ((m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO] - dHop) > 0.01)
			{
				szMsg.Format(_T("加工头Z2(%.3f)移动至跳转高度位置(%.3f)"), m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO], dHop);
				AddedProcessMsg(LOG_DEBUG, szMsg);
				if (!ZGoPositionAbs(Z2_AXIS_NO, dHop, FALSE))
				{
					szMsg = _T("加工头移动至跳转高度位置失败!");
					AddedErrorMsg(szMsg);
					bResult = FALSE;
				}
				else
					AddedProcessMsg(LOG_DEBUG, _T("加工头跳转高度位置完成!"));

			}
		}
	}
	m_nKq = 0;
	return bResult;
}

BOOL CMainApp::VProcessAction(USHORT nWp, CProcessAction& vAct, BOOL bTrigger, BOOL bBase)
{
	CString ErrMsg = _T("");
	CString szMsg = _T("");
	BOOL bSuccess(TRUE);
	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun,0 };
	std::vector<TrackPoint> list_pt;
	list_pt.reserve(2);
	if (vAct.vAction.size())
	{
		BYTE nLoop(0);
		float foffset[2] = { -0.001,0.001 };
		BYTE nLimit(16);
		BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
		BYTE nCrd = TAKE_CAM;
		m_GgMotion.RuninConfig(nCrd, 3, X1_AXIS_NO, nAx_Y, Z1_AXIS_NO);
		TrackPoint tempPoint;
		ZeroMemory(&tempPoint, sizeof(tempPoint));
		m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
		VisionDataMap* pMapVD;
		if (nWp)
			pMapVD = &m_VisionData2;
		else
			pMapVD = &m_VisionData;
		VisionDataMap& MapVD = *pMapVD;

		for (vector<CProcessAction_NODE>::iterator it = vAct.vAction.begin(); it < vAct.vAction.end(); )
		{
			if (it->uActionType == 5)
			{
				BYTE np = it->nPort + 1;
				BYTE bOn = it->bOn;
				USHORT nsize = m_cParam.UserPP[np].cAction.vAction.size();
				it = vAct.vAction.erase(it);
				if (nsize && bOn)
				{
					it = vAct.vAction.insert(it, m_cParam.UserPP[np].cAction.vAction.begin(), m_cParam.UserPP[np].cAction.vAction.end());
					it += m_cParam.UserPP[np].cAction.vAction.size();
				}
			}
			else
				it++;
		}
		for (auto& c : vAct.vAction)
		{
			if (!c.bOn)
				continue;
			switch (c.uActionType)
			{
			case 0:
				//连续辅助指令有数量限制
				nLimit++;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 1;
				}
				bSuccess = m_GgMotion.Buf_SetOutput(nCrd, c.nPort + 1, c.nActValue);
				break;
			case 1:
				//连续辅助指令有数量限制
				nLimit++;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 1;
				}
				bSuccess = m_GgMotion.Buf_SetDA(nCrd, c.nPort, c.nActValue * 0.1);
				break;
			case 2:
				if (c.vActionPoint.size())
				{
					list_pt.clear();
					for (auto& p : c.vActionPoint)
					{
						tempPoint.EndPoint[0] += p.EndPoint[0];
						tempPoint.EndPoint[1] += p.EndPoint[1];
						tempPoint.EndPoint[2] += p.EndPoint[2];
						list_pt.push_back(tempPoint);
						list_pt.back().ACC = p.ACC;
						list_pt.back().Vel = p.Vel;
					}
					bSuccess = AddedPointMove(nCrd, list_pt);
					nLimit = 0;
				}
				break;
			case 3:
				//连续辅助指令有数量限制
				nLimit += 2;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 2;
				}
				bSuccess = m_GgMotion.Buf_SetDelay(nCrd, c.nDelayTime);
				break;
			case 6://光源操作
				if (nLimit ^ 16)
				{
					bSuccess = m_GgMotion.RuninMove(nCrd);
					if (bSuccess)
					{
						nLimit = 16;
						bSuccess = FALSE;
						Sleep(50);
						m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
						switch (WaitMotionDone(nCrd, vAct.nOverTime))
						{
						case 0://到位
							bSuccess = TRUE;
							break;
						case 1://停止
							break;
						case 2://
							break;
						case 3://
							ErrMsg.Format(_T("动作超时%dms！可能超时时间设定太短\n"), vAct.nOverTime);
						default://
							AddedErrorMsg(ErrMsg);
							break;
						}
					}
					else
					{
						ErrMsg.Format(_T("启动加工动作失败！"));
						AddedErrorMsg(ErrMsg);
					}
					m_GgMotion.AxCrdStop(nCrd + 1);
					if (!bSuccess)
						break;
				}
				if (c.nPort < 5) {
					if (theApp.m_hHKLightCtrol)
					{
						MV_IO_LIGHT_PARAM stParam;
						if (c.nPort < 1)
							stParam.nPortNumber = 0x0f;
						else
							stParam.nPortNumber = 1 << (c.nPort - 1);
						if (c.nActValue < 101)
						{
							if (m_hHKLightCtrol)
							{
								memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
								stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
								stParam.nDurationTime = 0; //表示亮灯持续时间
								stParam.nLightState = c.nActValue > 0 ? 2 : 1; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
								stParam.nLightValue = c.nActValue; //亮度值 0 -100
								MV_IO_SetLightParam(m_hHKLightCtrol, &stParam);
							}
						}
					}
					else
					{
						BYTE va = c.nActValue;
						if (c.nPort < 1)
						{
							for (BYTE i = 0; i < 4; i++)
								m_LightCtrol.Command(2, i, va);
						}
						else
							m_LightCtrol.Command(2, c.nPort - 1, va);
					}
				}
				break;
			case 7:
				if (nLimit ^ 16)
				{
					bSuccess = m_GgMotion.RuninMove(nCrd);
					if (bSuccess)
					{
						nLimit = 16;
						bSuccess = FALSE;
						Sleep(50);
						m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
						switch (WaitMotionDone(nCrd, vAct.nOverTime))
						{
						case 0://到位
							bSuccess = TRUE;
							break;
						case 1://停止
							break;
						case 2://
							break;
						case 3://
							ErrMsg.Format(_T("动作超时%dms！可能超时时间设定太短\n"), vAct.nOverTime);
						default://
							AddedErrorMsg(ErrMsg);
							break;
						}
					}
					else
					{
						ErrMsg.Format(_T("启动加工动作失败！"));
						AddedErrorMsg(ErrMsg);
					}
					m_GgMotion.AxCrdStop(nCrd + 1);
					if (!bSuccess)
						break;
				}
				if (c.nPort)
				{
					if (MapVD[c.nPort].nVisionStatus == VISION_PROCESSING)
					{
						//等待反馈视觉结束
						WaitForSingleObject(m_hVisonEvent[1], c.nDelayTime);
					}

					switch (MapVD[c.nPort].nVisionStatus)
					{
					case VISION_POS_OK:
						break;
					case VISION_CLASSIFY_OK:
						break;
					default:
						switch (MapVD[c.nPort].nVisionStatus)
						{
						case VISION_POS_FAIL:
							szMsg.Format(_T("%c工位任务点%d执行视觉操作：视觉组%d结果定位失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nPort);
							break;
						case VISION_CLASSIFY_FAIL:
							szMsg.Format(_T("%c工位任务点%d执行视觉操作：视觉组%d结果判定异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nPort);
							break;
						case VISION_STOP:
						case VISION_PROCESSING:
							szMsg.Format(_T("%c工位任务点%d执行视觉操作：视觉组%d结果状态超时"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nPort);
							break;
						default:
							szMsg.Format(_T("%c工位任务点%d执行视觉操作：视觉组%d结果状态异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nPort);
							break;
						}
						AddedProcessMsg(LOG_WARN, szMsg);
						break;
					}
				}
				if (bTrigger && c.nActValue)
				{
					if (bBase)
					{
						MapVD[c.nActValue].angle = 0;
						MapVD[c.nActValue].VisionData.origin.x = 0;
						MapVD[c.nActValue].VisionData.origin.y = 0;
					}
					c.vExtParam.resize(1, 0);
					szMsg.Format(_T("%d,%d,%.3f,%.3f"), c.nActValue & 0x7fff | (nWp << 15), c.vExtParam.at(0), tempPoint.EndPoint[0] + m_cParam.m_BaseCfg.dLCCDOffset[nWp][0], tempPoint.EndPoint[1] + m_cParam.m_BaseCfg.dLCCDOffset[nWp][1]);
					//发送触发消息
					ResetEvent(m_hVisonEvent[1]);
					MapVD[c.nActValue].nVisionStatus = VISION_PROCESSING;
					if (m_mapNetServer[0])
						m_mapNetServer[0]->SendDevMsg(0, szMsg);
					if (bBase)
					{
						WaitForSingleObject(m_hStopRun, 50 + m_cParam.nSnapAfterDelay);
						if (MapVD[c.nActValue].nVisionStatus == VISION_PROCESSING)
						{
							//等待反馈视觉结束
							if (WAIT_OBJECT_0 != WaitForSingleObject(m_hVisonEvent[1], c.nDelayTime + 1000))
								MapVD[c.nActValue].nVisionStatus = VISION_STOP;
						}
						switch (MapVD[c.nActValue].nVisionStatus)
						{
						case VISION_POS_OK:
							MapVD[c.nActValue].angle += MapVD[c.nActValue].VisionData.angle;
							MapVD[c.nActValue].VisionData.origin.x += MapVD[c.nActValue].VisionData.dOffset.x;
							MapVD[c.nActValue].VisionData.origin.y += MapVD[c.nActValue].VisionData.dOffset.y;

							MapVD[c.nActValue].VisionData.angle = 0;
							MapVD[c.nActValue].VisionData.dOffset = { 0,0 };
							VisionBaseDataChange(MapVD, c.nActValue);

							break;
						case VISION_CLASSIFY_OK:
							break;
						default:
							switch (MapVD[c.nActValue].nVisionStatus)
							{
							case VISION_POS_FAIL:
								szMsg.Format(_T("%c工位任务点%d动作，视觉组%d基准设定定位失败"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nActValue);
								break;
							case VISION_CLASSIFY_FAIL:
								szMsg.Format(_T("%c工位任务点%d动作，视觉组%d基准设定判定异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nActValue);
								break;
							case VISION_PROCESSING:
							case VISION_STOP:
								szMsg.Format(_T("%c工位任务点%d动作，视觉组%d基准设定状态超时"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nActValue);
								break;
							default:
								szMsg.Format(_T("%c工位任务点%d动作，视觉组%d基准设定状态异常"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, c.nActValue);
								break;
							}
							AddedProcessMsg(LOG_WARN, szMsg);
							bSuccess = FALSE;
							break;
						}
					}
				}
				break;
			default:
				break;
			}
			if (!bSuccess)
				break;
		}
		if (nLimit ^ 16)
		{
			if (bSuccess)
			{
				bSuccess = m_GgMotion.RuninMove(nCrd);
				if (bSuccess)
				{
					bSuccess = FALSE;
					Sleep(50);
					m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
					switch (WaitMotionDone(nCrd, vAct.nOverTime))
					{
					case 0://到位
						bSuccess = TRUE;
						break;
					case 1://停止
						break;
					case 2://
						break;
					case 3://
						ErrMsg.Format(_T("动作超时%dms！可能超时时间设定太短\n"), vAct.nOverTime);
					default://
						AddedErrorMsg(ErrMsg);
						break;
					}
				}
				else
				{
					ErrMsg.Format(_T("启动工艺动作失败！"));
					AddedErrorMsg(ErrMsg);
				}
				m_GgMotion.AxCrdStop(nCrd + 1);

			}
			else
			{
				ErrMsg.Format(_T("工艺动作配置失败！"));
				AddedErrorMsg(ErrMsg);
			}
		}
	}
	return bSuccess;
}

BOOL CMainApp::ProcessAction(USHORT nWp, CProcessAction& vAct)
{
	CString ErrMsg = _T("");
	CString Msg = _T("");
	DWORD dEvent;
	BOOL bSuccess(TRUE);
	BYTE nLimit(16);
	USHORT nResume = 0;
	HANDLE hEvent[3] = { m_hCloseRun,m_hStopRun,0 };
	std::vector<TrackPoint> list_pt;
	list_pt.reserve(2);
	BYTE nAx_Y = (nWp ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nCrd = TAKE_NOZZLE;
	if (vAct.vAction.size())
	{
		BYTE bLaser(0);
		BYTE nLoop(0);
		float foffset[2] = { -0.001,0.001 };
		m_GgMotion.RuninConfig(nCrd, 3, X2_AXIS_NO, nAx_Y, Z2_AXIS_NO);
		TrackPoint lastPoint;
		TrackPoint tempPoint;
		ZeroMemory(&tempPoint, sizeof(tempPoint));
		m_GgMotion.GetCurCrdPos(nCrd, tempPoint.EndPoint);
		m_dResumePos[nWp][0] = tempPoint.EndPoint[0];
		m_dResumePos[nWp][1] = tempPoint.EndPoint[1];
		m_dResumePos[nWp][2] = tempPoint.EndPoint[2];

		for (vector<CProcessAction_NODE>::iterator it = vAct.vAction.begin(); it < vAct.vAction.end(); )
		{
			if (it->uActionType == 5)
			{
				BYTE np = it->nPort + 1;
				BYTE bOn = it->bOn;
				USHORT nsize = m_cParam.UserPP[np].cAction.vAction.size();
				it = vAct.vAction.erase(it);
				if (nsize && bOn)
				{
					it = vAct.vAction.insert(it, m_cParam.UserPP[np].cAction.vAction.begin(), m_cParam.UserPP[np].cAction.vAction.end());
					it += m_cParam.UserPP[np].cAction.vAction.size();
				}
			}
			else
				it++;
		}

		/*检查中断现场（for锡球焊）*/
		if (m_nCurProcAction[nWp] > vAct.vAction.size())
			m_nCurProcAction[nWp] = 0;
		if (m_nCurProcAction[nWp] > 1)
		{
			list_pt.push_back(tempPoint);
			for (USHORT i = 0; i < m_nCurProcAction[nWp]; i++)
			{
				if (vAct.vAction[i].bOn && (vAct.vAction[i].uActionType == 2))
				{
					if (vAct.vAction[i].vActionPoint.size())
					{
						for (auto& p : vAct.vAction[i].vActionPoint)
						{
							tempPoint.EndPoint[0] += p.EndPoint[0];
							tempPoint.EndPoint[1] += p.EndPoint[1];
							tempPoint.EndPoint[2] += p.EndPoint[2];
						}
						list_pt.resize(3, tempPoint);
					}
				}
			}
			if (list_pt.size() == 3)
			{
				/*安全移动*/
				list_pt[0].EndPoint[2] -= m_cParam.m_PrjCfg.fClimbHeight[1];
				list_pt[1].EndPoint[2] = list_pt[0].EndPoint[2];
				bSuccess = AddedPointMove(nCrd, list_pt);
				nLimit = 0;
			}
		}
		/************/
		for (auto& c : vAct.vAction)
		{
			if ((m_nCurrentRunMode == AUTORUN) && (m_cParam.In_ClampCylinder[nWp][0] < 16) && 0 == m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]))
			{
				ErrMsg.Format(_T("%c工位治具感应丢料!"), m_szWorkerName[nWp]);
				AddedErrorMsg(ErrMsg);
				m_bLoose[nWp] = 1;
				return TRUE;
			}

			nResume++;
			if ((!c.bOn) || (nResume < m_nCurProcAction[nWp]))
				continue;
			Msg.Format(_T("%c工位任务点%d解析动作%d"), m_szWorkerName[nWp], m_nCurTaskObj[nWp] + 1, nResume);
			AddedProcessMsg(LOG_TRACE, Msg);
			m_nCurProcAction[nWp] = 0;

			switch (c.uActionType)
			{
			case 0:
				//连续辅助指令有数量限制
				nLimit++;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 1;
				}
				if (c.nPort == m_cParam.Ou_LaserOn)
					bLaser = 1;
				bSuccess = m_GgMotion.Buf_SetOutput(nCrd, c.nPort + 1, c.nActValue);
				break;
			case 1:
				//连续辅助指令有数量限制
				nLimit++;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 1;
				}
				bSuccess = m_GgMotion.Buf_SetDA(nCrd, c.nPort, c.nActValue * 0.1);
				break;
			case 2:
				if (c.vActionPoint.size())
				{
					list_pt.clear();
					for (auto& p : c.vActionPoint)
					{
						tempPoint.EndPoint[0] += p.EndPoint[0];
						tempPoint.EndPoint[1] += p.EndPoint[1];
						tempPoint.EndPoint[2] += p.EndPoint[2];
						list_pt.push_back(tempPoint);
						list_pt.back().ACC = p.ACC;
						list_pt.back().Vel = p.Vel;
					}
					nLimit = 0;
					bSuccess = AddedPointMove(nCrd, list_pt);
				}
				break;
			case 3:
				//连续辅助指令有数量限制
				nLimit += 2;
				if (nLimit > 15)
				{
					tempPoint.EndPoint[1] += foffset[nLoop & 0x01];
					nLoop ^= 0x01;
					if (!m_GgMotion.AddInpTo2D(nCrd, tempPoint))
					{
						bSuccess = FALSE;
						break;
					}
					else
						nLimit = 2;
				}
				bSuccess = m_GgMotion.Buf_SetDelay(nCrd, c.nDelayTime);
				break;
			case 4:
				lastPoint = tempPoint;
				if (c.vActionPoint.size())
				{
					list_pt.clear();
					for (auto& p : c.vActionPoint)
					{
						lastPoint.EndPoint[0] += p.EndPoint[0];
						lastPoint.EndPoint[1] += p.EndPoint[1];
						lastPoint.EndPoint[2] += p.EndPoint[2];
						list_pt.push_back(lastPoint);
						list_pt.back().ACC = p.ACC;
						list_pt.back().Vel = p.Vel;
					}
					bSuccess = AddedPointMove(nCrd, list_pt);
					nLimit = 0;
				}
				if (!bSuccess)
					break;
				Msg.Format(_T("空缺标识= %d"), m_nKq);
				AddedProcessMsg(LOG_DEBUG, Msg);

				if (m_nKq & 0x01)
				{
					m_nKq = m_nKq >> 1;
					break;
				}
				m_nKq = m_nKq >> 1;

				m_dResumePos[nWp][0] = lastPoint.EndPoint[0];
				m_dResumePos[nWp][1] = lastPoint.EndPoint[1];
				m_dResumePos[nWp][2] = lastPoint.EndPoint[2];
				if (nLimit ^ 16)
				{
					bSuccess = m_GgMotion.RuninMove(nCrd);
					if (bSuccess)
					{
						nLimit = 16;
						bSuccess = FALSE;
						Sleep(50);
						m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
						switch (WaitMotionDone(nCrd, vAct.nOverTime))
						{
						case 0://到位
							bSuccess = TRUE;
							break;
						case 1://停止
							break;
						case 2://
							break;
						case 3://
							ErrMsg.Format(_T("动作超时%dms！可能超时时间设定太短\n"), vAct.nOverTime);
						default://
							AddedErrorMsg(ErrMsg);
							break;
						}
					}
					else
					{
						ErrMsg.Format(_T("启动加工动作失败！"));
						AddedErrorMsg(ErrMsg);
					}
					m_GgMotion.AxCrdStop(nCrd + 1);
					if (bLaser) m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, 0);
					if (!bSuccess)
						break;
				}
				hEvent[2] = m_hBallProcDoneEvent[BALL_PROCESSING_DONE];

				if (m_nSemiBallRun != STANDBY)
				{
					::WaitForSingleObject(m_hCloseRun, 5);
					dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, 500);
					if ((m_nSemiBallRun != STANDBY) && (dEvent != (WAIT_OBJECT_0 + 2)))
					{
						bSuccess = FALSE;
						ErrMsg.Format(_T("焊接头未准备好，请检查焊接头工作状态！"));
						AddedErrorMsg(ErrMsg);
						break;
					}
					if (m_nSemiBallRun != STANDBY)
					{
						if (m_cParam.nDisksolderMode)
							::WaitForSingleObject(m_hBallProcDoneEvent[BALL_READY_DONE], m_cParam.nFallMinTime + (m_cParam.nEmptyBall + 1) * m_cParam.nFallOverTime);
						if ((m_nSemiBallRun != STANDBY) || (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 0)))
						{
							bSuccess = FALSE;
							ErrMsg.Format(_T("焊接头工作状态未准备好，请检查焊接头！"));
							AddedErrorMsg(ErrMsg);
							break;
						}
					}
				}
				m_nCurBallChn = c.nPort;
				m_nSemiBallRun = BALL_PROCESSING_START;
				ResetEvent(m_hBallProcDoneEvent[BALL_PROCESSING_DONE]);
				SetEvent(m_hBallProcStartEvent);
				dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, 5000);
				if (/*(m_nCurrentRunMode & AUTORUN)&&*/(dEvent == WAIT_TIMEOUT))
				{
					ErrMsg.Format(_T("进入等待状态：焊接头须5分钟内恢复正常，否则任务将退出！"));//
					AddedProcessMsg(LOG_INFO, ErrMsg);
					dEvent = ::WaitForMultipleObjects(3, hEvent, FALSE, 300000);//再等5分钟
				}

				if (dEvent != (WAIT_OBJECT_0 + 2))
				{
					bSuccess = FALSE;
					if (dEvent == WAIT_TIMEOUT)
					{
						ErrMsg.Format(_T("等待焊接头恢复超时！"));
						AddedErrorMsg(ErrMsg);
					}
					else {
						ErrMsg.Format(_T("焊接动作状态异常"));//
						AddedProcessMsg(LOG_WARN, ErrMsg);
					}
				}
				else m_bOneCycle[nWp] = 1;

				/*ResetEvent(m_hBallProcDoneEvent[BALL_PROCESSING_DONE]);*/

				break;
			default:
				break;
			}
			if (!bSuccess)
			{
				m_nCurProcAction[nWp] = nResume;
				break;
			}
		}
		if (nLimit ^ 16)
		{
			if (bSuccess)
			{
				bSuccess = m_GgMotion.RuninMove(nCrd);
				if (bSuccess)
				{
					bSuccess = FALSE;
					Sleep(50);
					m_GgMotion.ResetRuninMoveDoneFlag(nCrd);
					switch (WaitMotionDone(nCrd, vAct.nOverTime))
					{
					case 0://到位
						bSuccess = TRUE;
						break;
					case 1://停止
						break;
					case 2://
						break;
					case 3://
						ErrMsg.Format(_T("动作超时%dms！可能超时时间设定太短\n"), vAct.nOverTime);
					default://
						AddedErrorMsg(ErrMsg);
						break;
					}
				}
				else
				{
					ErrMsg.Format(_T("启动工艺动作失败！"));
					AddedErrorMsg(ErrMsg);
				}
				m_GgMotion.AxCrdStop(nCrd + 1);
				if (bLaser) m_GgMotion.SetOutput(m_cParam.Ou_LaserOn + 1, 0);

			}
			else
			{
				ErrMsg.Format(_T("工艺动作配置失败！"));
				AddedErrorMsg(ErrMsg);
			}
		}
	}
	return bSuccess;
}

BOOL CMainApp::StartVision()
{
	CString ErrorMsg;
	CWinThread* pThread(NULL);
	BOOL bResult(FALSE);
	ClearOverlayInfo(m_nCurrentCameraID);
	if (!m_bVisionAlive)
	{
		ResetEvent(m_hStopRun);
		ErrorMsg = _T("启动视觉数据接收准备...");
		AddedProcessMsg(LOG_DEBUG, ErrorMsg);

		pLuckyBag pOperateOrder = new LuckyBag;
		pOperateOrder->pOwner = m_pMainWnd;
		pOperateOrder->nIndex = new int;
		*pOperateOrder->nIndex = 0;
		pThread = AfxBeginThread(VisionThread, (LPVOID)pOperateOrder);
		if (!pThread)
		{
			SAFE_DELETE(pOperateOrder->nIndex);
			SAFE_DELETE(pOperateOrder);
			ErrorMsg = _T("警告：启动视觉数据接收线程失败！");
			AddedErrorMsg(ErrorMsg);
		}
		else {
			bResult = TRUE;
		}
	}
	else
		bResult = m_bVisionAlive;
	return bResult;
}

UINT _cdecl CMainApp::VisionThread(LPVOID lpParam)
{
	LuckyBag* pOperateOrder = (LuckyBag*)lpParam;
	CMainFrame* pFrame = (CMainFrame*)(theApp.m_pMainWnd);
	UINT nIndex = pOperateOrder->nIndex[0];
	SAFE_DELETE(pOperateOrder->nIndex);
	SAFE_DELETE(pOperateOrder);
	theApp.m_bVisionAlive = TRUE;
	UINT nResult = 0;
	HANDLE hEvent[2] = { theApp.m_hCloseRun,theApp.m_hNetEvent };
	while (WAIT_OBJECT_0 != WaitForMultipleObjects(2, hEvent, FALSE, INFINITE))
	{
		theApp.VisionResultProcess();
	};
	theApp.m_bVisionAlive = FALSE;
	// 	::PostMessage(pFrame->GetSafeHwnd(), WM_USER_UPDATEUI, 2, 1);
	theApp.AddedProcessMsg(LOG_DEBUG, _T("视觉轮询已退出！"));
	return 0;
}

BOOL CMainApp::TransformTrack(CProcessAction_NODE& tdst, const CProcessAction_NODE& tTracks, TransformCoordinate& trans)
{
	BOOL bSuccess(FALSE);
	UINT nCount = tTracks.vActionPoint.size();
	if (!nCount)
		return FALSE;
	if (&tdst != &tTracks)
		tdst = tTracks;
	double aMatrix[3][3] = { { cos(trans.angle * ARADIAN), sin(trans.angle * ARADIAN), 0 }, { -sin(trans.angle * ARADIAN), cos(trans.angle * ARADIAN), 0 }, { 0, 0, 1 } };
	for (UINT i = 0; i < nCount; i++)
	{
		//仅对运动点变换
		if (tdst.uActionType ^ 0x02)
			continue;
		double bMatrix[3];
		double ResultMatrix[3] = { 0, 0, 0 };
		//目标点变换
		bMatrix[0] = tdst.vActionPoint.at(i).EndPoint[0];
		bMatrix[1] = tdst.vActionPoint.at(i).EndPoint[1];
		bMatrix[2] = 1;
		for (int m = 0; m < 3; m++)
		{
			for (int inner = 0; inner < 3; inner++) {
				ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
			}
		}
		tdst.vActionPoint.at(i).EndPoint[0] = ResultMatrix[0];
		tdst.vActionPoint.at(i).EndPoint[1] = ResultMatrix[1];
		//辅助点变换
		if (tdst.vActionPoint.at(i).uType >> 1)
		{
			ZeroMemory(ResultMatrix, sizeof(ResultMatrix));
			bMatrix[0] = tdst.vActionPoint.at(i).CenterPt[0];
			bMatrix[1] = tdst.vActionPoint.at(i).CenterPt[1];
			bMatrix[2] = 1;
			for (int m = 0; m < 3; m++)
			{
				for (int inner = 0; inner < 3; inner++) {
					ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
				}
			}
			tdst.vActionPoint.at(i).CenterPt[0] = ResultMatrix[0];
			tdst.vActionPoint.at(i).CenterPt[1] = ResultMatrix[1];
		}
	}
	return TRUE;
}

BOOL CMainApp::TransformAction(CProcessAction& tdst, const CProcessAction& tTracks, TransformCoordinate& trans)
{
	BOOL bSuccess(FALSE);
	UINT nCount = tTracks.vAction.size();
	if (!nCount)
		return FALSE;
	if (&tdst != &tTracks)
		tdst = tTracks;
	for (UINT i = 0; i < nCount; i++)
	{
		TransformTrack(tdst.vAction.at(i), tTracks.vAction.at(i), trans);
	}
	return TRUE;
}

BOOL CMainApp::StartReturnHome(UINT nMode)
{
	CString ErrorMsg;
	BOOL bSuccess(TRUE);
	CWinThread* pThread(NULL);

	if (!m_bHomeThreadAlive)
	{
		m_GgMotion.m_dHomeVel[X1_AXIS_NO] = m_cParam.HOME_VEL[0];
		m_GgMotion.m_dHomeAcc[X1_AXIS_NO] = m_cParam.HOME_ACC[0];
		m_GgMotion.m_dHomeVel[X2_AXIS_NO] = m_cParam.HOME_VEL[0];
		m_GgMotion.m_dHomeAcc[X2_AXIS_NO] = m_cParam.HOME_ACC[0];
		m_GgMotion.m_dHomeVel[Y1_AXIS_NO] = m_cParam.HOME_VEL[1];
		m_GgMotion.m_dHomeAcc[Y1_AXIS_NO] = m_cParam.HOME_ACC[1];
		m_GgMotion.m_dHomeVel[Y2_AXIS_NO] = m_cParam.HOME_VEL[1];
		m_GgMotion.m_dHomeAcc[Y2_AXIS_NO] = m_cParam.HOME_ACC[1];
		m_GgMotion.m_dHomeVel[Z1_AXIS_NO] = m_cParam.HOME_VEL[2];
		m_GgMotion.m_dHomeAcc[Z1_AXIS_NO] = m_cParam.HOME_ACC[2];
		m_GgMotion.m_dHomeVel[Z2_AXIS_NO] = m_cParam.HOME_VEL[2];
		m_GgMotion.m_dHomeAcc[Z2_AXIS_NO] = m_cParam.HOME_ACC[2];
		if (m_bAutoThreadAlive)
			bSuccess = StartAuto(FALSE);

		if (bSuccess)
		{
			CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
			pFrame->ShowHomeProcessDlg();

			//		theApp.m_GgMotion.LoadConfig(theApp.m_cParam.m_szCurrentFolder + _T("GTS_TCV初始.cfg"));
			ResetEvent(m_hStopRun);
			pThread = AfxBeginThread(HomeThread, (LPVOID)nMode);
			if (!pThread)
			{
				ErrorMsg = _T("警告：启动复位失败！\n");
				AddedErrorMsg(ErrorMsg);
				bSuccess = FALSE;
			}
			if (nMode == 0)
				StartSlaveThread(SLAVE_TASK_CLEANUP, 0);
		}
	}
	return bSuccess;
}

void CMainApp::HomeProcess()
{
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	m_bHomeThreadAlive = XY_HOMING | R_HOMING | (m_cParam.nEnableCylinder ? (FLIP_LHOMING | FLIP_RHOMING) : 0);
	m_nIsHomeEnd = 0;
	m_nCurrentRunMode = m_bHomeThreadAlive;
	BYTE dir = m_cParam.nHomeDir;
	BYTE Flip_First(0);
	int nResult(1);
	int nBallExisted = GetN2PressHs() >= m_cParam.vSprayChanel.at(0).nPressureExt ? 1 : 0;
	//先Z
	BYTE nAx = (1 << Z1_AXIS_NO) | (1 << Z2_AXIS_NO);
	HWND hWnd = pFrame->m_pHomeProcessDlg->m_hWnd;
	// 	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0, 0);

	for (BYTE i = 0; i < 6; i++)
		m_GgMotion.SoftLimitConfig(AXIS_X + i, FALSE);
	m_GgMotion.SoftLimitConfig(DISC_AXIS_NO, FALSE);
	::PostMessage(hWnd, WM_USER_HOMING, 0, 0);
	if (m_cParam.nEnableCylinder)
	{
		if ((GetDockSts(0) == -1) || (GetDockSts(1) == -1))
		{
			Flip_First = 1;
			CString strMsg;
			AddedProcessMsg(LOG_INFO, _T("有翻转台处未知状态..."));

			if (m_GgMotion.AxisGoLimit(nAx, dir))
			{
				AddedErrorMsg(_T("Z轴停留负极限位失败"));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			BYTE nRet = FlipHomeProcess(3);
			if (nRet)
			{
				switch (nRet)
				{
				case 1:
					strMsg = _T("左工位翻转回零失败!请停机检查...");
					break;
				case 2:
					strMsg = _T("右工位翻转回零失败!请停机检查...");
					break;
				case 3:
					strMsg = _T("两工位翻转回零失败!请停机检查...");
					break;
				}
				AddedErrorMsg(strMsg);
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
		}
	}
	pFrame->m_nHomingAx = 0x3F | DISC_AXIS_INDIC | ((m_cParam.nEnableCylinder && !Flip_First) ? (FLIP_LAXIS_INDIC | FLIP_RAXIS_INDIC) : 0);
	nResult = m_GgMotion.AxisComplexHome(nAx, dir);
	if (!nResult)
	{
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);
		nAx = (1 << X1_AXIS_NO) | (1 << X2_AXIS_NO) | (1 << Y1_AXIS_NO) | (1 << Y2_AXIS_NO);
		switch (m_cParam.nStagesHomeMode)
		{
		case 1:
			nResult = m_GgMotion.AxisComplexHomeByLimit(nAx, dir);
			break;
		case 2:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_LIMIT);
			break;
		case 3:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_HOME);
			break;
		default:
			nResult = m_GgMotion.AxisComplexHome(nAx, dir);
			break;
		}

		if (!nResult)
		{
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);
			m_nIsHomeEnd |= 1;
			m_bHomeThreadAlive &= 0x0e;
			m_nCurrentRunMode &= 0x0e;
			if (!GoLoadPosition(0))
			{
				AddedErrorMsg(_T("左工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			if (!GoLoadPosition(1))
			{
				AddedErrorMsg(_T("右工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}

			if (m_cParam.nEnableCylinder && !Flip_First)
			{
				ResetEvent(m_hFlipHomeEvent[0]);
				ResetEvent(m_hFlipHomeEvent[1]);
				thread x([=]() {
					theApp.FlipHomeProcess(3);
					});
				x.detach();
			}
			if (m_cParam.nSkipBond)
				m_cParam.nSkipBond = 0;
			else
				nResult = m_GgMotion.AxisHomeMid(DISC_AXIS_NO, 0x01, m_cParam.nDiskHomeMode);
			if (!nResult)
			{
				m_nIsHomeEnd |= 0x02;
				m_bFirstBall = 1;
			}
			else if (hWnd)
				::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)0x10 | DISC_AXIS_NO, -1);
			if (nBallExisted) m_nAutoCleanTimes = 0;
			for (BYTE i = 0; i < 6; i++)
				m_GgMotion.SoftLimitConfig(AXIS_X + i, TRUE, m_cParam.dSoftLimit[i][1], m_cParam.dSoftLimit[i][0]);
		}
		else
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);
	}
	else
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);

	if (m_cParam.nEnableCylinder && !Flip_First)
	{
		if (WAIT_TIMEOUT == ::WaitForMultipleObjects(2, m_hFlipHomeEvent, TRUE, m_cParam.nFlipHomeOverTime * 1000))
		{
			AddedErrorMsg(_T("警告：等待翻转回零超时！"));
			SetEvent(m_hStopRun);
		}
	}
	Sleep(1000);
	m_bHomeThreadAlive = FALSE;
	m_nCurrentRunMode = 0;
	::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
}

UINT _cdecl CMainApp::HomeThread(LPVOID lpParam)
{
	UINT nType = (UINT)lpParam;
	double doffset = 0;
	switch (nType)
	{
	case 0:
		doffset = theApp.m_GgMotion.m_dAxisCurPos[DISC_AXIS] - floor(theApp.m_GgMotion.m_dAxisCurPos[DISC_AXIS]);
		if (!(theApp.m_nIsHomeEnd >> 1) || (doffset > 0.01))
		{
			theApp.HomeProcess();
			break;
		}
	case 1:
		theApp.XYHomeProcess();
		break;
	case 2:
		theApp.DiscHomeProcess();
		break;
	case 3:
		theApp.FlipHomeProcess(3, 1);
		break;
	}
	return 0;
}

void CMainApp::AutoHomeProcess()
{
	ResetEvent(m_hStopRun);
	m_GgMotion.m_dHomeVel[X1_AXIS_NO] = m_cParam.HOME_VEL[0];
	m_GgMotion.m_dHomeAcc[X1_AXIS_NO] = m_cParam.HOME_ACC[0];
	m_GgMotion.m_dHomeVel[X2_AXIS_NO] = m_cParam.HOME_VEL[0];
	m_GgMotion.m_dHomeAcc[X2_AXIS_NO] = m_cParam.HOME_ACC[0];
	m_GgMotion.m_dHomeVel[Y1_AXIS_NO] = m_cParam.HOME_VEL[1];
	m_GgMotion.m_dHomeAcc[Y1_AXIS_NO] = m_cParam.HOME_ACC[1];
	m_GgMotion.m_dHomeVel[Y2_AXIS_NO] = m_cParam.HOME_VEL[1];
	m_GgMotion.m_dHomeAcc[Y2_AXIS_NO] = m_cParam.HOME_ACC[1];
	m_GgMotion.m_dHomeVel[Z1_AXIS_NO] = m_cParam.HOME_VEL[2];
	m_GgMotion.m_dHomeAcc[Z1_AXIS_NO] = m_cParam.HOME_ACC[2];
	m_GgMotion.m_dHomeVel[Z2_AXIS_NO] = m_cParam.HOME_VEL[2];
	m_GgMotion.m_dHomeAcc[Z2_AXIS_NO] = m_cParam.HOME_ACC[2];
	
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	pFrame->ShowHomeProcessDlg();
	m_bHomeThreadAlive = XY_HOMING | R_HOMING | (m_cParam.nEnableCylinder ? (FLIP_LHOMING | FLIP_RHOMING) : 0);
	m_nIsHomeEnd = 0;
	m_nCurrentRunMode = m_bHomeThreadAlive;
	BYTE dir = m_cParam.nHomeDir;
	BYTE Flip_First(0);
	int nResult(1);
	int nBallExisted = GetN2PressHs() >= m_cParam.vSprayChanel.at(0).nPressureExt ? 1 : 0;
	//先Z
	BYTE nAx = (1 << Z1_AXIS_NO) | (1 << Z2_AXIS_NO);
	HWND hWnd = pFrame->m_pHomeProcessDlg->m_hWnd;
	// 	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0, 0);

	for (BYTE i = 0; i < 6; i++)
		m_GgMotion.SoftLimitConfig(AXIS_X + i, FALSE);
	m_GgMotion.SoftLimitConfig(DISC_AXIS_NO, FALSE);
	::PostMessage(hWnd, WM_USER_HOMING, 0, 0);
	
	if (m_cParam.nEnableCylinder)
	{
		if ((GetDockSts(0) == -1) || (GetDockSts(1) == -1))
		{
			Flip_First = 1;
			CString strMsg;
			AddedProcessMsg(LOG_INFO, _T("有翻转台处未知状态..."));

			if (m_GgMotion.AxisGoLimit(nAx, dir))
			{
				AddedErrorMsg(_T("Z轴停留负极限位失败"));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			BYTE nRet = FlipHomeProcess(3);
			if (nRet)
			{
				switch (nRet)
				{
				case 1:
					strMsg = _T("左工位翻转回零失败!请停机检查...");
					break;
				case 2:
					strMsg = _T("右工位翻转回零失败!请停机检查...");
					break;
				case 3:
					strMsg = _T("两工位翻转回零失败!请停机检查...");
					break;
				}
				AddedErrorMsg(strMsg);
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
		}
	}
	pFrame->m_nHomingAx = 0x3F | DISC_AXIS_INDIC | ((m_cParam.nEnableCylinder && !Flip_First) ? (FLIP_LAXIS_INDIC | FLIP_RAXIS_INDIC) : 0);
	nResult = m_GgMotion.AxisComplexHome(nAx, dir);
	if (!nResult)
	{
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);
		nAx = (1 << X1_AXIS_NO) | (1 << X2_AXIS_NO) | (1 << Y1_AXIS_NO) | (1 << Y2_AXIS_NO);
		switch (m_cParam.nStagesHomeMode)
		{
		case 1:
			nResult = m_GgMotion.AxisComplexHomeByLimit(nAx, dir);
			break;
		case 2:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_LIMIT);
			break;
		case 3:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_HOME);
			break;
		default:
			nResult = m_GgMotion.AxisComplexHome(nAx, dir);
			break;
		}

		if (!nResult)
		{
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);
			m_nIsHomeEnd |= 1;
			m_bHomeThreadAlive &= 0x0e;
			m_nCurrentRunMode &= 0x0e;
			if (!GoLoadPosition(0))
			{
				AddedErrorMsg(_T("左工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				//::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				//return;
				goto End;
			}
			if (!GoLoadPosition(1))
			{
				AddedErrorMsg(_T("右工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				//::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				//return;
				goto End;
			}

			if (m_cParam.nEnableCylinder && !Flip_First)
			{
				ResetEvent(m_hFlipHomeEvent[0]);
				ResetEvent(m_hFlipHomeEvent[1]);
				thread x([=]() {
					theApp.FlipHomeProcess(3);
					});
				x.detach();
			}
			if (m_cParam.nSkipBond)
				m_cParam.nSkipBond = 0;
			else
				nResult = m_GgMotion.AxisHomeMid(DISC_AXIS_NO, 0x01, m_cParam.nDiskHomeMode);
			if (!nResult)
			{
				m_nIsHomeEnd |= 0x02;
				m_bFirstBall = 1;
			}
			else if (hWnd)
				::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)0x10 | DISC_AXIS_NO, -1);
			if (nBallExisted) m_nAutoCleanTimes = 0;
			for (BYTE i = 0; i < 6; i++)
				m_GgMotion.SoftLimitConfig(AXIS_X + i, TRUE, m_cParam.dSoftLimit[i][1], m_cParam.dSoftLimit[i][0]);
		}
		else
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);
	}
	else
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);

	if (m_cParam.nEnableCylinder && !Flip_First)
	{
		if (WAIT_TIMEOUT == ::WaitForMultipleObjects(2, m_hFlipHomeEvent, TRUE, m_cParam.nFlipHomeOverTime * 1000))
		{
			AddedErrorMsg(_T("警告：等待翻转回零超时！"));
			SetEvent(m_hStopRun);
		}
	}
	//Sleep(1000);
	m_bHomeThreadAlive = FALSE;
	m_nCurrentRunMode = 0;
	//::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
End:
	pFrame->ShowHomeProcessDlg(0);
	if (nResult)
		AddedProcessMsg(LOG_WARN, _T("回零流程结束"));
	else
		AddedProcessMsg(LOG_INFO, _T("回零成功完成"));
}

void CMainApp::XYHomeProcess()
{
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	m_bHomeThreadAlive |= XY_HOMING;
	m_nCurrentRunMode |= XY_HOMING;
	m_nIsHomeEnd &= 0x0e;
	BYTE Flip_First(0);
	BYTE dir = m_cParam.nHomeDir;
	BYTE nAx = (1 << Z1_AXIS_NO) | (1 << Z2_AXIS_NO);
	int nResult(1);
	HWND hWnd = pFrame->m_pHomeProcessDlg->m_hWnd;
	//	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0, 0);

	for (BYTE i = 0; i < 6; i++)
		m_GgMotion.SoftLimitConfig(AXIS_X + i, FALSE);
	::PostMessage(hWnd, WM_USER_HOMING, 0, 0);
	if (m_cParam.nEnableCylinder)
	{
		if ((GetDockSts(0) == -1) || (GetDockSts(1) == -1))
		{
			Flip_First = 1;
			CString strMsg;
			AddedProcessMsg(LOG_INFO, _T("有翻转台处未知状态..."));

			if (m_GgMotion.AxisGoLimit(nAx, dir))
			{
				AddedErrorMsg(_T("Z轴停留负极限位失败"));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			BYTE nRet = FlipHomeProcess(3);
			if (nRet)
			{
				switch (nRet)
				{
				case 1:
					strMsg = _T("左工位翻转回零失败!请停机检查...");
					break;
				case 2:
					strMsg = _T("右工位翻转回零失败!请停机检查...");
					break;
				case 3:
					strMsg = _T("两工位翻转回零失败!请停机检查...");
					break;
				}
				AddedErrorMsg(strMsg);
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
		}
	}

	pFrame->m_nHomingAx |= 0x3f | ((m_cParam.nEnableCylinder && !Flip_First) ? (FLIP_LAXIS_INDIC | FLIP_RAXIS_INDIC) : 0);
	nResult = m_GgMotion.AxisComplexHome(nAx, dir);
	if (!nResult)
	{
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);

		nAx = (1 << X1_AXIS_NO) | (1 << X2_AXIS_NO) | (1 << Y1_AXIS_NO) | (1 << Y2_AXIS_NO);
		switch (m_cParam.nStagesHomeMode)
		{
		case 1:
			nResult = m_GgMotion.AxisComplexHomeByLimit(nAx, dir);
			break;
		case 2:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_LIMIT);
			break;
		case 3:
			nResult = m_GgMotion.AxisHome(nAx, dir, 0xff, HOME_MODE_HOME);
			break;
		default:
			nResult = m_GgMotion.AxisComplexHome(nAx, dir);
			break;
		}

		if (!nResult)
		{
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 1);
			m_nIsHomeEnd |= 1;
			for (BYTE i = 0; i < 6; i++)
				m_GgMotion.SoftLimitConfig(AXIS_X + i, TRUE, m_cParam.dSoftLimit[i][1], m_cParam.dSoftLimit[i][0]);
			if (!GoLoadPosition(0))
			{
				AddedErrorMsg(_T("左工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			if (!GoLoadPosition(1))
			{
				AddedErrorMsg(_T("右工位走上料位失败!请检查..."));
				m_bHomeThreadAlive = FALSE;
				m_nCurrentRunMode = 0;
				::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
				return;
			}
			if (m_cParam.nEnableCylinder && !Flip_First)
			{
				FlipHomeProcess(3);
			}

		}
		else
			::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);
	}
	else
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)nAx, 0);
	Sleep(1000);
	m_bHomeThreadAlive &= 0x0e;
	m_nCurrentRunMode &= 0x0e;
	::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0x0ff, nResult);
}

void CMainApp::DiscHomeProcess()
{
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	m_nCurrentRunMode |= R_HOMING;
	m_bHomeThreadAlive |= R_HOMING;
	m_nIsHomeEnd &= 0x0d;
	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0x00, 0);
	BYTE dir = 0x01;
	int nResult(1);
	int nBallExisted = GetN2PressHs() >= m_cParam.vSprayChanel.at(0).nPressureExt ? 1 : 0;
	HWND hWnd = NULL;
	if (pFrame->m_pHomeProcessDlg)
		hWnd = pFrame->m_pHomeProcessDlg->m_hWnd;

	m_GgMotion.SoftLimitConfig(DISC_AXIS_NO, FALSE);
	if (hWnd)
		::PostMessage(hWnd, WM_USER_HOMING, 0, 0);
	pFrame->m_nHomingAx |= DISC_AXIS_INDIC;
	nResult = m_GgMotion.AxisHomeMid(DISC_AXIS_NO, dir, m_cParam.nDiskHomeMode);
	if (!nResult)
	{
		m_nIsHomeEnd |= R_HOMING;
		m_bFirstBall = 1;
		SetBallAlarm(FALSE);

	}
	else if (hWnd)
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)0x10 | DISC_AXIS_NO, -1);
	if (nBallExisted) m_nAutoCleanTimes = 0;
	Sleep(1000);
	m_bHomeThreadAlive &= 0x0d;
	m_nCurrentRunMode &= ~R_HOMING;
	::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
}

BOOL CMainApp::FlipHomeProcess(BYTE nWp, BYTE bType)
{
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	CString strMsg;
	if (!m_bAutoThreadAlive)
		ResetEvent(m_hStopRun);
	switch (nWp)
	{
	case 1:
		m_nCurrentRunMode |= FLIP_LHOMING;
		m_bHomeThreadAlive |= FLIP_LHOMING;
		m_nIsHomeEnd &= 0x0B;
		pFrame->m_nHomingAx |= FLIP_LAXIS_INDIC;
		break;
	case 2:
		m_nCurrentRunMode |= FLIP_RHOMING;
		m_bHomeThreadAlive |= FLIP_RHOMING;
		m_nIsHomeEnd &= 0x07;
		pFrame->m_nHomingAx |= FLIP_RAXIS_INDIC;
		break;
	default:
		nWp = 3;
		m_nCurrentRunMode |= FLIP_LHOMING | FLIP_RHOMING;
		m_bHomeThreadAlive |= m_nCurrentRunMode;
		m_nIsHomeEnd &= 0x03;
		pFrame->m_nHomingAx |= FLIP_RAXIS_INDIC | FLIP_LAXIS_INDIC;
		break;
	}
	// 	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0x00, 0);
	int nResult(nWp);
	HWND hWnd = NULL;
	if (pFrame->m_pHomeProcessDlg)
		hWnd = pFrame->m_pHomeProcessDlg->m_hWnd;
	if (hWnd)
		::PostMessage(hWnd, WM_USER_HOMING, 0, 0);
	for (BYTE i = 0; i < 2; i++)
	{
		if ((nWp >> i) & 0x01)
		{
			m_GgMotion.SetInputEvent(m_cParam.In_Home[i], FALSE);
			m_GgMotion.SetOutput(m_cParam.Ou_Home[i] + 1, TRUE, 250, MC_GPO);
			strMsg.Format(_T("%c旋转触发回零！"), m_szWorkerName[i]);
			AddedProcessMsg(LOG_INFO, strMsg);
			ResetEvent(m_hFlipHomeEvent[i]);
			Sleep(250);
		}
	}
	std::chrono::steady_clock::time_point t = std::chrono::steady_clock::now() + std::chrono::seconds(m_cParam.nFlipHomeOverTime);
	do
	{
		for (BYTE i = 0; i < 2; i++)
		{
			if ((nResult >> i) & 0x01)
			{
				if (m_GgMotion.WaitInputSignal(m_cParam.In_Home[i], TRUE))
				{
					strMsg.Format(_T("%c旋转回零成功！"), m_szWorkerName[i]);
					AddedProcessMsg(LOG_INFO, strMsg);
					m_nIsHomeEnd |= i ? FLIP_RHOMING : FLIP_LHOMING;
					nResult ^= 1 << i;
					m_tAutoHome[i] = std::chrono::steady_clock::now();
					SetEvent(m_hFlipHomeEvent[i]);
				}
				else if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 50))
					break;
			}
		}
		if (!nResult)break;
		if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hStopRun, 0))
			break;
	} while (std::chrono::steady_clock::now() < t);


	if (nResult && hWnd)
		::PostMessage(hWnd, WM_USER_HOMING, (WPARAM)0x10 | 8, -1);
	switch (nWp)
	{
	case 1:
		m_nCurrentRunMode &= ~FLIP_LHOMING;
		break;
	case 2:
		m_nCurrentRunMode &= ~FLIP_RHOMING;
		break;
	default:
		m_nCurrentRunMode &= ~(FLIP_LHOMING | FLIP_RHOMING);
		break;
	}
	m_bHomeThreadAlive &= m_nCurrentRunMode;
	if (bType)
	{
		Sleep(1000);
		::PostMessage(pFrame->m_hWnd, WM_USER_HOMED, (WPARAM)0xff, nResult);
	}
	return nResult;
}

int CMainApp::StartUpProcess()
{
	InitHardware();
	//加载文件
	SetHardWareRun();
	CStartUpDlg::AddMsg(_T(""));
	SetEvent(m_hStartUpEvent);
	::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0xe1, 0);
	return 0;
}

UINT _cdecl CMainApp::StartUpThread(LPVOID lpParam)
{
	return theApp.StartUpProcess();
}

void CMainApp::CreateProcessDlg(BOOL bShow, UINT nCmd)
{
	if (bShow)
	{
		if (!m_pProcessingDlg)
			m_pProcessingDlg = new CProcessingDlg;
		if (m_pProcessingDlg->GetSafeHwnd() == NULL)
		{
			m_pProcessingDlg->Create(CProcessingDlg::IDD);
		}
		m_pProcessingDlg->ShowWindow(SW_SHOW);
		m_pProcessingDlg->PostMessage(WM_USER_PROCESS_MESSAGE, nCmd);
	}
	else
	{
		if (m_pProcessingDlg)
			::PostMessage(m_pProcessingDlg->GetSafeHwnd(), WM_CLOSE, 0, 0);
	}
}

void CMainApp::ShowProcessDlg(BOOL bShow, UINT nCmd)
{
	::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x0e2, (bShow << 4) | nCmd);
}

BOOL CMainApp::Init_Check()
{
	BOOL bReleaseApp(TRUE);
	PROCESSENTRY32 pp = { 0 };
	if (!m_cParam.InitializeContext())
	{
		AfxMessageBox(_T("初始化读本目录下配置文件失败，已生成初始化参数!"));
	}
	CString str = m_cParam.m_szCurrentFolder + _T("\\更新日志.txt");
	CCommon::ReleaseRes(str, IDR_TXT_VERSION, _T("txt"));
	if (m_cParam.nVersion ^ MY_VERSION)
	{
		m_cParam.nVersion = MY_VERSION;
		ShellExecute(NULL, _T("open"), str, NULL, NULL, SW_SHOWNORMAL);
	}
	str = m_cParam.m_szCurrentFolder + _T("7za.dll");
	if (!m_cParam.IsFileExisted(str))
		CCommon::ReleaseRes(str, IDR_DLL_7ZA, _T("DLL"));
	str = m_cParam.m_szCurrentFolder + _T("Res.bin");
	if (!m_cParam.IsFileExisted(str))
	{
		str = m_cParam.m_szCurrentFolder + _T("temp.7z");
		bReleaseApp = CCommon::ReleaseRes(str, IDR_GIF_HOME, _T("ZIP"));
		if (m_cParam.IsFileExisted(str))
		{
			try {
				Bit7zLibrary lib{ L"7za.dll" };
				BitExtractor extractor{ lib, BitFormat::SevenZip };

				std::wstring path;
				path = m_cParam.m_szCurrentFolder;
				extractor.extract(path + L"temp.7z", path); //extracting a simple archive
			}
			catch (const BitException& ex) {
				//do something with ex.what()...
				CStringA str;
				str = ex.what();
				MessageBoxA(0, str, "", MB_OK);
			}
		}
	}
	return TRUE;
}

BOOL CMainApp::LoadPrj(CString Info)
{
	BOOL bUpdate(TRUE);
	if (Info == _T(""))
	{
		Info = m_strCurPrj;
	}
	if (Info == _T(""))
	{
		AfxMessageBox(_T("方案名为空"));
		return FALSE;
	}
	if (m_bIsHikLoading)
	{
		CMyMessageBox dlg(_T("视觉方案尚未加载完成，请稍后再操作..."), _T("重要提示"), MB_OK, 5);
		dlg.DoModal();
		return FALSE;
	}

	if (Info != m_cParam.DefaultProjectName)
		bUpdate = TRUE;
	CDABMDoc* pDoc = (CDABMDoc*)((CFrameWnd*)AfxGetMainWnd())->GetActiveDocument();
	if (!m_cParam.LoadPrjData(Info, TRUE))
	{
		AfxMessageBox(_T("读取配置PRJ文件失败"));
		return FALSE;
	}
	CMainFrame* pFrame = (CMainFrame*)(m_pMainWnd);
	pFrame->m_pMidView->EnableImageViewBasicInfo(TRUE);
	if (!pDoc->OnOpenDocument(m_cParam.DefaultProjectFolder + m_cParam.DefaultProjectName + _T(".mdata")))
	{
		AfxMessageBox(_T("读取流程mdata文件失败"));
	}
	if (bUpdate) {
		::PostMessage(m_pMainWnd->GetSafeHwnd(), WM_USER_UPDATEUI, 3, 0);
		m_strCurPrj = Info;
	}
	RunHik();

	/*
		if (m_mapNetServer[0])
			m_mapNetServer[0]->SendDevMsg(0, _T("方案:")+Info, CP_UTF8);
	*/
	return TRUE;
}

BOOL CMainApp::RunHik(CString Info, BOOL bShow)
{
	if (Info == _T(""))
		Info = m_strCurPrj;
	if (Info == _T(""))
	{
		AfxMessageBox(_T("方案名为空"));
		return FALSE;
	}
	if (m_bIsHikLoading)
	{
		CMyMessageBox dlg(_T("视觉方案尚未加载完成，请稍后再操作..."), _T("重要提示"), MB_OK, 5);
		dlg.DoModal();
		return FALSE;
	}

	CString str;
	// 	str.Format(_T("%s%s\\"), m_cParam.m_szCurrentFolder, lpszFileName);
	str = m_cParam.m_szCurrentSol;
	if ((int)ShellExecute(NULL, _T("open"), str, NULL, NULL, SW_SHOWNORMAL) < 32)
	{
		AfxMessageBox(_T("视觉方案文件不存在或者路径不对!"));
		return FALSE;
	}
	m_bIsHikLoading = TRUE;
	thread x([=](BOOL bAc) {
		WaitForSingleObject(m_hCloseRun, 6000);
		ShowHikWnd(bAc);
		}, bShow);
	x.detach();
	return TRUE;
}

BOOL CMainApp::SaveHik(CString Info)
{
	return TRUE;
	if (Info == _T(""))
	{
		Info = m_cParam.m_szCurrentSol;
	}
	if (Info == _T(""))
	{
		AfxMessageBox(_T("方案路径为空"));
		return FALSE;
	}
	CString    cstraFilePath(CT2W(Info, CP_UTF8));
	if (m_mapNetServer[0])
		m_mapNetServer[0]->SendDevMsg(0, _T("Save:") + cstraFilePath);

	return TRUE;
}

void CMainApp::ShowHikWnd(BOOL bShow)
{
	// TODO:  在此添加控件通知处理程序代码
	static BOOL bHandle(FALSE);
	if (bHandle) return;
	bHandle = 1;
	BYTE nOvertime = 11;
	WINDOWINFO m_WinInfo;
	m_WinInfo.cbSize = sizeof(WINDOWINFO);
	CString str;
	auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
	//	AddedProcessMsg(LOG_TRACE, _T("查找视觉软件窗口..."));
	while (nOvertime && !pWndPrev) {
		if (WAIT_OBJECT_0 == WaitForSingleObject(m_hCloseRun, 1000)) return;
		nOvertime--;
		pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));
	}
	if (!pWndPrev)
		pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("VisionMaster"));//
	if (pWndPrev)
	{
		//		AddedProcessMsg(LOG_TRACE, _T("找到视觉软件窗口..."));
		if (!bShow)
		{
			nOvertime = 11;
			while (nOvertime-- && m_bIsHikLoading) {
				if (WAIT_OBJECT_0 == WaitForSingleObject(m_hCloseRun, 1000)) return;
			}
			pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));
			if (::IsWindowVisible(pWndPrev))
				::SetWindowPos(pWndPrev, HWND_BOTTOM, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
			//			AddedProcessMsg(LOG_TRACE, _T("后台化视觉软件"));
		}
		else if (!::IsWindowVisible(pWndPrev))
		{
			::SetWindowPos(pWndPrev, HWND_TOPMOST, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
			::PostMessage(pWndPrev, WM_SIZE, 0, 0);
		}
	}
	else
	{
		m_bIsHikLoading = FALSE;
		AddedErrorMsg(_T("视觉软件服务未成功启动!"));
	}
	bHandle = 0;
}

BOOL CMainApp::SetHikLight(BYTE nindex, BYTE nvalue)
{
	CString str;
	str.Format(_T("SetGlobalValue:Light%d=%d"), nindex, nvalue);
	if (m_mapNetServer[0])
		m_mapNetServer[0]->SendDevMsg(0, str, CP_UTF8);
	return TRUE;
}

BOOL CMainApp::StartPolling()
{
	BOOL bSuccess(TRUE);
	CWinThread* pThread(NULL);
	if (!m_bPollingAlive)
	{
		ResetEvent(m_hPollingStop);
		if (!(pThread = AfxBeginThread(PollingThread, (LPVOID)this)))
			return FALSE;
		OutputDebugString(_T("启动轮询监控\n"));
	}
	return TRUE;
}

BOOL CMainApp::StartBallingWork()
{
	BOOL bSuccess(TRUE);
	CWinThread* pThread(NULL);
	if (!(pThread = AfxBeginThread(BallThread, (LPVOID)this)))
		return FALSE;
	OutputDebugString(_T("启动锡球焊工作线程\n"));
	return TRUE;
}

BOOL CMainApp::PollingHandle()
{
	static long llast(0);
	BYTE bPopAlarm = 0;
#ifdef USE_CAN
	CString ErrorMsg(_T(""));
	BOOL bSuccess(FALSE);
	static BYTE nDisConnect = 0;
	bSuccess = m_LaserCtrl.GetStatus(CMyCan::SEND_WAIT);
	if (bSuccess == -3)
	{
		ErrorMsg = _T("激光控制器轮询状态超时");
	}
	else if (bSuccess)
	{
		ErrorMsg = _T("激光控制器通讯轮询异常");
	}
	bSuccess = !bSuccess;
	if (bSuccess)
	{
		if (nDisConnect >= 5)
		{
			nDisConnect = 0;
			bSuccess = m_LaserCtrl.SetlaserEnable(TRUE, CMyCan::SEND_WAIT);
			if (bSuccess == -3)
			{
				ErrorMsg = _T("执行激光使能超时");
			}
			else if (bSuccess)
				ErrorMsg = _T("执行激光使能通讯异常");
			else
				ErrorMsg = _T("激光控制通讯恢复");
			bSuccess = !bSuccess;
		}

	}
	else
	{
		if (nDisConnect < 5)
			nDisConnect++;
	}
	if ((!bSuccess || (m_LaserCtrl.m_ldpCur.nStatus == 0x5A)) && !(m_nBallAlarm & 0x10))
	{
		m_nBallAlarm |= 0x10;
		bPopAlarm = 1;
	}
	else if ((bSuccess && (m_LaserCtrl.m_ldpCur.nStatus != 0x5A)) && (m_nBallAlarm & 0x10))
	{
		m_nBallAlarm &= 0xEF;
		bPopAlarm = 1;
	}

	if (!ErrorMsg.IsEmpty())
		AddedProcessMsg(ErrorMsg);
#endif
	short sN2Value[8] = { 0 };
	m_GgMotion.GetAD(1, sN2Value, 8);
	sN2Value[m_cParam.In_AD_N2 - 1] *= 0.381476;
	sN2Value[m_cParam.In_AD_N2Diff - 1] *= 0.381476;
#ifdef _DEBUG
	sN2Value[m_cParam.In_AD_N2Diff - 1] = CCommon::randf(2500, 5214);
#endif
	m_sN2Value = sN2Value[m_cParam.In_AD_N2Diff - 1];
	long lcur = Observe(sN2Value[m_cParam.In_AD_N2Diff - 1], m_nTick.fetch_and(0));
	if (lcur && (lcur - llast) < 500)
		return 1;
	llast = lcur;

	//	sN2Value[m_cParam.In_AD_LaserAlarm - 1] *= 3.814755474174105;
	if (m_cParam.nLaserType == 1)
	{
		if (sN2Value[m_cParam.In_AD_LaserReady - 1] < m_cParam.nValLow)
		{
			m_nIsLaserReady = FALSE;
		}
		else
		{
			m_nIsLaserReady = TRUE;
		}
		if ((sN2Value[m_cParam.In_AD_LaserAlarm - 1] > m_cParam.nValLow) && !(m_nBallAlarm & 0x10))
		{
			m_nBallAlarm |= 0x10;
			bPopAlarm = 1;
		}
	}
	if (bPopAlarm)
		SetBallAlarm();

	::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x05, (((int)sN2Value[m_cParam.In_AD_N2 - 1]) << 16) | m_sN2Value);
	return 1;
}

UINT _cdecl CMainApp::PollingThread(LPVOID lpParam)
{
	CString ErrorMsg;
	BOOL bSuccess(TRUE);
	theApp.m_bPollingAlive = TRUE;
	Sleep(1000);
#ifdef USE_CAN
	bSuccess = theApp.m_LaserCtrl.GetVersion(CMyCan::WAIT_SEND);
	if (!bSuccess)
	{
		ResetEvent(theApp.m_LaserCtrl.m_hRecvEvent);
		if (::WaitForSingleObject(theApp.m_LaserCtrl.m_hRecvEvent, 500) == WAIT_OBJECT_0)
			ErrorMsg.Format(_T("激光控制器版本：%C"), theApp.m_LaserCtrl.m_ldpCur.nVersion);
		else
			ErrorMsg = _T("激光控制器版本获取超时");
	}
	else if (bSuccess != -3)
	{
		ErrorMsg = _T("激光控制器通讯异常");
	}
	else
		ErrorMsg = _T("执行获取激光控制器版本超时");
	theApp.AddedProcessMsg(ErrorMsg);
#endif
	HANDLE hEvent[2] = { theApp.m_hPollingStop,theApp.m_hAggressiveEvent };
	DWORD dEvent(0);
	while (bSuccess)
	{
		dEvent = ::WaitForMultipleObjects(2, hEvent, FALSE, 500);
		switch (dEvent)
		{
		case 1:
			theApp.PollingHandle();
			::WaitForSingleObject(theApp.m_hPollingStop, 5);
			break;
		case WAIT_TIMEOUT:
			theApp.PollingHandle();
			break;
		default:
		case 0:
			bSuccess = FALSE;
			break;
		}
	}
	theApp.m_GgMotion.SetDA(theApp.m_cParam.Ou_DA_Laser, 0);

	theApp.m_bPollingAlive = FALSE;
	OutputDebugString(_T("停止轮询\n"));
	return 0;
}

BOOL CMainApp::SetHardWareRun()
{
	m_GgMotion.SetDA(m_cParam.Ou_DA_N2, m_cParam.m_PrjCfg.nSupplyN2 * 0.01);
	m_GgMotion.SetOutput(m_cParam.Ou_Emv_N2 + 1, 1);
	m_GgMotion.SetOutput(m_cParam.Ou_LaserEnable + 1, 1);
#ifdef USE_CAN
	CString ErrorMsg(_T(""));
	BOOL bSuccess(FALSE);
	bSuccess = m_LaserCtrl.SetlaserEnable(TRUE, CMyCan::WAIT_SEND);
	if (bSuccess == -3)
	{
		ErrorMsg = _T("执行激光使能超时");
	}
	else if (bSuccess)
		ErrorMsg = _T("执行激光使能通讯异常");
	if (!ErrorMsg.IsEmpty())
		AddedProcessMsg(ErrorMsg);
#endif
	StartPolling();
	StartBallingWork();

	StartVision();
	if (m_cParam.nEnableSafetyDev & 0x1)
		EnableSaftyDev(0, TRUE);
	if (m_cParam.nEnableSafetyDev & 0x20)
		EnableSaftyDev(5, TRUE);

	return 0;
}

BOOL CMainApp::AddBuffImage(int camid, BYTE* pData, MV_FRAME_OUT_INFO_EX* pFrameInfo)
{
	static UINT nlaststs = 0;
	static UINT nlast = 0;
	BOOL bRise(FALSE);
	BOOL bSuccess(FALSE);
	if (nlaststs ^ pFrameInfo->nTriggerIndex)
		bRise = TRUE;
	nlaststs = pFrameInfo->nTriggerIndex;
	UINT ncur = pFrameInfo->nHostTimeStamp & 0xFFFFFFFF;

	return bSuccess;
}

void CMainApp::WriteCsv()
{
	CTime time = CTime::GetCurrentTime();
	CString strMsg = time.Format(_T("%H时调试气压数据.csv"));
	g_Logger.SetCurCsvName(strMsg);

	CString strData = _T("");
	CString strItem;
	CStringArray  mapLableName;
	mapLableName.InsertAt(0, _T("未定义"), 9);
	mapLableName.SetAt(TAG_IDLE, _T(""));
	mapLableName.SetAt(TAG_BALL_SUPPLY, _T("开始送球:"));
	mapLableName.SetAt(TAG_BALL_INCHECK, _T("供球检查:"));
	mapLableName.SetAt(TAG_BALL_INCHECK_DONE, _T("供球检查结束:"));
	mapLableName.SetAt(TAG_LASER_TRI, _T("出光:"));
	mapLableName.SetAt(TAG_BALL_OUTCHECK, _T("检测堵球:"));
	mapLableName.SetAt(TAG_BALL_OUTCHECK_DONE, _T("检测堵球结束:"));
	mapLableName.SetAt(TAG_ENDCHECK_DONE, _T("完成:"));
	mapLableName.SetAt(TAG_ENDCHECK_DONE + 1, _T("未知"));
	MyLabel ml;
	// 	SYSTEMTIME st;
	// 	FILETIME ft = { 0 };
	// 	ULARGE_INTEGER    _tTime;
	while (m_ObsData.try_dequeue(ml)) {
		if (ml.nMark > TAG_ENDCHECK_DONE)
			ml.nMark = TAG_ENDCHECK_DONE + 1;
		// 		FileTimeToLocalFileTime(&ft, &ft);
		// 		FileTimeToSystemTime(&ft, &st);
		strItem.Format(_T("%d,%d,%s\n"), ml.x, ml.y, mapLableName.GetAt(ml.nMark));
		strData += strItem;
	};
	g_Logger.WriteCsv(strData);
}

BOOL CMainApp::SetDockReady(USHORT nWp, BOOL bState, BOOL bComfirm /* = TRUE */)
{
	BOOL bSuccess(TRUE);
	CString szMsg;
	bState = bState ? 1 : 0;
	if (((m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][1]) == bState) &&
		(m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][0]) == !bState) //&&
		//		(m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][0]) == 1) &&
		/*(m_GgMotion.GetGPInput(m_cParam.In_ClampCylinder[nWp][1]) == 1)*/) ||
		!m_cParam.nEnableCylinder)
	{
		szMsg.Format(_T("%c治具无需翻动%d"), m_szWorkerName[nWp], bState);
		AddedProcessMsg(LOG_DEBUG, szMsg);
		return bSuccess;
	}
	if (!IsZSafe(nWp, Z1_AXIS_NO))
	{
		if (!ZGoPosition(Z1STANDBY_POS, FALSE, TRUE))
		{
			szMsg = _T("相机头移动至安全高度位置失败!");
			AddedErrorMsg(szMsg);
			return FALSE;
		}
	}
	if (!IsZSafe(nWp, Z2_AXIS_NO))
	{
		if (!ZGoPosition(Z2STANDBY_POS, FALSE, TRUE))
		{
			szMsg = _T("加工头移动至安全高度位置失败!");
			AddedErrorMsg(szMsg);
			return FALSE;
		}
	}

	/*
		OperateCylinder(0, m_cParam.Ou_ClampCylinder[nWp][0]);
		bSuccess = OperateCylinder(1, m_cParam.Ou_ClampCylinder[nWp][1], m_cParam.In_ClampCylinder[nWp][1]+1, m_cParam.In_ClampCylinder[nWp][0] + 1,0x03);
	*/
	if (bSuccess)
	{
		OperateCylinder(0, m_cParam.Ou_Cylinder[nWp][1 >> bState]);
		bSuccess = OperateCylinder(1, m_cParam.Ou_Cylinder[nWp][bState],
			m_cParam.In_Cylinder[nWp][bState] + 1, m_cParam.In_Cylinder[nWp][1 >> bState] + 1, bComfirm ? 0x03 : 0, m_cParam.uCylinderTime, TRUE);
	}
	if (bSuccess && bComfirm)
		::PostMessage(m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x04, 0);
	return bSuccess;
}

BOOL CMainApp::GetDockSts(USHORT nWp)
{
	int nSts(-1);
	if ((m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][0]) == 0) &&
		(m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][1]) == 1))
	{
		nSts = 1;
	}
	else if ((m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][1]) == 0) &&
		(m_GgMotion.GetGPInput(m_cParam.In_Cylinder[nWp][0]) == 1))
	{
		nSts = 0;
	}
	return nSts;
}

BOOL CMainApp::CheckGateSts()
{
	BOOL bSuccess(TRUE);
	CString ErrMsg;
	if (m_bSaftyDevice & 0x20) {
		size_t i;
		for (i = 0; (i < 1) && bSuccess; i++)
		{
			bSuccess = m_GgMotion.CheckInput(m_cParam.In_SafetyBackGate[i]);
		}
		if (!bSuccess)//
		{
			ErrMsg.Format(_T("门%d被打开!"), i);
			AddedErrorMsg(ErrMsg);
			SetEvent(m_hStopRun);
		}
	}
	return bSuccess;
}

BOOL CMainApp::ScanCode()
{

	return 0;
}

BOOL CMainApp::OperateCylinder(BOOL bState, UINT nOutPort,
	UINT nInPort, UINT nInPort2, BYTE nCheckSensor, UINT dwWaitTime, BYTE nAutoFlip)
{
	BOOL bSuccess(TRUE);
	CString ErrMsg;
	bool nCheck1 = nCheckSensor & 0x01;
	bool nCheck2 = (nCheckSensor >> 1) == 1;
	if (nCheckSensor &&
		((nCheck1 && nInPort && m_GgMotion.GetGPInput(nInPort - 1) == bState) || !nCheck1) &&
		((nCheck2 && nInPort2 && m_GgMotion.GetGPInput(nInPort2 - 1) == !bState) || !nCheck2))
	{
		AddedProcessMsg(LOG_DEBUG, _T("气缸无需动作"));
		goto EndCheck;
	}
	m_GgMotion.SetOutput(nOutPort + 1, bState);
	if (nCheck1 && nInPort)
	{
		if (!m_GgMotion.WaitInputSignal(nInPort - 1, bState, dwWaitTime)) {
			ErrMsg.Format(_T("警告：气缸动作1未到位"));
			AddedErrorMsg(ErrMsg);
			bSuccess = FALSE;
			goto EndCheck;
		}
	}
	if (nCheck2 && nInPort2)
	{
		if (!m_GgMotion.WaitInputSignal(nInPort2 - 1, !bState, dwWaitTime)) {
			ErrMsg.Format(_T("警告：气缸动作2未到位"));
			AddedErrorMsg(ErrMsg);
			bSuccess = FALSE;
			goto EndCheck;
		}
	}
	if ((nCheck1 && nInPort) && (m_GgMotion.GetGPInput(nInPort - 1) != bState))
	{
		bSuccess = FALSE;
		goto EndCheck;
	}
	if ((nCheck2 && nInPort2) && (m_GgMotion.GetGPInput(nInPort2 - 1) == bState))
	{
		bSuccess = FALSE;
	}
EndCheck:
	if (nCheckSensor && nAutoFlip) m_GgMotion.SetOutput(nOutPort + 1, 1 >> bState);
	return bSuccess;
}

UINT CMainApp::LaserTuningProcess()
{
	if (m_bAutoThreadAlive)return 0;
	if (m_nCurrentRunMode)return 0;
	m_nCurrentRunMode = DEBUGRUN;
	m_bAutoThreadAlive = 1;
	AddedProcessMsg(LOG_INFO, _T("连续触发测试激光器，动作开始"));
	if (m_nTunBallChn == 0xff) m_nTunBallChn = m_nCurBallChn;
	if (m_nTunBallChn == 0xff) m_nTunBallChn = 0;
	SetChnReady(0x01, m_nTunBallChn);
	CString strMsg = _T("");
	UINT nlQ(0);
	while (nlQ < m_cParam.nDebugMode && ::WaitForSingleObject(m_hStopRun, 2000) == WAIT_TIMEOUT) {
		for (size_t i = 0; i < 5; i++)
		{
			strMsg.Format(_T("第%d次出光测试，触发"), ++nlQ);
			AddedProcessMsg(LOG_DEBUG, strMsg);
			SetChnReady(0x40);
			if (WAIT_TIMEOUT != ::WaitForSingleObject(m_hStopRun, 50))
				break;
			if (WAIT_TIMEOUT != ::WaitForSingleObject(m_hStopRun, m_cParam.nTestDelay))
				break;
		}
		if ((nlQ % 3 == 0))
			AddedProcessMsg(LOG_INFO, _T("连续测试激光器中，闲人勿动"));
	}
	AddedProcessMsg(LOG_INFO, _T("激光器测试结束"));
	m_nCurrentRunMode = 0;
	m_bAutoThreadAlive = 0;
	return 1;
}