// HeadDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "HeadDlg.h"
#include "MainFrm.h"
#include "EventsManage.h"
#include "HomeSettingDlg.h"
#include "DABMDoc.h"
#include "MyMessageBox.h"
// CHeadDlg

IMPLEMENT_DYNCREATE(CHeadDlg, CFormView)

CHeadDlg::CHeadDlg()
	: CFormView(CHeadDlg::IDD)
{
	m_pPrjFileMngDlg = NULL;
}

CHeadDlg::~CHeadDlg()
{
	SAFE_DELETEDLG(m_pPrjFileMngDlg);
}

void CHeadDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCBUTTON_USER, m_BtnLogin);
	DDX_Control(pDX, IDC_MFCBUTTON_HOME, m_BtnHome);
	DDX_Control(pDX, IDC_BUTTON_AUTO, m_BtnAuto);
	DDX_Control(pDX, IDC_BUTTON_STOP, m_BtnStop);
	DDX_Control(pDX, IDC_BUTTON_RESET, m_BtnReset);
	DDX_Control(pDX, IDC_BUTTON_VIEWCFG, m_BtnSetting);
	DDX_Control(pDX, IDC_BUTTON_DATAVIEW, m_BtnData);
	DDX_Control(pDX, IDC_BUTTON_IOVIEW, m_Btn[0]);
	DDX_Control(pDX, IDC_BUTTON_HOMESET, m_Btn[1]);
	DDX_Control(pDX, IDC_BUTTON_SAVECFG, m_Btn[2]);
	DDX_Control(pDX, IDC_STATIC1, m_lStatus[0]);
	DDX_Control(pDX, IDC_STATIC2, m_lStatus[1]);
	DDX_Control(pDX, IDC_STATIC3, m_lStatus[2]);
	DDX_Control(pDX, IDC_STATIC4, m_lStatus[3]);
}

BEGIN_MESSAGE_MAP(CHeadDlg, CFormView)
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_MESSAGE(WM_USER_UPDATEUI,OnUpdateDlg)
	ON_BN_CLICKED(IDC_MFCBUTTON_USER, OnBnClickedMenubuttonUser)
	ON_BN_CLICKED(IDC_BUTTON_VIEWCFG, OnBnClickedButtonViewSetting)
	ON_BN_CLICKED(IDC_BUTTON_AUTO, &CHeadDlg::OnBnClickedButtonAuto)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CHeadDlg::OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CHeadDlg::OnBnClickedButtonReset)
 	ON_BN_CLICKED(IDC_MFCBUTTON_HOME, &CHeadDlg::OnBnClickedButtonHome)
	ON_BN_CLICKED(IDC_BUTTON_SAVECFG, &CHeadDlg::OnBnClickedButtonSavecfg)
 	ON_BN_CLICKED(IDC_BUTTON_HOMESET, &CHeadDlg::OnBnClickedButtonHomeSet)

	ON_BN_CLICKED(IDC_BUTTON_IOVIEW, &CHeadDlg::OnBnClickedButtonIoview)
	ON_BN_CLICKED(IDC_BUTTON_DATAVIEW, &CHeadDlg::OnBnClickedButtonDataView)
	ON_BN_CLICKED(IDC_CHECK_N2, &CHeadDlg::OnBnClickedCheckN2)
	ON_STN_DBLCLK(IDC_STATIC2, &CHeadDlg::OnStnDblclickStatic2)
	ON_STN_CLICKED(IDC_STATIC3, &CHeadDlg::OnStnClickedStatic3)
	ON_STN_CLICKED(IDC_STATIC4, &CHeadDlg::OnStnClickedStatic4)
END_MESSAGE_MAP()


// CHeadDlg 诊断

#ifdef _DEBUG
void CHeadDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CHeadDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG



// CHeadDlg 消息处理程序

void CHeadDlg::OnBnClickedMenubuttonUser()
{
	theApp.UserLogin();
}

void CHeadDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	// TODO:  在此添加专用代码和/或调用基类
	// 	pBtn->SizeToContent();
	HDC hdc = ::GetDC(NULL); 
	float dpi = GetDeviceCaps(hdc, LOGPIXELSY);
	::ReleaseDC(NULL, hdc);
	dpi *= 0.0139;
	LOGFONT lf = {0};
	_tcsncpy_s(lf.lfFaceName, _countof(lf.lfFaceName), _T("微软雅黑"), _TRUNCATE);
	lf.lfWeight = FW_BOLD;
	lf.lfHeight= dpi*16;

	m_lStatus[0].SetFont(lf, FALSE);
	m_lStatus[0].SetBkColor(FloralWhite, FALSE);
	m_lStatus[0].SetTextColor(DarkBlue);

	m_lStatus[1].SetFont(lf, FALSE);
	m_lStatus[1].SetBkColor(FloralWhite, FALSE);
	m_lStatus[1].SetTextColor(DarkBlue);

	m_lStatus[2].SetFont(lf, FALSE);
	m_lStatus[2].SetBkColor(FloralWhite, FALSE);
	m_lStatus[2].SetTextColor(DarkBlue);


//	lf.lfHeight = dpi * 16;

	m_BtnHome.SetFont(lf);
	m_BtnHome.SetTextColor(DarkOrange);

	m_BtnAuto.SetFont(lf);
	m_BtnAuto.SetTextColor(DarkOrange);

	m_BtnStop.SetFont(lf);
	m_BtnStop.SetTextColor(DarkOrange);

	m_BtnReset.SetFont(lf);
	m_BtnReset.SetTextColor(DarkOrange);

	m_Btn[1].SetFont(lf);
	m_Btn[1].SetTextColor(DarkOrange);
	m_BtnSetting.SetFont(lf);
	m_BtnSetting.SetTextColor(DarkOrange);

	m_Btn[0].SetFont(lf);
	m_Btn[0].SetTextColor(DarkOrange);

	m_BtnData.SetFont(lf);
	m_BtnData.SetTextColor(DarkOrange);
//	m_BtnData.ShowWindow(theApp.m_cParam.nShowGlobalData);

	m_Btn[2].SetFont(lf);
	m_Btn[2].SetTextColor(DarkOrange);

	m_BtnLogin.SetFont(lf);
	m_BtnLogin.SetTextColor(DarkOrange);

//	lf.lfWidth = dpi * 30;

	m_lStatus[3].SetFont(lf, FALSE);
	m_lStatus[3].SetBkColor(FloralWhite, FALSE);
	m_lStatus[3].SetTextColor(DarkBlue);
	m_lStatus[3].SetText(_T("请及时更换喷嘴"), FALSE);

	PostMessage(WM_USER_UPDATEUI, 7, 1);
}


void CHeadDlg::OnBnClickedButtonViewSetting()
{
	// TODO:  在此添加控件通知处理程序代码
	theApp.OnViewLaserParamDlg();
}

void CHeadDlg::OnBnClickedButtonHome()
{	
	if (theApp.m_bNeedClose) {
		theApp.AddedErrorMsg(_T("请重启程序后再操作！\n请重启程序后再操作！\n请重启程序后再操作！\n)"));
		return;
	}
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();	
	pFrame->OperationMode(0);
}

void CHeadDlg::OnBnClickedButtonAuto()
{
	CString strContent;
	BOOL bSuccess(FALSE);
	m_BtnAuto.GetWindowText(strContent);

	theApp.AddedProcessMsg(LOG_DEBUG, strContent+ _T("按钮被点击"));
	if (strContent.Find(_T("进入自动"))!= -1)
	{
		theApp.StartAuto(TRUE);
	}
	else
	{
		theApp.StartAuto(FALSE);
	}

}

void CHeadDlg::OnBnClickedButtonStop()
{
	theApp.AddedProcessMsg(LOG_DEBUG, _T("停止按钮被点击"));
	theApp.StopAutoRun(FALSE);
	if (theApp.m_nCurrentRunMode & 0x0f)
		theApp.m_GgMotion.SetEStop();
}

void CHeadDlg::OnBnClickedButtonReset()
{
	m_BtnReset.EnableWindow(FALSE);
	thread x([&]() {
		theApp.ResetSts();
	});
	x.detach();
	SetTimer(2, 1000, NULL);
}


void CHeadDlg::OnBnClickedButtonSavecfg()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.m_bAutoThreadAlive || theApp.GetUserType() == 0)
		return;
	if (m_pPrjFileMngDlg == NULL)
		m_pPrjFileMngDlg = new CPrjFileMng;
	if (m_pPrjFileMngDlg->GetSafeHwnd() == NULL)
	{
		m_pPrjFileMngDlg->Create(CPrjFileMng::IDD, theApp.m_pMainWnd);
	}
	m_pPrjFileMngDlg->ShowWindow(SW_SHOW);
}


void CHeadDlg::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
//	GetWindowRect(rc);
	if (!::IsWindow(m_hWnd))
		return;
	return;
	if (IsWindow(m_BtnLogin.m_hWnd))
	{
		m_BtnLogin.GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - rc.Width();
		m_BtnLogin.MoveWindow(x, 0, rc.Width(), ClientRc.Height() );

		GetDlgItem(IDC_BUTTON_SAVECFG)->GetWindowRect(rc);
		ScreenToClient(rc);
		x = x - rc.Width() - 2;
		GetDlgItem(IDC_BUTTON_SAVECFG)->MoveWindow(x, 0, rc.Width(), ClientRc.Height());

		GetDlgItem(IDC_BUTTON_VIEWCFG)->GetWindowRect(rc);
		ScreenToClient(rc);
		x = x - rc.Width() - 2;
		GetDlgItem(IDC_BUTTON_VIEWCFG)->MoveWindow(x, 0, rc.Width(), ClientRc.Height());

		GetDlgItem(IDC_BUTTON_IOVIEW)->GetWindowRect(rc);
		ScreenToClient(rc);
		x = x - rc.Width() - 2;
		GetDlgItem(IDC_BUTTON_IOVIEW)->MoveWindow(x, 0, rc.Width(), ClientRc.Height());

		GetDlgItem(IDC_BUTTON_HOMESET)->GetWindowRect(rc);
		ScreenToClient(rc);
		x = x - rc.Width() - 2;
		GetDlgItem(IDC_BUTTON_HOMESET)->MoveWindow(x, 0, rc.Width(), ClientRc.Height());

		m_BtnData.GetWindowRect(rc);
		ScreenToClient(rc);
		x = x - rc.Width() - 2;
		m_BtnData.MoveWindow(x, 0, rc.Width(), ClientRc.Height());


		m_lStatus[3].GetWindowRect(rc);
		ScreenToClient(rc);
		rc.left = rc.right-150;
		m_lStatus[3].MoveWindow(rc);

// 		m_BtnMng.GetWindowRect(rc);
// 		ScreenToClient(rc);
// 		x = x - rc.Width()-2;
// 		m_BtnMng.MoveWindow(x, 0, rc.Width(), ClientRc.Height());

		m_BtnHome.GetWindowRect(rc);
		m_BtnHome.MoveWindow(1, 0, rc.Width(), ClientRc.Height());

		m_BtnAuto.GetWindowRect(rc);
		m_BtnAuto.MoveWindow(rc.Width() + 3, 0, rc.Width(), ClientRc.Height());

		m_BtnStop.GetWindowRect(rc);
		m_BtnStop.MoveWindow(2 * rc.Width() + 5, 0, rc.Width(), ClientRc.Height());

		m_BtnReset.GetWindowRect(rc);
		m_BtnReset.MoveWindow(3 * rc.Width() + 7, 0, rc.Width(), ClientRc.Height());


//		m_Digitstr.MoveWindow(rc.Width() * 2 + 3, 0, ClientRc.Width() - rc.Width() * 7-20, ClientRc.Height());
	}


	// TODO:  在此处添加消息处理程序代码
}

LRESULT CHeadDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	BOOL bEnable=theApp.GetUserType() ;
	switch (wParam)
	{
	case 0:
		GetDlgItem(IDC_BUTTON_SAVECFG)->EnableWindow(bEnable);
		m_BtnAuto.EnableWindow(bEnable&&(theApp.m_nIsHomeEnd&0x01));
 //		GetDlgItem(IDC_BUTTON_VIEWCFG)->EnableWindow(bEnable&&!theApp.m_bAutoThreadAlive);
// 		m_BtnMng.EnableWindow(bEnable);
 		m_BtnSetting.EnableWindow(bEnable&&!theApp.m_bAutoThreadAlive);
		m_BtnReset.EnableWindow(!theApp.m_bAutoThreadAlive);
		break;
	case 1:
		str.Format(_T("%s:%ld"), theApp.m_cParam.DefaultProjectName, lParam);
		// 		m_Digitstr.SetText(str);
		break;
	case 2:
		m_lStatus[2].ShowWindow(lParam);
		m_lStatus[2].FlashText(lParam);
		break;
	case 3:
		GetDlgItem(IDC_BUTTON_SAVECFG)->EnableWindow(lParam);
		if (lParam)
			OnBnClickedButtonSavecfg();
		break;
	case 4:
		if (lParam)
		{
			m_BtnAuto.SetWindowText(_T("退出自动"));
		}
		else
		{
			m_BtnAuto.SetWindowText(_T("进入自动"));
		}
		break;
	case 5://压差
		str.Format(_T("%5d"), (short)(lParam & 0x0ffff));
		m_lStatus[0].SetText(str);
	case 6://激光控制板状态
		if ((theApp.m_nBallAlarm & 0x10))
		{
			str = _T("故障");
		}else if (theApp.m_nIsLaserReady)
			str = _T("正常");
		else
			str = _T("发射");
		m_lStatus[1].SetText(str);
		if (theApp.m_cParam.nMaxDurability)
		{
			if (theApp.m_cParam.m_BaseCfg.nDurability)
			{
				if (m_lStatus[3].IsFlash())
				{
					m_lStatus[3].FlashText(FALSE);
					m_lStatus[3].ShowWindow(FALSE);
				}
			}
			else if (!m_lStatus[3].IsFlash())
			{
				CRect rc;
				m_lStatus[3].GetWindowRect(rc);
				ScreenToClient(rc);
				rc.left = rc.right - 150;
				m_lStatus[3].MoveWindow(rc);

				m_lStatus[3].ShowWindow(TRUE);
				m_lStatus[3].FlashText(TRUE);
			}
		}
		break;
	case 7:
		((CButton*)GetDlgItem(IDC_CHECK_N2))->SetCheck(lParam&0x01);
		break;
	}
	return 1;
}


void CHeadDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		m_BtnAuto.EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 2:
		m_BtnReset.EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 3:
		GetDlgItem(IDC_BUTTON_SAVECFG)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 4:
		break;
	case 5:
		m_BtnData.EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	}
	CFormView::OnTimer(nIDEvent);
}


BOOL CHeadDlg::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此添加专用代码和/或调用基类
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL);

	return CFormView::PreCreateWindow(cs);
}


void CHeadDlg::OnBnClickedButtonIoview()
{
	// TODO:  在此添加控件通知处理程序代码
	theApp.OnViewIODlg();
}

void CHeadDlg::OnBnClickedButtonHomeSet()
{
	GetDlgItem(IDC_BUTTON_HOMESET)->EnableWindow(FALSE);
	CHomeSettingDlg dlg;
	dlg.DoModal();
	GetDlgItem(IDC_BUTTON_HOMESET)->EnableWindow(TRUE);
}

void CHeadDlg::OnBnClickedButtonDataView()
{
	m_BtnData.EnableWindow(FALSE);
	CEventsManage dlg;
	dlg.DoModal();
	m_BtnData.EnableWindow(TRUE);
}


void CHeadDlg::OnBnClickedCheckN2()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	INT nSts = ((CButton*)GetDlgItem(IDC_CHECK_N2))->GetCheck();
	if (theApp.m_cParam.Ou_Emv_N2<16)
	{
		theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_Emv_N2 + 1, 0x01 &nSts);
	}
}


void CHeadDlg::OnStnDblclickStatic2()
{
	// TODO: 在此添加控件通知处理程序代码
	theApp.m_GgMotion.SetOutput(theApp.m_cParam.Ou_LaserReset + 1, TRUE, 10, MC_GPO);//
}

void CHeadDlg::OnStnClickedStatic3()
{
	// TODO: 在此添加控件通知处理程序代码
	CMyMessageBox dlg(_T("确定焊接头已经人工处理并准备好了？"), _T("重要提示"), MB_YESNO, 5);
	if (dlg.DoModal() == IDNO)
		return;
	m_lStatus[2].FlashText(FALSE);
	m_lStatus[2].ShowWindow(FALSE);
	::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x10, 1);
}


void CHeadDlg::OnStnClickedStatic4()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.m_cParam.nMaxDurability)
	{
		theApp.m_cParam.m_BaseCfg.nDurability = theApp.m_cParam.nMaxDurability;
		theApp.WriteProfileInt(_T("settings"), _T("喷嘴耐久度"), theApp.m_cParam.nMaxDurability); //写入数字
	}
}
