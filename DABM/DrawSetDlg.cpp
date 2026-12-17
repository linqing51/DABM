// DrawSetDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "DrawSetDlg.h"
#include "afxdialogex.h"
#include "MainFrm.h"

// CDrawSetDlg 对话框

IMPLEMENT_DYNAMIC(CDrawSetDlg, CDialogEx)

CDrawSetDlg::CDrawSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDrawSetDlg::IDD, pParent)
{
	m_bShowType = 0;
}

CDrawSetDlg::~CDrawSetDlg()
{
}

void CDrawSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COLOR_PICKER, m_ColorPicker);
}


BEGIN_MESSAGE_MAP(CDrawSetDlg, CDialogEx)
	ON_BN_CLICKED(IDC_COLOR_PICKER, OnColorPicker)
	ON_BN_CLICKED(IDOK, &CDrawSetDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHECK_DISLABEL, &CDrawSetDlg::OnBnClickedCheckDisabel)
	ON_BN_CLICKED(IDC_BUTTON_SHAPE, &CDrawSetDlg::OnBnClickedButtonShape)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &CDrawSetDlg::OnCbnSelchangeComboType)
END_MESSAGE_MAP()


// CDrawSetDlg 消息处理程序


BOOL CDrawSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString szno;
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FONTSIZE);
	// TODO:  在此添加额外的初始化
	SetDlgItemText(IDC_EDIT_LABEL, m_dm.m_strlabel);
	((CButton*)GetDlgItem(IDC_CHECK_DISLABEL))->SetCheck(m_dm.GetFlag(CFlags::FlagNoLabel));
	// Create color picker:
//	m_ColorPicker.EnableAutomaticButton(_T("Automatic"), RGB(255, 0, 255));
	m_ColorPicker.EnableOtherButton(_T("Other"));
	m_ColorPicker.SetColor(m_dm.m_color);
	m_ColorPicker.SetColumnsNumber(10);
	for (int i = 1; i < 51; i++)
	{
		szno.Format(_T("%d"),i);
		pCombox->AddString(szno);
	}
	pCombox->SetCurSel(m_dm.m_nFontSize-1);
	if (m_bShowType)
	{
		GetDlgItem(IDC_STATIC1)->ShowWindow(SW_SHOW);
		pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
		pCombox->ShowWindow(SW_SHOW);
		CDrawLabelFncParam  temParam;
		for (size_t i = 0; i < temParam.GetSubTypeCount(); i++)
			pCombox->AddString(temParam.GetSubTypeName(i));
		pCombox->SetCurSel(m_dm.GetType());
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CDrawSetDlg::OnColorPicker()
{
	COLORREF color = m_ColorPicker.GetColor();
	if (color == -1)
	{
		color = m_ColorPicker.GetAutomaticColor();
	}
	m_dm.m_color = color;
	UpdateData(FALSE);
}


void CDrawSetDlg::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	GetDlgItemText(IDC_EDIT_LABEL, m_dm.m_strlabel);
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_FONTSIZE);
	m_dm.m_nFontSize=pCombox->GetCurSel()+1;
	CDialogEx::OnOK();
}


void CDrawSetDlg::OnBnClickedCheckDisabel()
{
	// TODO:  在此添加控件通知处理程序代码
	if (((CButton*)GetDlgItem(IDC_CHECK_DISLABEL))->GetCheck())
		m_dm.SetFlag(CFlags::FlagNoLabel);
	else
		m_dm.DelFlag(CFlags::FlagNoLabel);
}

void CDrawSetDlg::OnBnClickedButtonShape()
{
	// TODO:  在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	ContourInfo2 Roi;
	Roi.color.alpha = 0;
	Roi.color.R = GetRValue(m_dm.m_color);
	Roi.color.G = GetGValue(m_dm.m_color);
	Roi.color.B = GetBValue(m_dm.m_color);
	switch (m_dm.GetType())
	{
	case 0:
	case 1:
	default:
		Roi.type = IMAQ_POINT;
		Roi.structure.point = &m_dm.m_Obj.point;
		break;
	case 2:
		Roi.type = IMAQ_LINE;
		Roi.structure.line = &m_dm.m_Obj.line;
		break;
	case 3:
		Roi.type = IMAQ_RECT;
		Roi.structure.rect = &m_dm.m_Obj.rect;
		break;
	case 4:
		Roi.type = IMAQ_OVAL;
		Roi.structure.rect = &m_dm.m_Obj.rect;
		break;
	case 5:
		Roi.type = IMAQ_CLOSED_CONTOUR;
		Roi.structure.closedContour = &m_dm.m_Obj.closedContour;
		break;
	case 6:
		Roi.type = IMAQ_OPEN_CONTOUR;
		Roi.structure.openContour = &m_dm.m_Obj.openContour;
		break;
	case 7:
		Roi.type = IMAQ_ANNULUS;
		Roi.structure.annulus = &m_dm.m_Obj.annulus;
		break;
	case 8:
		Roi.type = IMAQ_ROTATED_RECT;
		Roi.structure.rotatedRect = &m_dm.m_Obj.rotatedRect;
		break;
	}
	pFrame->OnImageRoiTool(&Roi);
}


void CDrawSetDlg::OnCbnSelchangeComboType()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
	m_dm.SetType(pCombox->GetCurSel());
}
