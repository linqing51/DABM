// NameEditDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "NameEditDlg.h"
#include "afxdialogex.h"
#include "IsValidFileName.h"

// CNameEditDlg 对话框

IMPLEMENT_DYNAMIC(CNameEditDlg, CDialogEx)

CNameEditDlg::CNameEditDlg(CString old)
	: CDialogEx(CNameEditDlg::IDD)
	, m_strName(old)
{
}

CNameEditDlg::~CNameEditDlg()
{
}

void CNameEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_NAME, m_strName);
}


BEGIN_MESSAGE_MAP(CNameEditDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CNameEditDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNameEditDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CNameEditDlg 消息处理程序


void CNameEditDlg::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	UpdateData();
	
	if (0!=IsValidFileName(m_strName))
	{
		AfxMessageBox(_T("非法名称"));
		return;
	}
	if (theApp.m_cParam.m_cListPrjName.Find(m_strName)!=NULL)
	{
		AfxMessageBox(_T("重复名称"));
		return;
	}
	CDialogEx::OnOK();
}


void CNameEditDlg::OnBnClickedCancel()
{
	// TODO:  在此添加控件通知处理程序代码
	CDialogEx::OnCancel();
}
