// SprayTaskDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "PPTaskDlg.h"
#include "afxdialogex.h"


// CPPTaskDlg 对话框

IMPLEMENT_DYNAMIC(CPPTaskDlg, CDialogEx)

CPPTaskDlg::CPPTaskDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CPPTaskDlg::IDD, pParent)
{
	ZeroMemory(&m_data,sizeof(ProcessPackage_BASE));
	m_data.cAction.nCount = 0;
	m_data.cAction.nOverTime = theApp.m_cParam.nTaskOverTime;
}

CPPTaskDlg::~CPPTaskDlg()
{
}

void CPPTaskDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CPPTaskDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CPPTaskDlg::OnBnClickedOk)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
END_MESSAGE_MAP()


// CPPTaskDlg 消息处理程序


void CPPTaskDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	CString szNo;
	GetDlgItemText(IDC_EDIT1, szNo);
	m_data.cAction.nOverTime = STR_INT(szNo);
	GetDlgItemText(IDC_EDIT8, szNo);
	_tcsncpy_s(m_data.stepName, _countof(m_data.stepName), szNo, _TRUNCATE);
	GetDlgItemText(IDC_RICHEDIT21, szNo);
	_tcsncpy_s(m_data.stepInfo, _countof(m_data.stepInfo), szNo, _TRUNCATE);

	CDialogEx::OnOK();
}

BOOL CPPTaskDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	PostMessage(WM_USER_UPDATEUI, 0, 0);

	return TRUE;  // return TRUE unless you set the focus to a control
			    // 异常: OCX 属性页应返回 FALSE
}

LRESULT CPPTaskDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CWnd * pWnd;
	CString szNo;
	BOOL bEnable(FALSE);
	switch (wParam)
	{
	case 0:
		szNo.Format(_T("%d"), m_data.cAction.nOverTime);
		SetDlgItemText(IDC_EDIT1, szNo);
		SetDlgItemText(IDC_EDIT8, m_data.stepName);
		SetDlgItemText(IDC_RICHEDIT21, m_data.stepInfo);
		szNo.Format(_T("工艺号：%03d"), m_nID);
		SetDlgItemText(IDC_STATIC1, szNo);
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
