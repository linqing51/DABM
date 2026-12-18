// IOStatusDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "IOStatusDlg.h"
#include "MainFrm.h"

// CIOStatusDlg 对话框

IMPLEMENT_DYNAMIC(CIOStatusDlg, CDialogEx)

CIOStatusDlg::CIOStatusDlg(CWnd* pParent /*=NULL*/)
: CDialogEx(CIOStatusDlg::IDD, pParent)
{
	nOuptSts = 0;
}

CIOStatusDlg::~CIOStatusDlg()
{
	TRACE0("done!\n");
}

void CIOStatusDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	for (int i = 0; i < 16; ++i)
	{
		DDX_Control(pDX, IDC_CHECK00+i, m_btnCheck[i]);
		DDX_Control(pDX, IDC_PICT00+i, m_btnStatic[i]);

		if (i<12)
		{
			DDX_Control(pDX, IDC_STATIC_XPLIMIT + i, m_lStatus[i]);
			DDX_Control(pDX, IDC_STATIC_XPLIMIT2 + i, m_lStatus2[i]);
		}
	}

}


BEGIN_MESSAGE_MAP(CIOStatusDlg, CDialogEx)
	ON_WM_TIMER()
	ON_WM_CLOSE()
	ON_WM_SHOWWINDOW()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_CHECK00, IDC_CHECK17, OnOutPut)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
END_MESSAGE_MAP()


// CIOStatusDlg 消息处理程序


BOOL CIOStatusDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CMainFrame* pFrame=(CMainFrame*)AfxGetMainWnd();

	int i;
	CString sz;
	for (i=0;i<16;i++)
	{
		sz.Format(_T("%d:%s"), i, theApp.m_cParam.mapOutputName.GetAt(i));
		m_btnCheck[i].SetWindowTextW(sz);
		m_btnCheck[i].SetImage(IDB_BITMAP_OFF );
		m_btnCheck[i].SetCheckedImage(IDB_BITMAP_ON);
		m_btnCheck[i].m_nFlatStyle = CMFCButton::BUTTONSTYLE_SEMIFLAT;
		sz.Format(_T("%d:%s"), i, theApp.m_cParam.mapInputName.GetAt(i));
		for (int j =6; j<sz.GetLength();j+=7)
			sz.Insert(j, _T("\n"));
		m_btnStatic[i].SetWindowTextW(sz);
		m_btnStatic[i].SetImage(IDB_LED_OFF);
		m_btnStatic[i].m_nFlatStyle = CMFCButton::BUTTONSTYLE_NOBORDERS;
		m_btnStatic[i].m_nAlignStyle = CMFCButton::ALIGN_LEFT;
//		m_btnStatic[i].m_bTopImage = 1;
//		m_btnStatic[i].SizeToContent();
	}
	for (i = 0; i < 6; i++)
		SetDlgItemText(IDC_STATIC1+i, theApp.m_GgMotion.GetAxName(i));
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CIOStatusDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	BOOL bBitState = FALSE;
	LONG uOutValue(0);
	static LONG uoldValue(0x0ff);
	int i = 0;
	CString sz;
	UINT nAlarm;
 	CRect rc;
	GetDlgItem(IDC_STATIC_1)->GetWindowRect(rc);
	ScreenToClient(rc);
	switch (nIDEvent)
	{
	case 3:
		theApp.m_GgMotion.GetInput(ALL_CH, uOutValue, MC_GPO);
		uOutValue =0x0ffff& ~uOutValue;
		nOuptSts = uOutValue;
		for (i = 0; i < 16; i++)
		{
			bBitState = theApp.m_GgMotion.GetGPInput(i);
			m_btnStatic[i].SetImage(bBitState ? IDB_LED_ON :IDB_LED_OFF);

			if (uoldValue^uOutValue)
			{
				m_btnCheck[i].SetCheck((uOutValue >> i) & 0x01);
			}
		}
		InvalidateRect(&rc, FALSE);
		uoldValue = uOutValue;
		nAlarm = 0x03f & theApp.m_GgMotion.m_nAlarm;
		for (i = 0; i < 3; i++)
		{
			UINT nStatus(0);
			theApp.m_GgMotion.GetSensorState(ALL_AXES, i, nStatus);
			for (int j = 0; j < 3; j++)//XYZ
			{
				m_lStatus[i + 3 * j].SetBkColor(((nStatus >> j) & 0x01) ? DarkRed : DarkGreen);
				m_lStatus2[i + 3 * j].SetBkColor(((nStatus >> (3 + j)) & 0x01) ? DarkRed : DarkGreen);
			}
		}
		m_lStatus[9].SetBkColor((nAlarm & 0x01) ? DarkRed : DarkGreen);
		m_lStatus[10].SetBkColor(((nAlarm >> 1) & 0x01) ? DarkRed : DarkGreen);
		m_lStatus[11].SetBkColor(((nAlarm >> 2) & 0x01) ? DarkRed : DarkGreen);
		m_lStatus2[9].SetBkColor((nAlarm >> 0x03) ? DarkRed : DarkGreen);
		m_lStatus2[10].SetBkColor(((nAlarm >> 4) & 0x01) ? DarkRed : DarkGreen);
		m_lStatus2[11].SetBkColor(((nAlarm >> 5) & 0x01) ? DarkRed : DarkGreen);

		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CIOStatusDlg::OnClose()
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	KillTimer(3);
	CDialogEx::OnClose();
}

void CIOStatusDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (!bShow)
		KillTimer(3);

}

LRESULT CIOStatusDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode;
	switch (wParam)
	{
	case 0:
		for (BYTE i = 0; i < 16; i++)
			m_btnCheck[i].EnableWindow(bEnable);
		break;
	case  1:
		if (theApp.m_nHwReady)
			SetTimer(3, 400, NULL);
		break;
	}
	return 1;
}

void CIOStatusDlg::OnOutPut(UINT idCtl)
{
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode;
	if (!bEnable)
		return;
	UINT nPort = idCtl - IDC_CHECK00;
	theApp.m_GgMotion.SetOutput(nPort + 1, 0x01 & (~nOuptSts >> nPort));
}



void CIOStatusDlg::OnOK()
{
	// TODO:  在此添加专用代码和/或调用基类

// 	CDialogEx::OnOK();
}
