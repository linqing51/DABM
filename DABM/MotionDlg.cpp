// MotionDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MotionDlg.h"
#include "MainFrm.h"
#include "CalculateOffsetDlg.h"
#include "MyMessageBox.h"

// CMotionDlg 对话框

IMPLEMENT_DYNCREATE(CMotionDlg, CAdjustableViewEx)

CMotionDlg::CMotionDlg(CWnd* pParent /*=NULL*/)
: CAdjustableViewEx(CMotionDlg::IDD)
{
	bMove = 0;
	m_nCurrentAxis = 0;
	m_bInching = TRUE;
	m_fPace = 10;
	m_nCurrentWP=0;
}

CMotionDlg::~CMotionDlg()
{
}

void CMotionDlg::DoDataExchange(CDataExchange* pDX)
{
	int i = 0;
	CAdjustableViewEx::DoDataExchange(pDX);
	for (i = 0; i < 6; i++)
		DDX_Control(pDX, IDC_STATIC_ACTUAL_X + i, m_lStatus[i]);
	DDX_Control(pDX, IDC_LIST_POS, m_cPositionChs);
	DDX_Control(pDX, IDC_COMBO_SPACING, m_cPaceChs);

	DDX_Control(pDX, IDC_BUTTON1, m_btnSwitch);
}

BEGIN_MESSAGE_MAP(CMotionDlg, CAdjustableViewEx)
	ON_WM_LBUTTONUP()
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_BUTTON_MOVE_XL, IDC_BUTTON_MOVE_ZD2, OnBnClickedMove)
	ON_CBN_KILLFOCUS(IDC_COMBO_SPACING, &CMotionDlg::OnCbnKillfocusComboPace)
	ON_NOTIFY(NM_CLICK, IDC_LIST_POS, OnNMClickListData)
	ON_NOTIFY(NM_RCLICK, IDC_LIST_POS, &CMotionDlg::OnNMRClickListPos)
	ON_BN_CLICKED(IDC_BUTTON_MOV_STOP, &CMotionDlg::OnBnClickedButtonMovStop)
	ON_BN_CLICKED(IDC_BUTTON1, &CMotionDlg::OnBnClickedButton1)
	ON_COMMAND_RANGE(MENU_BEGINID, MENU_ENDID, OnCommandMy)
	ON_MESSAGE(WM_USER_UPDATEUI, &CMotionDlg::OnUpdateDlg)
END_MESSAGE_MAP()

void CMotionDlg::FillComponentList()
{
}

void CMotionDlg::FillComplexComponentList(PVOID param)
{
	UINT8 ucType(0);
	if (param)
	{
		ucType = *(UINT8*)param;
	}
}

// CMotionDlg 消息处理程序
void CMotionDlg::OnCommandMy(UINT nID)
{
	CCalculateOffsetDlg dlg;
	dlg.m_nWp = m_nCurrentWP;
	if (m_nCurrentPosType < 0) 
		return;
	switch (nID)
	{
	case MOVE_TO:
		PositionAct(m_nCurrentWP, FALSE);
		break;
	case UPDATE_POS:
		PositionAct(m_nCurrentWP, TRUE);
		PostMessage(WM_USER_UPDATEUI, 1, 0);
		break;
	case VIEW_OFFSET:
		dlg.DoModal();
		break;
	}
	theApp.m_bChangeSet = 1;
}

void  CMotionDlg::OnInitialUpdate()
{
	CAdjustableViewEx::OnInitialUpdate();
	DWORD dwStyle = m_cPositionChs.GetExtendedStyle();
	dwStyle |= LVS_EX_FULLROWSELECT;
	dwStyle |= LVS_EX_GRIDLINES;
	m_cPositionChs.SetExtendedStyle(dwStyle);
	// TODO:  在此添加额外的初始化代码
	CRect ClientRc;
	m_cPositionChs.GetClientRect(ClientRc);

	m_cPositionChs.InsertColumn(0, _T("类型"), LVCFMT_LEFT, 140);
	m_cPositionChs.InsertColumn(1, _T("坐标"), LVCFMT_CENTER, ClientRc.Width() - 140);
	m_cPositionChs.InsertItem(0, _T("相机安全高度"));
	m_cPositionChs.InsertItem(1, _T("焊接安全高度"));
	m_cPositionChs.InsertItem(2, _T("上料位"));
	m_cPositionChs.InsertItem(3, _T("喷嘴清洁位"));
	m_cPositionChs.InsertItem(4, _T("喷嘴检查位"));
	m_cPositionChs.InsertItem(5, _T("工位分界-X1"));
	m_cPositionChs.InsertItem(6, _T("工位分界-X2"));
	m_cPositionChs.InsertItem(7, _T("试工位"));
	m_cPositionChs.InsertItem(8, _T("试工检视位"));
	m_cPositionChs.InsertItem(9, _T("喷嘴擦拭位"));
	//	m_cPositionChs.InsertItem(9, _T("扫码位"));

	m_cPaceChs.SetCurSel(7);
	((CButton*)GetDlgItem(IDC_CHECK_INCHING))->SetCheck(m_bInching);
	PostMessage(WM_USER_UPDATEUI, 1, 0);
	return;
}

void CMotionDlg::OnBnClickedMove(UINT idCtl)
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	if (theApp.m_bNeedClose&& (idCtl!= IDC_BUTTON_MOVE_ZU&& idCtl != IDC_BUTTON_MOVE_ZU2)) {
		return;
	}
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	int nDir(0);
	if (!m_bInching)
		return;
	switch (idCtl)
	{
	case IDC_BUTTON_MOVE_XL:
		nDir = 1;
	case IDC_BUTTON_MOVE_XR:
		if (theApp.m_cParam.nAxDirType)
			nDir ^= 0x01;
		m_nCurrentAxis = X1_AXIS_NO;
		break;
	case IDC_BUTTON_MOVE_YD:
		nDir = 1;
	case IDC_BUTTON_MOVE_YU:
		if (theApp.m_cParam.nAxDirType)
			nDir ^= 0x01;
		m_nCurrentAxis = Y1_AXIS_NO;
		break;
	case IDC_BUTTON_MOVE_ZD:
		nDir = 1;
	case IDC_BUTTON_MOVE_ZU:
		m_nCurrentAxis = Z2_AXIS_NO;
		break;
	case IDC_BUTTON_MOVE_XL2:
		nDir = 1;
	case IDC_BUTTON_MOVE_XR2:
		if (theApp.m_cParam.nAxDirType)
			nDir ^= 0x01;
		m_nCurrentAxis = X2_AXIS_NO;
		break;
	case IDC_BUTTON_MOVE_YD2:
		nDir = 1;
	case IDC_BUTTON_MOVE_YU2:
		if (theApp.m_cParam.nAxDirType)
			nDir ^= 0x01;
		m_nCurrentAxis = Y2_AXIS_NO;
		break;
	case IDC_BUTTON_MOVE_ZD2:
		nDir = 1;
	case IDC_BUTTON_MOVE_ZU2:
		m_nCurrentAxis = Z1_AXIS_NO;
		break;
	default:
		return;
	}
	if (!theApp.m_GgMotion.m_bAxisMotionDone[m_nCurrentAxis])
	{
		theApp.m_GgMotion.AxStop();
		return;
	}
	double dvel = theApp.m_cParam.Run_VEL[0];
	double dAcc = theApp.m_cParam.Run_ACC[0];
	OnCbnKillfocusComboPace();
	if (m_bInching)
		theApp.m_GgMotion.AxMovePtp(m_nCurrentAxis + 1, dvel, dAcc, ((nDir << 1) - 1)*m_fPace, FALSE);

}

void CMotionDlg::OnBnDownMove(UINT idCtl)
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	int nDir(0);
	if (m_bInching || bMove || theApp.m_bAutoThreadAlive || !(theApp.m_nIsHomeEnd & 0x01))
		return;
	static long c(0);
	CString str;
// 	bMove = 1;
// 	return;
// 
	switch (idCtl)
	{
	case IDC_BUTTON_MOVE_XR:
		nDir = 1;
	case IDC_BUTTON_MOVE_XL:
		m_nCurrentAxis = 0;
		break;
	case IDC_BUTTON_MOVE_YD:
		nDir = 1;
	case IDC_BUTTON_MOVE_YU:
		m_nCurrentAxis = 1;
		break;
	case IDC_BUTTON_MOVE_ZD:
		nDir = 1;
	case IDC_BUTTON_MOVE_ZU:
		m_nCurrentAxis = 2;
		break;
	default:
		return;
	}
	if (m_nCurrentAxis==3||!theApp.m_GgMotion.m_bAxisMotionDone[m_nCurrentAxis])
	{
		theApp.m_GgMotion.AxStop();
		return;
	}
	GetDlgItem(IDC_CHECK_INCHING)->EnableWindow(FALSE);

	double dvel = theApp.m_cParam.Run_VEL[0];
	double dAcc = theApp.m_cParam.Run_ACC[0];
	bMove = TRUE;
	if (!(theApp.m_nIsHomeEnd & 0x01))
	{
		dvel = 0.5;
		dAcc = 1;
	}
	theApp.m_GgMotion.AxMovePtp(m_nCurrentAxis + 1, dvel, dAcc, ((nDir << 1) - 1) * 1000);

}

void CMotionDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CAdjustableViewEx::OnLButtonUp(nFlags, point);
}

void CMotionDlg::OnBnClickedCheckInching()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CEdit* pEdit(NULL);
	m_bInching = !m_bInching;
	pEdit = (CEdit*)GetDlgItem(IDC_COMBO_SPACING);
	pEdit->EnableWindow(m_bInching);

}

void CMotionDlg::OnBnClickedButtonMovStop()
{
	// TODO:  在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (theApp.m_nCurrentRunMode &0x0f)
		theApp.m_GgMotion.SetEStop();
	else
		theApp.m_GgMotion.AxStop();
	bMove = FALSE;

}

void CMotionDlg::OnCbnKillfocusComboPace()
{
	CString str;
	float fvalue = m_fPace;
	UpdateData();
	m_cPaceChs.GetWindowText(str);
	m_fPace = _tstof(str);
	if (m_fPace > 500.0 || m_fPace < 0.001)
	{
		m_fPace = fvalue;
		str.Format(_T("%f"), m_fPace);
		m_cPaceChs.SetWindowText(str);
		UpdateData(FALSE);
	}
}

LRESULT CMotionDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str;
	BOOL	bEnable=theApp.GetUserType()&&!theApp.m_nCurrentRunMode && !theApp.m_bAutoThreadAlive;
	UINT nOrder(0), nTotal(0);
	UINT i(0), j(3);
	UINT nIndex = wParam;

	switch (nIndex)
	{
	case 0:
		for (i = 0; i < 12;i++)
			GetDlgItem(IDC_BUTTON_MOVE_XL + i)->EnableWindow(bEnable);
// 		m_cPositionChs.EnableWindow(lParam);

		break;
	case 1:
		str.Format(_T("Z1:%.3f"),theApp.m_cParam.m_PrjCfg.Pos_Data.dZPosition[0]);
		m_cPositionChs.SetItemText(0, 1, str);

		str.Format(_T("Z2:%.3f"), theApp.m_cParam.m_PrjCfg.Pos_Data.dZPosition[1]);
		m_cPositionChs.SetItemText(1, 1, str);

		str.Format(_T("Y%d:%.3f"), m_nCurrentWP+1,theApp.m_cParam.m_PrjCfg.dYPosition[m_nCurrentWP]);
		m_cPositionChs.SetItemText(2, 1, str);

		str.Format(_T("X2:%.3f,Y%d:%.3f,Z2:%.3f"), theApp.m_cParam.m_BaseCfg.dNozzleClean[m_nCurrentWP][0], m_nCurrentWP + 1, theApp.m_cParam.m_BaseCfg.dNozzleClean[m_nCurrentWP][1], theApp.m_cParam.m_BaseCfg.dNozzleClean[m_nCurrentWP][2]);
		m_cPositionChs.SetItemText(3, 1, str);

		str.Format(_T("X2:%.3f,Z2:%.3f"), theApp.m_cParam.m_BaseCfg.dNozzleCheck[0], theApp.m_cParam.m_BaseCfg.dNozzleCheck[2]);
		m_cPositionChs.SetItemText(4, 1, str);

		str.Format(_T("X1:%.3f"), theApp.m_cParam.m_PrjCfg.dMidX[0]);
		m_cPositionChs.SetItemText(5, 1, str);

		str.Format(_T("X2:%.3f"), theApp.m_cParam.m_PrjCfg.dMidX[1]);
		m_cPositionChs.SetItemText(6, 1, str);

		str.Format(_T("X2:%.3f,Y%d:%.3f,Z2:%.3f"), theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nCurrentWP][0], m_nCurrentWP + 1, theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nCurrentWP][1], theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nCurrentWP][2]);
		m_cPositionChs.SetItemText(7, 1, str);

		str.Format(_T("X1:%.3f,Y%d:%.3f,Z1:%.3f"), theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nCurrentWP][0], m_nCurrentWP + 1, theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nCurrentWP][1], theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nCurrentWP][2]);
		m_cPositionChs.SetItemText(8, 1, str);
		str.Format(_T("X2:%.3f,Y%d:%.3f,Z2:%.3f"), theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[m_nCurrentWP][0], m_nCurrentWP + 1, theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[m_nCurrentWP][1], theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[m_nCurrentWP][2]);
		m_cPositionChs.SetItemText(9, 1, str);
		/*
		str.Format(_T("X1:%.3f,Y%d:%.3f,Z1:%.3f"), theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[m_nCurrentWP][0], m_nCurrentWP + 1, theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[m_nCurrentWP][1], theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[m_nCurrentWP][2]);
		m_cPositionChs.SetItemText(9, 1, str);
*/
		break;
	case 2:
	case 3://更新坐标
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO]);
		m_lStatus[0].SetText(str);
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO]);
		m_lStatus[1].SetText(str);
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO]);
		m_lStatus[2].SetText(str);
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO]);
		m_lStatus[3].SetText(str);
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[Y2_AXIS_NO]);
		m_lStatus[4].SetText(str);
		str = DOUBLE_STR07(theApp.m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO]);
		m_lStatus[5].SetText(str);
		break;
	case 4://项目参数更新
	case 5:
		
	case 6:
	default:
	{
	}
			break;
	}
	return 0;
}

void CMotionDlg::OnNMClickListData(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	m_nCurrentPosType = pNMItemActivate->iItem;
	if (m_nCurrentPosType < 0)
		return;

	*pResult = 0;
}

void CMotionDlg::OnNMRClickListPos(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_bAutoThreadAlive;
	if (!bEnable)
		return;
	m_nCurrentPosType = pNMItemActivate->iItem;
	if (m_nCurrentPosType < 0)
		return;
	CPoint pt = pNMItemActivate->ptAction;
	m_cPositionChs.ClientToScreen(&pt);

	CMenu menu;
	menu.CreatePopupMenu();

	menu.AppendMenuW(MF_STRING, MOVE_TO, _T("移动至目标位"));
	menu.AppendMenuW(MF_SEPARATOR);
	menu.AppendMenuW(MF_SEPARATOR);
	menu.AppendMenuW(MF_SEPARATOR);
	menu.AppendMenuW(MF_STRING, UPDATE_POS, _T("更新目标位"));
	if (m_nCurrentPosType==7|| m_nCurrentPosType == 8)
	{
		menu.AppendMenuW(MF_SEPARATOR);
		menu.AppendMenuW(MF_STRING, VIEW_OFFSET, _T("硬件偏移值"));
	}
	if (menu.GetMenuItemCount())
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, pt.x, pt.y, this);
	menu.DestroyMenu();
	*pResult = 0;
}

//Z Safe;Z laser position;Z snap position;
void CMotionDlg::OnCbnSelchangePositionType()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	PostMessage(WM_USER_UPDATEUI, 5, 0);
}
//Z Safe;Z laser position;Z snap position;
void CMotionDlg::PositionAct(BYTE nWp,UINT bSave)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	int nRow = m_cPositionChs.GetSelectionMark();
	if ((nWp>>1)||theApp.GetUserType() == 0 ||!(theApp.m_nIsHomeEnd&0x01) || theApp.m_bAutoThreadAlive)
		return;
	UINT	nOrder(0), nTotal(0);
	int i(0),nWrn(0);
	if ((theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO] > theApp.m_cParam.m_PrjCfg.dMidX[0]) ^ (nWp == theApp.m_cParam.nAxDirType))
		nWrn = 1;
	if ((theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO] > theApp.m_cParam.m_PrjCfg.dMidX[1]) ^ (nWp == theApp.m_cParam.nAxDirType))
		nWrn |= 2;
	if (bSave)
	{
		switch (nRow)
		{
		case 0://Z1 standby position

			theApp.m_cParam.m_PrjCfg.Pos_Data.dZPosition[0] = theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
			break;
		case 1://Z2 jump position
			theApp.m_cParam.m_PrjCfg.Pos_Data.dZPosition[1] = theApp.m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
			break;
		case 2://
			if(nWp)
				theApp.m_cParam.m_PrjCfg.dYPosition[1] = theApp.m_GgMotion.m_dAxisCurPos[Y2_AXIS_NO];
			else
				theApp.m_cParam.m_PrjCfg.dYPosition[0] = theApp.m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO];
			break;
		case 3://
			if (!theApp.IsCamSafe())
			{
				CMyMessageBox dlg(_T("警告：无效，请确认相机安全"), _T("重要提示"), MB_OK, 5);
				dlg.DoModal();
				break;
			}
			theApp.m_cParam.m_BaseCfg.dNozzleClean[nWp][0] = theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			theApp.m_cParam.m_BaseCfg.dNozzleClean[nWp][1] = theApp.m_GgMotion.m_dAxisCurPos[nWp? Y2_AXIS_NO: Y1_AXIS_NO];
			theApp.m_cParam.m_BaseCfg.dNozzleClean[nWp][2] = theApp.m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
			break;
		case 4://
			theApp.m_cParam.m_BaseCfg.dNozzleCheck[0] = theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			theApp.m_cParam.m_BaseCfg.dNozzleCheck[2] = theApp.m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
			break;
		case 5://
			theApp.m_cParam.m_PrjCfg.dMidX[0] = theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			break;
		case 6://
			theApp.m_cParam.m_PrjCfg.dMidX[1] = theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			break;
		case 7://
			if (nWrn>>1)
			{
					CMyMessageBox dlg(_T("警告：无效，请确认所处工位"), _T("重要提示"), MB_OK, 5);
					dlg.DoModal();
					break;
			}
			theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][1] = theApp.m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO+nWp];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][0] = theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[nWp][2] = theApp.m_GgMotion.m_dAxisCurPos[Z2_AXIS_NO];
			break;
		case 8://
			if (nWrn&0x01)
			{
				CMyMessageBox dlg(_T("警告：无效，请确认所处工位"), _T("重要提示"), MB_OK, 5);
				dlg.DoModal();
				break;
			}
			theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][1] = theApp.m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO + nWp];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][0] = theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[nWp][2] = theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
			break;
		case 10://
			if (nWrn & 0x01)
			{
				CMyMessageBox dlg(_T("警告：无效，请确认所处工位"), _T("重要提示"), MB_OK, 5);
				dlg.DoModal();
				break;
			}
			theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][1] = theApp.m_GgMotion.m_dAxisCurPos[Y1_AXIS_NO + nWp];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][0] = theApp.m_GgMotion.m_dAxisCurPos[X1_AXIS_NO];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dScanCheck[nWp][2] = theApp.m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO];
			break;
		case 9://
			nWrn = 0;
			if (nWp) {
				if (theApp.m_cParam.nAxDirType)
				{
					if (theApp.m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)]
						< (theApp.m_cParam.m_PrjCfg.dMidX[1] + 10))
						nWrn = 1;
				}
				else
				{
					if (theApp.m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)]
						> (theApp.m_cParam.m_PrjCfg.dMidX[1] - 10))
						nWrn = 1;
				}
			}
			else
			{
				if (theApp.m_cParam.nAxDirType)
				{
					if (theApp.m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)]
						> (theApp.m_cParam.m_PrjCfg.dMidX[1] - 10))
						nWrn = 1;
				}
				else
				{
					if (theApp.m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)]
						< (theApp.m_cParam.m_PrjCfg.dMidX[1] + 10))
						nWrn = 1;
				}

			}
			if (nWrn)
			{
				CMyMessageBox dlg(_T("警告：无效，请确认所处工位区域"), _T("重要提示"), MB_OK, 5);
				dlg.DoModal();
				break;
			}
			theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][1] = theApp.m_GgMotion.m_dAxisCurPos[(Y1_AXIS_NO + nWp)];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][0] = theApp.m_GgMotion.m_dAxisCurPos[(X2_AXIS_NO)];
			theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[nWp][2] = theApp.m_GgMotion.m_dAxisCurPos[(Z2_AXIS_NO)];
			break;

		default:
			break;
		}
		PostMessage(WM_USER_UPDATEUI, 5, 0);
		theApp.m_bChangeSet = 1;
	}
	else if(theApp.m_GgMotion.m_bCrdDone[0]){
		if (nRow>1) {
			CMyMessageBox dlg(_T("警告：移动前请确认安全"), _T("重要提示"), MB_YESNO, 5);
			if(dlg.DoModal()== IDNO)
				return;
		}
		switch (nRow)
		{
		case 0://Z safe position
		case 1://Z safe position
			theApp.ZGoPosition(nRow, FALSE);
			break;
		case 2://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.LOAD_POS);
			SetTimer(1, 500, NULL);
			break;
		case 3://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.NOZZLE_CLEAN_POS);
			SetTimer(1, 500, NULL);
			break;
		case 4://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, theApp.NOZZLE_CHECK_POS);
			SetTimer(1, 500, NULL);
			break;
		case 5://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, theApp.X1_MID_POS);
			SetTimer(1, 500, NULL);
			break;
		case 6://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, theApp.X2_MID_POS);
			SetTimer(1, 500, NULL);
			break;
		case 7://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.TRY_LASER_POS);
			SetTimer(1, 500, NULL);
			break;
		case 8://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.TRY_CHECK_POS);
			SetTimer(1, 500, NULL);
			break;
		case 10://
			break;
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.SCAN_POS);
			SetTimer(1, 500, NULL);
			break;
		case 9://
			PostMessage(WM_USER_UPDATEUI, 0, 0);
			theApp.StartSlaveThread(theApp.SLAVE_MOVE_XY, (nWp << 8) | theApp.POLISH_POS);
			SetTimer(1, 500, NULL);
			break;
		default:break;
		}
	}
}

BOOL CMotionDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO:  在此添加专用代码和/或调用基类
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (pMsg->message == WM_LBUTTONDOWN)
	{
		int buID;
		buID = GetWindowLong(pMsg->hwnd, GWL_ID);
		OnBnDownMove(buID);
	}
	else if (pMsg->message == WM_LBUTTONUP&&bMove)
	{
		theApp.m_GgMotion.AxStop();
//		GetDlgItem(IDC_CHECK_INCHING)->EnableWindow(TRUE);
		bMove = FALSE;
	}

	return CAdjustableViewEx::PreTranslateMessage(pMsg);
}

void CMotionDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		if (!theApp.m_bAutoThreadAlive)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			KillTimer(nIDEvent);
		}
		break;
	default:
		break;
	}
	CAdjustableViewEx::OnTimer(nIDEvent);
}

void CMotionDlg::OnSize(UINT nType, int cx, int cy)
{
	CAdjustableViewEx::OnSize(nType, cx, cy);
	// TODO: 在此处添加消息处理程序代码
	if (!::IsWindow(m_hWnd))
		return;
	CRect rc;
	GetClientRect(rc);
	TraceMsg(_T("OnOnSize:(%d,%d)---->宽：%d  高：%d\n"),cx,cy, rc.Width(), rc.Height());
	if (cx&&cy)
	{
		float rw =1;
		float rh =1;
		HWND item = NULL;
		CRect r;
		bool bChange(true);
		bool bInit = m_OriginLayout.empty();
		if (!(m_ow&& m_oh)) {
			m_ow = cx;
			m_oh = cy;
			bChange = false;
		}
		else
		{
			rw = (float)cx / m_ow;
			rh = (float)cy / m_oh;
			if((rw+rh)<0.02)
				bChange = false;
		}
		CRect rect;
		GetClientRect(rect);
		while (NULL != (item = ::FindWindowEx(GetSafeHwnd(), item, NULL, NULL)))
		{
			if (bInit)
			{
				if (!::GetWindowRect(item, &r))
					continue;
				ScreenToClient(&r);
				m_OriginLayout[item] = r;
			}
			else
			{
				if (m_OriginLayout.find(item) == m_OriginLayout.end())
					continue;
				r = m_OriginLayout[item];
			}
			if (bChange)
			{
				r.left *= rw;
				r.right *= rw;
				r.top *= rh;
				r.bottom *= rh;
				::MoveWindow(item, r.left, r.top, r.right - r.left, r.bottom - r.top, true);
			}
		}
	}
	if (m_cPositionChs.GetSafeHwnd())
	{
		m_cPositionChs.GetClientRect(rc);
		m_cPositionChs.SetColumnWidth(1, rc.Width() - 140);
	}
}


void CMotionDlg::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	m_nCurrentWP ^= 0x01;
	HBITMAP old(NULL);
	if (m_nCurrentWP)
	{
		old = m_btnSwitch.SetBitmap(theApp.m_RightBitmap);
		SetDlgItemText(IDC_BUTTON1, _T("右"));
	}
	else {
		SetDlgItemText(IDC_BUTTON1, _T("左"));
		old = m_btnSwitch.SetBitmap(theApp.m_LeftBitmap);
	}
	SAFE_DELETEOBJ(old);
	PostMessage(WM_USER_UPDATEUI, 1);
}

