// ArrayDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ArrayDlg.h"
#include "afxdialogex.h"

// CArrayDlg 对话框

IMPLEMENT_DYNAMIC(CArrayDlg, CDialogEx)
UINT CArrayDlg::m_nRow = 1;
UINT CArrayDlg::m_nCol = 1;
int CArrayDlg::m_nType = 0;
int CArrayDlg::m_bAutoIncremIn = 0;
int CArrayDlg::m_bAutoIncremOut = 0;
int CArrayDlg::m_bAutoIncremPos = 0;
CPoint CArrayDlg::m_Offset = {1,1};

CArrayDlg::CArrayDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_ARRAY, pParent)
{

}

CArrayDlg::CArrayDlg(BYTE bV, BYTE n) : CArrayDlg()
{
	m_nbIsVision = bV;
}

CArrayDlg::~CArrayDlg()
{
}


void CArrayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_nType);
	DDX_Check(pDX, IDC_CHECK1, m_bAutoIncremIn);
	DDX_Check(pDX, IDC_CHECK4, m_bAutoIncremOut);
	DDX_Check(pDX, IDC_CHECK5, m_bAutoIncremPos);
}


BEGIN_MESSAGE_MAP(CArrayDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CArrayDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHECK4, &CArrayDlg::OnBnClickedCheck4)
END_MESSAGE_MAP()


// CArrayDlg 消息处理程序


BOOL CArrayDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString str;

	// TODO:  在此添加额外的初始化
	str.Format(_T("%d"),m_nRow);
	SetDlgItemText(IDC_COMBO_ROW,str);
	str.Format(_T("%d"), m_nCol);
	SetDlgItemText(IDC_COMBO_COL, str);
	str.Format(_T("%.4f"), m_Offset.x*0.0001);
	SetDlgItemText(IDC_EDIT_OFFSETX, str);
	str.Format(_T("%.4f"), m_Offset.y*0.0001);
	SetDlgItemText(IDC_EDIT_OFFSETY, str);
	if (m_nType>-1)
	{
		GetDlgItem(IDC_RADIO1)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO2)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO3)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_RADIO4)->ShowWindow(SW_SHOW);
	}
	GetDlgItem(IDC_CHECK4)->ShowWindow(m_nbIsVision);
	GetDlgItem(IDC_CHECK5)->ShowWindow(m_nbIsVision);
	m_bAutoIncremPos &= m_bAutoIncremOut;
	GetDlgItem(IDC_CHECK5)->EnableWindow(m_bAutoIncremOut);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}


void CArrayDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	CString str;
	CPoint pt;
	GetDlgItemText(IDC_COMBO_ROW, str);
	m_nRow = STR_INT(str) ;
	GetDlgItemText(IDC_COMBO_COL, str);
	m_nCol = STR_INT(str) ;
	GetDlgItemText(IDC_EDIT_OFFSETX, str);
	m_Offset.x = STR_DOUBLE(str) * 10000;
	GetDlgItemText(IDC_EDIT_OFFSETY, str);
	m_Offset.y = STR_DOUBLE(str) * 10000;
	if (m_nRow == 0 || m_nCol == 0 /*|| (m_Offset.x == 0 && m_Offset.y == 0)*/)
		return;
	
	CDialogEx::OnOK();
}

void CArrayDlg::OnBnClickedCheck4()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	m_bAutoIncremPos &= m_bAutoIncremOut;
	GetDlgItem(IDC_CHECK5)->EnableWindow(m_bAutoIncremOut);
	UpdateData(FALSE);
}
