// CalculateOffsetDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "CalculateOffsetDlg.h"
#include "afxdialogex.h"
#include "MyMessageBox.h"


// CCalculateOffsetDlg 对话框

IMPLEMENT_DYNAMIC(CCalculateOffsetDlg, CDialogEx)

CCalculateOffsetDlg::CCalculateOffsetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_OFFSET, pParent)
{
	theApp.EnableUpdate(0);

}

CCalculateOffsetDlg::~CCalculateOffsetDlg()
{
	theApp.EnableUpdate(1);
}

void CCalculateOffsetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CCalculateOffsetDlg, CDialogEx)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BUTTON1, &CCalculateOffsetDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CCalculateOffsetDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CCalculateOffsetDlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDOK, &CCalculateOffsetDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CCalculateOffsetDlg 消息处理程序


BOOL CCalculateOffsetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CString str;
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][0] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0]);
	SetDlgItemText(IDC_EDIT1, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][1] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1]);
	SetDlgItemText(IDC_EDIT2, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][2] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2]);
	SetDlgItemText(IDC_EDIT3, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0]);
	SetDlgItemText(IDC_EDIT4, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1]);
	SetDlgItemText(IDC_EDIT5, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2]);
	SetDlgItemText(IDC_EDIT6, str);
	if (theApp.m_cParam.nDbOffset)
	{
		if(m_nWp)
			SetDlgItemText(IDC_BUTTON3, _T("右"));
		GetDlgItem(IDC_BUTTON3)->EnableWindow(TRUE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
			    // 异常: OCX 属性页应返回 FALSE
}


void CCalculateOffsetDlg::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	if (IDNO == MessageBox(_T("确定从已设定的<试加工位置>与<校正检视位置>计算偏移值?"), _T("重要提示"), MB_YESNO))
		return;
	CString str;
	double dpos = theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nWp][0] - theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nWp][0];
	str.Format(_T("%.3f"), dpos);
	SetDlgItemText(IDC_EDIT1, str);
	dpos = theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nWp][1] - theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nWp][1];
	str.Format(_T("%.3f"), dpos);
	SetDlgItemText(IDC_EDIT2, str);
	dpos = theApp.m_cParam.m_PrjCfg.Pos_Data.dTryLaser[m_nWp][2] - theApp.m_cParam.m_PrjCfg.Pos_Data.dLaserCheck[m_nWp][2];
	str.Format(_T("%.3f"), dpos);
	SetDlgItemText(IDC_EDIT3, str);
}


void CCalculateOffsetDlg::OnBnClickedButton2()
{
	// TODO: 在此添加控件通知处理程序代码
	if (IDNO == MessageBox(_T("确定从已设定的<试加工位置>与<校正检视位置>执行全自动校正动作?"), _T("重要提示"), MB_YESNO))
		return;
	CString str;
}

void CCalculateOffsetDlg::OnBnClickedButton3()
{
	m_nWp ^= 0x01;
	if (m_nWp)
		SetDlgItemText(IDC_BUTTON3, _T("右"));
	else
		SetDlgItemText(IDC_BUTTON3, _T("左"));
	CString str;
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][0] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0]);
	SetDlgItemText(IDC_EDIT1, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][1] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1]);
	SetDlgItemText(IDC_EDIT2, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][2] - theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2]);
	SetDlgItemText(IDC_EDIT3, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0]);
	SetDlgItemText(IDC_EDIT4, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1]);
	SetDlgItemText(IDC_EDIT5, str);
	str.Format(_T("%.3f"), theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2]);
	SetDlgItemText(IDC_EDIT6, str);
}

void CCalculateOffsetDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	if (IDNO == MessageBox(_T("确定修改硬件机械位置偏移值?"), _T("重要提示"), MB_YESNO))
		return;
	double dValue[2][3];
	GetDlgItemText(IDC_EDIT4, str);
	theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0] = STR_DOUBLE(str);
	GetDlgItemText(IDC_EDIT5, str);
	theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1] = STR_DOUBLE(str);
	GetDlgItemText(IDC_EDIT6, str);
	theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2] = STR_DOUBLE(str);

	GetDlgItemText(IDC_EDIT1, str);
	dValue[0][0] = STR_DOUBLE(str);
	dValue[0][0] += theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][0];
	dValue[1][0]= theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][0] - dValue[0][0];
	theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][0] = dValue[0][0];

	GetDlgItemText(IDC_EDIT2, str);
	dValue[0][1] = STR_DOUBLE(str);
	dValue[0][1] += theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][1];
	dValue[1][1] = theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][1] - dValue[0][1];
	theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][1] = dValue[0][1];

	GetDlgItemText(IDC_EDIT3, str);
	dValue[0][2] = STR_DOUBLE(str);	
	dValue[0][2] += theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][2];
	dValue[1][2] = theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][2] - dValue[0][2];
	theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp][2] = dValue[0][2];

	theApp.m_bChangeSet = 1;

	if (!theApp.m_cParam.nDbOffset)
	{
		auto&a = theApp.m_cParam.m_BaseCfg.dLCCDOffset[m_nWp];
		auto&b = theApp.m_cParam.m_BaseCfg.dLCCDOffset[1 >> m_nWp];
		for (BYTE i=0;i<3;i++)
		{
			b[i]= a[i];
			theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[1 >> m_nWp][i] = theApp.m_cParam.m_BaseCfg.dLCCDOffsetFixed[m_nWp][i];
		}
	}
	CMyMessageBox dlg(_T("是否自动修改加工点坐标值？\n选择是-将根据与前次的差异，相应调整加工位置坐标，请确保动作安全性\n只适合焊接头安装变动校正后，其他情况下选择否"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
	if (dlg.DoModal() == IDNO)
		return;
	for (auto&i : theApp.m_cParam.vTaskPoint[m_nWp].vTaskList)
	{
		if (i.bTaskType&0x01)
		{
			i.EndPoint[0]-= dValue[1][0];
			i.EndPoint[1] -= dValue[1][1];
			i.EndPoint[2] -= dValue[1][2];
		}
	}
	if (!theApp.m_cParam.nDbOffset)
	{
		for (auto&i : theApp.m_cParam.vTaskPoint[1 >> m_nWp].vTaskList)
		{
			if (i.bTaskType&0x01)
			{
				i.EndPoint[0] -= dValue[1][0];
				i.EndPoint[1] -= dValue[1][1];
				i.EndPoint[2] -= dValue[1][2];
			}
		}
	}
}

void CCalculateOffsetDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) theApp.EnableUpdate(1);
	// TODO: 在此处添加消息处理程序代码
}