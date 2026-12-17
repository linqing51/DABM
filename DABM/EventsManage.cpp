// EventsManage.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "EventsManage.h"
#include "afxdialogex.h"
#include "MainFrm.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"
#include "newcelltypes/GridCellNumeric.h"
#include "newcelltypes/GridCellButton.h"


// CEventsManage 对话框

IMPLEMENT_DYNAMIC(CEventsManage, CDialogEx)

CEventsManage::CEventsManage(CWnd* pParent)
: CDialogEx(CEventsManage::IDD, pParent)
{
	m_bModifyEvent = 0;
	theApp.EnableUpdate(0);
}

CEventsManage::~CEventsManage()
{
	theApp.EnableUpdate(1);
}

void CEventsManage::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_VAR, m_listVar);
	DDX_Control(pDX, IDC_BUTTON_WP, m_btnSwitch);

}

BEGIN_MESSAGE_MAP(CEventsManage, CDialogEx)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_NOTIFY(NM_CLICK, IDC_GRID_VAR, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_VAR, OnGridEndEdit)
	ON_BN_CLICKED(IDOK, &CEventsManage::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CEventsManage::OnBnClickedCancel)

	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_STN_CLICKED(IDC_BUTTON_WP, &CEventsManage::OnStnClickedButtonWp)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CEventsManage::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_CLEAN, &CEventsManage::OnBnClickedButtonClean)
END_MESSAGE_MAP()

void CEventsManage::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (!::IsWindow(m_hWnd))
		return;
	// TODO:  在此处添加消息处理程序代码
	if (m_bModifyEvent)
		PostMessage(WM_USER_UPDATEUI, 2);
	/*
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
*/
}

BOOL CEventsManage::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加专用代码和/或调用基类
	CreateVarList();

	PostMessage(WM_USER_UPDATEUI, 2);
	return TRUE;  // return TRUE unless you set the focus to a control
}

LRESULT CEventsManage::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	switch (wParam)
	{
	case 0:
		if (theApp.GetUserType() && !theApp.m_bAutoThreadAlive)
		{
			m_listVar.SetItemState(CCellRange(), GVIS_READONLY,MODIFY_SUB );
		}
		else
		{
			m_listVar.SetItemState(CCellRange(), GVIS_READONLY,MODIFY_ADD );
		}
		break;
	case 1:
		break;
	case 2:
		UpdateVarList();
//		if(lParam)
			PostMessage(WM_USER_UPDATEUI, 0, 0);
		break;
	default: break;
	}
	return 0;
}


// CEventsManage 消息处理程序


void CEventsManage::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
}

void CEventsManage::OnBnClickedCancel()
{
	// TODO:  在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}

void CEventsManage::CreateVarList()
{
	CString szNo;
	VisionDataMap*pMapVD;
	if (m_nCurWP)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;

	m_listVar.SetListMode();
	m_listVar.SetAutoSizeStyle();
	m_listVar.SetRowResize(FALSE);
	m_listVar.SetColumnResize(FALSE);
	m_listVar.SetGridBkColor(LightSteelBlue);
	m_listVar.GetDefaultCell(FALSE, FALSE)->SetBackClr(LightYellow);
	m_listVar.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listVar.SetRowCount(1);
	m_listVar.SetColumnCount(9);
	m_listVar.SetFixedRowCount(1);
	m_listVar.SetFixedColumnCount(1);
	m_listVar.SetFixedColumnSelection(FALSE);
	m_listVar.SetFixedRowSelection(FALSE);
	m_listVar.EnableSelection(FALSE);
	m_listVar.SetDefCellHeight(25);

	m_listVar.SetItemText(0, 0, _T("组号"));
	m_listVar.SetColumnWidth(0, 60);
	m_listVar.SetItemText(0, 1, _T("状态"));
	m_listVar.SetColumnWidth(1, 100);
	m_listVar.SetItemText(0, 2, _T("基准同步"));
	m_listVar.SetColumnWidth(2, 100);
	m_listVar.SetItemText(0, 3, _T("基准X"));
	m_listVar.SetColumnWidth(3, 100);
	m_listVar.SetItemText(0, 4, _T("基准Y"));
	m_listVar.SetColumnWidth(4, 100);
	m_listVar.SetItemText(0, 5, _T("基准R"));
	m_listVar.SetColumnWidth(5, 100);
	m_listVar.SetItemText(0, 6, _T("结果X"));
	m_listVar.SetColumnWidth(6, 100);
	m_listVar.SetItemText(0, 7, _T("结果Y"));
	m_listVar.SetColumnWidth(7, 100);
	m_listVar.SetItemText(0, 8, _T("结果R"));
	m_listVar.SetColumnWidth(8, 100);
}

void CEventsManage::UpdateVarList()
{
	UINT nIndex(1);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
	VisionDataMap*pMapVD;
	if (m_nCurWP)
		pMapVD =&theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	nNum = pMapVD->size();
	CCellRange cr(1, 1, nNum + 1, 9);
	m_listVar.SetRowCount(nNum + 1);
	if(nNum)
		m_listVar.SetItemState(cr, GVIS_READONLY, theApp.GetUserType() == 2 ? MODIFY_SUB : MODIFY_SET);
	CStringArray options;
	options.Add(_T("空闲"));
	options.Add(_T("处理中"));
	options.Add(_T("定位失败"));
	options.Add(_T("定位成功"));
	options.Add(_T("判定失败"));
	options.Add(_T("判定成功"));
	options.Add(_T("超时"));
	options.Add(_T("未知异常"));
	for (auto&v : *pMapVD)
	{
		//组号
		szNo.Format(_T("%03d"), v.first);
		m_listVar.SetItemText(nIndex, 0, szNo);
		//状态
		m_listVar.SetCellType(nIndex, 1, RUNTIME_CLASS(CGridCellCombo));

		CGridCellCombo *pCell = (CGridCellCombo*)m_listVar.GetCell(nIndex, 1);
		pCell->SetOptions(options);
		pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
		pCell->SetCurSel(v.second.nVisionStatus & 0x07);

		//基准源
		if (v.second.nIndex)
			szNo.Format(_T("%03d"), v.second.nIndex);
		else
			szNo = _T("否");
		m_listVar.SetCellType(nIndex, 2, RUNTIME_CLASS(CGridCellNumeric));
		((CGridCellNumeric*)m_listVar.GetCell(nIndex, 2))->SetFixNumberString(0, _T("否"));
		m_listVar.SetItemText(nIndex, 2, szNo);
		//基准值
		szNo.Format(_T("%.3f"), v.second.VisionData.origin.x);
		m_listVar.SetItemText(nIndex, 3, szNo);
		//基准值
		szNo.Format(_T("%.3f"), v.second.VisionData.origin.y);
		m_listVar.SetItemText(nIndex, 4, szNo);
		//基准值
		szNo.Format(_T("%.3f"), v.second.angle);
		m_listVar.SetItemText(nIndex, 5, szNo);
		//值			
		szNo.Format(_T("%.3f"), v.second.VisionData.dOffset.x);
		m_listVar.SetItemText(nIndex, 6, szNo);
		//值			
		szNo.Format(_T("%.3f"), v.second.VisionData.dOffset.y);
		m_listVar.SetItemText(nIndex, 7, szNo);
		//值			
		szNo.Format(_T("%.3f"), v.second.VisionData.angle);
		m_listVar.SetItemText(nIndex, 8, szNo);
		nIndex++;
	}
// 	m_listVar.ExpandLastColumn();
	m_listVar.ExpandColumnsToFit(FALSE);
	m_listVar.Invalidate();
	m_bModifyEvent = 1;
}

void CEventsManage::UpdateVarListSize()
{
	if (IsWindow(m_listVar.m_hWnd))
	{
		CRect ClientRc;
		UINT nWidth, nHeight;
		m_listVar.GetClientRect(ClientRc);
		nWidth = (ClientRc.Width() - 80) / 16.0 + 0.5;
		nHeight = ClientRc.Height() / (m_listVar.GetRowCount());
	}

}

void CEventsManage::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	if (pItem->iRow < 1)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CString szNo;
	CString szData;
	CGridCellCombo *pCell;
	USHORT nOrder(0);
	USHORT nRef(0);
	szNo = m_listVar.GetItemText(pItem->iRow, 0);
	nOrder = STR_INT(szNo);
	szData = m_listVar.GetItemText(pItem->iRow, pItem->iColumn);

	VisionDataMap*pMapVD;
	if (m_nCurWP)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	VisionDataMap&MapVD=*pMapVD;

	switch (pItem->iColumn)
	{
	case 1://状态
		pCell = (CGridCellCombo*)m_listVar.GetCell(pItem->iRow, 1);
		if (!pCell)
			break;
		(MapVD)[nOrder].nVisionStatus = pCell->GetCurSel();
		break;
	case 2://源
		nRef= STR_INT(szData);
		MapVD[nOrder].nIndex= nRef;
		pFrame->PostMessage(WM_USER_UPDATEUI, 0x0A1, 1);
		if (nRef)
		{
			MapVD[nOrder].VisionData.origin = MapVD[nRef].VisionData.origin;
			MapVD[nOrder].angle = MapVD[nRef].angle;
			theApp.VisionBaseDataChange(MapVD, nOrder);
		}
		break;
	case 3://基准值
		MapVD[nOrder].VisionData.origin.x=STR_DOUBLE(szData);
		theApp.VisionBaseDataChange(MapVD, nOrder);
		break;
	case 4://基准值
		MapVD[nOrder].VisionData.origin.y = STR_DOUBLE(szData);
		theApp.VisionBaseDataChange(MapVD, nOrder);
		break;
	case 5://基准值
		MapVD[nOrder].angle = STR_DOUBLE(szData);
		theApp.VisionBaseDataChange(MapVD, nOrder);
		break;
	case 6://运行值
		MapVD[nOrder].VisionData.dOffset.x = STR_DOUBLE(szData);
		break;
	case 7://运行值
		MapVD[nOrder].VisionData.dOffset.y = STR_DOUBLE(szData);
		break;
	case 8://运行值
		MapVD[nOrder].VisionData.angle = STR_DOUBLE(szData);
		break;
	default:
		return;
	}
	*pResult = 0;
}

void CEventsManage::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	BOOL bEnable = theApp.GetUserType();
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow < 1 || !bEnable)
	{
		return;
	}
}


void CEventsManage::OnStnClickedButtonWp()
{
	// TODO: 在此添加控件通知处理程序代码
	HBITMAP old(NULL);
	m_nCurWP ^= 0x01;
	if (m_nCurWP)
		old = m_btnSwitch.SetBitmap(theApp.m_RightBitmap);
	else 
		old = m_btnSwitch.SetBitmap(theApp.m_LeftBitmap);
	SAFE_DELETEOBJ(old);
	PostMessage(WM_USER_UPDATEUI, 2);
}


void CEventsManage::OnBnClickedButtonUpdate()
{
	// TODO: 在此添加控件通知处理程序代码
	PostMessage(WM_USER_UPDATEUI, 2);
}


void CEventsManage::OnBnClickedButtonClean()
{
	// TODO: 在此添加控件通知处理程序代码
	VisionDataMap*pMapVD;
	if (m_nCurWP)
		pMapVD = &theApp.m_VisionData2;
	else
		pMapVD = &theApp.m_VisionData;
	VisionDataMap&MapVD = *pMapVD;
	map<UINT, UINT> mapUse;
	for (const auto &a : theApp.m_cParam.vTaskPoint[m_nCurWP].vTaskList)
	{
		if(a.nRefMarkIn)
			mapUse[a.nRefMarkIn] = 0;
		if (a.nRefMarkOut)
			mapUse[a.nRefMarkOut] = 0;
	}
	for (VisionDataMap::iterator it= MapVD.begin(); it != MapVD.end();)
	{
		if (mapUse.find(it->first)==mapUse.end())
		{
			it=MapVD.erase(it);
		}else
			it++;
	}
	PostMessage(WM_USER_UPDATEUI, 2);
}

void CEventsManage::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);
	if (bShow) theApp.EnableUpdate(1);
	// TODO: 在此处添加消息处理程序代码
}
