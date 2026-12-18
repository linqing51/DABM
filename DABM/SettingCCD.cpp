// SettingCCD.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "SettingCCD.h"
#include "afxdialogex.h"


// CSettingCCD 对话框

IMPLEMENT_DYNAMIC(CSettingCCD, CDialogEx)

CSettingCCD::CSettingCCD(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSettingCCD::IDD, pParent)
{

}

CSettingCCD::~CSettingCCD()
{
}

void CSettingCCD::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER_EXPOSE, m_SldExpose);
}


BEGIN_MESSAGE_MAP(CSettingCCD, CDialogEx)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_COMBO_CCD, &CSettingCCD::OnCbnSelchangeComboCcd)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_CHECK2, IDC_CHECK3, OnBnClickedReverse)
	ON_BN_CLICKED(IDC_CHECK_AUTOEXP, &CSettingCCD::OnBnClickedCheckAutoexp)
	ON_EN_KILLFOCUS(IDC_EDIT_EXPOSURE, &CSettingCCD::OnEnKillfocusEditExpose)
	ON_EN_KILLFOCUS(IDC_EDIT_FPS, &CSettingCCD::OnEnKillfocusEditFPS)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDOK, &CSettingCCD::OnBnClickedOk)
END_MESSAGE_MAP()


// CSettingCCD 消息处理程序


void CSettingCCD::OnCbnSelchangeComboCcd()
{
	// TODO:  在此添加控件通知处理程序代码
	CString str;
	int nCur(0);
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	nCur = pComboBox->GetCurSel();
	if (nCur==-1)
	{
		GetDlgItem(IDC_CHECK_AUTOEXP)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK3)->EnableWindow(FALSE);
		GetDlgItem(IDC_CHECK2)->EnableWindow(FALSE);
		GetDlgItem(IDC_SLIDER_EXPOSE)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_EXPOSURE)->EnableWindow(FALSE);
	}
	else
	{
		GetDlgItem(IDC_CHECK_AUTOEXP)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK3)->EnableWindow(TRUE);
		GetDlgItem(IDC_CHECK2)->EnableWindow(TRUE);
		for (auto c : theApp.m_cParam.m_UseCamera)
		{
			if ((c.second.nCameraID^nCur)==0)
			{
				GetDlgItem(IDC_SLIDER_EXPOSE)->EnableWindow(!c.second.bAutoExp);
				GetDlgItem(IDC_EDIT_EXPOSURE)->EnableWindow(!c.second.bAutoExp);
				str.Format(_T("%d"), c.second.nExposure);
				SetDlgItemText(IDC_EDIT_EXPOSURE, str);
				str.Format(_T("%d"), c.second.nFps);
				SetDlgItemText(IDC_EDIT_FPS, str);
				if (!c.second.bAutoExp)
				{
					m_SldExpose.SetPos(c.second.nExposure);
					KillTimer(1);
				}
				else
				{
					SetTimer(1,500,NULL);
				}
				((CButton*)GetDlgItem(IDC_CHECK_AUTOEXP))->SetCheck(c.second.bAutoExp);
				((CButton*)GetDlgItem(IDC_CHECK2))->SetCheck(c.second.nMirror & 0x01);
				((CButton*)GetDlgItem(IDC_CHECK3))->SetCheck(c.second.nMirror >> 1);
				SetTimer(2, 250, NULL);

				break;
			}
		}
	}


}

void CSettingCCD::OnBnClickedReverse(UINT idCtl)
{
	int nCur(0);
	int nSts(0);
	UpdateData();
	nSts = ((CButton*)GetDlgItem(idCtl))->GetCheck();
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	nCur = pComboBox->GetCurSel();
	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if ((c.second.nCameraID^nCur) == 0)
		{
			if (idCtl == IDC_CHECK2)
			{
				c.second.nMirror = (c.second.nMirror &0x2) | (nSts & 0x01);
			}
			else
			{
				c.second.nMirror = (c.second.nMirror &0x01) | ((nSts & 0x01)<<1);
			}
			theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetMirror(c.second.nMirror);
			break;
		}
	}
}


void CSettingCCD::OnBnClickedCheckAutoexp()
{
	// TODO:  在此添加控件通知处理程序代码
	CString str;
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	pComboBox->GetWindowText(str);
	int nSts(0);
	UpdateData();
	nSts = ((CButton*)GetDlgItem(IDC_CHECK_AUTOEXP))->GetCheck();

	GetDlgItem(IDC_EDIT_EXPOSURE)->EnableWindow(!nSts);
	m_SldExpose.EnableWindow(!nSts);
	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if (c.second.nCameraID >= theApp.m_mapCamera.size() || c.second.nIndex == 0xff)
			continue;
		if (c.first == str)
		{
			c.second.bAutoExp = nSts;
			if(nSts==0)
			{
				theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetExposureTime(c.second.nExposure);
				m_SldExpose.SetPos(c.second.nExposure);
				str.Format(_T("%d"), c.second.nExposure);
				SetDlgItemText(IDC_EDIT_EXPOSURE, str);
				KillTimer(1);
			}
			else {
				SetTimer(1,500,NULL);
				theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetAutoExposure(2);
			}
			break;
		}
	}
}


void CSettingCCD::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CString str;
	CSliderCtrl* pSlider = (CSliderCtrl*)pScrollBar;
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	int nCur = pComboBox->GetCurSel();
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SLIDER_EXPOSE:
		for (auto& c : theApp.m_cParam.m_UseCamera)
		{
			if (c.second.nCameraID  >= theApp.m_mapCamera.size() || c.second.nIndex == 0xff)
				continue;
			if ((c.second.nCameraID^nCur) == 0)
			{
				c.second.nExposure = m_SldExpose.GetPos();
				str.Format(_T("%d"), c.second.nExposure);
				SetDlgItemText(IDC_EDIT_EXPOSURE, str);
				theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetExposureTime(c.second.nExposure);
				SetTimer(2, 250, NULL);
				break;
			}
		}

		break;
	}
	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}


BOOL CSettingCCD::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString str;
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);

	// TODO:  在此添加额外的初始化
	for (auto a : theApp.m_mapCamera)
	{
		for (auto c:theApp.m_cParam.m_UseCamera)
		{
			if (c.second.nCameraID==a.first)
			{
				pComboBox->AddString(c.first);
				break;
			}
		}
	}

	if (pComboBox->GetCount())
	{
		pComboBox->SetCurSel(0);
	}
	m_SldExpose.SetRange(10, 1000000);
	m_SldExpose.SetLineSize(10);
	m_SldExpose.SetTicFreq(10);

	OnCbnSelchangeComboCcd();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CSettingCCD::OnEnKillfocusEditExpose()
{
	CString str;
	int nCur(0);
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	nCur=pComboBox->GetCurSel();
	GetDlgItemText(IDC_EDIT_EXPOSURE, str);

	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if ((c.second.nCameraID^nCur) == 0)
		{
			c.second.nExposure = STR_INT(str);
			m_SldExpose.SetPos(c.second.nExposure);
			theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetExposureTime(c.second.nExposure);
			break;
		}
	}
	SetTimer(2, 250, NULL);
}


void CSettingCCD::OnEnKillfocusEditFPS()
{
	CString str;
	int nCur(0);
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	nCur = pComboBox->GetCurSel();
	GetDlgItemText(IDC_EDIT_FPS, str);

	for (auto& c : theApp.m_cParam.m_UseCamera)
	{
		if ((c.second.nCameraID^nCur) == 0)
		{
			c.second.nFps = STR_INT(str);
			theApp.m_mapCamera.at(c.second.nCameraID)->Camera_SetFrameRate(c.second.nFps);
			break;
		}
	}
	SetTimer(2, 250, NULL);
}

void CSettingCCD::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CString str;
	int nCur(0);
	UINT	nexp(0);
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CCD);
	nCur = pComboBox->GetCurSel();
	switch (nIDEvent)
	{
	case 1:
		if (nCur > -1)
		{
			theApp.m_mapCamera.at(nCur)->Camera_GetExposureTime(nexp);
			m_SldExpose.SetPos(nexp);
			str.Format(_T("%d"), nexp);
			SetDlgItemText(IDC_EDIT_EXPOSURE, str);
		}
		break;
	case 2:
		if (nCur > -1)
		{
			float fps = theApp.m_mapCamera.at(nCur)->Camera_GetFrameRate();
			str.Format(_T("当前%.1f"), fps);
			SetDlgItemText(IDC_STATIC_MAX, str);
		}
		KillTimer(nIDEvent);
		break;
	default:
		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CSettingCCD::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}
