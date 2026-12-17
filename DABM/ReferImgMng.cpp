// ReferImgMng.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ReferImgMng.h"
#include "afxdialogex.h"
#include "MainFrm.h"

// CReferImgMng 对话框

IMPLEMENT_DYNAMIC(CReferImgMng, CDialogEx)

CReferImgMng::CReferImgMng(CWnd* pParent /*=NULL*/)
	: CDialogEx(CReferImgMng::IDD, pParent)
{
	bDataChange = FALSE;
}

CReferImgMng::~CReferImgMng()
{
}

void CReferImgMng::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_REFER, m_listRefer);
	DDX_Control(pDX, IDC_PIC_REFER, m_PicBox);
}


BEGIN_MESSAGE_MAP(CReferImgMng, CDialogEx)
	ON_LBN_SELCHANGE(IDC_LIST_REFER, OnLbnSelchangeListRefere)
	ON_CBN_SELCHANGE(IDC_COMBO_COORDLIST, OnComboCoordIndex)
	ON_CONTROL_RANGE(EN_KILLFOCUS, IDC_EDIT_ORGX, IDC_EDIT_ORGY, OnEditCoord)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE_REFER, OnUpdateRefere)
	ON_BN_CLICKED(IDC_BUTTON_NEW_REFER, OnNewRefere)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_REFER, OnDeleRefere)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_REFER, OnBnClickedButtonSelectRefer)
	ON_BN_CLICKED(IDC_BUTTON_GET, OnBnClickedButtonGet)

	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDOK, &CReferImgMng::OnBnClickedOk)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CReferImgMng 消息处理程序

LRESULT CReferImgMng::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	int nIndex;
	CString str;
	switch (wParam)
	{
	case 0:
		// 
		nIndex = theApp.m_taskEdit.m_vpReferImg.size();
		if (m_listRefer.GetCount() < nIndex)
		{
			for (int i = m_listRefer.GetCount(); i < nIndex; i++)
			{
				str.Format(_T("%d"), i + 1);
				m_listRefer.AddString(str);
			}
		}
		else
		{
			for (int i = nIndex; i <m_listRefer.GetCount() ; i++)
			{
				m_listRefer.DeleteString(i);
			}
		}
		OnLbnSelchangeListRefere();

		break;
	}
	return 0;
}

BOOL CReferImgMng::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CComboBox* pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_CALIBLIST);
	for (size_t i = 0; i < theApp.m_taskEdit.m_vpCaliImg.size();i++)
	{
		CString str;
		str.Format(_T("%2d"), i + 1);
		pComboBox->AddString(str);
	}
	if (theApp.m_taskEdit.m_vpCaliImg.size())
		pComboBox->SetCurSel(0);
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_COORDLIST);
	for (size_t i = 0; i < theApp.m_taskEdit.m_vdReferCoord.size(); i++)
	{
		CString str;
		str.Format(_T("%d"), i + 1);
		pComboBox->AddString(str);
	}

	PostMessage(WM_USER_UPDATEUI);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CReferImgMng::OnNewRefere()
{
	GetDlgItem(IDC_BUTTON_NEW_REFER)->EnableWindow(FALSE);
	BOOL bSuccess(FALSE);
	CString str;
	theApp.m_taskEdit.m_vpReferImg.push_back(imaqCreateImage(IMAQ_IMAGE_U8, 2));
	theApp.m_taskEdit.m_vdReferCoord.push_back({0.0,0.0});
	UINT nIndex = theApp.m_taskEdit.m_vpReferImg.size() - 1;
	int nSel = ((CComboBox*)GetDlgItem(IDC_COMBO_CALIBLIST))->GetCurSel();
	theApp.ClearOverlayInfo(theApp.m_nCurrentCameraID);
	bSuccess = theApp.m_NiVision.GetImage(theApp.m_nCurrentCameraID, theApp.m_taskEdit.m_vpReferImg.back());
	if (bSuccess)
	{
		if (nSel >= 0)
		{
			if (nSel<(int)theApp.m_taskEdit.m_vpCaliImg.size())
				theApp.m_NiVision.ImageCalib(theApp.m_taskEdit.m_vpReferImg.back(), theApp.m_taskEdit.m_vpCaliImg.at(nSel));
		}
		if (!theApp.LoadReference(theApp.m_taskEdit.m_vpReferImg.back(), FALSE, nIndex))
		{
			AfxMessageBox(_T("新基准图像文件保存失败！"));
		}
		else{
			str.Format(_T("%d"), nIndex+1);
			m_listRefer.AddString(str);
			str.Format(_T("创建了新的基准图像%d\r\n"), nIndex + 1);
			theApp.AddedProcessMsg(str);
		}
	}
	else
	{
		imaqDispose(theApp.m_taskEdit.m_vpReferImg.back());
		theApp.m_taskEdit.m_vpReferImg.pop_back();
		theApp.m_taskEdit.m_vdReferCoord.pop_back();
	}
	SetTimer(2, 500, NULL);
}

void CReferImgMng::OnDeleRefere()
{
	BOOL bSuccess(FALSE);
	int nIndex;
	nIndex = m_listRefer.GetCurSel();
	if (nIndex < 0 || nIndex >= (int)theApp.m_taskEdit.m_vpReferImg.size() )
		return;
	GetDlgItem(IDC_BUTTON_DELETE_REFER)->EnableWindow(FALSE);
	CString Tip;
	Tip.Format(_T("确认删除第%d号基准图吗？（删除后图序重排）\n"), nIndex + 1);
	if (IDYES == MessageBox(Tip, _T("提示"), MB_YESNO))
	{
		if (theApp.m_taskEdit.m_vpReferImg.at(nIndex))
			imaqDispose(theApp.m_taskEdit.m_vpReferImg.at(nIndex));
		theApp.m_taskEdit.m_vpReferImg.erase(theApp.m_taskEdit.m_vpReferImg.begin() + nIndex);
		theApp.m_taskEdit.m_vdReferCoord.erase(theApp.m_taskEdit.m_vdReferCoord.begin() + nIndex);
		m_listRefer.DeleteString(m_listRefer.GetCount() - 1);
		OnLbnSelchangeListRefere();
		bDataChange = TRUE;
	}
	SetTimer(2, 500, NULL);
}

void CReferImgMng::OnUpdateRefere()
{
	BOOL bSuccess(FALSE);
	int nIndex;
	nIndex = m_listRefer.GetCurSel();
	if (nIndex < 0 || nIndex >= (int)theApp.m_taskEdit.m_vpReferImg.size())
		return;
	GetDlgItem(IDC_BUTTON_NEW_REFER)->EnableWindow(FALSE);
	CString Tip;
	Tip.Format(_T("确认从当前相机获取新的图像,更新%d号基准图吗？\n"), nIndex + 1);
	if (IDYES == MessageBox(Tip, _T("提示"), MB_YESNO))
	{
		Image* pimg = imaqCreateImage(IMAQ_IMAGE_U8, 2);
		int nSel = ((CComboBox*)GetDlgItem(IDC_COMBO_CALIBLIST))->GetCurSel();
		theApp.ClearOverlayInfo(theApp.m_nCurrentCameraID);
		bSuccess = theApp.m_NiVision.GetImage(theApp.m_nCurrentCameraID, pimg);
		if (bSuccess)
		{
			if (nSel >= 0)
			{
				theApp.m_NiVision.ImageCalib(pimg, theApp.m_taskEdit.m_vpCaliImg.at(nSel));
			}
			// Check if the image is calibrated.
			unsigned int visionInfo;
			imaqGetVisionInfoTypes(pimg, &visionInfo);
			if (visionInfo & 0x01)
				theApp.AddedProcessMsg(_T("已校正\r\n"));
			if (!theApp.LoadReference(pimg, FALSE, nIndex))
				AfxMessageBox(_T("更新基准图像文件失败！"));
			else
				theApp.AddedProcessMsg(_T("更新了基准图像\r\n"));
			Image* p = theApp.m_taskEdit.m_vpReferImg.at(nIndex);
			theApp.m_taskEdit.m_vpReferImg.at(nIndex) = pimg;
			pimg = p;
			OnLbnSelchangeListRefere();
		}
		imaqDispose(pimg);
	}
	SetTimer(2, 500, NULL);
}

void CReferImgMng::OnLbnSelchangeListRefere()
{
	CString str=_T("0.0");
	int nSel = m_listRefer.GetCurSel();
	if (nSel == -1 || nSel >= (int)theApp.m_taskEdit.m_vpReferImg.size())
	{
		m_PicBox.SetImg(NULL);
		SetDlgItemText(IDC_EDIT_ORGX, str);
		SetDlgItemText(IDC_EDIT_ORGY, str);
		return;
	}
	m_PicBox.SetImg(theApp.m_taskEdit.m_vpReferImg.at(nSel));
	if (nSel < (int)theApp.m_VisionHandle.m_vdReferCoord.size())
	{
		str.Format(_T("%.3f"), theApp.m_taskEdit.m_vdReferCoord.at(nSel).origin.x);
		SetDlgItemText(IDC_EDIT_ORGX, str);
		str.Format(_T("%.3f"), theApp.m_taskEdit.m_vdReferCoord.at(nSel).origin.y);
		SetDlgItemText(IDC_EDIT_ORGY, str);
	}
}

void CReferImgMng::OnComboCoordIndex()
{
	int nIndex;
	CString str;
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_COORDLIST);
	nIndex=pComboBox->GetCurSel();
	if (nIndex < 0)
		return;
	if (nIndex < (int)theApp.m_VisionHandle.m_vdReferCoord.size())
	{
		str.Format(_T("%.3f"), theApp.m_taskEdit.m_vdReferCoord.at(nIndex).origin.x);
		SetDlgItemText(IDC_EDIT_ORGX, str);
		str.Format(_T("%.3f"), theApp.m_taskEdit.m_vdReferCoord.at(nIndex).origin.y);
		SetDlgItemText(IDC_EDIT_ORGY, str);
	}
}

void CReferImgMng::OnBnClickedButtonSelectRefer()
{
	theApp.m_nCurrentRefer = m_listRefer.GetCurSel();
}

void CReferImgMng::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	if (bDataChange)
	{
		bDataChange = FALSE;
		theApp.LoadReference(FALSE);
	}
	CDialogEx::OnOK();
}

void CReferImgMng::OnEditCoord(UINT idCtrl)
{
	CString str;
	GetDlgItemText(idCtrl, str);
	int nSel = m_listRefer.GetCurSel();
	if (nSel == -1 || nSel >= (int)theApp.m_taskEdit.m_vdReferCoord.size())
		return;
	switch (idCtrl)
	{
	case IDC_EDIT_ORGX:
		theApp.m_taskEdit.m_vdReferCoord.at(nSel).origin.x = STR_DOUBLE(str);
		break;
	case IDC_EDIT_ORGY:
		theApp.m_taskEdit.m_vdReferCoord.at(nSel).origin.y = STR_DOUBLE(str);
		break;
	}
}

void CReferImgMng::OnBnClickedButtonGet()
{
	int nSel = m_listRefer.GetCurSel();
	if (nSel == -1)
		return;
	GetDlgItem(IDC_BUTTON_GET)->EnableWindow(FALSE);
	SetTimer(1, 1500, NULL);
}

void CReferImgMng::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		PostMessage(WM_USER_UPDATEUI);
		GetDlgItem(IDC_BUTTON_GET)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 2:
		GetDlgItem(IDC_BUTTON_NEW_REFER)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_DELETE_REFER)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_UPDATE_REFER)->EnableWindow(TRUE);
// 		GetDlgItem(IDC_BUTTON_CAL)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}
