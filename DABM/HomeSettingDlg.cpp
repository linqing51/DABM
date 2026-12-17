// HomeSettingDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "HomeSettingDlg.h"
#include "MainFrm.h"
#include "MyMessageBox.h"


// CHomeSettingDlg 对话框

IMPLEMENT_DYNAMIC(CHomeSettingDlg, CDialog)

CHomeSettingDlg::CHomeSettingDlg(CWnd* pParent /*=NULL*/)
: CDialog(CHomeSettingDlg::IDD, pParent)
{

}

CHomeSettingDlg::~CHomeSettingDlg()
{
}

void CHomeSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	int i(0);

	for (i = 0; i < 12; i++){
		DDX_Text(pDX, IDC_EDIT_HOME_XVEL + i, m_dAxisSpeed[i]);
	}
	DDX_Text(pDX, IDC_EDIT_MU_ZVEL2 , m_dAxisSpeed[12]);
	DDX_Text(pDX, IDC_EDIT_MU_ZACVEL2 , m_dAxisSpeed[13]);
	DDX_Text(pDX, IDC_EDIT_ZLIMIT, m_dZSafePos[1]);
	DDX_Text(pDX, IDC_EDIT_ZLIMIT2, m_dZSafePos[3]);
	DDX_Text(pDX, IDC_EDIT_ZSAFE, m_dZSafePos[0]);
	DDX_Text(pDX, IDC_EDIT_ZSAFE2, m_dZSafePos[2]);
	DDX_Text(pDX, IDC_EDIT_ZSAFE3, m_dZSafePos[4]);

}


BEGIN_MESSAGE_MAP(CHomeSettingDlg, CDialog)
	ON_CONTROL_RANGE(EN_KILLFOCUS, IDC_EDIT_HOME_XVEL, IDC_EDIT_MU_ZACVEL, OnKillFocusEditVel)
	ON_CONTROL_RANGE(EN_KILLFOCUS, IDC_EDIT_MU_ZVEL2, IDC_EDIT_MU_ZACVEL2, OnKillFocusEditVel2)
	ON_CONTROL_RANGE(EN_KILLFOCUS, IDC_EDIT_ZSAFE, IDC_EDIT_ZSAFE3, OnKillFocusEditPos)
	ON_CBN_KILLFOCUS(IDC_COMBO_FLIPHOME, &CHomeSettingDlg::OnCbnKillfocusComboFliphome)
	ON_CBN_KILLFOCUS(IDC_COMBO_FLIPHOME2, &CHomeSettingDlg::OnCbnKillfocusComboFliphome2)
	ON_CBN_KILLFOCUS(IDC_COMBO_FLIPHOME5, &CHomeSettingDlg::OnCbnKillfocusComboFliphome5)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CHomeSettingDlg::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_CHECK_FLIP, &CHomeSettingDlg::OnBnClickedCheckFlip)
	ON_BN_CLICKED(IDC_CHECK_ENABLESAFEGATE, &CHomeSettingDlg::OnBnClickedCheckEnablesafegate)
	ON_BN_CLICKED(IDC_CHECK_ENABLESAFEGATE2, &CHomeSettingDlg::OnBnClickedCheckEnablesafegate2)
	ON_EN_KILLFOCUS(IDC_EDIT3, &CHomeSettingDlg::OnEnKillfocusEdit3)
END_MESSAGE_MAP()

void CHomeSettingDlg::OnKillFocusEditVel(UINT idCtl)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	UINT nIndex = idCtl - IDC_EDIT_HOME_XVEL;
	double dvalue = m_dAxisSpeed[nIndex];
	switch (nIndex)
	{
	case 0://IDC_EDIT_HOME_XVEL
	case 1://IDC_EDIT_HOME_YVEL
	case 2://IDC_EDIT_HOME_ZVEL
		UpdateData();
		theApp.m_cParam.HOME_VEL[nIndex] = m_dAxisSpeed[nIndex];
		return;
		break;
	case 3://IDC_EDIT_HOME_XACVEL
	case 4://IDC_EDIT_HOME_YACVEL
		UpdateData();
		if (m_dAxisSpeed[nIndex] < 0.05){
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.HOME_ACC[nIndex - 3] = m_dAxisSpeed[nIndex];
		return;
	case 5://IDC_EDIT_HOME_ZACVEL
		UpdateData();
		if (m_dAxisSpeed[nIndex] < 0.05){
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.HOME_ACC[2] = m_dAxisSpeed[nIndex];
		return;
		break;
	case 6://
		IDC_EDIT_MU_XVEL;
	case 7://
		IDC_EDIT_MU_YVEL;
		UpdateData();
		if (m_dAxisSpeed[nIndex] > 1000.0){
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.Run_VEL[nIndex - 6] = m_dAxisSpeed[nIndex];
		if (nIndex == 6)
		{
			theApp.m_GgMotion.m_dCrdVel[0] = theApp.m_cParam.Run_VEL[0];
			theApp.m_GgMotion.m_dCrdVel[1] = theApp.m_cParam.Run_VEL[0];
		}
		return;
	case 8://
		IDC_EDIT_MU_ZVEL;
		UpdateData();
		if (m_dAxisSpeed[nIndex] > 1000.0) {
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.SingleAx_VEL[2] = m_dAxisSpeed[nIndex];
		break;
	case 9://
		IDC_EDIT_MU_XACVEL;
	case 10://
		IDC_EDIT_MU_YACVEL;
		UpdateData();
		if (m_dAxisSpeed[nIndex] < 0.05){
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.Run_ACC[nIndex - 9] = m_dAxisSpeed[nIndex];
		if (nIndex == 9)
		{
			theApp.m_GgMotion.m_dCrdAcc[0] = theApp.m_cParam.Run_ACC[0];
			theApp.m_GgMotion.m_dCrdAcc[1] = theApp.m_cParam.Run_ACC[0];
		}
		return;
	case 11://
		IDC_EDIT_MU_ZACVEL;
		UpdateData();
		if (m_dAxisSpeed[nIndex] < 0.05) {
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.SingleAx_ACC[2] = m_dAxisSpeed[nIndex];		
		break;
	}
	theApp.m_bChangeSet = 1;
	UpdateData(FALSE);
}

void CHomeSettingDlg::OnKillFocusEditVel2(UINT idCtl)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	UINT nIndex = 12 +idCtl - IDC_EDIT_MU_ZVEL2;
	double dvalue = m_dAxisSpeed[ nIndex];
	UpdateData();
	switch (idCtl)
	{
	case IDC_EDIT_MU_ZVEL2://
		if (m_dAxisSpeed[nIndex] > 1000.0) {
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.SingleAx_VEL[1] = m_dAxisSpeed[nIndex];
		break;
	case IDC_EDIT_MU_ZACVEL2://
		if (m_dAxisSpeed[nIndex] < 0.05) {
			m_dAxisSpeed[nIndex] = dvalue;
			break;
		}
		theApp.m_cParam.SingleAx_ACC[1] = m_dAxisSpeed[nIndex];
		break;
	}
	theApp.m_bChangeSet = 1;
	UpdateData(FALSE);
}
// CHomeSettingDlg 消息处理程序

void CHomeSettingDlg::OnKillFocusEditPos(UINT idCtl)
{
	UINT nIndex = idCtl - IDC_EDIT_ZSAFE;
	UpdateData();
	switch (nIndex)
	{
	case 0:
		theApp.m_cParam.m_PrjCfg.fClimbHeight[0] = abs(m_dZSafePos[0]);
		break;
	case 1:
		theApp.m_cParam.dSoftLimit[Z1_AXIS_NO][1] = m_dZSafePos[1];
		break;
	case 2:
		theApp.m_cParam.m_PrjCfg.fClimbHeight[1] = abs(m_dZSafePos[2]);
		break;
	case 3:
		theApp.m_cParam.dSoftLimit[Z2_AXIS_NO][1] = m_dZSafePos[3];
		break;
	case 4:
		theApp.m_cParam.m_PrjCfg.fClimbHeight[2] = abs(m_dZSafePos[4]);
		break;
	default:
		break;
	}
	theApp.m_bChangeSet = 1;
}

void CHomeSettingDlg::OnBnClickedButtonApply()
{
	// TODO:  在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	theApp.m_GgMotion.SoftLimitConfig(Z1_AXIS_NO+1, TRUE, m_dZSafePos[1], theApp.m_cParam.dSoftLimit[Z1_AXIS_NO][0]);
	theApp.m_GgMotion.SoftLimitConfig(Z2_AXIS_NO+1, TRUE, m_dZSafePos[3], theApp.m_cParam.dSoftLimit[Z2_AXIS_NO][0]);
	CDialog::OnOK();
}

BOOL CHomeSettingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CString szNo;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	for (int i = 0; i < 2; i++)
	{
		m_dAxisSpeed[i] = theApp.m_cParam.HOME_VEL[i];
		m_dAxisSpeed[i + 3] = theApp.m_cParam.HOME_ACC[i];
		m_dAxisSpeed[i + 6] = theApp.m_cParam.Run_VEL[i];
		m_dAxisSpeed[i + 9] = theApp.m_cParam.Run_ACC[i];
	}
	m_dAxisSpeed[2] = theApp.m_cParam.HOME_VEL[2];
	m_dAxisSpeed[5] = theApp.m_cParam.HOME_ACC[2];
	m_dAxisSpeed[8] = theApp.m_cParam.SingleAx_VEL[2];
	m_dAxisSpeed[11] = theApp.m_cParam.SingleAx_ACC[2];
	m_dAxisSpeed[12] = theApp.m_cParam.SingleAx_VEL[1];
	m_dAxisSpeed[13] = theApp.m_cParam.SingleAx_ACC[1];
	m_dZSafePos[0] = theApp.m_cParam.m_PrjCfg.fClimbHeight[0];
	m_dZSafePos[1] = theApp.m_cParam.dSoftLimit[Z1_AXIS_NO][1];
	m_dZSafePos[2] = theApp.m_cParam.m_PrjCfg.fClimbHeight[1];
	m_dZSafePos[3] = theApp.m_cParam.dSoftLimit[Z2_AXIS_NO][1];
	m_dZSafePos[4] = theApp.m_cParam.m_PrjCfg.fClimbHeight[2];
	UpdateData(FALSE);
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode;
	GetDlgItem(IDC_EDIT_ZLIMIT)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_ZLIMIT2)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_ZSAFE)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_ZSAFE2)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_ZSAFE3)->EnableWindow(bEnable);
	GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(bEnable);
	GetDlgItem(IDC_CHECK_FLIP)->EnableWindow(bEnable);
	GetDlgItem(IDC_CHECK_FLIP)->ShowWindow(theApp.m_cParam.nEnableCylinder);
	for (int i = 0; i < 12; i++){
		GetDlgItem(IDC_EDIT_HOME_XVEL + i)->EnableWindow(bEnable);
	}
	GetDlgItem(IDC_EDIT_MU_ZVEL2 )->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_MU_ZACVEL2 )->EnableWindow(bEnable);
	((CButton*)GetDlgItem(IDC_CHECK_FLIP))->SetCheck(theApp.m_cParam.nEnableCylinder);
	((CButton*)GetDlgItem(IDC_CHECK_ENABLESAFEGATE))->SetCheck((theApp.m_cParam.nEnableSafetyDev >> 5) & 0x01);
	GetDlgItem(IDC_CHECK_ENABLESAFEGATE)->EnableWindow(bEnable);
	((CButton*)GetDlgItem(IDC_CHECK_ENABLESAFEGATE2))->SetCheck((theApp.m_cParam.nEnableSafetyDev) & 0x01);
	GetDlgItem(IDC_CHECK_ENABLESAFEGATE2)->EnableWindow(bEnable);
	CComboBox* pCombox= (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME);
	pCombox->ShowWindow(theApp.m_cParam.nEnableCylinder?SW_SHOW:SW_HIDE);
	pCombox->EnableWindow(bEnable);
	szNo.Format(_T("%d"),theApp.m_cParam.nAutoHome);
	pCombox->SetWindowTextW(szNo);
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME2);
	pCombox->ShowWindow(SW_SHOW);
	pCombox->EnableWindow(bEnable);
	szNo.Format(_T("%d"), theApp.m_cParam.nAutoCleanTimes);
	pCombox->SetWindowTextW(szNo);
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME5);
	pCombox->ShowWindow(SW_SHOW);
	pCombox->EnableWindow(bEnable&&theApp.m_cParam.m_PrjCfg.bAutoCleanEx);
	szNo.Format(_T("%d"), theApp.m_cParam.nAutoCleanExTimes);
	pCombox->SetWindowTextW(szNo);

	szNo.Format(_T("%d"), theApp.m_cParam.nMaxDurability);
	GetDlgItem(IDC_EDIT3)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT3)->SetWindowTextW(szNo);

	GetDlgItem(IDC_STATIC1)->ShowWindow(theApp.m_cParam.nEnableCylinder ? SW_SHOW : SW_HIDE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CHomeSettingDlg::OnCbnKillfocusComboFliphome5()
{
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME5);
	CString szNo;
	pCombox->GetWindowTextW(szNo);
	int t = abs(STR_INT(szNo));
	theApp.m_cParam.nAutoCleanExTimes = t;
	theApp.m_nAutoCleanExTimes = t;
	theApp.m_bChangeSet = 1;
	theApp.WriteProfileInt(_T("settings"), _T("自擦拭"), t);//写入
	theApp.AddedProcessMsg(LOG_INFO, _T("自擦拭进度已重置"));
}

void CHomeSettingDlg::OnBnClickedCheckFlip()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	theApp.m_cParam.nEnableCylinder = ((CButton*)GetDlgItem(IDC_CHECK_FLIP))->GetCheck();
	theApp.m_bChangeSet = 1;
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME);
	pCombox->ShowWindow(theApp.m_cParam.nEnableCylinder ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_STATIC1)->ShowWindow(theApp.m_cParam.nEnableCylinder ? SW_SHOW : SW_HIDE);
}

void CHomeSettingDlg::OnCbnKillfocusComboFliphome()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME);
	CString szNo;
	pCombox->GetWindowTextW(szNo);
	theApp.m_cParam.nAutoHome = STR_INT(szNo);
	theApp.m_bChangeSet = 1;
}

void CHomeSettingDlg::OnCbnKillfocusComboFliphome2()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FLIPHOME2);
	CString szNo;
	pCombox->GetWindowTextW(szNo);
	int t = STR_INT(szNo);
	if (t < 101)
	{
		CMyMessageBox dlg(_T("警告：自动清洗间隔太短，频率过高会大幅降低喷嘴寿命\n确定修改吗？"), _T("重要提示"), MB_YESNO, 10);
		if (dlg.DoModal() == IDNO)
		{
			szNo.Format(_T("%d"), theApp.m_cParam.nAutoCleanTimes);
			pCombox->SetWindowTextW(szNo);
			return;
		}
	}
	theApp.m_cParam.nAutoCleanTimes =t;
	theApp.m_bChangeSet = 1;
}


void CHomeSettingDlg::OnBnClickedCheckEnablesafegate()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	int nsts = ((CButton*)GetDlgItem(IDC_CHECK_ENABLESAFEGATE))->GetCheck();
	if (nsts)
	{
		theApp.m_cParam.nEnableSafetyDev |= 0x020;
	}
	else
	{
		theApp.m_cParam.nEnableSafetyDev &= ~0x20;
	}
	theApp.EnableSaftyDev(5, nsts);
	theApp.m_bChangeSet = 1;
}

void CHomeSettingDlg::OnBnClickedCheckEnablesafegate2()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	int nsts = ((CButton*)GetDlgItem(IDC_CHECK_ENABLESAFEGATE2))->GetCheck();
	if (nsts)
	{
		theApp.m_cParam.nEnableSafetyDev |= 0x01;
	}
	else
	{
		theApp.m_cParam.nEnableSafetyDev &= 0xfe;
	}
	theApp.EnableSaftyDev(0, nsts);
	theApp.m_bChangeSet = 1;
}

void CHomeSettingDlg::OnEnKillfocusEdit3()
{
	CString str;
	GetDlgItemTextW(IDC_EDIT3, str);
	int value = STR_INT(str);
	theApp.m_cParam.nMaxDurability = value;
}
