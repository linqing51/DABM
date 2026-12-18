
// MainFrm.cpp : CMainFrame 类的实现
//

#include "stdafx.h"
#include "Common.h"
#include "DABM.h"

#include "MainFrm.h"
#include "HeadDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWndEx)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWndEx)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_CLOSE()
	/****/
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateMainFrm)
	ON_MESSAGE(WM_USER_IOCHANGE, OnIochange)
	ON_MESSAGE(WM_USER_HOMED, OnHomed)
	ON_MESSAGE(WM_USER_MOTIONPOS, OnPositionChange)
	ON_MESSAGE(WM_USER_SHOWERRORINFO, OnShowErrorInfo)
	ON_MESSAGE(WM_USER_CLOSEWND, OnClosePopupWnd)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // 状态行指示器
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

// CMainFrame 构造/析构

CRightTabbedView* CMainFrame::m_pRightView=NULL;


CMainFrame::CMainFrame()
{
	// TODO:  在此添加成员初始化代码
  	m_pLeftView = NULL;
	m_pMidView = NULL;
	m_pRightView = NULL;
	m_bCreateSpl = FALSE;
	m_nCloseTimerId = 3;
	m_pHomeProcessDlg = NULL;
}

CMainFrame::~CMainFrame()
{
	m_pLeftView = NULL;
	m_pMidView = NULL;
	m_pRightView = NULL;
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
	SetMenu(NULL);


	SetTitle(_T("视觉定位修正"));
	CenterWindow();

	return 0;
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT /*lpcs*/,
	CCreateContext* pContext)
	{
	CRect rect1;    GetWindowRect(rect1);
	CRect ClientRc; GetClientRect(ClientRc);
	m_SplitterWnd.CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE /*| WS_BORDER*/);
	m_SplitterWnd.CreateView(0, 0, RUNTIME_CLASS(CHeadDlg), CSize(0, 0), pContext);
	m_SplitterWnd.SetRowInfo(0, 50, 20);
// 	m_SplitterWnd.SetRowInfo(1, ClientRc.Height()-125, 10);
	// 
	if (m_btmSplitterWnd.CreateStatic(&m_SplitterWnd, 1, 2, WS_CHILD | WS_VISIBLE, m_SplitterWnd.IdFromRowCol(1, 0)) == NULL)
		return FALSE;
	m_btmSplitterWnd.CreateView(0, 0, RUNTIME_CLASS(CleftTabbedView), CSize(0, 0), pContext);
	m_btmSplitterWnd.SetColumnInfo(0, 400, 320);
	if (m_rightSplitterWnd.CreateStatic(&m_btmSplitterWnd, 2, 1, WS_CHILD | WS_VISIBLE, m_btmSplitterWnd.IdFromRowCol(0, 1)) == NULL)
		return FALSE;
	m_rightSplitterWnd.CreateView(0, 0, RUNTIME_CLASS(CMidTabbedView), CSize(0, 0), pContext);
	m_rightSplitterWnd.CreateView(1, 0, RUNTIME_CLASS(CRightTabbedView), CSize(0, 0), pContext);
	m_rightSplitterWnd.SetRowInfo(0, 640, 10);
 	m_rightSplitterWnd.SetRowInfo(1, 150, 10);

	m_pHeadDlg = m_SplitterWnd.GetPane(0, 0);
	m_pLeftView = (CleftTabbedView*)m_btmSplitterWnd.GetPane(0, 0);
	m_pMidView = (CMidTabbedView*)m_rightSplitterWnd.GetPane(0, 0);
	m_pRightView = (CRightTabbedView*)m_rightSplitterWnd.GetPane(1, 0);
	m_bCreateSpl = TRUE;
	RecalcLayout(FALSE);
	return TRUE;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CFrameWndEx::PreCreateWindow(cs) )
		return FALSE;
	// TODO:  在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	cs.style = WS_OVERLAPPED | WS_CAPTION | FWS_ADDTOTITLE
		| WS_MINIMIZEBOX|WS_MAXIMIZEBOX | WS_SYSMENU;

	return TRUE;
}

// CMainFrame 诊断

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWndEx::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWndEx::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 消息处理程序

void CMainFrame::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
//	if (nHitTest == HTCAPTION)
//		return;
	CFrameWndEx::OnNcLButtonDblClk(nHitTest, point);
}


void CMainFrame::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
//	if (nHitTest == HTCAPTION)
//		return;
	CFrameWndEx::OnNcLButtonDown(nHitTest, point);
}

void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWndEx::OnSize(nType, cx, cy);
	CRect ClientRc; GetClientRect(ClientRc);
	return;
	if (m_bCreateSpl)
	{
		m_SplitterWnd.RecalcLayout();
		m_btmSplitterWnd.RecalcLayout();
		m_rightSplitterWnd.SetRowInfo(1, 175, 10);
		m_rightSplitterWnd.RecalcLayout();

	}
	// TODO:  在此处添加消息处理程序代码
}

void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	static BYTE n = 0;
	if (nIDEvent == m_nCloseTimerId)
	{
		if (!theApp.m_bAutoThreadAlive)
		{
			PostMessage(WM_CLOSE);
			KillTimer(nIDEvent);
		}
		else
			AddedProcessMsg(LOG_WARN,_T("自动任务尚未退出..."));
	}
	else
	{
		if (nIDEvent==55)
		{
			if (theApp.m_GgMotion.StartMotionCardMonitor(this)==0)
				AddedProcessMsg(LOG_ERROR,_T("运动控制器后台服务启动失败..."));
			KillTimer(nIDEvent);
		}
		else if (nIDEvent == 66)
		{
			auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
			if (pWndPrev||(++n>10))
			{
				n = 0;
				if (pWndPrev)
					SetTimer(77, 500, NULL);
				KillTimer(nIDEvent);
			}
		}
		else if (nIDEvent == 77)
		{
			auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
			if (pWndPrev&&::IsWindowVisible(pWndPrev))
			{
				n = 0;
				::SetWindowPos(pWndPrev, HWND_BOTTOM, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
				KillTimer(nIDEvent);
			}
			else if (++n > 10)
			{
				n = 0;
				KillTimer(nIDEvent);
			}

		}
	}
	CFrameWndEx::OnTimer(nIDEvent);
}

void CMainFrame::AddedProcessMsg(BYTE nType, CString Info, BOOL bClear /*= FALSE*/)
{
	if (!bClear)
	{
		if (Info.IsEmpty())
			return;
		SYSTEMTIME st = { 0 };
		GetLocalTime(&st);
		CString strMsg;
		strMsg.Format(_T("[%02d:%02d:%02d.%03d]:"), st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
		Info = strMsg + Info;
		if (theApp.m_cParam.bSaveLog)
			g_Logger.WriteLog((LOGTYPE)nType, TIME_NONE, Info);
		if ((nType > LOG_ERROR) && (2 != theApp.GetUserType()))
			return;
	}
	if (m_pRightView&&m_pRightView->m_pDlgMsg)
		m_pRightView->m_pDlgMsg->AddedStatusMsgNoneT(Info, bClear);
}

void CMainFrame::DeleteProcessMsg()
{
	if (m_pRightView&&m_pRightView->m_pDlgMsg)
		m_pRightView->m_pDlgMsg->DeleteProcessMsg();
}

BOOL CMainFrame::UpdateHeadDlg(WPARAM wParam , LPARAM lParam)
{
	if (m_pHeadDlg&&m_pHeadDlg->GetSafeHwnd())
		m_pHeadDlg->PostMessage(WM_USER_UPDATEUI, wParam, lParam);
	return 0;
}

LRESULT CMainFrame::OnUpdateMainFrm(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString sz;
	switch (wParam)
	{
	case 1:
		sz.Format(_T("双工位锡球焊-%s[%s]<---------%s"), CCommon::GetAppVersion(NULL), theApp.m_cParam.DefaultProjectName, theApp.m_szUserName);
		SetWindowText(sz);		
		break;
	case 2:
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x12, 0);
		break;
	case 3://项目更新左视图
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x37, 0);
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x11, 0);
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x21, 0);
		PostMessage(WM_USER_UPDATEUI, 1, 0);
		break;
	case 4:
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x16, 0);
		break;
	case 5:
		UpdateHeadDlg(5, lParam);
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x33, 0);
		break;
	case 6:
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x13, lParam);
		break;
	case 7:
		if (lParam)
		{
			m_pMidView->EnableLMoveFromImageInfo(theApp.m_cParam.nImgMoveMode & 0x01, 1);
			m_pMidView->EnableRMoveFromImageInfo((theApp.m_cParam.nImgMoveMode & 0x02)>>1, 1);
		} 
		else
		{
			m_pMidView->EnableLMoveFromImageInfo(0, 1);
			m_pMidView->EnableRMoveFromImageInfo(0, 1);
		}
		break;
	case 8:
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x38, 0);

		break;
	case 0x10:
		m_pLeftView->EnableSwitch(TRUE);
		if (lParam&&theApp.m_bManualCtrl)
		{
			::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x00, 1);
			theApp.SetBallAlarm(FALSE);
			theApp.m_bManualCtrl = 0;
			theApp.StartSlaveThread(theApp.SLAVE_RESUME, 0);
		}
		else
		{
			::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x02, 1);
			UpdateHeadDlg(2, 1);
		}
		m_pLeftView->EnableSwitch(FALSE);
		break;
	case 0x20://界面权限更新
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x0A, lParam);
		::PostMessage(m_pRightView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x0A, lParam);
		UpdateHeadDlg(0, 0);
		PostMessage(WM_USER_UPDATEUI, 1, 0);
		break;
	case 0x21:
		m_pMidView->SetMainCCD(lParam);
		break;
	case 0x22:
		m_pMidView->SetCCDViewStyle(lParam);
		break;
	case 0x23:
		m_pMidView->PostMessage(WM_USER_UPDATEUI,0, lParam);
		break;
	case 0x0A0:
		::PostMessage(m_pRightView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x00, 1);
		break;
	case 0xA1://
		GetActiveDocument()->SetModifiedFlag(lParam);
		break;
	case 0xA2://
		m_nCloseTimerId = SetTimer(m_nCloseTimerId, 1000, NULL);
		if (m_nCloseTimerId == 0)
		{
			g_Logger.error(TIME_LOC, _T("关闭定时器ID为0"));
		}
		break;
	case 0x0e0:
		AfxBeginThread(theApp.StartUpThread, (LPVOID)this);
		break;
	case 0x0e1:
		SetHardWareRun();
		ShowWindow(SW_RESTORE);
		ShowWindow(SW_SHOWMAXIMIZED);
		UpdateWindow();
		PostMessage(WM_USER_UPDATEUI, 0x020, 0);
		PostMessage(WM_USER_UPDATEUI, 0x03, 0);
		// 		::PostMessage(m_pLeftView->m_hWnd, WM_USER_UPDATEUI, 0x11, 0);
// 		::PostMessage(m_pLeftView->m_hWnd, WM_USER_UPDATEUI, 0x12, 0);
// 		::PostMessage(m_pLeftView->m_hWnd, WM_USER_UPDATEUI, 0x13, 0);
		SetTimer(55, 1500, NULL);
//		SetTimer(66, 1000, NULL);
		break;
	case 0x0e2:
		theApp.CreateProcessDlg(lParam >> 4, lParam & 0x0f);

		break;
	case 0x0e3:
		UpdateHeadDlg(1, 0);
		break;
	case 0x0e4:
		break;
	case 0x0e5:
		break;
	}
	return 1;

}

void CMainFrame::ActivateFrame(int nCmdShow)
{
	// TODO:  在此添加专用代码和/或调用基类
	if (::WaitForSingleObject(theApp.m_hStartUpEvent, 0) == WAIT_TIMEOUT)
		nCmdShow = SW_HIDE;

	CFrameWndEx::ActivateFrame(nCmdShow);
}

void CMainFrame::OnClose()
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CString str;
	theApp.m_bForceStop = TRUE;
	SetEvent(theApp.m_hPollingStop);
	SetEvent(theApp.m_hStopRun);
	SetEvent(theApp.m_hCloseRun);
	if (theApp.m_bAutoDeleteFiles || theApp.m_bPollingAlive || theApp.m_bAutoThreadAlive)
	{
		if (theApp.m_bAutoThreadAlive)
		{
			str.Format(_T("触发软件关闭,自动任务状态：%d 等待任务退出中..."), theApp.m_bAutoThreadAlive.load());
		}
		else if (theApp.m_bPollingAlive)
		{
			str = _T("等待轮询任务退出中...");
		}else
			str = _T("触发软件关闭,等待清理任务状态结束");
		AddedProcessMsg(LOG_INFO, str);
		PostMessage(WM_USER_UPDATEUI, 0x0A2, 0);
		return;
	}
	m_pMidView->EnableUpdate(2);
	theApp.m_mapNetClient.clear();
	theApp.m_mapNetServer.clear();
	auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
	if (pWndPrev&&::IsWindowVisible(pWndPrev))
	{
		::SetWindowPos(pWndPrev, HWND_BOTTOM, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
	}
	theApp.WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), theApp.m_cParam.m_BaseCfg.nDurability); //写入
	ShellExecute(NULL, _T("open"), _T("taskkill.exe"), _T("/f /im VisionMaster.exe"), NULL, SW_HIDE);
	for (auto& pCam : theApp.m_mapCamera)
	{
		pCam.second->StartImageMonitor(FALSE);
	}
	if (theApp.m_hHKLightCtrol)
	{
		MV_IO_LIGHT_PARAM stParam;
		memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
		stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
		stParam.nDurationTime = 0; //表示亮灯持续时间
		stParam.nLightState = 1; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
		stParam.nPortNumber = 0x0f;
		stParam.nLightValue = 0; //亮度值 0 -100
		MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
	}
	else
	{
		/*
		for (auto& p : theApp.m_cParam.vLightValue)
		{
			BYTE z = 0;
			theApp.m_LightCtrol.Command(1, p.first, z);
			Sleep(100);
		}*/
	}

	__super::OnClose();
}

BOOL CMainFrame::SetHardWareRun()
{
	UINT mode;
	CString str;
	mode = theApp.m_mapCamera.size();
	m_pMidView->SetViewNum(mode +1);
	m_pMidView->SetImgWndDocked(mode, /*mode|*/0x10);
	m_pMidView->EnableLMoveFromImageInfo(theApp.m_cParam.nImgMoveMode&0x01, 1);
	m_pMidView->EnableRMoveFromImageInfo(theApp.m_cParam.nImgMoveMode & 0x02, 1);

	if (theApp.m_nHwReady & 0x001)
	{
		m_pMidView->EnableImageViewBasicInfo(TRUE);
		for (auto& pCam : theApp.m_mapCamera)
		{
			pCam.second->SetHandleWnd(m_pMidView->GetSafeHwnd());
			m_pMidView->SetImgWndDocked(pCam.first, pCam.first);
			mode = theApp.m_cParam.m_UseCamera[pCam.second->Camera_GetName()].bAcqMode;
			pCam.second->Camera_RegisterImageCallBack(fnImageCallBack);
			pCam.second->Camera_Live(TRUE, mode);
		}
		PostMessage(WM_USER_UPDATEUI, 0x21, 0);
		PostMessage(WM_USER_UPDATEUI, 0x22, theApp.m_cParam.nCameraViewStyle);
	}
	if (theApp.m_nHwReady & 0x100)
	{
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_ZBreaker[0] + 1, TRUE);
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_ZBreaker[1] + 1, TRUE);
	}
	theApp.RunHik();
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerGreen + 1, 1);//

	return TRUE;
}

void CMainFrame::EnableUpdate(short bEn)
{
	if (!m_pMidView || !m_pMidView->GetSafeHwnd()) return;
	m_pMidView->EnableUpdate(bEn);
}
void CMainFrame::OperationMode(UINT idCtl)
{
	switch (idCtl)
	{
	case 0:
		if (!theApp.m_nCurrentRunMode)
		{
			if (!theApp.StartReturnHome())
				PostMessage(WM_USER_HOMED, (WPARAM)0x07, -1);
		}
		break;
	case 1:
		if (theApp.m_nIsHomeEnd&0x01&&!theApp.m_nCurrentRunMode )
		{
			theApp.m_GgMotion.SetEStop(FALSE);
			theApp.StartAuto(TRUE);	
		}
		break;
	case 2:
		break;
	default:break;
	}

}

BOOL CMainFrame::ShowHomeProcessDlg(BOOL bShow /*= TRUE*/)
{
	if (bShow){
		if (m_pHomeProcessDlg == NULL)
			m_pHomeProcessDlg = new CHomeProcessDlg;
		if (m_pHomeProcessDlg &&  m_pHomeProcessDlg->GetSafeHwnd() == NULL)
			m_pHomeProcessDlg->Create(CHomeProcessDlg::IDD, this);
		m_pHomeProcessDlg->ShowWindow(SW_RESTORE);
	}
	else if (m_pHomeProcessDlg != NULL)
	{
		SAFE_DELETEDLG(m_pHomeProcessDlg);
	}
	return TRUE;
}

void CMainFrame::OnUpdateMainDlgSts(BYTE nWp, UINT nNum )
{
	WPARAM wParam=nWp|0x04;
	LPARAM lParam=nNum;
	::PostMessage(m_pLeftView->m_pMainDlg->GetSafeHwnd(), WM_USER_UPDATEUI, wParam, lParam);
}

LRESULT CMainFrame::OnHomed(WPARAM wParam, LPARAM lParam)
{
	LONG sts(0);
	if ((wParam == 0xff))//线程消息
	{
		ShowHomeProcessDlg(0);
		if (lParam)
			AddedProcessMsg(LOG_WARN, _T("回零流程结束"));
		else
			AddedProcessMsg(LOG_INFO, _T("回零成功完成"));
	}
	else if (wParam == 0xffff) {
		if (theApp.m_bHomeThreadAlive)
		{
			theApp.m_GgMotion.SetEStop(TRUE);
		}
		AddedProcessMsg(LOG_INFO, _T("回零动作手动停止"));
	}
	else if (wParam & 0x0f) {
		m_nHomingAx ^= 1 << ((wParam & 0x0f) - 1);
		if (m_nHomingAx)
		{
			if (m_pHomeProcessDlg)
			{
				m_pHomeProcessDlg->m_strProcess = theApp.m_GgMotion.m_sErrorMsg;
				m_pHomeProcessDlg->PostMessage(WM_USER_HOMING, (WPARAM)(wParam & 0x0f) | 0x10, 100);
			}
		}
		else
		{
			ShowHomeProcessDlg(0);
			if (lParam)
				AddedProcessMsg(LOG_WARN, _T("回零流程结束"));
			else
				AddedProcessMsg(LOG_INFO, _T("回零成功完成"));
		}
	}
	PostMessage(WM_USER_UPDATEUI, 0x20, 1);
	return 0;
}

LRESULT CMainFrame::OnIochange(WPARAM wParam, LPARAM lParam)
{
	ULONG nCount(0);
	BOOL bNormal(TRUE);
	BYTE bPopAlarm = 0;
	CString str;
	if (theApp.m_cParam.In_N2 < MAX_INPUT_PORT)
	{
		if (theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_N2))
		{
			if (theApp.m_nBallAlarm & 0x08)
				theApp.m_nBallAlarm &= 0xF7;
		}
		else
		{
			if (!(theApp.m_nBallAlarm & 0x08))
			{
				theApp.m_nBallAlarm |= 0x08;
				bPopAlarm = 1;
			}
		}
	}
	/*abandon
	if (theApp.m_bSaftyDevice & 0x01)
	{
		theApp.m_GgMotion.GetInputCounter(theApp.m_cParam.In_SafetyAlarm + 1, nCount);
		if (nCount)
		{
			theApp.m_GgMotion.EnableInputCounter(theApp.m_cParam.In_SafetyAlarm + 1);
			if (!theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_SafetyAlarm))
			{
				bNormal = FALSE;
				theApp.StopAutoRun(TRUE);
				theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerAlarm + 1, TRUE, 2500, MC_GPO);//蜂鸣
				theApp.AddedErrorMsg(_T("安全光幕报警，请检查OK后，点击状态清除\r\n"));
			}
			else
			{
				theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_TowerAlarm + 1, FALSE);
			}
		}
	}
	*/
	if (!theApp.m_cParam.nLaserType)
	{
		if (theApp.m_cParam.In_LaserReady < MAX_INPUT_PORT)
		{
			theApp.m_nIsLaserReady = theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_LaserReady);
		}
		if (theApp.m_cParam.In_LaserAlarm < MAX_INPUT_PORT)
		{
			if (!theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_LaserAlarm) && !(theApp.m_nBallAlarm & 0x10))
			{
				theApp.m_nBallAlarm |= 0x10;	
				bPopAlarm = 1;
			}
		}
	}
	if(bPopAlarm)
		theApp.SetBallAlarm();
	if (lParam && theApp.m_cParam.nEnableCylinder)
	{
		for (auto& i : theApp.m_cParam.In_Cylinder)
			for (auto& j : i)
				if (j < 16)
					nCount |= (1 << j);
		if (lParam & nCount)
			::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x16, 0);
		/*
				nCount = 0;
				for (auto& i : theApp.m_cParam.In_ClampCylinder)
					for (auto& j : i)
						if (j < 16)
							nCount |= (1 << j);
				if (lParam&nCount)
					::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x17, 0);
		*/
	}

	if ((theApp.m_cParam.In_ExtStop < MAX_INPUT_PORT) && theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_ExtStop))
	{
		theApp.m_GgMotion.GetInputCounter(theApp.m_cParam.In_ExtStop + 1, nCount);
		if (nCount)
		{
			theApp.StartAuto(FALSE);
			theApp.m_GgMotion.EnableInputCounter(theApp.m_cParam.In_ExtStop + 1);
			AddedProcessMsg(LOG_DEBUG, _T("设备停止按钮触发"));
		}
	}
	else if (bNormal&&theApp.m_bAutoThreadAlive)
	{
		if (!theApp.CheckGateSts())
		{
			theApp.StartAuto(FALSE);
			return 0;
		}
		for (BYTE i = 0; i < 2; i++)
		{
			if ((theApp.m_cParam.In_ExtStart[i] < MAX_INPUT_PORT) && theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_ExtStart[i]))
			{
				theApp.m_GgMotion.GetInputCounter(theApp.m_cParam.In_ExtStart[i] + 1, nCount);
				if (nCount)
				{
					if (theApp.m_bWaitforTrigger[i] & 0x01)
					{
						SetEvent(theApp.m_hOneCycleStart[i]);
						str.Format(_T("%c工位外部启动按钮触发"),theApp.m_szWorkerName[i]);
						AddedProcessMsg(LOG_DEBUG, str);
					}
					theApp.m_GgMotion.EnableInputCounter(theApp.m_cParam.In_ExtStart[i] + 1);
				}
			}
		}
	}
	return 0;
}

LRESULT CMainFrame::OnPositionChange(WPARAM wParam, LPARAM lParam)
{
	::PostMessage(m_pRightView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x020 | 0x03, 0);
	if(lParam&DISC_AXIS_INDIC)
		::PostMessage(m_pLeftView->GetSafeHwnd(), WM_USER_UPDATEUI, 0x030 | 0x02, 0);

	BOOL bDriverAlarm = theApp.m_GgMotion.m_nAlarm & 0x03f;
	if (bDriverAlarm)
	{
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_ZBreaker[0] + 1, FALSE);
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_ZBreaker[1] + 1, FALSE);
		theApp.SetStop(TRUE, TRUE);
	}
	else
	{
		if (theApp.m_bIsEmergencyStop)
			theApp.SetStop(FALSE);
	}
	if (theApp.m_GgMotion.m_nAlarm &DISC_AXIS_INDIC)
		AddedProcessMsg(LOG_ERROR, _T("旋转轴驱动器报警...如无法处理请关闭软件，断电重新上电设备再开启程序！"));
	return 0;
}

LRESULT CMainFrame::OnShowErrorInfo(WPARAM wParam, LPARAM lParam)
{
	return theApp.CreateErrorDlg();
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (0&&WM_KEYUP == pMsg->message)
	{
		TCHAR nchar = pMsg->wParam;
		BOOL bCtrl = ::GetKeyState(VK_CONTROL) <0;
		BOOL bShift = ::GetKeyState(VK_SHIFT) <0;
		BOOL bAlt = ::GetKeyState(VK_MENU) <0;

		CString cszHotkey;
		cszHotkey.Format(_T("%s%s%s%c"), bShift ? _T("SHIFT + ") : _T(""),
			bCtrl ? _T("CTRL +") : _T(""), bAlt ? _T("ALT + ") : _T(""), nchar);
		AddedProcessMsg(LOG_DEBUG, cszHotkey);
	}
	return CFrameWndEx::PreTranslateMessage(pMsg);
}

LRESULT CMainFrame::OnClosePopupWnd(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	switch (wParam)
	{
	case 1://手动停止加工

		break;
	}
	return 0;
}

void __stdcall CMainFrame::fnImageCallBack(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser)
{
	if (pFrameInfo)
	{
		CMyCamera* pCam = (CMyCamera*)pUser;
		int nid = pCam->GetConectID();
		theApp.AddBuffImage(nid, pData, pFrameInfo);
		pCam->FillImageInfo(pData, pFrameInfo);
		pCam->PostUpdateDisplay();
		if (pCam->IsRecord())
		{
			MV_CC_INPUT_FRAME_INFO stInputFrameInfo = { 0 };
			stInputFrameInfo.pData = pData;
			stInputFrameInfo.nDataLen = pFrameInfo->nFrameLen;
			pCam->Camera_AddedRecord(&stInputFrameInfo);
		}
	}
}