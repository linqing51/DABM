
// ReBallingDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ReBallingDlg.h"
#include "Common.h"
#include "MyMessageBox.h"

// CMainDlg 对话框

IMPLEMENT_DYNCREATE(CMainDlg, CFormView)

CMainDlg::CMainDlg(CWnd* pParent /*=NULL*/)
	: CFormView(CMainDlg::IDD)
{

}

CMainDlg::~CMainDlg()
{
}

void CMainDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	int i = 0;
	DDX_Control(pDX, IDC_STATIC1 , m_lStatus);
	DDX_Control(pDX, IDC_COMBO1, m_cPositionChs);
	DDX_Control(pDX, IDC_CHECK00 , m_btnCheck);
}

BOOL CMainDlg::PreTranslateMessage(MSG * pMsg)
{
	int buID;
	if (pMsg->message == WM_LBUTTONDBLCLK)//
	{
		buID = GetWindowLong(pMsg->hwnd, GWL_ID);
		DlgItemDbClick(buID);
	}
	else if (pMsg->message == WM_RBUTTONDBLCLK)
	{
		buID = GetWindowLong(pMsg->hwnd, GWL_ID);
		DlgItemDbClick(buID, 1);
	}
	return CFormView::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CMainDlg, CFormView)
	ON_WM_TIMER()
	/****/
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDC_CHECK_ENABLE, &CMainDlg::OnBnClickedCheckEnable)
	ON_BN_CLICKED(IDC_BUTTON_HOME, &CMainDlg::OnBnClickedButtonHome)
	ON_CBN_SELCHANGE(IDC_COMBO1, &CMainDlg::OnCbnSelchangeCombo1)
	ON_BN_CLICKED(IDC_BUTTON_PUSHBALL, &CMainDlg::OnBnClickedButtonPushball)
	ON_BN_CLICKED(IDC_BUTTON_LASER, &CMainDlg::OnBnClickedButtonLaser)
	ON_BN_CLICKED(IDC_BUTTON_CLEAN, &CMainDlg::OnBnClickedButtonClean)
	ON_BN_CLICKED(IDC_BUTTON_BALLTEST, &CMainDlg::OnBnClickedButtonTest)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CMainDlg::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_APPLY2, &CMainDlg::OnBnClickedButtonApply2)
	ON_BN_CLICKED(IDC_CHECK00, &CMainDlg::OnBnClickedCheck00)
	ON_BN_CLICKED(IDC_BUTTON_TUN, &CMainDlg::OnBnClickedButtonTun)
	ON_BN_CLICKED(IDC_BUTTON_REDLIGHT, &CMainDlg::OnBnClickedButtonRedlight)
	ON_BN_CLICKED(IDC_BUTTON_BALLRESET, &CMainDlg::OnBnClickedButtonBallreset)
END_MESSAGE_MAP()


// CMainDlg 消息处理程序

void CMainDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	CStatic* pStatic = NULL;
	pStatic = (CStatic*)GetDlgItem(IDC_PICT01);
	m_hGrayBitmap = pStatic->GetBitmap();
	pStatic = (CStatic*)GetDlgItem(IDC_PICT00);
	m_hGreenBitmap = pStatic->GetBitmap();
	pStatic->SetBitmap(m_hGrayBitmap);

	pStatic = (CStatic*)GetDlgItem(IDC_PICT01);
	pStatic->SetBitmap(m_hGreenBitmap);

	m_lStatus.SetBkColor(GreenYellow);
	CString str;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
	for (BYTE i = 0; i < MAX_LASERPARAM; i++)
	{
		str.Format(_T("%02d"), i + 1);
		pCombox->AddString(str);
	}
	((CButton*)GetDlgItem(IDC_CHECK_ENABLE))->SetCheck(TRUE);
	m_btnCheck.SetImage(IDB_BITMAP_OFF);
	m_btnCheck.SetCheckedImage(IDB_BITMAP_ON);
	m_btnCheck.m_bRightImage = TRUE;
	m_btnCheck.m_nFlatStyle = CMFCButton::BUTTONSTYLE_SEMIFLAT;
	m_btnCheck.SetCheck(theApp.m_cParam.nDisksolderMode);
	return ;  
}

void CMainDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case 2:
		if (theApp.m_nSemiBallRun == theApp.STANDBY)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			KillTimer(nIDEvent);
		}
		break;
	case 3:
		break;
	case 4:
		KillTimer(nIDEvent);
		break;
	case 5:
		KillTimer(nIDEvent);
		break;
	case 55:
		KillTimer(nIDEvent);
		break;
	case 56:
		break;
	}

	CFormView::OnTimer(nIDEvent);
}

void CMainDlg::DlgItemDbClick(UINT idCtl, BYTE nType)
{
	if ((idCtl == IDC_STATIC_DISC) && (theApp.m_nSemiBallRun == CMainApp::STANDBY))
	{
		theApp.m_nSemiBallRun = CMainApp::DISC_ONEMOVE;
		SetEvent(theApp.m_hBallProcStartEvent);
	}
	else if (idCtl == IDC_STATIC1) {
		m_bDisMode ^= 0x01;
		PostMessage(WM_USER_UPDATEUI, 2, 0);
	}
}

LRESULT CMainDlg::OnUpdateDlg(WPARAM wParam, LPARAM lParam)
{
	CStatic* pState = NULL;
	CString sz;
	UINT i(0);
	int j(0);
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_nSemiBallRun &&lParam;
	HBITMAP old(NULL);
	switch (wParam)
	{
	case 0:
		for (i = 0; i < 4; i++)
		{
			GetDlgItem(IDC_EDIT1 + i)->EnableWindow(bEnable);
			GetDlgItem(IDC_EDIT5 + i)->EnableWindow(bEnable&&theApp.m_cParam.nFollowLaser);
		}
		for (i = 0; i < 6; i++)
			GetDlgItem(IDC_EDIT9 + i)->EnableWindow(bEnable);
		GetDlgItem(IDC_EDIT15)->EnableWindow(bEnable);

		m_btnCheck.EnableWindow(bEnable);
		GetDlgItem(IDC_CHECK_ENABLE)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_HOME)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_APPLY2)->EnableWindow(bEnable);
// 		GetDlgItem(IDC_BUTTON_RESET)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_BALLTEST)->EnableWindow(bEnable&&(theApp.m_nIsHomeEnd& 0x02));
		GetDlgItem(IDC_BUTTON_PUSHBALL)->EnableWindow(bEnable&&(theApp.m_nIsHomeEnd & 0x02));
		GetDlgItem(IDC_BUTTON_LASER)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_CLEAN)->EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_TUN)->EnableWindow(bEnable);
		break;
	case 1:
		sz.Format(_T("ReBalling-%s[%s]<---------%s"), CCommon::GetAppVersion(NULL), theApp.m_cParam.DefaultProjectName, theApp.m_szUserName);
		SetWindowText(sz);
		break;
	case 2://更新坐标
		if(m_bDisMode)
			sz.Format(_T("%.4f"), theApp.m_GgMotion.m_dAxisCurPos[DISC_AXIS]);
		else {
			j = theApp.m_GgMotion.m_dAxisCurPos[DISC_AXIS]+0.002;
			sz.Format(_T("%d"),j);
		}
		m_lStatus.SetText(sz);
		break;
	case 5://压差
		sz.Format(_T("%5d"), (short)lParam & 0x0ffff);

	case 6://激光控制板状态
		if ((theApp.m_nBallAlarm & 0x10))
		{
			sz = _T("故障");
		}
		else if (theApp.m_nIsLaserReady)
			sz = _T("正常");
		else
			sz = _T("发射");
#ifdef USE_CAN
		switch (theApp.m_LaserCtrl.m_ldpCur.nStatus)
		{
		case 0:
			sz = _T("正常");
			break;
		case 0x5A:
			sz = _T("故障");
			break;
		case 0x55:
			sz = _T("发射中");
			break;
		default:
			sz = _T("未知");
			break;
		}
#endif
	case 3:
		sz.Format(_T("%u"), theApp.m_cParam.m_BaseCfg.nDurability);
		SetDlgItemText(IDC_STATIC_NJ, sz);
		pState = (CStatic*)GetDlgItem(IDC_PICT01);
		old=pState->SetBitmap((theApp.m_GgMotion.m_nHome&DISC_AXIS_INDIC)? m_hGreenBitmap : m_hGrayBitmap);
		SAFE_DELETEOBJ(old);
	case 4:
		pState = (CStatic*)GetDlgItem(IDC_PICT00);
		old=pState->SetBitmap((theApp.m_nIsHomeEnd & 0x02) ? m_hGreenBitmap : m_hGrayBitmap);
		break;
	case 7://更新固定参数
		sz.Format(_T("%d"), theApp.m_cParam.nTestBall);
		SetDlgItemText(IDC_EDIT9, sz);
		sz.Format(_T("%.1f"), theApp.m_cParam.nCleanPower/40.950);
		SetDlgItemText(IDC_EDIT10, sz);
		sz.Format(_T("%d"), theApp.m_cParam.nCleanTime);
		SetDlgItemText(IDC_EDIT11, sz);
		sz.Format(_T("%d"), theApp.m_cParam.nFallOverTime);
		SetDlgItemText(IDC_EDIT12, sz);
		sz.Format(_T("%d"), theApp.m_cParam.nEmptyBall);
		SetDlgItemText(IDC_EDIT13, sz);
		sz.Format(_T("%.1f"), theApp.m_cParam.m_PrjCfg.nSupplyN2*0.1);
		SetDlgItemText(IDC_EDIT14, sz);
// 		sz.Format(_T("%d"), theApp.m_cParam.nLaserOnDelay);
// 		SetDlgItemText(IDC_EDIT13, sz);
		if(lParam)
			break;
	case 8://更新通道参数
		j=m_cPositionChs.GetCurSel();
		theApp.m_nTunBallChn = j;
		if ((j>=0)&&j<theApp.m_cParam.vSprayChanel.size())
		{
			sz.Format(_T("%d"), theApp.m_cParam.vSprayChanel[j].nPressure[0]);
			SetDlgItemText(IDC_EDIT1, sz);
			sz.Format(_T("%d"), theApp.m_cParam.vSprayChanel[j].nPressure[1]);
			SetDlgItemText(IDC_EDIT2, sz);
			sz.Format(_T("%.1f"), theApp.m_cParam.vSprayChanel[j].nPower[0] / 40.950);
			SetDlgItemText(IDC_EDIT3, sz);
			sz.Format(_T("%.2f"), theApp.m_cParam.vSprayChanel[j].nTime[0]*0.01 );
			SetDlgItemText(IDC_EDIT4, sz);
			sz.Format(_T("%.1f"), theApp.m_cParam.vSprayChanel[j].nPower[1] / 40.950);
			SetDlgItemText(IDC_EDIT5, sz);
			sz.Format(_T("%.2f"), theApp.m_cParam.vSprayChanel[j].nTime[1] * 0.01);
			SetDlgItemText(IDC_EDIT6, sz);
			sz.Format(_T("%.1f"), theApp.m_cParam.vSprayChanel[j].nPower[2] / 40.950);
			SetDlgItemText(IDC_EDIT7, sz);
			sz.Format(_T("%.2f"), theApp.m_cParam.vSprayChanel[j].nTime[2] * 0.01);
			SetDlgItemText(IDC_EDIT8, sz);
			sz.Format(_T("%d"), theApp.m_cParam.vSprayChanel[j].nPressureExt);
			SetDlgItemText(IDC_EDIT15, sz);
			sz.Format(_T("%.2f"), theApp.m_cParam.vSprayChanel[j].nReserve[0]*0.001);
			SetDlgItemText(IDC_EDIT16, sz);

		}
		break;
	case 9:
		m_cPositionChs.SetCurSel(lParam);
		PostMessage(WM_USER_UPDATEUI, 8, 0);
		break;
	case 10:
		for (i = 0; i < 6; i++)
			GetDlgItem(IDC_EDIT9 + i)->EnableWindow(theApp.m_bManualCtrl);
		GetDlgItem(IDC_EDIT12)->EnableWindow(bEnable);
		GetDlgItem(IDC_EDIT14)->EnableWindow(bEnable);
		m_btnCheck.EnableWindow(bEnable);
		GetDlgItem(IDC_BUTTON_BALLTEST)->EnableWindow(theApp.m_bManualCtrl);
		GetDlgItem(IDC_BUTTON_PUSHBALL)->EnableWindow(theApp.m_bManualCtrl);
		GetDlgItem(IDC_BUTTON_LASER)->EnableWindow(theApp.m_bManualCtrl);
		GetDlgItem(IDC_BUTTON_CLEAN)->EnableWindow(theApp.m_bManualCtrl);
		GetDlgItem(IDC_BUTTON_HOME)->EnableWindow(theApp.m_bManualCtrl);

		break;
	case 0x20:
		break;
	case 0x21:

		break;
	case 0x22:
		break;
	case 0x0A0:
		break;
	case 0xA1://
			// 		GetActiveDocument()->SetModifiedFlag(lParam);
		break;
	case 0xA2://
		break;
	case 0x0e0:
// 		AfxBeginThread(StartUpThread, (LPVOID)this);
		break;
	case 0x0e1:
		break;
	case 0x0e2:
		theApp.CreateProcessDlg(lParam >> 4, lParam & 0x0f);

		break;
	case 0x0e3:
		break;
	case 0x0e4:
		break;
	case 0x0e5:
		break;
	}
	SAFE_DELETEOBJ(old);
	return 1;
}

void CMainDlg::OnBnClickedCheckEnable()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	INT nSts = ((CButton*)GetDlgItem(IDC_CHECK_ENABLE))->GetCheck();
	if (nSts)
	{
		theApp.m_GgMotion.SetAxSvOn(TRUE, DISC_AXIS_NO);
	}
	else
	{
		if (theApp.m_nSemiBallRun == CMainApp::STANDBY)
		{
			theApp.m_nIsHomeEnd &= 0x01;
			theApp.m_GgMotion.SetAxSvOn(FALSE, DISC_AXIS_NO);
			GetDlgItem(IDC_BUTTON_BALLTEST)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_PUSHBALL)->EnableWindow(FALSE);
// 			PostMessage(WM_USER_UPDATEUI, 4, 0);
		}
	}
}


void CMainDlg::OnBnClickedButtonHome()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.StartReturnHome(theApp.R_HOMING);
}


void CMainDlg::OnBnClickedCheckRed()
{
	// TODO: 在此添加控件通知处理程序代码
}


void CMainDlg::OnCbnSelchangeCombo1()
{
	// TODO: 在此添加控件通知处理程序代码
	PostMessage(WM_USER_UPDATEUI, 0x08, 0);
}


void CMainDlg::OnBnClickedButtonReset()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.SetStop(FALSE);
	theApp.SetBallAlarm(FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_ENABLE))->SetCheck(TRUE);
}

void CMainDlg::OnBnClickedButtonPushball()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	int j = m_cPositionChs.GetCurSel();
	if (j < 0)
	{
		sz.Format(_T("通道号未选定..."));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	if (theApp.m_nSemiBallRun ^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));

		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	theApp.SetBallAlarm(FALSE);
	ResetEvent(theApp.m_hStopRun);
	theApp.m_Curlaserdata = theApp.m_cParam.vSprayChanel.at(j);
	theApp.m_Curlaserdata.nPower[0] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nPower[1] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nPower[2] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nIndex = j;
	theApp.m_nSemiBallRun = theApp.BALL_READY;
	SetEvent(theApp.m_hBallProcStartEvent);
	SetTimer(2, 500, NULL);
	PostMessage(WM_USER_UPDATEUI, 0x00, 0);
}

void CMainDlg::OnBnClickedButtonLaser()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	GetDlgItemText(IDC_BUTTON_REDLIGHT, sz);
	if (sz == _T("关红光"))
		SetDlgItemText(IDC_BUTTON_REDLIGHT, _T("开红光"));
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_LaserRed + 1, 0);
	if (!(theApp.m_nIsHomeEnd & 0x01))
	{
		CMyMessageBox dlg(_T("请确认喷嘴下方安全（无相机），是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
		if (dlg.DoModal() == IDNO)
			return;
	}else if (!theApp.IsCamSafe())
	{
		sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	int j = m_cPositionChs.GetCurSel();
	if (j < 0)
	{
		sz.Format(_T("通道号未选定..."));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	if (theApp.m_nSemiBallRun^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	theApp.SetBallAlarm(FALSE);
	theApp.m_Curlaserdata = theApp.m_cParam.vSprayChanel.at(j);
	theApp.m_Curlaserdata.nPower[0] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nPower[1] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nPower[2] *= theApp.m_cParam.fLaserMaxVolt * 0.1;
	theApp.m_Curlaserdata.nIndex = j;
	theApp.m_nSemiBallRun = theApp.LASER_PROCESSING_START;
	SetEvent(theApp.m_hBallProcStartEvent);
	SetTimer(2, 500, NULL);
	PostMessage(WM_USER_UPDATEUI, 0x00, 0);
}

void CMainDlg::OnBnClickedButtonClean()
{
	// TODO: 在此添加控件通知处理程序代码
	if (!(theApp.m_nIsHomeEnd & 0x01))
	{
		CMyMessageBox dlg(_T("请确认喷嘴下方安全（无相机），是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
		if (dlg.DoModal() == IDNO)
			return;
	}
	CString sz;
	if (theApp.m_nSemiBallRun ^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));

		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	if (!theApp.IsCamSafe())
	{
		sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	theApp.SetBallAlarm(FALSE);
	theApp.m_nSemiBallRun = theApp.LASER_CLEAN;
	SetEvent(theApp.m_hBallProcStartEvent);
	SetTimer(2,500,NULL);
	PostMessage(WM_USER_UPDATEUI, 0x00, 0);
}

void CMainDlg::OnBnClickedButtonTest()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	if (!(theApp.m_nIsHomeEnd & 0x01))
	{
		CMyMessageBox dlg(_T("请确认喷嘴下方安全（无相机），是否继续执行动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
		if (dlg.DoModal() == IDNO)
			return;
	}else if (!theApp.IsCamSafe())
	{
		sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	if (theApp.m_nSemiBallRun ^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));

		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	UINT nValue(0);
	GetDlgItemText(IDC_EDIT9, sz);
	nValue = STR_INT(sz);
	if (!nValue) {
		nValue = 1;
		SetDlgItemText(IDC_EDIT9, _T("1"));
	}
	theApp.m_cParam.nTestBall = nValue;

	ResetEvent(theApp.m_hStopRun);
	int j = m_cPositionChs.GetCurSel();
	if (j < 0)
	{
		sz.Format(_T("通道号未选定..."));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	theApp.SetBallAlarm(FALSE);
	::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x23, 1);

// 	theApp.m_Curlaserdata = theApp.m_cParam.vSprayChanel.at(j);
// 	theApp.m_Curlaserdata.nIndex = j;
 	theApp.m_nCurBallChn = j;
	theApp.m_nSemiBallRun = theApp.BALL_TEST;
	SetEvent(theApp.m_hBallProcStartEvent);
	SetTimer(2, 500, NULL);
	PostMessage(WM_USER_UPDATEUI, 0x00, 0);
}

void CMainDlg::OnBnClickedButtonApply()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	UINT nValue(0);
	double dValue(0);
	double dJoule[3];
	int j = m_cPositionChs.GetCurSel();
	if (j < 0)
	{
		sz.Format(_T("通道号未选定..."));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	GetDlgItemText(IDC_EDIT1, sz);
	nValue = STR_INT(sz);
	if (nValue > 10000) {
		nValue = 10000;
		SetDlgItemText(IDC_EDIT1, _T("10000"));
	}
	theApp.m_cParam.vSprayChanel[j].nPressure[0] = nValue;

	GetDlgItemText(IDC_EDIT2, sz);
	nValue = STR_INT(sz);
	if (nValue > 10000) {
		nValue = 10000;
		SetDlgItemText(IDC_EDIT2, _T("10000"));
	}
	theApp.m_cParam.vSprayChanel[j].nPressure[1] = nValue;

	GetDlgItemText(IDC_EDIT15, sz);
	nValue = STR_INT(sz);
	if (nValue > (UINT)theApp.m_cParam.vSprayChanel[j].nPressure[1]) {
		nValue = theApp.m_cParam.vSprayChanel[j].nPressure[1];
		GetDlgItemText(IDC_EDIT2, sz);
		SetDlgItemText(IDC_EDIT15, sz);
	}
	theApp.m_cParam.vSprayChanel[j].nPressureExt = nValue;
	ZeroMemory(dJoule, sizeof(dJoule));
	for (BYTE i=0;i<3;i++)
	{
		GetDlgItemText(IDC_EDIT3+2*i, sz);
		dValue = STR_DOUBLE(sz);
		nValue = dValue * 40.95;
		if (i & 0x01) {
			if (nValue > 4095) {
				nValue = 4095;
				SetDlgItemText(IDC_EDIT3 + 2 * i, _T("100"));
			}
			else if (nValue < 410) {
				nValue = 0;
				SetDlgItemText(IDC_EDIT3 + 2 * i, _T("0"));
			}
		}
		else {
			if (nValue > 4095) {
				nValue = 4095;
				SetDlgItemText(IDC_EDIT3 + 2 * i, _T("100"));
			}else if (nValue < 410) {
				nValue = 410;
				SetDlgItemText(IDC_EDIT3 + 2 * i, _T("10"));
			}
		}
		theApp.m_cParam.vSprayChanel[j].nPower[i] = nValue;
		dJoule[0] = nValue *theApp.m_cParam.fLaserMaxPower*0.0002442;

		GetDlgItemText(IDC_EDIT4 + 2 * i, sz);
		dValue = STR_DOUBLE(sz);

		nValue = dValue*100+0.01 ;
		if (i & 0x01) {
			if (nValue > 80000) {
				nValue = 80000;
			}
		}
		else
		{
			if ((theApp.m_cParam.nTimelimit>1)&&(nValue > theApp.m_cParam.nTimelimit)) {
				nValue = theApp.m_cParam.nTimelimit;
			}
		}
		dValue = (nValue / 25) * 0.25001;

		sz.Format(_T("%.2f"), dValue);
		SetDlgItemText(IDC_EDIT4 + 2 * i, sz);
		theApp.m_cParam.vSprayChanel[j].nTime[i] = nValue;
		dJoule[1] = dValue* dJoule[0];
		if ((theApp.m_cParam.nFollowLaser && i) || i == 0)
		{
			dJoule[2] += dJoule[1];
		}
	}
	sz.Format(_T("%.2f"), dJoule[2]*0.001);
	SetDlgItemText(IDC_EDIT16, sz);
	theApp.m_cParam.vSprayChanel[j].nReserve[0] = dJoule[2];
	if(!(j^theApp.m_Curlaserdata.nIndex))
		theApp.m_Curlaserdata.nIndex = 0xff;
	theApp.m_bChangeSet = 1;
}

void CMainDlg::OnBnClickedButtonApply2()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	UINT nValue(0);
	double dValue(0);
	GetDlgItemText(IDC_EDIT10, sz);
	dValue=STR_DOUBLE(sz);
	nValue = dValue * 40.95;
	if (nValue > 4095) {
		nValue = 4095;
		SetDlgItemText(IDC_EDIT10, _T("100"));
	}
	theApp.m_cParam.nCleanPower = nValue;

	GetDlgItemText(IDC_EDIT11, sz);
	dValue = STR_DOUBLE(sz);
	nValue = dValue ;
	if (nValue > 50) {
		nValue = 50;
		SetDlgItemText(IDC_EDIT11, _T("50"));
	}
	theApp.m_cParam.nCleanTime = nValue;

	GetDlgItemText(IDC_EDIT12, sz);
	nValue = STR_INT(sz);
	if (nValue > 2000) {
		nValue = 2000;
		SetDlgItemText(IDC_EDIT12, _T("2000"));
	}
	else if (nValue <10) {
		nValue = 10;
		SetDlgItemText(IDC_EDIT12, _T("10"));
	}
	theApp.m_cParam.nFallOverTime = nValue;

	GetDlgItemText(IDC_EDIT13, sz);
	nValue = STR_INT(sz);
	if (nValue > 2000) {
		nValue = 2000;
		SetDlgItemText(IDC_EDIT13, _T("2000"));
	}
	else if(nValue == 0) {
		nValue = 1;
		SetDlgItemText(IDC_EDIT13, _T("1"));
	}
	theApp.m_cParam.nEmptyBall = nValue;

	GetDlgItemText(IDC_EDIT14, sz);
	dValue = STR_DOUBLE(sz);
	nValue = dValue * 10;
	if (nValue > 1000) {
		nValue = 1000;
		SetDlgItemText(IDC_EDIT14, _T("100"));
	}
	theApp.m_cParam.m_PrjCfg.nSupplyN2 = nValue;
	if (!theApp.m_cParam.m_PrjCfg.bFixedN2Mode)
		theApp.m_cParam.nSupplyN2 = nValue;
	theApp.m_GgMotion.SetDA(theApp.m_cParam.Ou_DA_N2, nValue*0.01);
	theApp.m_bChangeSet = 1;
	INT nSts = m_btnCheck.GetCheck();
	theApp.m_cParam.nDisksolderMode = nSts;

}

void CMainDlg::OnBnClickedCheck00()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
}

void CMainDlg::OnBnClickedButtonTun()
{
	// TODO: 在此添加控件通知处理程序代码
	CString sz;
	int j = m_cPositionChs.GetCurSel();
	if (j < 0)
	{
		sz.Format(_T("通道号未选定..."));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x23, 0);
}

void CMainDlg::OnBnClickedButtonRedlight()
{
	// TODO: 在此添加控件通知处理程序代码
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

void CMainDlg::OnBnClickedButtonBallreset()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.m_cParam.nMaxDurability)
	{
		theApp.m_cParam.m_BaseCfg.nDurability = theApp.m_cParam.nMaxDurability;
		theApp.WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), theApp.m_cParam.nMaxDurability); //写入数字
	}
}
