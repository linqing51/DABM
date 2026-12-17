// ActionDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ActionDlg.h"
#include "afxdialogex.h"


// CActionDlg 对话框

IMPLEMENT_DYNAMIC(CActionDlg, CDialogEx)

CActionDlg::CActionDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_ACTION, pParent)
{
	m_nCur = 0xffff;
	ZeroMemory(&m_data, sizeof(_ProcessAction_NODE));
	m_data.bOn = TRUE;
	theApp.EnableUpdate(0);
}

CActionDlg::~CActionDlg()
{
	theApp.EnableUpdate(1);
}

void CActionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}


BEGIN_MESSAGE_MAP(CActionDlg, CDialogEx)
	ON_WM_SHOWWINDOW()
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDOK, &CActionDlg::OnBnClickedOk)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_CBN_SELCHANGE(IDC_COMBO_ROW, &CActionDlg::OnCbnSelchangeComboRow)
END_MESSAGE_MAP()


// CActionDlg 消息处理程序

void CActionDlg::OnCbnSelchangeComboRow()
{
	// TODO: 在此添加控件通知处理程序代码
	CString cl_str;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW);
	if (m_data.uActionType == 5) {
		pCombox->GetWindowTextW(cl_str);
		if (!cl_str.IsEmpty())
			m_data.nPort = STR_INT(cl_str.Left(3)) - 1;
	}
	else if (m_data.uActionType == 0 || m_data.uActionType == 6)
	{
		pCombox->GetWindowTextW(cl_str);
		if (!cl_str.IsEmpty())
			m_data.nPort = STR_INT(cl_str.Left(2));
	}
}


void CActionDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW);
	switch (m_data.uActionType)
	{
	case 0:
		pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
		m_data.nActValue = pCombox->GetCurSel();
		break;
	case 1:
		m_data.nPort = pCombox->GetCurSel();
		GetDlgItemText(IDC_COMBO1, szNo);
		m_data.nActValue = STR_DOUBLE(szNo) * 10;
		break;
	case 2:
		break;
	case 4:
		m_data.nPort = pCombox->GetCurSel();
		break;
	case 5:
		break;
	case 6:
		GetDlgItemText(IDC_COMBO3, szNo);
		m_data.nPort = abs(STR_INT(szNo));
		GetDlgItemText(IDC_COMBO5, szNo);
		m_data.nActValue = STR_INT(szNo);
		break;
	case 7:
		m_data.vExtParam.assign(1,pCombox->GetCurSel());
		GetDlgItemText(IDC_COMBO5, szNo);
		m_data.nPort = abs(STR_INT(szNo));
		GetDlgItemText(IDC_COMBO3, szNo);
		m_data.nActValue = abs(STR_INT(szNo));
		GetDlgItemText(IDC_COMBO1, szNo);
		m_data.nDelayTime = abs(STR_INT(szNo));
		break;
	default:
	case 3:
		GetDlgItemText(IDC_COMBO1, szNo);
		m_data.nDelayTime = STR_INT(szNo);
		break;
	}
	CDialogEx::OnOK();
}


BOOL CActionDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	PostMessage(WM_USER_UPDATEUI, 0, 0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CActionDlg::OnGridEndEdit(NMHDR* pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	int nflag(-1);
	if (pItem->iRow < 1)
		return;
	CGridCtrl* pCtrl = (CGridCtrl*)GetDlgItem(pItem->hdr.idFrom);
	CGridCellBase* pCell;
	pCell = pCtrl->GetCell(pItem->iRow, pItem->iColumn);
	if (pCell == NULL)
		return;

	if (m_nCur >= m_data.vActionPoint.size())
		m_nCur = pItem->iRow - 1;
	if (m_nCur >= m_data.vActionPoint.size())
		return;
	szNo = pCell->GetText();
	switch (pItem->iColumn)
	{
	case 1://X
		m_data.vActionPoint.at(m_nCur).EndPoint[0] = STR_DOUBLE(szNo);
		break;
	case 2://Y
		m_data.vActionPoint.at(m_nCur).EndPoint[1] = STR_DOUBLE(szNo);
		break;
	case 3://Z
		m_data.vActionPoint.at(m_nCur).EndPoint[2] = STR_DOUBLE(szNo);
		break;
	case 4:
		m_data.vActionPoint.at(m_nCur).Vel = STR_DOUBLE(szNo);
		break;
	case 5:
		m_data.vActionPoint.at(m_nCur).ACC = STR_DOUBLE(szNo);
		break;
	default:
		return;
	}
	*pResult = 0;
}

void CActionDlg::OnGridClick(NMHDR* pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	if (pItem->iRow > 0)
	{
		m_nCur = pItem->iRow - 1;
	}
	else
	{
		m_nCur = 0xffff;
	}
	PostMessage(WM_USER_UPDATEUI, 2, 0);
}

LRESULT CActionDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CComboBox* pCombox;
	CString szNo;
	int nSelec;
	switch (wParam)
	{
	case 0:
		pCombox = (CComboBox*)GetDlgItem(IDC_COMBO_ROW);
		pCombox->ResetContent();
		switch (m_data.uActionType)
		{
		case 0:
			GetDlgItem(IDC_STATIC1)->ShowWindow(SW_NORMAL);
			pCombox->ShowWindow(SW_NORMAL);
			for (auto& c : theApp.m_cParam.vEnableUseIO)
			{
				szNo.Format(_T("%02d:%s"), c.first, (LPCTSTR)c.second);
				nSelec = pCombox->AddString(szNo);
				if (m_data.nPort == c.first)
					pCombox->SetCurSel(nSelec);
			}

			GetDlgItem(IDC_STATIC2)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC2, _T("状态"));
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
			pCombox->ShowWindow(SW_NORMAL);
			pCombox->AddString(_T("OFF"));
			pCombox->AddString(_T("ON"));
			pCombox->SetCurSel(m_data.nActValue);
			break;
		case 1:
			GetDlgItem(IDC_STATIC1)->ShowWindow(SW_NORMAL);
			pCombox->ShowWindow(SW_NORMAL);
			for (BYTE i = 1; i < 5; i++)
			{
				szNo.Format(_T("%d"), i);
				pCombox->AddString(szNo);
			}
			pCombox->SetCurSel(m_data.nPort);
			GetDlgItem(IDC_STATIC2)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC2, _T("电压"));
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
			pCombox->ShowWindow(SW_NORMAL);
			for (BYTE i = 0; i < 11; i++)
			{
				szNo.Format(_T("%d"), i);
				pCombox->AddString(szNo);
			}
			szNo.Format(_T("%.1f"), m_data.nActValue * 0.1);
			pCombox->SetWindowTextW(szNo);
			GetDlgItem(IDC_STATIC3)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC3, _T("V"));
			break;
		case 4:
			GetDlgItem(IDC_BUTTON_DELETE)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_STATIC1)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC1, _T("通道号"));
			pCombox->ShowWindow(SW_NORMAL);
			for (BYTE i = 0; i < theApp.m_cParam.vSprayChanel.size(); i++)
			{
				szNo.Format(_T("%d"), i + 1);
				pCombox->AddString(szNo);
			}
			pCombox->SetCurSel(m_data.nPort);
		case 2:
			GetDlgItem(IDC_STATIC4)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_BUTTON_ADD)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_BUTTON_DELETE)->ShowWindow(SW_NORMAL);
			m_listData.ShowWindow(SW_NORMAL);
			CreateList();
			break;
		case 5:
			GetDlgItem(IDC_STATIC1)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC1, _T("工艺包"));
			pCombox->ShowWindow(SW_NORMAL);
			for (auto& p : theApp.m_cParam.UserPP)
			{
				szNo.Format(_T("%03d:%s"), p.first, p.second.stepName);
				nSelec = pCombox->AddString(szNo);
				if (!(m_data.nPort ^ (p.first - 1)))
					pCombox->SetCurSel(nSelec);
			}
			break;
		case 6:
			GetDlgItem(IDC_STATIC5)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC5, _T("接口"));
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO3);
			pCombox->ShowWindow(SW_NORMAL);
			for (auto& c : theApp.m_cParam.vLightValue)
			{
				szNo.Format(_T("%02d"), c.first + 1);
				nSelec = pCombox->AddString(szNo);
				if (m_data.nPort == (c.first + 1))
					pCombox->SetCurSel(nSelec);
			}
			GetDlgItem(IDC_STATIC6)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC6, _T("亮度"));
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO5);
			pCombox->ShowWindow(SW_NORMAL);
			szNo.Format(_T("%d"), m_data.nActValue);
			pCombox->SetWindowTextW(szNo);
			break;
		case 7:
			m_data.vExtParam.resize(1, 0);
			GetDlgItem(IDC_STATIC1)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC1, _T("视觉类型"));
			pCombox->ShowWindow(SW_NORMAL);
			pCombox->AddString(_T("定位+判定"));
			pCombox->AddString(_T("定位"));
			pCombox->AddString(_T("判定"));
			pCombox->SetCurSel(m_data.vExtParam.at(0));
			pCombox->EnableWindow(theApp.m_cParam.nEnableMulitVision);

			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO5);
			pCombox->ShowWindow(SW_NORMAL);
			szNo.Format(_T("%d"), m_data.nPort);
			pCombox->SetWindowTextW(szNo);
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO3);
			pCombox->ShowWindow(SW_NORMAL);
			szNo.Format(_T("%d"), m_data.nActValue);
			pCombox->SetWindowTextW(szNo);
			SetDlgItemText(IDC_STATIC6, _T("输入组"));
			SetDlgItemText(IDC_STATIC5, _T("输出组"));
			GetDlgItem(IDC_STATIC5)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_STATIC6)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_STATIC2)->ShowWindow(SW_NORMAL);
			GetDlgItem(IDC_STATIC3)->ShowWindow(SW_NORMAL);
			SetDlgItemText(IDC_STATIC2, _T("等待"));
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
			pCombox->ShowWindow(SW_NORMAL);
			szNo.Format(_T("%d"), m_data.nDelayTime);
			pCombox->SetWindowTextW(szNo);
			break;
		default:
		case 3:
			GetDlgItem(IDC_STATIC2)->ShowWindow(SW_NORMAL);
			pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
			pCombox->ShowWindow(SW_NORMAL);
			for (BYTE i = 10; i < 110; i += 10)
			{
				szNo.Format(_T("%d"), i);
				pCombox->AddString(szNo);
			}
			szNo.Format(_T("%d"), m_data.nDelayTime);
			pCombox->SetWindowTextW(szNo);
			GetDlgItem(IDC_STATIC3)->ShowWindow(SW_NORMAL);
			break;
		}

	case 1:
		if ((m_data.uActionType != 2) && (m_data.uActionType != 4))
			break;
		UpdateList(FALSE);
	case 2:
		GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(m_nCur < m_data.vActionPoint.size());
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

void CActionDlg::CreateList()
{
	CString szNo;
	CRect rect;
	m_listData.GetClientRect(rect);
	m_listData.SetListMode();
	m_listData.SetAutoSizeStyle();
	m_listData.SetRowResize(FALSE);
	m_listData.SetColumnResize(FALSE);
	m_listData.SetGridBkColor(LightSteelBlue);
	m_listData.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listData.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listData.SetRowCount(m_data.vActionPoint.size() + 1);
	m_listData.SetColumnCount(6);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(TRUE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("序号"));
	m_listData.SetColumnWidth(0, 35);
	m_listData.SetItemText(0, 1, _T("X"));
	m_listData.SetColumnWidth(1, 60);
	m_listData.SetItemText(0, 2, _T("Y"));
	m_listData.SetColumnWidth(2, 60);
	m_listData.SetItemText(0, 3, _T("Z"));
	m_listData.SetColumnWidth(3, 60);
	m_listData.SetItemText(0, 4, _T("Vel"));
	m_listData.SetColumnWidth(4, 60);
	m_listData.SetItemText(0, 5, _T("Acc"));
	m_listData.SetColumnWidth(5, 60);
	m_listData.SetDefCellWidth(25);
	m_listData.EnableTitleTips(FALSE);
}


void CActionDlg::UpdateList(BOOL bSaveAndValidate /*= FALSE*/)
{
	UINT nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
	if (!bSaveAndValidate)
	{
		auto& mp = m_data.vActionPoint;
		nNum = mp.size();
		if (m_nCur >= nNum)
			m_nCur = 0xffff;
		m_listData.SetRowCount(nNum + 1);
		for (nIndex = 0; nIndex < nNum; nIndex++)
		{
			//调整高度
			//m_listVar.SetRowHeight(nIndex, 35);
			//序号
			szNo.Format(_T("%02d"), nIndex + 1);
			m_listData.SetItemText(nIndex + 1, 0, szNo);
			//X
			szNo.Format(_T("%.3f"), mp.at(nIndex).EndPoint[0]);
			m_listData.SetItemText(nIndex + 1, 1, szNo);
			//Y
			szNo.Format(_T("%.3f"), mp.at(nIndex).EndPoint[1]);
			m_listData.SetItemText(nIndex + 1, 2, szNo);
			//Z
			szNo.Format(_T("%.3f"), mp.at(nIndex).EndPoint[2]);
			m_listData.SetItemText(nIndex + 1, 3, szNo);
			//v
			szNo.Format(_T("%.1f"), mp.at(nIndex).Vel);
			m_listData.SetItemText(nIndex + 1, 4, szNo);
			//A
			szNo.Format(_T("%.1f"), mp.at(nIndex).ACC);
			m_listData.SetItemText(nIndex + 1, 5, szNo);
		}
		m_listData.ExpandLastColumn();
		m_listData.Invalidate();
	}
	else
	{

	}
}

void CActionDlg::OnBnClickedButtonAdd()
{
	// TODO: 在此添加控件通知处理程序代码
	TrackPoint mp;
	ZeroMemory(&mp, sizeof(mp));
	auto& ss = m_data.vActionPoint;
	if (m_nCur < ss.size())
	{
		ss.insert(ss.begin() + m_nCur, mp);
	}
	else
	{
		ss.push_back(mp);
	}
	PostMessage(WM_USER_UPDATEUI, 1, 0);
}

void CActionDlg::OnBnClickedButtonDelete()
{
	// TODO: 在此添加控件通知处理程序代码
	auto& ss = m_data.vActionPoint;
	if (m_nCur < ss.size())
	{
		ss.erase(ss.begin() + m_nCur);
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
}

void CActionDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) theApp.EnableUpdate(1);
	// TODO: 在此处添加消息处理程序代码
}
