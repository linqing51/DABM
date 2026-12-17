// SprayTaskDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "TaskDlg.h"
#include "afxdialogex.h"


// CTaskDlg 对话框

IMPLEMENT_DYNAMIC(CTaskDlg, CDialogEx)

CTaskDlg::CTaskDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CTaskDlg::IDD, pParent)
{
	ZeroMemory(&m_data, sizeof(_TaskNode));
	m_data.bOn = 1;
	m_data.ChnB_No = 0;
	m_data.ChnT_No = 0;
	m_data.nRefMarkIn = 0;
	m_data.nRefMarkOut = 0;
	m_data.cAction.nCount = 0;
	m_data.cAction.nOverTime = theApp.m_cParam.nTaskOverTime;
	m_data.ACC = 0;
	m_data.Vel = 0;
	m_data.nRunSts = 1;
	theApp.EnableUpdate(0);
	ZeroMemory(&m_vg, sizeof(m_vg));
}

CTaskDlg::CTaskDlg(USHORT nWp, BYTE n) : CTaskDlg()
{
	//	CTaskDlg();
	m_nWp = nWp;
}

CTaskDlg::~CTaskDlg()
{
	theApp.EnableUpdate(1);
}

void CTaskDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CTaskDlg, CDialogEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDOK, &CTaskDlg::OnBnClickedOk)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_EN_CHANGE(IDC_COMBO_ROW3, &CTaskDlg::OnEnChangeComboRow3)
	ON_EN_CHANGE(IDC_COMBO_REFSOURCE, &CTaskDlg::OnEnChangeComboRefSource)
	ON_BN_CLICKED(IDC_CHECK2, &CTaskDlg::OnBnClickedCheck2)
END_MESSAGE_MAP()


// CTaskDlg 消息处理程序
void CTaskDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) theApp.EnableUpdate(1);
	// TODO: 在此处添加消息处理程序代码
}


void CTaskDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW);
	if (0 == (m_data.bTaskType & 0x01)) 
		m_data.ChnT_No = pCombox->GetCurSel();
	else
		m_data.ChnB_No = pCombox->GetCurSel();
	GetDlgItemText(IDC_COMBO_ROW2, szNo);
	m_data.nRefMarkIn = STR_INT(szNo);
	GetDlgItemText(IDC_COMBO_ROW3, szNo);
	m_data.nRefMarkOut = STR_INT(szNo);
	for (BYTE i = 0; i < 3; i++)
	{
		GetDlgItemText(IDC_EDIT2 + i, szNo);
		m_data.EndPoint[i] = STR_DOUBLE(szNo);
	}
	GetDlgItemText(IDC_EDIT1, szNo);
	m_data.cAction.nOverTime = STR_INT(szNo);
	m_data.bOn = ((CButton*)GetDlgItem(IDC_CHECK1))->GetCheck() & 0x01;
	if ((m_data.nRunSts != 0) ^ m_data.bOn)
		m_data.nRunSts = m_data.bOn;
	GetDlgItemText(IDC_EDIT8, szNo);
	_tcsncpy_s(m_data.stepName, _countof(m_data.stepName), szNo, _TRUNCATE);
	GetDlgItemText(IDC_RICHEDIT21, szNo);
	_tcsncpy_s(m_data.stepInfo, _countof(m_data.stepInfo), szNo, _TRUNCATE);

	GetDlgItemText(IDC_EDIT5, szNo);
	m_vg.VisionData.origin.x = STR_DOUBLE(szNo);
	GetDlgItemText(IDC_EDIT6, szNo);
	m_vg.VisionData.origin.y = STR_DOUBLE(szNo);
	GetDlgItemText(IDC_EDIT7, szNo);
	m_vg.angle = STR_DOUBLE(szNo);
	GetDlgItemText(IDC_COMBO_REFSOURCE, szNo);
	m_vg.nIndex = STR_INT(szNo);

	CDialogEx::OnOK();
}


BOOL CTaskDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	PostMessage(WM_USER_UPDATEUI, 0, 0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

LRESULT CTaskDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CComboBox* pCombox;
	CWnd* pWnd;
	CString szNo;
	BOOL bEnable(FALSE);
	switch (wParam)
	{
	case 0:
		bEnable = ((m_data.bTaskType & 0x01) == 0x00);
		pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW);
		pCombox->ResetContent();
		if (0==(m_data.bTaskType&0x01)) {
			pCombox->ShowWindow(SW_NORMAL);
			pCombox->EnableWindow(theApp.m_cParam.nEnableMulitVision);
			pCombox->AddString(_T("定位+判定"));
			pCombox->AddString(_T("定位"));
			pCombox->AddString(_T("判定"));
			pCombox->SetCurSel(m_data.ChnT_No);
			GetDlgItem(IDC_STATIC1)->ShowWindow(bEnable);
			SetDlgItemText(IDC_STATIC1, _T("视觉类型"));
		}
		else
		{
			for (size_t i = 0; i < theApp.m_cParam.vSprayChanel.size(); i++)
			{
				szNo.Format(_T("%lld"), i + 1);
				pCombox->AddString(szNo);
			}
			pCombox->SetCurSel(m_data.ChnB_No);
		}
		pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW2);
		szNo.Format(_T("%d"), m_data.nRefMarkIn);
		pCombox->SetWindowTextW(szNo);

		pWnd = GetDlgItem(IDC_COMBO_ROW3);
		szNo.Format(_T("%d"), m_data.nRefMarkOut);
		pWnd->SetWindowTextW(szNo);
		pWnd->EnableWindow(bEnable);
		pWnd->ShowWindow(bEnable);
		GetDlgItem(IDC_STATIC5)->ShowWindow(bEnable);
		for (BYTE i = 0; i < 3; i++)
		{
			szNo.Format(_T("%.3f"), m_data.EndPoint[i]);
			SetDlgItemText(IDC_EDIT2 + i, szNo);
		}
		bEnable = bEnable && m_data.nRefMarkOut;
		GetDlgItem(IDC_STATIC14)->ShowWindow(bEnable);
		GetDlgItem(IDC_STATIC9)->ShowWindow(bEnable);
		GetDlgItem(IDC_STATIC10)->ShowWindow(bEnable);
		GetDlgItem(IDC_STATIC11)->ShowWindow(bEnable);
		GetDlgItem(IDC_EDIT6)->ShowWindow(bEnable);
		GetDlgItem(IDC_EDIT7)->ShowWindow(bEnable);
		GetDlgItem(IDC_EDIT5)->ShowWindow(bEnable);
		GetDlgItem(IDC_CHECK2)->ShowWindow(bEnable);
		pWnd = GetDlgItem(IDC_COMBO_REFSOURCE);
		pWnd->ShowWindow(bEnable);
		if (bEnable)
		{
			VisionDataMap* pMapVD;
			if (m_nWp)
				pMapVD = &theApp.m_VisionData2;
			else
				pMapVD = &theApp.m_VisionData;
			VisionDataMap::iterator iVD = pMapVD->find(m_data.nRefMarkOut);
			if (pMapVD->end() != iVD)
			{
				szNo.Format(_T("%.3f"), iVD->second.VisionData.origin.x);
				SetDlgItemText(IDC_EDIT5, szNo);
				szNo.Format(_T("%.3f"), iVD->second.VisionData.origin.y);
				SetDlgItemText(IDC_EDIT6, szNo);
				szNo.Format(_T("%.3f"), iVD->second.angle);
				SetDlgItemText(IDC_EDIT7, szNo);
				szNo.Format(_T("%d"), iVD->second.nIndex);
				pWnd->SetWindowTextW(szNo);
				pWnd->EnableWindow(iVD->second.nIndex);
				pWnd = GetDlgItem(IDC_CHECK2);
				((CButton*)pWnd)->SetCheck(iVD->second.nIndex ? 1 : 0);
				m_vg = iVD->second;
			}
		}
		szNo.Format(_T("%d"), m_data.cAction.nOverTime);
		SetDlgItemText(IDC_EDIT1, szNo);
		((CButton*)GetDlgItem(IDC_CHECK1))->SetCheck(m_data.bOn & 0x01);
		SetDlgItemText(IDC_EDIT8, m_data.stepName);
		SetDlgItemText(IDC_RICHEDIT21, m_data.stepInfo);

	case 1:
		break;
	case 2:
		break;
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
		break;
	default: break;
	}
	return 0;

}

void CTaskDlg::OnEnChangeComboRow3()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
	if (GetDlgItem(IDC_COMBO_ROW3) != this->GetFocus()) return;
	BOOL bEnable(FALSE);
	CString szNo;
	GetDlgItemText(IDC_COMBO_ROW3, szNo);
	int chn = STR_INT(szNo);
	VisionDataMap* pMapVD;
	if (m_nWp)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	VisionDataMap::iterator iVD = pMapVD->find(chn);
	ZeroMemory(&m_vg, sizeof(m_vg));
	if (pMapVD->end() != iVD)
		m_vg = iVD->second;
	CWnd* pWnd = GetDlgItem(IDC_COMBO_REFSOURCE);

	if (chn)
	{
		bEnable = 1;
		szNo.Format(_T("%.3f"), m_vg.VisionData.origin.x);
		SetDlgItemText(IDC_EDIT5, szNo);
		szNo.Format(_T("%.3f"), m_vg.VisionData.origin.y);
		SetDlgItemText(IDC_EDIT6, szNo);
		szNo.Format(_T("%.3f"), m_vg.angle);
		SetDlgItemText(IDC_EDIT7, szNo);
		szNo.Format(_T("%d"), m_vg.nIndex);
		pWnd->SetWindowTextW(szNo);
		pWnd->EnableWindow(m_vg.nIndex);
		((CButton*)GetDlgItem(IDC_CHECK2))->SetCheck(m_vg.nIndex ? 1 : 0);
	}
	GetDlgItem(IDC_STATIC9)->ShowWindow(bEnable);
	GetDlgItem(IDC_STATIC10)->ShowWindow(bEnable);
	GetDlgItem(IDC_STATIC11)->ShowWindow(bEnable);
	GetDlgItem(IDC_EDIT6)->ShowWindow(bEnable);
	GetDlgItem(IDC_EDIT7)->ShowWindow(bEnable);
	GetDlgItem(IDC_EDIT5)->ShowWindow(bEnable);
	GetDlgItem(IDC_CHECK2)->ShowWindow(bEnable);
	pWnd->ShowWindow(bEnable);

}


void CTaskDlg::OnEnChangeComboRefSource()
{
	CString szNo;
	if (GetDlgItem(IDC_COMBO_REFSOURCE) != this->GetFocus()) return;
	GetDlgItemText(IDC_COMBO_REFSOURCE, szNo);
	int chn = STR_INT(szNo);
	m_vg.nIndex = chn;
	VisionDataMap* pMapVD;
	if (m_nWp)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	VisionDataMap::iterator iVD = pMapVD->find(chn);
	if (pMapVD->end() != iVD)
	{
		szNo.Format(_T("%.3f"), iVD->second.VisionData.origin.x);
		SetDlgItemText(IDC_EDIT5, szNo);
		szNo.Format(_T("%.3f"), iVD->second.VisionData.origin.y);
		SetDlgItemText(IDC_EDIT6, szNo);
		szNo.Format(_T("%.3f"), iVD->second.angle);
		SetDlgItemText(IDC_EDIT7, szNo);
	}
	((CButton*)GetDlgItem(IDC_CHECK2))->SetCheck(m_vg.nIndex ? 1 : 0);
}

void CTaskDlg::OnBnClickedCheck2()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	CString szNo;
	CWnd* pWnd = GetDlgItem(IDC_COMBO_REFSOURCE);
	m_vg.nIndex = !m_vg.nIndex;
	szNo.Format(_T("%d"), m_vg.nIndex);
	pWnd->SetWindowTextW(szNo);
	pWnd->EnableWindow(m_vg.nIndex);
}
