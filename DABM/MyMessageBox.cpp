// MyMessageBox.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MyMessageBox.h"
#include "afxdialogex.h"


// CMyMessageBox 对话框

IMPLEMENT_DYNAMIC(CMyMessageBox, CDialogEx)

CMyMessageBox::CMyMessageBox(_In_opt_ LPCWSTR lpText,
	_In_opt_ LPCWSTR lpCaption,
	_In_ UINT uType, BOOL bAutoClsoe,CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_MESSAGEBOX, pParent)
{
	m_strTips = lpText;
	m_strTitle = lpCaption;
	m_nMode = uType;
	m_nAutoClose = bAutoClsoe;
	theApp.EnableUpdate(0);
}

CMyMessageBox::~CMyMessageBox()
{
	theApp.EnableUpdate(1);
}

INT_PTR CMyMessageBox::DoModal()
{
	CDialogEx::DoModal();
	return m_nReturn;
}

void CMyMessageBox::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_TIPS, m_lStatus);
}


BEGIN_MESSAGE_MAP(CMyMessageBox, CDialogEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDOK, &CMyMessageBox::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CMyMessageBox::OnBnClickedCancel)
	ON_BN_CLICKED(IDABORT, &CMyMessageBox::OnBnClickedAbort)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CMyMessageBox 消息处理程序


void CMyMessageBox::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) theApp.EnableUpdate(1);
	// TODO: 在此处添加消息处理程序代码
}

BOOL CMyMessageBox::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_lStatus.SetText(m_strTips, FALSE);
	m_lStatus.SetFontSize(23, FALSE);
	m_lStatus.SetTextColor(0x0000ff, FALSE);
	m_lStatus.FlashText(TRUE);
	// TODO:  在此添加额外的初始化
	SetWindowText(m_strTitle);
	CRect rc;
	switch (m_nMode)
	{
	default:
		GetDlgItem(IDCANCEL)->ShowWindow(FALSE);
		GetDlgItem(IDABORT)->GetWindowRect(rc);
		ScreenToClient(rc);
		GetDlgItem(IDOK)->MoveWindow(rc);
		break;
	case MB_OKCANCEL:
		break;
	case MB_ABORTRETRYIGNORE:
		SetDlgItemText(IDOK, _T("重试"));
		SetDlgItemText(IDCANCEL, _T("忽略"));
		GetDlgItem(IDABORT)->ShowWindow(TRUE);
		break;
	case MB_YESNOCANCEL:
		SetDlgItemText(IDOK, _T("是"));
		SetDlgItemText(IDABORT, _T("否"));
		GetDlgItem(IDABORT)->ShowWindow(TRUE);
		break;
	case MB_YESNO:
		SetDlgItemText(IDOK, _T("是"));
		SetDlgItemText(IDCANCEL, _T("否"));
		break;
	case MB_RETRYCANCEL:
		SetDlgItemText(IDOK, _T("重试"));
		break;
	case MB_CANCELTRYCONTINUE:
		SetDlgItemText(IDOK, _T("继续"));
		SetDlgItemText(IDABORT, _T("重试"));
		GetDlgItem(IDABORT)->ShowWindow(TRUE);
		break;
	}
	if (m_nAutoClose)
	{
		SetTimer(1,1000,NULL);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
			    // 异常: OCX 属性页应返回 FALSE
}


void CMyMessageBox::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	switch (m_nMode)
	{
	default:
		m_nReturn=IDOK;
		break;
	case MB_ABORTRETRYIGNORE:
	case MB_RETRYCANCEL:
		m_nReturn = IDRETRY;
		break;
	case MB_YESNOCANCEL:
	case MB_YESNO:
		m_nReturn = IDYES;
		break;
	case MB_CANCELTRYCONTINUE:
		m_nReturn = IDCONTINUE;
		break;
	}
	CDialogEx::OnOK();
}


void CMyMessageBox::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	switch (m_nMode)
	{
	default:
		m_nReturn = IDCANCEL;
		break;
	case MB_ABORTRETRYIGNORE:
		m_nReturn = IDIGNORE;
		break;
	case MB_YESNO:
		m_nReturn = IDNO;
		break;
	}
	CDialogEx::OnCancel();
}


void CMyMessageBox::OnBnClickedAbort()
{
	// TODO: 在此添加控件通知处理程序代码
	switch (m_nMode)
	{
	default:
		m_nReturn = IDABORT;
		break;
	case MB_YESNOCANCEL:
		m_nReturn = IDNO;
		break;
	case MB_CANCELTRYCONTINUE:
		m_nReturn = IDTRYAGAIN;
		break;
	}
	CDialogEx::OnOK();
}


void CMyMessageBox::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CString str;
	switch (nIDEvent)
	{
	case 1:
		m_nAutoClose--;
		str.Format(_T("---%d 秒后自动关闭"),m_nAutoClose);
		SetWindowText(m_strTitle+str);

		if (!m_nAutoClose)
		{
			PostMessage(WM_CLOSE);
			KillTimer(nIDEvent);
		}
		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}
