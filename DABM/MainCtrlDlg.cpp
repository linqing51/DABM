// MainCtrlDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MainCtrlDlg.h"
#include "MainFrm.h"
#include "TaskDlg.h"
#include "ActionDlg.h"
#include "ArrayDlg.h"
#include "MyMessageBox.h"

// CMainCtrlDlg 对话框
CBitmap CMainCtrlDlg::m_OnBitmap;
CBitmap CMainCtrlDlg::m_OffBitmap;
CBitmap CMainCtrlDlg::m_UnknowBitmap;

CBitmap CMainCtrlDlg::m_OnCBitmap;
CBitmap CMainCtrlDlg::m_OffCBitmap;
CBitmap CMainCtrlDlg::m_OnCEBitmap;
CBitmap CMainCtrlDlg::m_OffCEBitmap;

IMPLEMENT_DYNCREATE(CMainCtrlDlg, CFormView)

CMainCtrlDlg::CMainCtrlDlg(CWnd* pParent /*=NULL*/)
	: CFormView(CMainCtrlDlg::IDD)
	, m_nCurWP(FALSE)
{
	m_lQuantity = 0;
	m_selTreeItem = NULL;
	m_nCurrentTask = -1;
	m_nCurrentAct = -1;
	m_nCurrentActType = -1;
	if (!m_OnBitmap.GetSafeHandle())
		m_OnBitmap.LoadBitmapW(IDB_BITMAP_FLIPON);
	if (!m_OffBitmap.GetSafeHandle())
		m_OffBitmap.LoadBitmapW(IDB_BITMAP_FLIPOFF);
	if (!m_UnknowBitmap.GetSafeHandle())
		m_UnknowBitmap.LoadBitmapW(IDB_BITMAP_FLIP);
	if (!m_OnCBitmap.GetSafeHandle())
		m_OnCBitmap.LoadBitmapW(IDB_BITMAP_CLAMPON);
	if (!m_OffCBitmap.GetSafeHandle())
		m_OffCBitmap.LoadBitmapW(IDB_BITMAP_CLAMPOFF);
	if (!m_OnCEBitmap.GetSafeHandle())
		m_OnCEBitmap.LoadBitmapW(IDB_BITMAP_ECLAMPON);
	if (!m_OffCEBitmap.GetSafeHandle())
		m_OffCEBitmap.LoadBitmapW(IDB_BITMAP_ECLAMPOFF);

}

CMainCtrlDlg::~CMainCtrlDlg()
{
}

void CMainCtrlDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_nCurWP);
	DDX_Control(pDX, IDC_TREE1, m_obj);
	DDX_Control(pDX, IDC_GRID_PD, m_listobj);
	DDX_Control(pDX, IDC_BUTTON_FLIP, m_btnSwitch);
	DDX_Control(pDX, IDC_BUTTON_CLAMP, m_btnSwitch2);
	DDX_Control(pDX, IDC_STATIC_QL, m_lStatus);
}


BEGIN_MESSAGE_MAP(CMainCtrlDlg, CFormView)
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_CONTEXTMENU()
	ON_COMMAND_RANGE(MENU_BEGINID, MENU_ENDID, OnCommandMy)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_BUTTON_PUSH_BALL, IDC_BUTTON_SHOT, OnBnClickedButtonPushBall)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_BUTTON_BOTTOMCHECK, IDC_BUTTON_NOZZLE_CLEAN, OnBnClickedButtonNozzlePos)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO1, IDC_RADIO2, OnBnChangeWP)
	ON_BN_CLICKED(IDC_BUTTON_REDLIGHT, &CMainCtrlDlg::OnClickedButtonRedlight)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CMainCtrlDlg::OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_CHECK_AUTOCLEAN, &CMainCtrlDlg::OnBnClickedCheckAutoclean)
	ON_BN_CLICKED(IDC_CHECK_DISABLESAFE, &CMainCtrlDlg::OnBnClickedCheckDisableSafe)
	ON_BN_CLICKED(IDC_BUTTON_YLOAD, &CMainCtrlDlg::OnBnClickedButtonYload)
	ON_BN_CLICKED(IDC_CHECK_LCERRORMOD, &CMainCtrlDlg::OnBnClickedCheckLcerrormod)
	ON_BN_DOUBLECLICKED(IDC_STATIC_PRODUCT, &CMainCtrlDlg::OnBnDoubleclickedStaticProduct)
	ON_NOTIFY(NM_CLICK, IDC_TREE1, &CMainCtrlDlg::OnNMClickTreeEz)
	ON_NOTIFY(TVN_ITEMCHANGING, IDC_TREE1, &CMainCtrlDlg::OnTvnItemChangingTreeEz)
	ON_NOTIFY(TVN_GETINFOTIP, IDC_TREE1, &CMainCtrlDlg::OnTvnGetInfoTipTree)
	ON_NOTIFY(NM_CLICK, IDC_GRID_PD, OnGridClick)
	ON_NOTIFY(NM_DBLCLK, IDC_GRID_PD, &CMainCtrlDlg::OnNMDClickList)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_PD, OnGridEndEdit)
	ON_MESSAGE(WM_USER_UPDATEUI, &CMainCtrlDlg::OnUpdateDlg)
	ON_STN_CLICKED(IDC_BUTTON_FLIP, &CMainCtrlDlg::OnStnClickedButtonFlip)
	ON_STN_CLICKED(IDC_BUTTON_CLAMP, &CMainCtrlDlg::OnStnClickedButtonClamp)
END_MESSAGE_MAP()


// CMainCtrlDlg 消息处理程序

void CMainCtrlDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	((CButton*)GetDlgItem(IDC_CHECK_AUTOCLEAN))->SetCheck(theApp.m_cParam.m_PrjCfg.bAutoClean);
	int nsts = theApp.m_cParam.nEnableSafetyDev & theApp.m_bSaftyDevice & 0x01;
	((CButton*)GetDlgItem(IDC_CHECK_LCERRORMOD))->SetCheck(theApp.m_cParam.m_PrjCfg.nLocErrorMode);
	((CButton*)GetDlgItem(IDC_CHECK_LCERRORMOD))->SetWindowTextW(theApp.m_cParam.m_PrjCfg.nLocErrorMode == 2 ? _T("视觉失败退料") : _T("视觉失败介入"));
	((CButton*)GetDlgItem(IDC_CHECK_DISABLESAFE))->SetCheck(!nsts);
	m_btnSwitch.ShowWindow(theApp.m_cParam.nEnableCylinder ? SW_SHOW : SW_HIDE);
	m_lStatus.SetBkColor(GreenYellow);
	
	CStatic* pStatic = NULL;
	pStatic = (CStatic*)GetDlgItem(IDC_PICT11);
	m_hGreenBitmap = pStatic->GetBitmap();
	pStatic = (CStatic*)GetDlgItem(IDC_PICT00);
	m_hGrayBitmap = pStatic->GetBitmap();
	pStatic->SetBitmap(m_hGreenBitmap);
	pStatic->SetWindowText(_T("P"));
	
	CreateVarList();
	PostMessage(WM_USER_UPDATEUI, 6, 0);
	PostMessage(WM_USER_UPDATEUI, 7, 0);
	PostMessage(WM_USER_UPDATEUI, 3, 1);
	if ((theApp.m_cParam.In_ClampCylinder[0][0] < 16) || (theApp.m_cParam.In_ClampCylinder[1][0] < 16))
	{
		pStatic->ShowWindow(SW_SHOW);
		SetTimer(4, 1000, NULL);
	}
}

LRESULT CMainCtrlDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	// TODO:  在此添加额外的
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str;
	UINT i(0), j(0);
	UINT nIndex = wParam & 0xff;
	BOOL bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode && lParam;
	CStatic* pStatic = NULL;
	HBITMAP old(NULL);
	HBITMAP old2(NULL);
	switch (nIndex)
	{
	case 0://

		GetDlgItem(IDC_BUTTON_SHOT)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_PUSH_BALL)->EnableWindow(bEnable && (theApp.m_nIsHomeEnd & 0x02));
		GetDlgItem(IDC_BUTTON_YLOAD)->EnableWindow(bEnable && (theApp.m_nIsHomeEnd & 0x01));
		GetDlgItem(IDC_BUTTON_NOZZLE_CLEAN)->EnableWindow(bEnable && (theApp.m_nIsHomeEnd & 0x01));
		GetDlgItem(IDC_BUTTON_BOTTOMCHECK)->EnableWindow(bEnable && (theApp.m_nIsHomeEnd & 0x01));
		GetDlgItem(IDC_CHECK_DISABLESAFE)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_FLIP)->EnableWindow(bEnable && theApp.m_cParam.nEnableCylinder);
		GetDlgItem(IDC_BUTTON_CLAMP)->EnableWindow(bEnable && theApp.m_cParam.nEnableCylinder);
		break;
	case 2:
		if (!m_nViewStyle)
			break;
		m_nViewStyle = 0;
	case 1://
		((CButton*)GetDlgItem(IDC_CHECK_AUTOCLEAN))->SetCheck(theApp.m_cParam.m_PrjCfg.bAutoClean);
		((CButton*)GetDlgItem(IDC_CHECK_LCERRORMOD))->SetCheck(theApp.m_cParam.m_PrjCfg.nLocErrorMode);
		if (m_nViewStyle)
		{
			UpdateTreeData();
			m_listobj.ShowWindow(SW_HIDE);
			m_obj.ShowWindow(SW_NORMAL);
		}
		else {
			UpdateVarList();
			m_obj.ShowWindow(SW_HIDE);
			m_listobj.ShowWindow(SW_NORMAL);
		}

		break;
	case 3:
		str.Format(_T("产量：%d"), theApp.m_cParam.nlQuantity[1].load());
		m_lStatus.SetText(str);
		if (m_nCurWP ^ lParam)
			break;
		str.Format(_T("工程：   上次加工-%.3f s 平均-%.3f s"), theApp.m_dCostTime[m_nCurWP][0], theApp.m_dCostTime[m_nCurWP][1]);
		SetDlgItemText(IDC_STATIC_PRODUCT, str);
		break;
	case 4:
	case 5:
		//更新指示器状态
		OnUpdateSts(nIndex & 0x01, lParam);
		break;
	case 6:
		if (!theApp.m_cParam.nEnableCylinder) break;
		if ((theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_Cylinder[m_nCurWP][0]) == 0) &&
			(theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_Cylinder[m_nCurWP][1]) == 1))
		{
			m_nCurrentFlip = 1;
			old = m_btnSwitch.SetBitmap(m_OnBitmap);
		}
		else if ((theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_Cylinder[m_nCurWP][1]) == 0) &&
			(theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_Cylinder[m_nCurWP][0]) == 1))
		{
			m_nCurrentFlip = 0;
			old = m_btnSwitch.SetBitmap(m_OffBitmap);
		}
		else
		{
			m_nCurrentFlip = -1;
			old = m_btnSwitch.SetBitmap(m_UnknowBitmap);
		}
		break;
	case 7:
		if (!theApp.m_cParam.nEnableCylinder) break;
		i = theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_ClampCylinder[m_nCurWP][0]) << 1;
		i |= theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_ClampCylinder[m_nCurWP][1]);
		switch (i)
		{
		case 0:
		default:
			m_nCurrentClamp = 0;
			old = m_btnSwitch2.SetBitmap(m_OffCEBitmap);
			break;
		case 1:
			m_nCurrentClamp = 1;
			old = m_btnSwitch2.SetBitmap(m_OnCEBitmap);
			break;
		case 2:
			m_nCurrentClamp = -1;
			old = m_btnSwitch2.SetBitmap(m_OffCBitmap);
			break;
			// 		case 3:
			// 			str = _T("已夹持");
			// 			old=m_btnSwitch2.SetBitmap(m_OnCBitmap);
			// 			break;
		}

		break;
	case 8:		
		i = theApp.m_GgMotion.GetGPInput(theApp.m_cParam.In_ClampCylinder[m_nCurWP][0]) | (theApp.m_bDebugNum & 0x01);
		pStatic = (CStatic*)GetDlgItem(IDC_PICT00);
		pStatic->GetWindowText(str);
		if (str != (i ? _T("P") : _T("N")))
		{
			old = pStatic->SetBitmap(i ? m_hGreenBitmap : m_hGrayBitmap);
			pStatic->SetWindowText(i ? _T("P") : _T("N"));
		}
		break;
	case 9:
		break;
	case 10:
		if (!m_nViewStyle)
		{
			OnUpdateSts(m_nCurWP, lParam + 1,1);
			break;
		}
	case 11:
	case 12:
	case 13:
		UpdateTreeData(lParam, nIndex - 10);
		break;
	case 0x10:
	case 0x11:
	case 0x12:
	case 0x13:
	case 0x14:
	case 0x20:
	case 0x21:
	case 0x22:
	case 0x23:
	case 0x24:
		break;

	}
	SAFE_DELETEOBJ(old);

	return 0;
}

void CMainCtrlDlg::OnBnChangeWP(UINT idCtl)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	UpdateData();
	PostMessage(WM_USER_UPDATEUI, 1);
	PostMessage(WM_USER_UPDATEUI, 3, m_nCurWP);
	PostMessage(WM_USER_UPDATEUI, 6);
	PostMessage(WM_USER_UPDATEUI, 7);
	PostMessage(WM_USER_UPDATEUI, 8);
}

void CMainCtrlDlg::OnBnClickedButtonPushBall(UINT idCtl)
{
	// TODO:  在此添加控件通知处理程序代码
	CString sz;
	if (theApp.m_nSemiBallRun ^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	GetDlgItem(idCtl)->EnableWindow(FALSE);
	ResetEvent(theApp.m_hStopRun);
	if (theApp.m_Curlaserdata.nIndex == 0xff)
	{
		if (theApp.m_nCurBallChn == 0xff)
		{
			theApp.m_Curlaserdata = theApp.m_cParam.vSprayChanel.at(0);
			theApp.m_Curlaserdata.nPower[0] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
			theApp.m_Curlaserdata.nPower[1] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
			theApp.m_Curlaserdata.nPower[2] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
			theApp.m_Curlaserdata.nIndex = 0;
		}
		else
			theApp.SetChnReady(1, theApp.m_nCurBallChn);
	}
	switch (idCtl)
	{
	case IDC_BUTTON_PUSH_BALL:
		theApp.m_nSemiBallRun = theApp.BALL_READY;
		break;
	case IDC_BUTTON_SHOT:
		GetDlgItem(idCtl)->EnableWindow(TRUE);
		GetDlgItemText(IDC_BUTTON_REDLIGHT, sz);
		if (sz == _T("关红光"))
		{
			SetDlgItemText(IDC_BUTTON_REDLIGHT, _T("开红光"));
		}
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_LaserRed + 1, 0);
		if (!(theApp.m_nIsHomeEnd & 0x01))
		{
			CMyMessageBox dlg(_T("请确认喷嘴下方安全（无相机），是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
			if (dlg.DoModal() == IDNO)
				return;
		}
		if (!theApp.IsCamSafe())
		{
			sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
			theApp.AddedProcessMsg(LOG_WARN, sz);
			return;
		}
		theApp.m_nSemiBallRun = theApp.LASER_PROCESSING_START;
		break;
	}
	SetEvent(theApp.m_hBallProcStartEvent);
	PostMessage(WM_USER_UPDATEUI, 0, 0);
	SetTimer(1, 500, NULL);
}

void CMainCtrlDlg::OnBnClickedButtonNozzlePos(UINT idCtl)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (!(theApp.m_nIsHomeEnd & 0x01) || theApp.m_nCurrentRunMode)
		return;
	int nId(0);
	GetDlgItem(idCtl)->EnableWindow(FALSE);
	PostMessage(WM_USER_UPDATEUI, 0, 0);
	switch (idCtl)
	{
	case IDC_BUTTON_BOTTOMCHECK:
		theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, theApp.NOZZLE_CHECK_POS);
		SetTimer(2, 500, NULL);
		break;
	case IDC_BUTTON_NOZZLE_CLEAN:
		theApp.StartSlaveThread(theApp.SLAVE_TASK_TEST, (m_nCurWP << 8) | theApp.CLEAN_PROCESSING_START);
		SetTimer(2, 500, NULL);
		break;
	}
}

void CMainCtrlDlg::OnClickedButtonRedlight()
{
	// TODO:  在此添加控件通知处理程序代码
	CString str;
	GetDlgItemText(IDC_BUTTON_REDLIGHT, str);
	if (str == _T("开红光"))
	{
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_LaserRed + 1, 1);
		SetDlgItemText(IDC_BUTTON_REDLIGHT, _T("关红光"));
	}
	else
	{
		SetDlgItemText(IDC_BUTTON_REDLIGHT, _T("开红光"));
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_LaserRed + 1, 0);
	}

}

void CMainCtrlDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	static int num(4);
	int sts(0);
	switch (nIDEvent)
	{
	case 1:
		if (theApp.m_nSemiBallRun == theApp.STANDBY)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			KillTimer(nIDEvent);
		}
		break;
	case 2:
	case 3:
		if (!theApp.m_bAutoThreadAlive)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			if (nIDEvent == 3)
				PostMessage(WM_USER_UPDATEUI, 1);
			KillTimer(nIDEvent);
		}
		break;
	case 4:
		if (IsWindowVisible())
			PostMessage(WM_USER_UPDATEUI, 8, 0);
		break;
	case 5:
		KillTimer(nIDEvent);
		break;

	}
	CFormView::OnTimer(nIDEvent);
}

BOOL CMainCtrlDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO:  在此添加专用代码和/或调用基类
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	int buID;
	if (pMsg->message == WM_LBUTTONDBLCLK)//
	{
		buID = GetWindowLong(pMsg->hwnd, GWL_ID);
		SelchangeProduct(buID, FALSE);
	}
	else if (pMsg->message == WM_RBUTTONDBLCLK)
	{
		buID = GetWindowLong(pMsg->hwnd, GWL_ID);
		//			SelchangeProduct(buID, TRUE);
	}
	return CFormView::PreTranslateMessage(pMsg);
}

void CMainCtrlDlg::SelchangeProduct(UINT idCtl, BOOL breset)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if ((idCtl == IDC_STATIC_QL))
	{
		if ((theApp.m_nCurrentRunMode == CMainApp::AUTORUN) && (theApp.m_nSemiRun[0] | theApp.m_nSemiRun[1]))
		{
			theApp.AddedProcessMsg(LOG_INFO, _T("设备非空闲状态下不能重置产量"));
			return;
		}
		theApp.m_cParam.nlQuantity[1] = 0;
		theApp.WriteProfileInt(_T("settings"), _T("产量"), 0); //写入
		PostMessage(WM_USER_UPDATEUI, 3, 1 >> m_nCurWP);
	}
}

void CMainCtrlDlg::OnCancel()
{
	// TODO:  在此添加专用代码和/或调用基类

// 	CFormView::OnCancel();
}


void CMainCtrlDlg::OnOK()
{
	// TODO:  在此添加专用代码和/或调用基类

// 	CFormView::OnOK();
}

void CMainCtrlDlg::OnBnClickedButtonStop()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.AddedProcessMsg(LOG_DEBUG, _T("停止按钮被点击"));

	theApp.StartAuto(FALSE);
}
/*
+共N点
-+点1:空跑/视觉/锡球
--+视觉通道
--+加工通道
--+坐标(x,y,z)
--+动作:M个
---+1:
---+2:
---+3:
---+M:
-+点N:空跑/视觉/锡球
--+视觉通道
--+加工通道
--+坐标(x,y,z)
--+动作:M个
---+1:
---+2:
---+3:
---+M:
*/
void CMainCtrlDlg::UpdateTreeData()
{
	int nCount(1);
	CString str;
	HTREEITEM hItem, hMainItem, hSubItem, hSubActItem;
	m_selTreeItem = NULL;
	m_obj.DeleteAllItems();
	nCount = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.size();
	str.Format(_T("共%d点,分%d列排布"), nCount, theApp.m_cParam.m_PrjCfg.uGridCol);
	hItem = m_obj.InsertItem(str, TVI_ROOT, TVI_LAST, nCount);
	nCount = 1;
	for (auto a : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList)
	{
		UINT nIndex(1);
		CString strOn = a.bOn ? _T("(启用任务)") : _T("(禁用任务)");
		switch (a.bTaskType)
		{
		case 3:
		case 1:
			if (m_nViewStyle == 0x03)
			{
				nCount++;
				continue;
			}
			if (a.bTaskType == 3)
				str.Format(_T("点%d:翻面加工%s%s"), nCount, strOn, a.stepName);
			else
				str.Format(_T("点%d:锡球加工%s%s"), nCount, strOn, a.stepName);
			hMainItem = m_obj.InsertItem(str, hItem);

			if (a.nRefMarkIn)
				str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
			else
				str = _T("视觉输入组号:无");
			m_obj.InsertItem(str, hMainItem);
			break;
		case 2:
		case 0:
			if (m_nViewStyle == 0x05)
			{
				nCount++;
				continue;
			}

			if (a.bTaskType == 2)
				str.Format(_T("点%d:翻面拍照%s%s"), nCount, strOn, a.stepName);
			else
				str.Format(_T("点%d:视觉拍照%s%s"), nCount, strOn, a.stepName);
			hMainItem = m_obj.InsertItem(str, hItem);

			if (a.nRefMarkIn)
				str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
			else
				str = _T("视觉输入组号:无");
			m_obj.InsertItem(str, hMainItem);
			if (a.nRefMarkOut)
			{
				VisionDataMap* pMapVD;
				if (m_nCurWP)
					pMapVD = &theApp.m_VisionData2;
				else
					pMapVD = &theApp.m_VisionData;
				VisionDataMap::iterator iVD = pMapVD->find(a.nRefMarkOut);
				if (pMapVD->end() != iVD)
				{
					if (iVD->second.nIndex)
						str.Format(_T("视觉输出组号:%d-同步基准自%d号视觉组"), a.nRefMarkOut, iVD->second.nIndex);
					else
						str.Format(_T("视觉输出组号:%d-独立基准X=%.3f Y=%.3f R=%.3f"), a.nRefMarkOut, iVD->second.VisionData.origin.x, iVD->second.VisionData.origin.y, iVD->second.angle);
				}
				else
					str.Format(_T("视觉输出组号:%d-基准默认0待设定"), a.nRefMarkOut);

			}
			else
				str = _T("视觉输出组号:无");
			m_obj.InsertItem(str, hMainItem);
			break;
		default:continue;
			break;
		}

		str.Format(_T("坐标 X:%.3f Y:%.3f Z:%.3f"), a.EndPoint[0], a.EndPoint[1], a.EndPoint[2]);
		m_obj.InsertItem(str, hMainItem);
		if (0 == (a.bTaskType & 0x01))
		{
			str.Format(_T("预备动作:%d个"), a.cPreAction.vAction.size());
			hSubItem = m_obj.InsertItem(str, hMainItem);
			if (nCount == (m_nCurrentTask + 1))
				m_selTreeItem = hMainItem;
			for (auto b : a.cPreAction.vAction)
			{
				switch (b.uActionType)
				{
				case 0:
					str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				case 1:
					str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				case 2:
					str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					for (size_t i = 0; i < b.vActionPoint.size(); i++)
					{
						str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
						m_obj.InsertItem(str, hSubActItem);
					}
					break;
				case 4:
					str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					for (size_t i = 0; i < b.vActionPoint.size(); i++)
					{
						str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
						m_obj.InsertItem(str, hSubActItem);
					}
					break;
				case 5:
					str.Format(_T("%d:调用工艺包%03d"), nIndex, (USHORT)b.nPort + 1);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				case 6:
					str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				case 7:
					str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				default:
				case 3:
					str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
					hSubActItem = m_obj.InsertItem(str, hSubItem);
					break;
				}
				if (nCount == (m_nCurrentTask + 1))
				{
					m_obj.Expand(m_selTreeItem, TVE_EXPAND);
					if (m_nCurrentActType == 1 && nIndex == (m_nCurrentAct + 1))
					{
						m_selTreeItem = hSubActItem;
						m_obj.Expand(m_selTreeItem, TVE_EXPAND);
					}
				}
				m_obj.SetStrikeOut(hSubActItem, !b.bOn);
				nIndex++;
			}
		}
		str.Format(_T("动作:%d个"), a.cAction.vAction.size());
		hSubItem = m_obj.InsertItem(str, hMainItem);
		if (nCount == (m_nCurrentTask + 1))
			m_selTreeItem = hMainItem;
		nIndex = 1;
		for (auto b : a.cAction.vAction)
		{
			switch (b.uActionType)
			{
			case 0:
				str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			case 1:
				str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			case 2:
				str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				for (size_t i = 0; i < b.vActionPoint.size(); i++)
				{
					str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
					m_obj.InsertItem(str, hSubActItem);
				}
				break;
			case 4:
				str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				for (size_t i = 0; i < b.vActionPoint.size(); i++)
				{
					str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
					m_obj.InsertItem(str, hSubActItem);
				}
				break;
			case 5:
				str.Format(_T("%d:调用工艺包%03d"), nIndex, (USHORT)b.nPort + 1);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			case 6:
				str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			case 7:
				str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			default:
			case 3:
				str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
				hSubActItem = m_obj.InsertItem(str, hSubItem);
				break;
			}
			if (nCount == (m_nCurrentTask + 1))
			{
				m_obj.Expand(m_selTreeItem, TVE_EXPAND);
				if (m_nCurrentActType == 0 && nIndex == (m_nCurrentAct + 1))
				{
					m_selTreeItem = hSubActItem;
					m_obj.Expand(m_selTreeItem, TVE_EXPAND);
				}
			}
			m_obj.SetStrikeOut(hSubActItem, !b.bOn);
			nIndex++;
		}
		m_obj.SetStrikeOut(hMainItem, !a.bOn);
		m_obj.EnsureVisible(m_selTreeItem);
		m_obj.Expand(m_selTreeItem, TVE_EXPAND);
		nCount++;
	}
	m_obj.Expand(hItem, TVE_EXPAND);
}

void CMainCtrlDlg::UpdateTreeData(short nMainIndex, BYTE Modifycode/*=0*/)
{
	int nCount, nTotal, nSize;
	CString str;
	HTREEITEM hRootItem, hMainItem, hSubItem, hTSubItem, hSubActItem;
	hRootItem = m_obj.GetRootItem();
	if (!hRootItem)
		return;
	nCount = m_obj.GetItemData(hRootItem);
	nTotal = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.size();
	nSize = abs(nCount - nTotal);
	str.Format(_T("共%d点"), nTotal);
	m_obj.SetItemText(hRootItem, str);
	m_obj.SetItemData(hRootItem, nTotal);
	hMainItem = m_obj.GetChildItem(hRootItem);
	switch (Modifycode)
	{
	case SET_DATA:
		if (nCount ^ nTotal)
		{
			PostMessage(WM_USER_UPDATEUI, 1);
			return;
		}
		for (short i = 0; i < nCount; i++)
		{
			if (i == nMainIndex)
			{
				UINT nIndex(1);
				const auto& a = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList[i];
				CString strOn = a.bOn ? _T("(启用任务)") : _T("(禁用任务)");
				switch (a.bTaskType)
				{
				case 3:
				case 1:
					if (a.bTaskType == 3)
						str.Format(_T("点%d:翻面加工%s%s"), i + 1, strOn, a.stepName);
					else
						str.Format(_T("点%d:锡球加工%s%s"), i + 1, strOn, a.stepName);
					m_obj.SetItemText(hMainItem, str);
					hSubItem = m_obj.GetChildItem(hMainItem);
					if (a.nRefMarkIn)
						str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
					else
						str = _T("视觉输入组号:无");

					break;
				case 0:
				case 2:
					if (a.bTaskType == 2)
						str.Format(_T("点%d:翻面拍照%s%s"), i + 1, strOn, a.stepName);
					else
						str.Format(_T("点%d:视觉拍照%s%s"), i + 1, strOn, a.stepName);
					m_obj.SetItemText(hMainItem, str);
					hSubItem = m_obj.GetChildItem(hMainItem);
					if (a.nRefMarkIn)
						str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
					else
						str = _T("视觉输入组号:无");
					m_obj.SetItemText(hSubItem, str);
					hSubItem = m_obj.GetNextSiblingItem(hSubItem);
					if (a.nRefMarkOut)
					{
						VisionDataMap* pMapVD;
						if (m_nCurWP)
							pMapVD = &theApp.m_VisionData2;
						else
							pMapVD = &theApp.m_VisionData;
						VisionDataMap::iterator iVD = pMapVD->find(a.nRefMarkOut);
						if (pMapVD->end() != iVD)
						{
							if (iVD->second.nIndex)
								str.Format(_T("视觉输出组号:%d-同步基准自%d号视觉组"), a.nRefMarkOut, iVD->second.nIndex);
							else
								str.Format(_T("视觉输出组号:%d-独立基准X=%.3f Y=%.3f R=%.3f"), a.nRefMarkOut, iVD->second.VisionData.origin.x, iVD->second.VisionData.origin.y, iVD->second.angle);
						}
						else
							str.Format(_T("视觉输出组号:%d-基准默认0待设定"), a.nRefMarkOut);

					}
					else
						str = _T("视觉输出组号:无");
					break;
				default:continue;
					break;
				}
				m_obj.SetItemText(hSubItem, str);
				hTSubItem = m_obj.GetNextSiblingItem(hSubItem);
				str.Format(_T("坐标 X:%.3f Y:%.3f Z:%.3f"), a.EndPoint[0], a.EndPoint[1], a.EndPoint[2]);
				m_obj.SetItemText(hTSubItem, str);
				hSubItem = m_obj.GetNextSiblingItem(hTSubItem);
				if ((a.bTaskType & 0x01) == 0) {
					m_obj.DeleteItem(hSubItem);

					str.Format(_T("预备动作:%d个"), a.cPreAction.vAction.size());
					hSubItem = m_obj.InsertItem(str, hMainItem, hTSubItem);

					nIndex = 1;
					for (auto b : a.cPreAction.vAction)
					{
						switch (b.uActionType)
						{
						case 0:
							str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 1:
							str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 2:
							str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							for (size_t i = 0; i < b.vActionPoint.size(); i++)
							{
								str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
								m_obj.InsertItem(str, hSubActItem);
							}
							break;
						case 4:
							str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							for (size_t i = 0; i < b.vActionPoint.size(); i++)
							{
								str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
								m_obj.InsertItem(str, hSubActItem);
							}
							break;
						case 5:
							str.Format(_T("%d:调用工艺包-%03d"), nIndex, (USHORT)b.nPort + 1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 6:
							str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 7:
							str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						default:
						case 3:
							str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						}
						m_obj.SetStrikeOut(hSubActItem, !b.bOn);
						nIndex++;
					}
					m_obj.Expand(hSubItem, TVE_EXPAND);
					hSubItem = m_obj.GetNextSiblingItem(hSubItem);
				}
				m_obj.DeleteItem(hSubItem);
				str.Format(_T("动作:%d个"), a.cAction.vAction.size());
				hSubItem = m_obj.InsertItem(str, hMainItem);

				nIndex = 1;
				for (auto b : a.cAction.vAction)
				{
					switch (b.uActionType)
					{
					case 0:
						str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					case 1:
						str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					case 2:
						str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						for (size_t i = 0; i < b.vActionPoint.size(); i++)
						{
							str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
							m_obj.InsertItem(str, hSubActItem);
						}
						break;
					case 4:
						str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						for (size_t i = 0; i < b.vActionPoint.size(); i++)
						{
							str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
							m_obj.InsertItem(str, hSubActItem);
						}
						break;
					case 5:
						str.Format(_T("%d:调用工艺包-%03d"), nIndex, (USHORT)b.nPort + 1);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					case 6:
						str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					case 7:
						str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					default:
					case 3:
						str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
						hSubActItem = m_obj.InsertItem(str, hSubItem);
						break;
					}
					m_obj.SetStrikeOut(hSubActItem, !b.bOn);
					nIndex++;
				}
				m_obj.SetStrikeOut(hMainItem, !a.bOn);
				m_obj.Expand(hMainItem, TVE_EXPAND);
				m_obj.Expand(hSubItem, TVE_EXPAND);
				break;
			}
			hMainItem = m_obj.GetNextSiblingItem(hMainItem);
		}
		break;
	case ADD_DATA:
	case ADD_MULITDATA:
		if (nCount >= nTotal)
		{
			PostMessage(WM_USER_UPDATEUI, 1);
			return;
		}
		if (nMainIndex == -1)
			nMainIndex = nCount;
		for (short i = 0; i <= nCount; i++)
		{
			if (i == nMainIndex)
			{
				if (nSize == 1)
				{
					if (hMainItem)
						hMainItem = m_obj.GetPrevSiblingItem(hMainItem);
					else
						hMainItem = TVI_LAST;
					if (!hMainItem)
						hMainItem = TVI_FIRST;
				}
				else if (nCount)
					i++;
				for (int j = 0; j++ < nSize; i++)
				{
					UINT nIndex(1);
					const auto& a = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList[i];
					CString strOn = a.bOn ? _T("(启用任务)") : _T("(禁用任务)");
					switch (a.bTaskType)
					{
					case 1:
					case 3:
						if (a.bTaskType == 3)
							str.Format(_T("点%d:翻面加工%s%s"), i + 1, strOn, a.stepName);
						else
							str.Format(_T("点%d:锡球加工%s%s"), i + 1, strOn, a.stepName);
						hMainItem = m_obj.InsertItem(str, hRootItem, hMainItem);

						if (a.nRefMarkIn)
							str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
						else
							str = _T("视觉输入组号:无");
						m_obj.InsertItem(str, hMainItem);
						break;
					case 0:
					case 2:
						if (a.bTaskType == 2)
							str.Format(_T("点%d:翻面拍照%s%s"), i + 1, strOn, a.stepName);
						else
							str.Format(_T("点%d:视觉拍照%s%s"), i + 1, strOn, a.stepName);
						hMainItem = m_obj.InsertItem(str, hRootItem, hMainItem);

						if (a.nRefMarkIn)
							str.Format(_T("视觉输入组号:%d"), a.nRefMarkIn);
						else
							str = _T("视觉输入组号:无");
						m_obj.InsertItem(str, hMainItem);
						if (a.nRefMarkOut)
						{
							VisionDataMap* pMapVD;
							if (m_nCurWP)
								pMapVD = &theApp.m_VisionData2;
							else
								pMapVD = &theApp.m_VisionData;
							VisionDataMap::iterator iVD = pMapVD->find(a.nRefMarkOut);
							if (pMapVD->end() != iVD)
							{
								if (iVD->second.nIndex)
									str.Format(_T("视觉输出组号:%d-同步基准自%d号视觉组"), a.nRefMarkOut, iVD->second.nIndex);
								else
									str.Format(_T("视觉输出组号:%d-独立基准X=%.3f Y=%.3f R=%.3f"), a.nRefMarkOut, iVD->second.VisionData.origin.x, iVD->second.VisionData.origin.y, iVD->second.angle);
							}
							else
								str.Format(_T("视觉输出组号:%d-基准默认0待设定"), a.nRefMarkOut);

						}
						else
							str = _T("视觉输出组号:无");
						m_obj.InsertItem(str, hMainItem);
						break;
					default:
						continue; break;
					}

					str.Format(_T("坐标 X:%.3f Y:%.3f Z:%.3f"), a.EndPoint[0], a.EndPoint[1], a.EndPoint[2]);
					m_obj.InsertItem(str, hMainItem);
					if ((a.bTaskType & 0x01) == 0) {
						str.Format(_T("预备动作:%d个"), a.cPreAction.vAction.size());
						hSubItem = m_obj.InsertItem(str, hMainItem);

						nIndex = 1;
						for (const auto& b : a.cPreAction.vAction)
						{
							switch (b.uActionType)
							{
							case 0:
								str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							case 1:
								str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							case 2:
								str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								for (size_t i = 0; i < b.vActionPoint.size(); i++)
								{
									str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
									m_obj.InsertItem(str, hSubActItem);
								}
								break;
							case 4:
								str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								for (size_t i = 0; i < b.vActionPoint.size(); i++)
								{
									str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
									m_obj.InsertItem(str, hSubActItem);
								}
								break;
							case 5:
								str.Format(_T("%d:调用工艺包-%03d"), nIndex, (USHORT)b.nPort + 1);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							case 6:
								str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							case 7:
								str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							default:
							case 3:
								str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
								hSubActItem = m_obj.InsertItem(str, hSubItem);
								break;
							}
							m_obj.SetStrikeOut(hSubActItem, !b.bOn);
							nIndex++;
						}
					}
					str.Format(_T("动作:%d个"), a.cAction.vAction.size());
					hSubItem = m_obj.InsertItem(str, hMainItem);

					nIndex = 1;
					for (const auto& b : a.cAction.vAction)
					{
						switch (b.uActionType)
						{
						case 0:
							str.Format(_T("%d:IO端口-%d%s-%s"), nIndex, b.nPort, theApp.m_cParam.mapOutputName.GetAt(b.nPort), b.nActValue ? _T("ON") : _T("OFF"));
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 1:
							str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, b.nPort + 1, b.nActValue * 0.1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 2:
							str.Format(_T("%d:相对运动%d个点"), nIndex, b.vActionPoint.size());
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							for (size_t i = 0; i < b.vActionPoint.size(); i++)
							{
								str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
								m_obj.InsertItem(str, hSubActItem);
							}
							break;
						case 4:
							str.Format(_T("%d:锡球加工-通道%d"), nIndex, b.nPort + 1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							for (size_t i = 0; i < b.vActionPoint.size(); i++)
							{
								str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, b.vActionPoint.at(i).EndPoint[0], b.vActionPoint.at(i).EndPoint[1], b.vActionPoint.at(i).EndPoint[2]);
								m_obj.InsertItem(str, hSubActItem);
							}
							break;
						case 5:
							str.Format(_T("%d:调用工艺包-%03d"), nIndex, (USHORT)b.nPort + 1);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 6:
							str.Format(_T("%d:光源-%d亮度-%d"), nIndex, b.nPort, b.nActValue);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						case 7:
							str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, b.nPort, b.nActValue);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						default:
						case 3:
							str.Format(_T("%d:延时%dms"), nIndex, b.nDelayTime);
							hSubActItem = m_obj.InsertItem(str, hSubItem);
							break;
						}
						m_obj.SetStrikeOut(hSubActItem, !b.bOn);
						nIndex++;
					}
					m_obj.SetStrikeOut(hMainItem, !a.bOn);
					m_obj.EnsureVisible(hMainItem);
					m_obj.Expand(hMainItem, TVE_EXPAND);
				}
				hMainItem = m_obj.GetNextSiblingItem(hMainItem);
				while (hMainItem)
				{
					const auto& a = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList[i];
					CString strOn = a.bOn ? _T("(启用任务)") : _T("(禁用任务)");
					switch (a.bTaskType)
					{
					case 1:
					case 3:
						if (a.bTaskType == 3)
							str.Format(_T("点%d:翻面加工%s%s"), i + 1, strOn, a.stepName);
						else
							str.Format(_T("点%d:锡球加工%s%s"), i + 1, strOn, a.stepName);
						break;
					case 0:
					case 2:
						if (a.bTaskType == 2)
							str.Format(_T("点%d:翻面拍照%s%s"), i + 1, strOn, a.stepName);
						else
							str.Format(_T("点%d:视觉拍照%s%s"), i + 1, strOn, a.stepName);
						break;
					default:str = _T("未知"); break;
					}
					m_obj.SetItemText(hMainItem, str);
					i++;
					hMainItem = m_obj.GetNextSiblingItem(hMainItem);
				}
				break;
			}
			hMainItem = m_obj.GetNextSiblingItem(hMainItem);
		}
		break;
	case DELE_DATA:
		if (nCount <= nTotal)
		{
			PostMessage(WM_USER_UPDATEUI, 1);
			return;
		}
		for (short i = 0; i < nCount; i++)
		{
			if (i == nMainIndex)
			{
				m_selTreeItem = m_obj.GetNextSiblingItem(hMainItem);
				if (!m_selTreeItem)
					m_selTreeItem = m_obj.GetParentItem(hMainItem);
				m_obj.DeleteItem(hMainItem);
				break;
			}
			hMainItem = m_obj.GetNextSiblingItem(hMainItem);
		}
		break;
	default: break;
	}

}

int CMainCtrlDlg::GetCurrentTask(HTREEITEM hItem)
{
	int nIndex(-1);
	if (hItem)
	{
		CString cl_str;
		do
		{
			HTREEITEM hParent = m_obj.GetParentItem(hItem);
			if (hParent)//
			{
				if (hParent == m_obj.GetRootItem())
				{
					cl_str = m_obj.GetItemText(hItem);
					if (cl_str.Left(1) == _T("点"))
					{
						nIndex = 0;
						cl_str = cl_str.Tokenize(_T(":"), nIndex);
						cl_str.Delete(0, 1);
						nIndex = STR_INT(cl_str) - 1;
					}
					break;
				}
				hItem = hParent;
			}
			else
				break;
		} while (1);
	}
	return nIndex;
}

int CMainCtrlDlg::GetTaskIndex(int nItem)
{
	int nIndex(-1);
	int ncur(0);
	HTREEITEM hRootItem = m_obj.GetRootItem();
	if (!hRootItem)
		return nIndex;
	for (HTREEITEM hChild = m_obj.GetChildItem(hRootItem); hChild != NULL; hChild = m_obj.GetNextSiblingItem(hChild))
	{
		if (nItem == ncur)
		{
			CString cl_str;
			cl_str = m_obj.GetItemText(hChild);
			if (cl_str.Left(1) == _T("点"))
			{
				ncur = 0;
				cl_str = cl_str.Tokenize(_T(":"), ncur);
				cl_str.Delete(0, 1);
				nIndex = STR_INT(cl_str) - 1;
			}
			break;
		}
		ncur++;
	}
	return nIndex;
}

int CMainCtrlDlg::GetCurrentAct(HTREEITEM hItem)
{
	int nIndex(-1);
	m_nCurrentActType = -1;
	if (hItem)
	{
		CString cl_str;
		cl_str = m_obj.GetItemText(hItem);
		if (cl_str.Left(1) == _T("动"))
			m_nCurrentActType = 0;
		else if (cl_str.Left(1) == _T("预"))
			m_nCurrentActType = 1;
		do
		{
			HTREEITEM hParent = m_obj.GetParentItem(hItem);
			if (hParent)//
			{
				cl_str = m_obj.GetItemText(hParent);
				if (cl_str.Left(1) == _T("动"))
				{
					nIndex = 0;
					cl_str = m_obj.GetItemText(hItem);
					cl_str = cl_str.Tokenize(_T(":"), nIndex);
					nIndex = STR_INT(cl_str) - 1;
					m_nCurrentActType = 0;
					break;
				}
				else if (cl_str.Left(1) == _T("预"))
				{
					nIndex = 0;
					cl_str = m_obj.GetItemText(hItem);
					cl_str = cl_str.Tokenize(_T(":"), nIndex);
					nIndex = STR_INT(cl_str) - 1;
					m_nCurrentActType = 1;
					break;
				}
				hItem = hParent;
			}
			else
				break;
		} while (1);
	}
	return nIndex;
}

void CMainCtrlDlg::AddTaskArray()
{
	if (m_nCurrentTask == -1)
		return;
	auto& ss = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;
	TaskNode tn = ss.at(m_nCurrentTask);
	CArrayDlg dlg(0 == (tn.bTaskType & 0x01), 0);
	VisionDataMap* pMapVD;
	if (m_nCurWP)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	VisionDataMap& MapVD = *pMapVD;
	if (dlg.DoModal() == IDOK)
	{
		vector<TaskNode> vtn;
		vtn.reserve(dlg.m_nRow * dlg.m_nCol);
		USHORT nBaseRefMarkOut = tn.nRefMarkOut;
		double dIncrem[2];
		if (dlg.m_nType >> 1)
		{
			for (UINT i = 0; i < dlg.m_nCol; i++)
			{
				for (UINT j = 0; j < dlg.m_nRow; j++)
				{
					if (!i && !j)
						continue;
					if ((i & 0x01) && dlg.m_nType == 3)
						dIncrem[1] = (dlg.m_nRow - j - 1) * 0.0001 * dlg.m_Offset.y;
					else
						dIncrem[1] = j * 0.0001 * dlg.m_Offset.y;
					dIncrem[0] = i * 0.0001 * dlg.m_Offset.x;
					tn.EndPoint[0] = ss.at(m_nCurrentTask).EndPoint[0] + dIncrem[0];
					tn.EndPoint[1] = ss.at(m_nCurrentTask).EndPoint[1] + dIncrem[1];
					if (dlg.m_bAutoIncremOut && ((tn.bTaskType & 0x01) == 0x00) && nBaseRefMarkOut)
					{
						tn.nRefMarkOut++;

						MapVD[tn.nRefMarkOut].angle = MapVD[nBaseRefMarkOut].angle;
						MapVD[tn.nRefMarkOut].VisionData.origin = MapVD[nBaseRefMarkOut].VisionData.origin;
						if (!MapVD[nBaseRefMarkOut].nIndex)
						{
							if (dlg.m_bAutoIncremPos)
							{
								MapVD[tn.nRefMarkOut].VisionData.origin.x += dIncrem[0];
								MapVD[tn.nRefMarkOut].VisionData.origin.y += dIncrem[1];
							}
						}
						MapVD[tn.nRefMarkOut].nIndex = MapVD[nBaseRefMarkOut].nIndex;
						theApp.VisionBaseDataChange(MapVD, tn.nRefMarkOut);

					}
					if (dlg.m_bAutoIncremIn && tn.nRefMarkIn)
						tn.nRefMarkIn++;
					vtn.push_back(tn);
				}
			}
		}
		else
		{
			for (UINT i = 0; i < dlg.m_nRow; i++)
			{
				for (UINT j = 0; j < dlg.m_nCol; j++)
				{
					if (!i && !j)
						continue;
					if ((i & 0x01) && dlg.m_nType == 1)
						dIncrem[0] = (dlg.m_nCol - j - 1) * 0.0001 * dlg.m_Offset.x;
					else
						dIncrem[0] = j * 0.0001 * dlg.m_Offset.x;
					dIncrem[1] = i * 0.0001 * dlg.m_Offset.y;
					tn.EndPoint[0] = ss.at(m_nCurrentTask).EndPoint[0] + dIncrem[0];
					tn.EndPoint[1] = ss.at(m_nCurrentTask).EndPoint[1] + dIncrem[1];
					if (dlg.m_bAutoIncremOut && ((tn.bTaskType & 0x01) == 0x00) && nBaseRefMarkOut)
					{
						tn.nRefMarkOut++;
						MapVD[tn.nRefMarkOut].angle = MapVD[nBaseRefMarkOut].angle;
						MapVD[tn.nRefMarkOut].VisionData.origin = MapVD[nBaseRefMarkOut].VisionData.origin;
						if (!MapVD[nBaseRefMarkOut].nIndex)
						{
							if (dlg.m_bAutoIncremPos)
							{
								MapVD[tn.nRefMarkOut].VisionData.origin.x += dIncrem[0];
								MapVD[tn.nRefMarkOut].VisionData.origin.y += dIncrem[1];
							}
						}
						MapVD[tn.nRefMarkOut].nIndex = MapVD[nBaseRefMarkOut].nIndex;
						theApp.VisionBaseDataChange(MapVD, tn.nRefMarkOut);
					}
					if (dlg.m_bAutoIncremIn && tn.nRefMarkIn)
						tn.nRefMarkIn++;
					vtn.push_back(tn);
				}
			}
		}

		if (vtn.size())
		{
			ss.insert(ss.begin() + m_nCurrentTask + 1, vtn.begin(), vtn.end());
			if (m_nViewStyle > 1)
				PostMessage(WM_USER_UPDATEUI, 1);
			else
				PostMessage(WM_USER_UPDATEUI, 10 + ADD_MULITDATA, m_nCurrentTask);

		}
	}
}

void CMainCtrlDlg::AddTask(BYTE nType)
{
	CTaskDlg dlg(m_nCurWP, 0);
	dlg.m_data.bTaskType = nType;
	if (nType & 0x01) {
		dlg.m_data.EndPoint[0] = theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][0];
		if ((theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] > theApp.m_cParam.m_PrjCfg.dMidX[0]) ^ (m_nCurWP == theApp.m_cParam.nAxDirType))
		{
			if (theApp.m_cParam.nAxDirType == m_nCurWP)
				dlg.m_data.EndPoint[0] += theApp.m_cParam.m_PrjCfg.dMidX[0];
			else
				dlg.m_data.EndPoint[0] -= theApp.m_cParam.m_PrjCfg.dMidX[0];
		}

		dlg.m_data.EndPoint[1] = theApp.m_GgMotion.m_dAxisCurPos[(m_nCurWP ? Y2_AXIS_NO : Y1_AXIS_NO)] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][1];
		dlg.m_data.EndPoint[2] = theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][2];
	}
	else
	{
		dlg.m_data.EndPoint[0] = theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
		if ((theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] > theApp.m_cParam.m_PrjCfg.dMidX[0]) ^ (m_nCurWP == theApp.m_cParam.nAxDirType))
		{
			if (theApp.m_cParam.nAxDirType == m_nCurWP)
				dlg.m_data.EndPoint[0] += theApp.m_cParam.m_PrjCfg.dMidX[0];
			else
				dlg.m_data.EndPoint[0] -= theApp.m_cParam.m_PrjCfg.dMidX[0];
		}
		dlg.m_data.EndPoint[1] = theApp.m_GgMotion.m_dAxisCurPos[(m_nCurWP ? Y2_AXIS_NO : Y1_AXIS_NO)];
		dlg.m_data.EndPoint[2] = theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
	}
	if (dlg.DoModal() == IDOK)
	{
		auto& ss = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;
		if (m_nCurrentTask ^ -1)
			ss.insert(ss.begin() + m_nCurrentTask, dlg.m_data);
		else
			ss.push_back(dlg.m_data);
		if (m_nViewStyle == 1)
		{
			PostMessage(WM_USER_UPDATEUI, 10 + ADD_DATA, m_nCurrentTask);
			m_nCurrentTask++;
		}
		else
			PostMessage(WM_USER_UPDATEUI, 1);
		if (dlg.m_data.nRefMarkOut)
		{
			VisionDataMap* pMapVD;
			if (m_nCurWP)
				pMapVD = &theApp.m_VisionData2;
			else
				pMapVD = &theApp.m_VisionData;
			VisionDataMap& MapVD = *pMapVD;
			MapVD[dlg.m_data.nRefMarkOut].VisionData.origin = dlg.m_vg.VisionData.origin;
			MapVD[dlg.m_data.nRefMarkOut].angle = dlg.m_vg.angle;
			MapVD[dlg.m_data.nRefMarkOut].nIndex = dlg.m_vg.nIndex;
			theApp.VisionBaseDataChange(MapVD, dlg.m_data.nRefMarkOut);
		}

	}
}

void CMainCtrlDlg::AddAct(BYTE nType)
{
	CActionDlg dlg;
	dlg.m_data.uActionType = nType;
	if (dlg.DoModal() == IDOK)
	{
		auto& ss = m_nCurrentActType == 1 ? theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cPreAction.vAction : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction.vAction;
		if (m_nCurrentAct ^ -1)
			ss.insert(ss.begin() + m_nCurrentAct, dlg.m_data);
		else
			ss.push_back(dlg.m_data);
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}

}

void CMainCtrlDlg::SetTaskDetail()
{
	CTaskDlg dlg(m_nCurWP, 0);
	dlg.m_data = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask);
	if (dlg.DoModal() == IDOK)
	{
		theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask) = dlg.m_data;
		if (dlg.m_data.nRefMarkOut)
		{
			VisionDataMap* pMapVD;
			if (m_nCurWP)
				pMapVD = &theApp.m_VisionData2;
			else
				pMapVD = &theApp.m_VisionData;
			VisionDataMap& MapVD = *pMapVD;
			MapVD[dlg.m_data.nRefMarkOut].VisionData.origin = dlg.m_vg.VisionData.origin;
			MapVD[dlg.m_data.nRefMarkOut].angle = dlg.m_vg.angle;
			MapVD[dlg.m_data.nRefMarkOut].nIndex = dlg.m_vg.nIndex;
			theApp.VisionBaseDataChange(MapVD, dlg.m_data.nRefMarkOut);
		}
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
}

void CMainCtrlDlg::SetActDetail()
{
	auto& ss = m_nCurrentActType == 1 ? theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cPreAction.vAction : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction.vAction;
	CActionDlg dlg;

	dlg.m_data = ss.at(m_nCurrentAct);
	if (dlg.DoModal() == IDOK)
	{
		ss.at(m_nCurrentAct) = dlg.m_data;
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
}

void CMainCtrlDlg::OnNMClickTreeEz(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO:  在此添加控件通知处理程序代码
	CPoint pt;
	UINT flag(0);
	GetCursorPos(&pt);
	m_obj.ScreenToClient(&pt);
	m_selTreeItem = m_obj.HitTest(pt, &flag);
	m_nCurrentTask = GetCurrentTask(m_selTreeItem);
	m_nCurrentAct = GetCurrentAct(m_selTreeItem);
#ifdef DEBUG
	CString str;
	str.Format(_T("选择的句柄：%d/0x%X\n"), m_nCurrentTask + 1, m_selTreeItem);
	theApp.AddedProcessMsg(LOG_DEBUG, str);
#endif // DEBUG

	* pResult = 0;
}

void CMainCtrlDlg::OnTvnItemChangingTreeEz(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMTVITEMCHANGE* pNMTVItemChange = reinterpret_cast<NMTVITEMCHANGE*>(pNMHDR);
	// TODO:  在此添加控件通知处理程序代码
	*pResult = 0;
}

void CMainCtrlDlg::SetChildCheck(HTREEITEM hRoot, BOOL bCheck)
{
	hRoot = m_obj.GetChildItem(hRoot);  //获取子项句柄
	while (NULL != hRoot)
	{
		if (bCheck)
			m_obj.SetItemStateEx(hRoot, TVIS_EX_DISABLED);
		else
			m_obj.SetItemStateEx(hRoot, 0);

		m_obj.SetCheck(hRoot, bCheck);
		SetChildCheck(hRoot, bCheck);     //递归调用
		hRoot = m_obj.GetNextSiblingItem(hRoot);    //获取兄弟的句柄
	}
}
/*
+共N点
-+点1:空跑/视觉/锡球
--+视觉通道
--+加工通道
--+坐标(x,y,z)
--+动作:M个
---+1:
---+2:
---+3:
---+M:
-+点N:空跑/视觉/锡球
--+视觉通道
--+加工通道
--+坐标(x,y,z)
--+动作:M个
---+1:
---+2:
---+3:
---+M:
*/

void CMainCtrlDlg::OnContextMenu(CWnd* pWnd, CPoint point)
{
	// TODO:  在此处添加消息处理程序代码
	BOOL 	blowEnable = theApp.GetUserType() && !theApp.m_bAutoThreadAlive;
	BOOL 	bEnable = (theApp.GetUserType() > 1) && blowEnable;
	if (!blowEnable)
		return;
	CPoint ptCtrl = point;
	CMenu menu, submenu;
	CCellID cell;
	if (pWnd == &m_listobj)
	{
		if (point != CPoint(-1, -1))
		{
			// 选择已单击的项: 
			m_listobj.ScreenToClient(&ptCtrl);
			cell = m_listobj.GetCellFromPt(ptCtrl);
			m_nCurrentTask = m_listobj.GetItemData(cell.row, cell.col) - 1;

		}
		else
			m_nCurrentTask = -1;
		m_listobj.SetFocus();

		menu.CreatePopupMenu();
		submenu.CreatePopupMenu();

		if (m_nCurrentTask ^ -1)
		{
			TaskNode tn = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask);
			menu.AppendMenuW(MF_STRING, TASK_ENABLE, tn.bOn ? _T("禁用任务") : _T("启用任务"));
			menu.AppendMenuW(MF_SEPARATOR);
			if (theApp.m_nIsHomeEnd & 0x01)
			{
				menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
				menu.AppendMenuW(MF_STRING, TASK_PROCESS_BOTH, _T("执行该点视觉并加工"));
				menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
				menu.AppendMenuW(MF_STRING, TASK_PROCESS, _T("仅执行该点"));
				menu.AppendMenuW(MF_SEPARATOR);
				menu.AppendMenuW(MF_STRING, MOVE_TO, _T("移动至设定位"));
				if (tn.bTaskType & 0x01)
					menu.AppendMenuW(MF_STRING, MOVE_TO_VIEW, _T("移动至相机视角"));
				if (tn.nRefMarkIn && m_nCurrentTask)
				{
					menu.AppendMenuW(MF_STRING, MOVE_TO_FIX, _T("移动至修正位"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_VISION4P, _T("仅执行前置视觉"));
					/*if (bEnable)
					{
						menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
						menu.AppendMenuW(MF_STRING, TASK_VISION4P_BASE, _T("执行前置视觉:重设基准"));
					}*/
				}
				menu.AppendMenuW(MF_SEPARATOR);
			}
			//menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
			//if (bEnable)
			//	menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
			menu.AppendMenuW(MF_SEPARATOR);
		}
		if ((m_nCurrentTask ^ -1) && bEnable/*&&!(theApp.m_cParam.m_PrjCfg.uGridCol^m_listobj.GetColumnCount())*/)
		{
			submenu.AppendMenuW(MF_STRING, VIEW_COL_ADD, _T("列数+"));
			if (theApp.m_cParam.m_PrjCfg.uGridCol >> 1)
				submenu.AppendMenuW(MF_STRING, VIEW_COL_SUB, _T("列数-"));
			submenu.AppendMenuW(MF_SEPARATOR);
		}
		submenu.AppendMenuW(MF_STRING, VIEW_STYLE, _T("切换详细视图"));
		menu.AppendMenuW(MF_POPUP | MF_STRING,
			(UINT)submenu.m_hMenu, _T("显示设置"));

	}
	else if (pWnd == &m_obj)
	{
		if (point != CPoint(-1, -1))
		{
			// 选择已单击的项: 
			m_obj.ScreenToClient(&ptCtrl);

			UINT flags = 0;
			HTREEITEM hTreeItem = m_obj.HitTest(ptCtrl, &flags);
			if (hTreeItem != NULL)
				m_obj.SelectItem(hTreeItem);
			m_selTreeItem = hTreeItem;//记录下选中的ITEM
			m_nCurrentTask = GetCurrentTask(m_selTreeItem);
			m_nCurrentAct = GetCurrentAct(m_selTreeItem);
		}
		m_obj.SetFocus();

		menu.CreatePopupMenu();
		submenu.CreatePopupMenu();
		CString str = m_obj.GetItemText(m_selTreeItem);

		if (m_nCurrentTask ^ -1)
		{
			TaskNode tn = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask);
			CString str_type = str.Left(2);
			if (str_type.Left(1) == _T("点"))
			{
				CMenu submenu3, submenu2;
				submenu2.CreatePopupMenu();
				if (bEnable)
				{
					submenu3.CreatePopupMenu();
					submenu3.AppendMenuW(MF_STRING, TASK_SETTOP, _T("置顶"));
					submenu3.AppendMenuW(MF_STRING, TASK_SETFRONT, _T("前移"));
					submenu3.AppendMenuW(MF_STRING, TASK_SETBACK, _T("后移"));
					submenu3.AppendMenuW(MF_STRING, TASK_SETBOT, _T("置底"));
					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu3.m_hMenu, _T("点序调整"));
				}
				//				menu.AppendMenuW(MF_SEPARATOR);
				menu.AppendMenuW(MF_STRING, TASK_ENABLE, tn.bOn ? _T("禁用任务") : _T("启用任务"));
				menu.AppendMenuW(MF_SEPARATOR);
				if (theApp.m_nIsHomeEnd & 0x01)
				{
					menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
					menu.AppendMenuW(MF_STRING, TASK_PROCESS_BOTH, _T("执行该点并加工"));
					menu.AppendMenuW(MF_STRING, MENU_ENDID, _T("***********"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_PROCESS, _T("执行该点"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, MOVE_TO, _T("移动至设定位"));
					if (tn.bTaskType & 0x01)
						menu.AppendMenuW(MF_STRING, MOVE_TO_VIEW, _T("移动至相机视角"));
					if (tn.nRefMarkIn /*| tn.nRefMarkOut*/)
						menu.AppendMenuW(MF_STRING, MOVE_TO_FIX, _T("移动至修正位"));
				}
				menu.AppendMenuW(MF_SEPARATOR);
				if (bEnable)
				{
					submenu.AppendMenuW(MF_STRING, TASK_ADD_VISION, _T("拍照点"));
					submenu.AppendMenuW(MF_STRING, TASK_ADD_PROCESS, _T("加工点"));
					if (theApp.m_cParam.nEnableCylinder)
					{
						submenu.AppendMenuW(MF_STRING, TASK_ADD_FLIPVISION, _T("翻转拍照点"));
						submenu.AppendMenuW(MF_STRING, TASK_ADD_FLIPPROCESS, _T("翻转加工点"));
					}
					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu.m_hMenu, _T("添加任务点"));
					submenu2.AppendMenuW(MF_STRING, TASK_DELE, _T("移除-所选任务"));
					submenu2.AppendMenuW(MF_SEPARATOR);
					submenu2.AppendMenuW(MF_STRING, TASK_DELE_FRONT, _T("移除-前置任务"));
					submenu2.AppendMenuW(MF_SEPARATOR);
					submenu2.AppendMenuW(MF_STRING, TASK_DELE_BACK, _T("移除-后置任务"));
					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu2.m_hMenu, _T("移除任务"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_ARRAY, _T("从该点添加阵列"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_COPY, _T("复制任务"));
					menu.AppendMenuW(MF_STRING, TASK_PASTE, _T("粘贴任务"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_CUT, _T("剪切任务"));
				}
			}
			else if (str_type == _T("坐标"))
			{
				menu.AppendMenuW(MF_STRING, MOVE_TO, _T("移动至设定位"));
				if (tn.bTaskType & 0x01)
					menu.AppendMenuW(MF_STRING, MOVE_TO_VIEW, _T("移动至相机视角"));
				menu.AppendMenuW(MF_SEPARATOR);
				if (bEnable)
				{
					submenu.AppendMenuW(MF_STRING, UPDATE_POS, _T("直接更新设定位"));
					if (tn.bTaskType & 0x01)
					{
						submenu.AppendMenuW(MF_SEPARATOR);
						submenu.AppendMenuW(MF_STRING, UPDATE_POS_FROM_CCD, _T("CCD中心更新设定位"));
					}
					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu.m_hMenu, _T("更新坐标"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
				}
			}
			else if (str_type.FindOneOf(_T("备作")) != -1)
			{
				if (m_nCurrentActType != 1)
					menu.AppendMenuW(MF_STRING, TASK_ACTION, _T("执行动作"));
				if (bEnable)
				{
					if (theApp.m_cParam.vEnableUseIO.size())
						submenu.AppendMenuW(MF_STRING, ACT_ADD_IO, _T("IO"));
					// 			submenu.AppendMenuW(MF_STRING, ACT_ADD_DA, _T("模拟量"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_MOVE, _T("移动"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_DELAY, _T("延时"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_LIGHT, _T("光源"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_PACKAGE, _T("工艺包"));
					if (tn.bTaskType & 0x01)
					{
						submenu.AppendMenuW(MF_STRING, ACT_ADD_BALLING, _T("锡球焊"));
					}
					else if (theApp.m_cParam.nActVision)
						submenu.AppendMenuW(MF_STRING, ACT_ADD_VISION, _T("视觉"));

					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu.m_hMenu, _T("添加动作"));
					menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, ACT_DELE_ALL, _T("移除全部动作"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, ACT_COPY, _T("复制动作"));
					menu.AppendMenuW(MF_STRING, ACT_PASTE, _T("粘贴动作"));
					menu.AppendMenuW(MF_SEPARATOR);
					menu.AppendMenuW(MF_STRING, ACT_CUT, _T("剪切动作"));
				}
			}
			else if (str_type == _T("视觉"))
			{
				if (str.Mid(2, 2) == _T("输出"))
				{
					menu.AppendMenuW(MF_STRING, TASK_VISION, _T("执行视觉"));
					if (bEnable)
					{
						submenu.AppendMenuW(MF_STRING, TASK_VISION_BASE, _T("执行"));
						menu.AppendMenuW(MF_POPUP | MF_STRING,
							(UINT)submenu.m_hMenu, _T("视觉设基准"));
					}
				}
				menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
			}
			else if (str_type == _T("加工"))
			{
				if (bEnable)
					menu.AppendMenuW(MF_STRING, TASK_EDIT_ATRRIB, _T("编辑属性"));
			}
			else if (str_type != _T("位移"))
			{
				if (m_nCurrentActType != 1)
					menu.AppendMenuW(MF_STRING, TASK_ACTION_TO, _T("执行动作"));
				if (bEnable)
				{
					if (theApp.m_cParam.vEnableUseIO.size())
						submenu.AppendMenuW(MF_STRING, ACT_ADD_IO, _T("IO"));
					// 			submenu.AppendMenuW(MF_STRING, ACT_ADD_DA, _T("模拟量"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_MOVE, _T("移动"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_DELAY, _T("延时"));
					submenu.AppendMenuW(MF_STRING, ACT_ADD_LIGHT, _T("光源"));
					if (tn.bTaskType & 0x01)
					{
						submenu.AppendMenuW(MF_STRING, ACT_ADD_BALLING, _T("锡球焊"));
						submenu.AppendMenuW(MF_STRING, ACT_ADD_PACKAGE, _T("工艺包"));
					}
					else if (theApp.m_cParam.nActVision)
						submenu.AppendMenuW(MF_STRING, ACT_ADD_VISION, _T("视觉"));
					menu.AppendMenuW(MF_POPUP | MF_STRING,
						(UINT)submenu.m_hMenu, _T("添加动作"));
					if (m_nCurrentAct ^ -1)
					{
						CMenu submenu2;
						submenu2.CreatePopupMenu();
						submenu2.AppendMenuW(MF_STRING, ACT_DELE, _T("移除-当前动作"));
						submenu2.AppendMenuW(MF_SEPARATOR);
						submenu2.AppendMenuW(MF_STRING, ACT_DELE_FRONT, _T("移除-前置动作"));
						submenu2.AppendMenuW(MF_STRING, ACT_DELE_BACK, _T("移除-后置动作"));
						if (m_nCurrentActType == 1)
							menu.AppendMenuW(MF_STRING, ACT_ENABLE, tn.cPreAction.vAction.at(m_nCurrentAct).bOn ? _T("禁用动作") : _T("启用动作"));
						else
							menu.AppendMenuW(MF_STRING, ACT_ENABLE, tn.cAction.vAction.at(m_nCurrentAct).bOn ? _T("禁用动作") : _T("启用动作"));
						menu.AppendMenuW(MF_POPUP | MF_STRING,
							(UINT)submenu2.m_hMenu, _T("移除动作"));
						menu.AppendMenuW(MF_STRING, TASK_EDIT_ACT, _T("编辑动作"));
						menu.AppendMenuW(MF_SEPARATOR);
						menu.AppendMenuW(MF_STRING, ACT_CUT, _T("剪切动作"));
						menu.AppendMenuW(MF_SEPARATOR);
						menu.AppendMenuW(MF_STRING, ACT_COPY, _T("复制动作"));
					}
					menu.AppendMenuW(MF_STRING, ACT_PASTE, _T("粘贴动作"));
				}
			}

		}
		else if (bEnable)
		{
			menu.AppendMenuW(MF_STRING, TASK_PASTE, _T("粘贴"));
			//		submenu.AppendMenuW(MF_STRING, TASK_ADD_DEF, _T("空跑点"));
			submenu.AppendMenuW(MF_STRING, TASK_ADD_VISION, _T("拍照点"));
			submenu.AppendMenuW(MF_STRING, TASK_ADD_PROCESS, _T("加工点"));
			if (theApp.m_cParam.nEnableCylinder)
			{
				submenu.AppendMenuW(MF_STRING, TASK_ADD_FLIPVISION, _T("翻转拍照点"));
				submenu.AppendMenuW(MF_STRING, TASK_ADD_FLIPPROCESS, _T("翻转加工点"));
			}
			menu.AppendMenuW(MF_POPUP | MF_STRING,
				(UINT)submenu.m_hMenu, _T("添加任务点"));
			menu.AppendMenuW(MF_STRING, TASK_DELE_ALL, _T("清空"));
			menu.AppendMenuW(MF_SEPARATOR);
			if (theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.size())
			{
				menu.AppendMenuW(MF_STRING, TASK_ALL_VISION, _T("执行视觉点:全部"));
				menu.AppendMenuW(MF_STRING, TASK_ALL_VISION_BASE, _T("执行视觉点:全部设基准"));
				menu.AppendMenuW(MF_SEPARATOR);
			}
		}
		else if (theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.size())
			menu.AppendMenuW(MF_STRING, TASK_ALL_VISION, _T("执行视觉点:全部"));

		menu.AppendMenuW(MF_SEPARATOR);
		CMenu  submenu2;
		submenu2.CreatePopupMenu();
		if (m_nViewStyle)
		{
			if (m_nViewStyle != 0x03)
				submenu2.AppendMenuW(MF_STRING, VIEW_TASK_V, _T("仅显示-视觉任务点"));
			if (m_nViewStyle != 0x05)
				submenu2.AppendMenuW(MF_STRING, VIEW_TASK_P, _T("仅显示-加工任务点"));
			if (m_nViewStyle != 0x01)
				submenu2.AppendMenuW(MF_STRING, VIEW_TASK_ALL, _T("显示-全部任务点"));
			submenu2.AppendMenuW(MF_SEPARATOR);
		}
		submenu2.AppendMenuW(MF_STRING, VIEW_STYLE, _T("切换状态视图"));
		menu.AppendMenuW(MF_POPUP | MF_STRING,
			(UINT)submenu2.m_hMenu, _T("显示设置"));
	}
	else return;
	if (menu.GetMenuItemCount())
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, point.x, point.y, this);
	menu.DestroyMenu();
}

void CMainCtrlDlg::OnCommandMy(UINT nID)
{
	if ((nID >= VIEW_STYLE) && (nID < MENU_ENDID))
	{
		switch (nID)
		{
		case VIEW_STYLE:
			m_nViewStyle = !m_nViewStyle;
			break;
		case VIEW_TASK_V:
			m_nViewStyle = 0x03;
			break;
		case VIEW_TASK_P:
			m_nViewStyle = 0x05;
			break;
		case VIEW_TASK_ALL:
			m_nViewStyle = 1;
			break;
		case VIEW_COL_ADD:
		case VIEW_COL_SUB:
		{
			CMyMessageBox dlg(_T("警告：列数影响换行判定\n确定修改吗？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDNO)
				break;
			if (VIEW_COL_ADD ^ nID)
				theApp.m_cParam.m_PrjCfg.uGridCol--;
			else
				theApp.m_cParam.m_PrjCfg.uGridCol++;
		}
		break;
		}
		PostMessage(WM_USER_UPDATEUI, 1);
		return;
	}
	if ((m_nCurrentTask < 0))
	{
		if ((nID < TASK_ADD_DEF) || (nID > TASK_COPY))
			return;
	}
	CString sz;
	int i(-1);
	BYTE nAx_X = X1_AXIS_NO;
	BYTE nAx_Y = (m_nCurWP ? Y2_AXIS_NO : Y1_AXIS_NO);
	BYTE nAx_Z = Z1_AXIS_NO;
	auto& task = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;
	switch (nID)
	{
	case MOVE_TO:
	case MOVE_TO_FIX:
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | (nID - MOVE_TO));
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case MOVE_TO_VIEW:
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 8);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case UPDATE_POS:
	{
		TaskNode& tn = task.at(m_nCurrentTask);
		if (tn.bTaskType & 0x01)
		{
			nAx_X = X2_AXIS_NO;
			nAx_Z = Z2_AXIS_NO;
			if (!theApp.IsCamSafe())
			{
				sz.Format(_T("喷嘴在相机上方区域...请移开"));
				theApp.AddedProcessMsg(LOG_WARN, sz);
				return;
			}
		}
		if ((theApp.m_GgMotion.m_dAxisCurPos[nAx_X] > theApp.m_cParam.m_PrjCfg.dMidX[tn.bTaskType & 0x01]) ^ (m_nCurWP == theApp.m_cParam.nAxDirType))
		{
			CMyMessageBox dlg(_T("警告：无效设置，请确认所处工位"), _T("重要提示"), MB_OK, 2);
			dlg.DoModal();
			break;
		}
		CMyMessageBox dlg(_T("警告：确定修改吗？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDNO)
			break;
		tn.EndPoint[0] = theApp.m_GgMotion.m_dAxisCurPos[nAx_X];
		tn.EndPoint[1] = theApp.m_GgMotion.m_dAxisCurPos[nAx_Y];
		tn.EndPoint[2] = theApp.m_GgMotion.m_dAxisCurPos[nAx_Z];
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
	break;
	case UPDATE_POS_FROM_CCD:
	{
		if ((theApp.m_GgMotion.m_dAxisCurPos[nAx_X] > theApp.m_cParam.m_PrjCfg.dMidX[0]) ^ (m_nCurWP == theApp.m_cParam.nAxDirType))
		{
			CMyMessageBox dlg(_T("警告：无效设置，请确认所处工位"), _T("重要提示"), MB_OK, 2);
			dlg.DoModal();
			break;
		}
		TaskNode& tn = task.at(m_nCurrentTask);
		tn.EndPoint[0] = theApp.m_GgMotion.m_dAxisCurPos[nAx_X] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][0];
		tn.EndPoint[1] = theApp.m_GgMotion.m_dAxisCurPos[nAx_Y] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][1];
		tn.EndPoint[2] = theApp.m_GgMotion.m_dAxisCurPos[nAx_Z] + theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nCurWP][2];
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
	break;
	case TASK_PROCESS:
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 2);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case TASK_PROCESS_BOTH:
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask % (task.size() / 2);
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 9);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case TASK_VISION:
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 3);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case TASK_VISION_BASE:
	{
		CMyMessageBox dlg(_T("警告：确定执行重设视觉基准吗？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDNO)
			break;
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 4);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(3, 1000, NULL);
	}
	break;
	case TASK_VISION4P:
		for (i = m_nCurrentTask - 1; i >= 0; i--)
		{
			if (task.at(i).bOn && ((task.at(i).bTaskType & 0x01) == 0) && (task.at(i).nRefMarkOut == task.at(m_nCurrentTask).nRefMarkIn))
				break;
		}
		if (i >= 0)
		{
			theApp.m_nCurTaskObj[m_nCurWP] = i;
			theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 3);
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			SetTimer(2, 500, NULL);
		}
		else
		{
			CMyMessageBox dlg(_T("警告：并无有效前置视觉任务点"), _T("重要提示"), MB_OK, 5);
			dlg.DoModal();
		}
		break;
	case TASK_VISION4P_BASE:
		for (i = m_nCurrentTask - 1; i >= 0; i--)
		{
			if (task.at(i).bOn && (task.at(i).bTaskType == 0) && (task.at(i).nRefMarkOut == task.at(m_nCurrentTask).nRefMarkIn))
				break;
		}
		if (i >= 0)
		{
			CMyMessageBox dlg(_T("警告：确定执行重设视觉基准吗？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDNO)
				break;
			theApp.m_nCurTaskObj[m_nCurWP] = i;
			theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 4);
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			SetTimer(3, 1000, NULL);
		}
		else
		{
			CMyMessageBox dlg(_T("警告：并无有效前置视觉任务点"), _T("重要提示"), MB_OK, 5);
			dlg.DoModal();
		}
		break;
	case TASK_ACTION:
		if (!theApp.IsCamSafe())
		{
			sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
			theApp.AddedProcessMsg(LOG_WARN, sz);
			return;
		}
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 5);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case TASK_ACTION_TO:
		if (!theApp.IsCamSafe())
		{
			sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
			theApp.AddedProcessMsg(LOG_WARN, sz);
			return;
		}
		theApp.m_nCurTaskObj[m_nCurWP] = m_nCurrentTask;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_ACT, (m_nCurWP << 8) | (m_nCurrentAct + 1));
		SetTimer(1, 500, NULL);
		break;
	case TASK_ENABLE:
	{
		BYTE& tn = task.at(m_nCurrentTask).bOn;
		tn = tn ? 0 : 0x01;
		task.at(m_nCurrentTask).nRunSts = tn;
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
	break;
	case TASK_EDIT_ATRRIB:
		SetTaskDetail();
		break;
	case TASK_ADD_VISION:
	case TASK_ADD_PROCESS:
	case TASK_ADD_FLIPVISION:
	case TASK_ADD_FLIPPROCESS:
		AddTask(nID - TASK_ADD_VISION);
		break;
	case TASK_ALL_VISION:
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 6);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(2, 500, NULL);
		break;
	case TASK_ALL_VISION_BASE:
	{
		CMyMessageBox dlg(_T("警告：确定执行全部重设视觉基准吗？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDNO)
			break;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_SEMI, (m_nCurWP << 8) | 7);
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		SetTimer(3, 1000, NULL);
	}
	break;
	case TASK_DELE:
	{
		CMyMessageBox dlg(_T("确定移除所选任务点？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			/*
						task.erase(task.begin() + m_nCurrentTask);
						PostMessage(WM_USER_UPDATEUI, 10+DELE_DATA, m_nCurrentTask);
			*/
			std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
			if (vIndex.size() != 2)
				return;
			vIndex = m_obj.GetIndexOfSelect(TRUE);
			for (auto i : vIndex)
			{
				int nIndex(i);
				if (m_nViewStyle > 1)
				{
					nIndex = GetTaskIndex(i);
					if (nIndex == -1)
						continue;
				}
				task.erase(task.begin() + nIndex);
			}
			m_nCurrentTask = 0;
			PostMessage(WM_USER_UPDATEUI, 1);
		}
	}
	break;
	case TASK_DELE_FRONT:
		if (m_nCurrentTask) {
			CMyMessageBox dlg(_T("确定移除此任务点的前置任务？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				switch (m_nViewStyle)
				{
				case 1:
					task.erase(task.begin(), task.begin() + m_nCurrentTask);
					break;
				case 3:
					for (i = m_nCurrentTask; i;)
					{
						if ((task.at(--i).bTaskType & 0x01) == 0)
							task.erase(task.begin() + i);
					}
					break;
				case 5:
					for (i = m_nCurrentTask; i;)
					{
						if (task.at(--i).bTaskType & 0x01)
							task.erase(task.begin() + i);
					}
					break;
				}
				m_nCurrentTask = 0;
				PostMessage(WM_USER_UPDATEUI, 1);
			}
		}
		break;
	case TASK_DELE_BACK:
		if ((m_nCurrentTask + 1) < (int)task.size()) {
			CMyMessageBox dlg(_T("确定移除此任务点的后置任务？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				switch (m_nViewStyle)
				{
				case 1:
					task.resize(m_nCurrentTask + 1);
					break;
				case 3:
					for (i = task.size() - 1; i > m_nCurrentTask; --i)
					{
						if ((task.at(i).bTaskType & 0x01) == 0)
							task.erase(task.begin() + i);
					}
					break;
				case 5:
					for (i = task.size() - 1; i > m_nCurrentTask; --i)
					{
						if (task.at(i).bTaskType & 0x01)
							task.erase(task.begin() + i);
					}
					break;
				}
				PostMessage(WM_USER_UPDATEUI, 1);
			}
		}
		break;
	case TASK_DELE_ALL:
	{
		CMyMessageBox dlg(_T("确定移除全部任务点？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			task.clear();
			PostMessage(WM_USER_UPDATEUI, 1);
		}
	}
	break;
	case ACT_ENABLE:
	{
		BYTE& sts = m_nCurrentActType == 1 ? task.at(m_nCurrentTask).cPreAction.vAction.at(m_nCurrentAct).bOn : task.at(m_nCurrentTask).cAction.vAction.at(m_nCurrentAct).bOn;
		sts = sts ? 0 : 0x01;
		if (m_nViewStyle > 1)
			PostMessage(WM_USER_UPDATEUI, 1);
		else
			PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	}
	break;
	case TASK_EDIT_ACT:
		SetActDetail();
		break;
	case TASK_COPY:
		TaskCopy();
		break;
	case TASK_PASTE:
		TaskPaste();
		break;
	case TASK_CUT:
		TaskCut();
		break;
	case TASK_ARRAY:
		AddTaskArray();
		break;
	case TASK_SETTOP:
		if (m_nCurrentTask)
		{
			std::vector<TaskNode>::iterator it = task.insert(task.begin(), task[m_nCurrentTask]);
			task.erase(it + m_nCurrentTask + 1);
			PostMessage(WM_USER_UPDATEUI, 1);
		}
		break;
	case TASK_SETBOT:
		if ((m_nCurrentTask + 1) < task.size())
		{
			task.push_back(task[m_nCurrentTask]);
			task.erase(task.begin() + m_nCurrentTask);
			PostMessage(WM_USER_UPDATEUI, 1);
		}
		break;
	case TASK_SETFRONT:
		if (m_nCurrentTask)
		{
			std::swap(task[m_nCurrentTask], task[m_nCurrentTask - 1]);
			PostMessage(WM_USER_UPDATEUI, 1);
		}
		break;
	case TASK_SETBACK:
		if ((m_nCurrentTask + 1) < task.size())
		{
			std::swap(task[m_nCurrentTask], task[m_nCurrentTask + 1]);
			PostMessage(WM_USER_UPDATEUI, 1);
		}
		break;
	case ACT_ADD_IO:
	case ACT_ADD_DA:
	case ACT_ADD_MOVE:
	case ACT_ADD_DELAY:
	case ACT_ADD_BALLING:
	case ACT_ADD_PACKAGE:
	case ACT_ADD_LIGHT:
	case ACT_ADD_VISION:
		AddAct(nID - ACT_ADD_IO);
		break;
	case ACT_DELE:
	{
		CMyMessageBox dlg(_T("确定移除此动作？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			auto& ss = m_nCurrentActType == 1 ? task.at(m_nCurrentTask).cPreAction.vAction : task.at(m_nCurrentTask).cAction.vAction;
			ss.erase(ss.begin() + m_nCurrentAct);
			if (m_nViewStyle > 1)
				PostMessage(WM_USER_UPDATEUI, 1);
			else
				PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
		}
	}
	break;
	case ACT_DELE_FRONT:
		if (m_nCurrentAct > 0) {
			CMyMessageBox dlg(_T("确定移除此动作的前置动作？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				auto& ss = m_nCurrentActType == 1 ? task.at(m_nCurrentTask).cPreAction.vAction : task.at(m_nCurrentTask).cAction.vAction;
				ss.erase(ss.begin(), ss.begin() + m_nCurrentAct);
				if (m_nViewStyle > 1)
					PostMessage(WM_USER_UPDATEUI, 1);
				else
					PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
			}
		}
		break;
	case ACT_DELE_BACK:
	{
		auto& ss = m_nCurrentActType == 1 ? task.at(m_nCurrentTask).cPreAction.vAction : task.at(m_nCurrentTask).cAction.vAction;
		if ((m_nCurrentAct + 1) < (int)ss.size()) {
			CMyMessageBox dlg(_T("确定移除此动作的后置动作？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				ss.resize(m_nCurrentAct + 1);
				if (m_nViewStyle > 1)
					PostMessage(WM_USER_UPDATEUI, 1);
				else
					PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
			}
		}
	}
	break;
	case ACT_DELE_ALL:
	{
		CMyMessageBox dlg(_T("确定移除全部动作？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			if (m_nCurrentActType == 1)
				task.at(m_nCurrentTask).cPreAction.vAction.clear();
			else
				task.at(m_nCurrentTask).cAction.vAction.clear();
			if (m_nViewStyle > 1)
				PostMessage(WM_USER_UPDATEUI, 1);
			else
				PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
		}
	}
	break;
	case ACT_COPY:
		ActCopy();
		break;
	case ACT_PASTE:
		ActPaste();
		break;
	case ACT_CUT:
		ActCut();
		break;
	}
	theApp.m_bChangeSet = 1;
}

void CMainCtrlDlg::PasteTask(COleDataObject& dataObject)
{
	// get file refering to clipboard data
	CSharedFile* pFile = (CSharedFile*)dataObject.GetFileData(theApp.m_cfTask);
	if (pFile == NULL)
		return;
	CTaskPoint tp;
	// connect the file to the archive
	TRY
	{
		theApp.m_cParam.TaskNodeRW(pFile,tp);
	}
		CATCH_ALL(e)
	{
		delete pFile;
		THROW_LAST();
	}
	END_CATCH_ALL
		if (tp.nCount)
		{
			auto& ss = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;
			if (m_nCurrentTask ^ -1)
			{
				ss.insert(ss.begin() + m_nCurrentTask, tp.vTaskList.begin(), tp.vTaskList.end());
			}
			else
			{
				ss.insert(ss.end(), tp.vTaskList.begin(), tp.vTaskList.end());
			}
		}
	delete pFile;
	PostMessage(WM_USER_UPDATEUI, 1);
	//	PostMessage(WM_USER_UPDATEUI, 10+ADD_MULITDATA, m_nCurrentTask);
}

void CMainCtrlDlg::PasteAct(COleDataObject& dataObject)
{
	// get file refering to clipboard data
	CSharedFile* pFile = (CSharedFile*)dataObject.GetFileData(theApp.m_cfAct);
	if (pFile == NULL || (m_nCurrentTask == -1))
		return;
	CProcessAction tp;
	// connect the file to the archive
	TRY
	{
		theApp.m_cParam.ActNodeRW(pFile,tp);
	}
		CATCH_ALL(e)
	{
		delete pFile;
		THROW_LAST();
	}
	END_CATCH_ALL
		if (tp.nCount)
		{
			auto& ss = m_nCurrentActType == 1 ? theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cPreAction : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction;
			if (m_nCurrentAct ^ -1)
			{
				ss.vAction.insert(ss.vAction.begin() + m_nCurrentAct, tp.vAction.begin(), tp.vAction.end());
			}
			else
			{
				ss.vAction.insert(ss.vAction.end(), tp.vAction.begin(), tp.vAction.end());
			}
		}
	delete pFile;
	PostMessage(WM_USER_UPDATEUI, 1, 1);
}

BOOL CMainCtrlDlg::TaskCopy()
{
	// 复制到剪贴板
	if (m_nCurrentTask == -1)
		return FALSE;
	CSharedFile file;
	COleDataSource* pDataSource = NULL;
	CTaskPoint tp;
	std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
	if (vIndex.size() != 2)
		return FALSE;
	vIndex = m_obj.GetIndexOfSelect();
	tp.vTaskList.reserve(vIndex.size());
	for (auto i : vIndex)
	{
#ifdef DEBUG
		CString str;
		str.Format(_T("选择的序号/数量：%d/%d\n"), i + 1, m_obj.GetSelectedCount());
		theApp.AddedProcessMsg(LOG_DEBUG, str);
#endif // DEBUG
		int nIndex(i);
		if (m_nViewStyle > 1)
		{
			nIndex = GetTaskIndex(i);
			if (nIndex == -1)
				continue;
		}
		tp.vTaskList.push_back(theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(nIndex));
	}
	theApp.m_cParam.TaskNodeRW(&file, tp, TRUE);
	TRY
	{
		pDataSource = new COleDataSource;
	// put on local format instead of or in addation to
	pDataSource->CacheGlobalData(theApp.m_cfTask, file.Detach());
	pDataSource->SetClipboard();

	}
		CATCH_ALL(e)
	{
		delete pDataSource;
		THROW_LAST();
	}
	END_CATCH_ALL
		return TRUE;
}

BOOL CMainCtrlDlg::TaskCut()
{
	if ((m_nCurrentTask == -1) || theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	TaskCopy();
	std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
	if (vIndex.size() != 2)
		return FALSE;
	vIndex = m_obj.GetIndexOfSelect(TRUE);
	for (auto i : vIndex)
	{
		int nIndex(i);
		if (m_nViewStyle > 1)
		{
			nIndex = GetTaskIndex(i);
			if (nIndex == -1)
				continue;
		}
		theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.erase(theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.begin() + nIndex);
	}
	PostMessage(WM_USER_UPDATEUI, 1);
	return TRUE;
}

BOOL CMainCtrlDlg::TaskPaste()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	COleDataObject dataObject;
	dataObject.AttachClipboard();
	if (!dataObject.IsDataAvailable(theApp.m_cfTask))
		return FALSE;
	PasteTask(dataObject);
	return TRUE;
}

BOOL CMainCtrlDlg::ActCopy()
{
	// 复制到剪贴板
	if (m_nCurrentTask == -1)
		return FALSE;
	CSharedFile file;
	COleDataSource* pDataSource = NULL;
	CProcessAction tp;
	auto& ss = m_nCurrentActType == 1 ? theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cPreAction : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction;
	if (m_nCurrentAct == -1)
	{
		tp = ss;
	}
	else
	{
		//		tp.vAction.assign(1, theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction.vAction.at(m_nCurrentAct));
		std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
		if (vIndex.size() != 4)
			return FALSE;
		vIndex = m_obj.GetIndexOfSelect();
		tp.vAction.reserve(vIndex.size());
		for (auto i : vIndex)
		{
#ifdef DEBUG
			CString str;
			str.Format(_T("选择的序号/数量：%d/%d\n"), i + 1, m_obj.GetSelectedCount());
			theApp.AddedProcessMsg(LOG_DEBUG, str);
#endif // DEBUG
			tp.vAction.push_back(ss.vAction.at(i));
		}
	}

	theApp.m_cParam.ActNodeRW(&file, tp, TRUE);

	TRY
	{
		pDataSource = new COleDataSource;
	// put on local format instead of or in addation to
	pDataSource->CacheGlobalData(theApp.m_cfAct, file.Detach());
	pDataSource->SetClipboard();

	}
		CATCH_ALL(e)
	{
		delete pDataSource;
		THROW_LAST();
	}
	END_CATCH_ALL
		return TRUE;
}

BOOL CMainCtrlDlg::ActCut()
{
	if ((m_nCurrentTask == -1) || theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	ActCopy();
	auto& ss = m_nCurrentActType == 1 ? theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cPreAction.vAction : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList.at(m_nCurrentTask).cAction.vAction;

	if (m_nCurrentAct == -1)
		ss.clear();
	else {
		std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
		if (vIndex.size() != 4)
			return FALSE;
		vIndex = m_obj.GetIndexOfSelect(TRUE);
		for (auto i : vIndex)
		{
			ss.erase(ss.begin() + i);
		}
	}
	if (m_nViewStyle > 1)
		PostMessage(WM_USER_UPDATEUI, 1);
	else
		PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	return TRUE;
}

BOOL CMainCtrlDlg::ActPaste()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	COleDataObject dataObject;
	dataObject.AttachClipboard();
	if (!dataObject.IsDataAvailable(theApp.m_cfAct))
		return FALSE;
	PasteAct(dataObject);
	if (m_nViewStyle > 1)
		PostMessage(WM_USER_UPDATEUI, 1);
	else
		PostMessage(WM_USER_UPDATEUI, 10, m_nCurrentTask);
	return TRUE;
}

void CMainCtrlDlg::OnBnClickedCheckAutoclean()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	theApp.m_cParam.m_PrjCfg.bAutoClean = ((CButton*)GetDlgItem(IDC_CHECK_AUTOCLEAN))->GetCheck();
	theApp.m_bChangeSet = 1;
}

void CMainCtrlDlg::OnBnClickedCheckLcerrormod()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	CButton* pBtn = (CButton*)GetDlgItem(IDC_CHECK_LCERRORMOD);
	theApp.m_cParam.m_PrjCfg.nLocErrorMode = pBtn->GetCheck();

	if (theApp.m_cParam.m_PrjCfg.nLocErrorMode == 2)
		pBtn->SetWindowTextW(_T("视觉失败退料"));
	else
		pBtn->SetWindowTextW(_T("视觉失败介入"));

	theApp.m_bChangeSet = 1;
}

void CMainCtrlDlg::OnBnClickedCheckDisableSafe()
{
	UpdateData();
	bool nsts = !((CButton*)GetDlgItem(IDC_CHECK_DISABLESAFE))->GetCheck();
	if (nsts)
	{
		theApp.m_cParam.nEnableSafetyDev |= 0x01;
		theApp.m_bSaftyDevice |= 0x01;
	}
	else
	{
		theApp.m_cParam.nEnableSafetyDev &= 0xfe;
		theApp.m_bSaftyDevice &= 0xfe;
	}
	theApp.m_bChangeSet = 1;
}

void CMainCtrlDlg::OnBnDoubleclickedStaticProduct()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.m_dCostTime[m_nCurWP][0] = 0;
	theApp.m_dCostTime[m_nCurWP][1] = 0;
	PostMessage(WM_USER_UPDATEUI, 3, m_nCurWP);
}

void CMainCtrlDlg::OnTvnGetInfoTipTree(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTVGETINFOTIP pGetInfoTip = reinterpret_cast<LPNMTVGETINFOTIP>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	CPoint pt;
	UINT flag(0);
	GetCursorPos(&pt);
	m_obj.ScreenToClient(&pt);
	HTREEITEM hTreeItem = m_obj.HitTest(pt, &flag);
	int nCurrentTask = GetCurrentTask(pGetInfoTip->hItem);

	if ((nCurrentTask ^ -1))
	{
		CString str;
		auto& ss = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;

		if (nCurrentTask < ss.size())
		{
			str = ss.at(nCurrentTask).stepInfo;
			if (!str.IsEmpty())
			{
				str = _T("任务描述：\r\n") + str;
				_tcsncpy_s(pGetInfoTip->pszText, pGetInfoTip->cchTextMax, str, _TRUNCATE);
			}
		}
	}
	*pResult = 0;
}

void CMainCtrlDlg::OnBnClickedButtonYload()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.AddedProcessMsg(LOG_DEBUG, _T("上料位按钮被点击"));

	theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (m_nCurWP << 8) | theApp.LOAD_POS);

}

void CMainCtrlDlg::CreateVarList()
{
	m_listobj.SetListMode();
	m_listobj.SetAutoSizeStyle();
	m_listobj.SetGridBkColor(LightSteelBlue);
	m_listobj.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listobj.EnableSelection(FALSE);
	m_listobj.EnableAnimation(TRUE, 300);
	m_listobj.SetEditable(FALSE);
	m_listobj.SetDefCellWidth(theApp.m_cParam.m_PrjCfg.szGridCell.cx);
	m_listobj.SetDefCellHeight(theApp.m_cParam.m_PrjCfg.szGridCell.cy);
}

void CMainCtrlDlg::UpdateVarList()
{
	UINT nIndex(0);
	UINT nRow(0);
	UINT nCol(0);
	UINT nR(0);
	UINT nC(0);
	UINT nTotal(0);
	LONG_PTR nOrder(1);
	CString szNo;
	std::unique_lock<std::mutex> _lock(m_mutex);
	m_listobj.DeleteAllItems();
	// 	m_listobj.ResetFlickedRange();
	for (auto& i : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList)
	{
		if (i.bTaskType & 0x01)
			nTotal++;
	}
	nCol = theApp.m_cParam.m_PrjCfg.uGridCol;
	if (nCol > nTotal)
		nCol = nTotal;
	if (!nCol)
		nCol = 1;
	nRow = nTotal / nCol;
	if (nTotal % nCol)
		nRow++;
	m_listobj.SetColumnCount(nCol);
	m_listobj.SetRowCount(nRow);
	for (auto& i : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList)
	{
		if (i.bTaskType & 0x01)
		{
			nR = nIndex / nCol;
			nC = nIndex % nCol;
			szNo.Format(_T("%03d"), ++nIndex);
			if (!i.bOn)
			{
				szNo = _T("禁用\n") + szNo;
				DWORD dwFlags = m_listobj.GetItemFormat(nR, nC);
				dwFlags |= DT_WORDBREAK;
				dwFlags &= ~DT_SINGLELINE;

				m_listobj.SetItemFormat(nR, nC, dwFlags);
			}
			m_listobj.SetItemText(nR, nC, szNo);
			m_listobj.SetItemData(nR, nC, nOrder);
			m_listobj.SetItemBkColour(nR, nC, theApp.m_cParam.cfg_RunColor[i.nRunSts]);
			m_listobj.EnableItemAnimation(nR++, nC, i.nRunSts == 2);
		}
		nOrder++;
	}
	m_listobj.SetRowCount(nR);
	m_listobj.AutoSize();
	m_listobj.ExpandToFit(FALSE);
}

void CMainCtrlDlg::UpdateVarListSize()
{
	if (IsWindow(m_listobj.m_hWnd))
	{
		CRect Rc;
		GetDlgItem(IDC_STATIC_PRODUCT)->GetWindowRect(Rc);
		ScreenToClient(Rc);
		Rc.DeflateRect(5, 30, 5, 5);
		m_listobj.MoveWindow(Rc);
		m_listobj.ExpandToFit();
	}
}

void CMainCtrlDlg::OnUpdateSts(BYTE nWp, UINT nIndex, BYTE loc)
{
	if (nWp ^ m_nCurWP)
		return;
	BYTE bRefresh(0);
	LONG_PTR nOrder(0);
	auto& t = theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList;
	std::unique_lock<std::mutex> _lock(m_mutex, std::try_to_lock);
	if (!_lock)
		return;
	for (int nRow = 0; nRow < m_listobj.GetRowCount(); nRow++)
	{
		for (int nCol = 0; nCol < m_listobj.GetColumnCount(); nCol++)
		{
			nOrder = m_listobj.GetItemData(nRow, nCol);
			if (!nOrder)
				continue;

			if (nIndex)
			{
				if (nOrder ^ nIndex)
					continue;
			}
			nOrder--;
			if (nOrder >= (int)t.size())
				return;
			BYTE nSts = t.at(nOrder).nRunSts;
			if (loc) {
				CString szNo;
				int i = m_listobj.GetColumnCount() * nRow + nCol + 1;
				szNo.Format(_T("%03d"), i);
				if (!nSts)
					szNo = _T("禁用\n") + szNo;
				m_listobj.SetItemText(nRow, nCol, szNo);

			}
			m_listobj.SetItemBkColour(nRow, nCol, theApp.m_cParam.cfg_RunColor[nSts]);
			m_listobj.EnableItemAnimation(nRow, nCol, nSts == 2);
			if (nIndex)
			{
				m_listobj.Refresh(nRow, nCol);
				return;
			}
			bRefresh |= 0x01;
		}
	}
	if (bRefresh)
		m_listobj.Refresh();
}

void CMainCtrlDlg::OnGridEndEdit(NMHDR* pNotifyStruct, LRESULT* pResult)
{
	*pResult = 0;
}

void CMainCtrlDlg::OnGridClick(NMHDR* pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	*pResult = 0;
}

void CMainCtrlDlg::OnNMDClickList(NMHDR* pNMHDR, LRESULT* pResult)
{
	BOOL 	blowEnable = theApp.GetUserType() && !theApp.m_bAutoThreadAlive;
	if (!blowEnable )
		return;
	CPoint pt;
	UINT flag(0);
	GetCursorPos(&pt);
	if (pt != CPoint(-1, -1))
	{
		// 选择已单击的项: 
		m_listobj.ScreenToClient(&pt);
		CCellID cell;
		cell = m_listobj.GetCellFromPt(pt);
		m_nCurrentTask = m_listobj.GetItemData(cell.row, cell.col) - 1;
	}
	else
		m_nCurrentTask = -1;
	m_nCurrentAct = -1;
	if (m_nCurrentTask >= 0) {
		OnCommandMy(TASK_ENABLE);
	}
}


void CMainCtrlDlg::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	UpdateVarListSize();
	// TODO: 在此处添加消息处理程序代码
}

void CMainCtrlDlg::OnStnClickedButtonClamp()
{
	// TODO: 在此添加控件通知处理程序代码
	static BYTE nSts = 0x03;
	if (theApp.m_cParam.nEnableCylinder && (nSts == 0x03))
	{
		nSts = m_nCurrentClamp == 0 ? 1 : 0;
		if (nSts == 0)
		{
			if (/*theApp.m_cParam.In_ClampCylinder[m_nCurWP][0]&& */theApp.m_cParam.In_Cylinder[m_nCurWP][1])
			{
				CMyMessageBox dlg(_T("请确认强制松开夹持，是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
				if (dlg.DoModal() == IDNO)
					return;
			}
		}
		thread x([=]() {
			//			theApp.OperateCylinder(0, theApp.m_cParam.Ou_ClampCylinder[m_nCurWP][1>>nSts]);
			theApp.OperateCylinder(nSts, theApp.m_cParam.Ou_ClampCylinder[m_nCurWP][1]);
			PostMessage(WM_USER_UPDATEUI, 7);
			nSts = 0x03;
			});
		x.detach();
	}
}

void CMainCtrlDlg::OnStnClickedButtonFlip()
{
	// TODO: 在此添加控件通知处理程序代码
	static BYTE nSts = 0x03;
	if (theApp.m_cParam.nEnableCylinder && (nSts == 0x03))
	{
		nSts = m_nCurrentFlip == 0 ? 1 : 0;
		if (nSts == 1)
		{
			if (0/*theApp.m_cParam.In_ClampCylinder[m_nCurWP][0] && !theApp.m_cParam.In_ClampCylinder[m_nCurWP][1]*/)
			{
				CMyMessageBox dlg(_T("请确认强制翻转，是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
				if (dlg.DoModal() == IDNO)
					return;
			}
		}

		thread x([=]() {
			theApp.SetDockReady(m_nCurWP, nSts);
			nSts = 0x03;
			});
		x.detach();
	}
}
