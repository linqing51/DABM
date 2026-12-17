// DrawLabelDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "DrawLabelDlg.h"
#include "newcelltypes/GridCellCombo.h"
#include "DrawSetDlg.h"

// CDrawLabelDlg

IMPLEMENT_DYNCREATE(CDrawLabelDlg, CFormView)

CDrawLabelDlg::CDrawLabelDlg()
	: CFormView(CDrawLabelDlg::IDD)
{
	m_nCurrent = -1;
}

CDrawLabelDlg::~CDrawLabelDlg()
{
}

void CDrawLabelDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}

BEGIN_MESSAGE_MAP(CDrawLabelDlg, CFormView)
	ON_BN_CLICKED(IDOK, &CDrawLabelDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_SETDETAIL, &CDrawLabelDlg::OnBnClickedButtonSetdetail)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CDrawLabelDlg::OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_ADD, &CDrawLabelDlg::OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELET, &CDrawLabelDlg::OnBnClickedButtonDelet)
	ON_BN_CLICKED(IDC_BUTTON_PREVIEW, &CDrawLabelDlg::OnBnClickedButtonPreview)
	ON_BN_CLICKED(IDC_CHECK_DISABLE, &CDrawLabelDlg::OnBnClickedCheckDisable)
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
END_MESSAGE_MAP()


// CDrawLabelDlg 诊断

#ifdef _DEBUG
void CDrawLabelDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CDrawLabelDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CDrawLabelDlg 消息处理程序


void CDrawLabelDlg::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	::PostMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_UPDATEUI, 0x24, 0);//刷新任务显示概览
	if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
		CScrollView::OnClose();
}


void CDrawLabelDlg::OnBnClickedButtonSetdetail()
{
	// TODO:  在此添加控件通知处理程序代码
	CDrawSetDlg dlg;
	CDrawMarker* pdata = (CDrawMarker*)theApp.m_pCurrentFnc->GetParam(m_nCurrent);
	if (pdata == NULL)
		return;
	dlg.m_dm = *(pdata);
	if (dlg.DoModal()==IDOK)
	{
		*(pdata) = dlg.m_dm;
	}
}

void CDrawLabelDlg::OnBnClickedButtonClear()
{
	// TODO:  在此添加控件通知处理程序代码
	CDrawMarker* pdata;
	if (m_nCurrent < 0)
	{
		for (size_t i = 0; i < theApp.m_pCurrentFnc->GetParamSize(); i++)
		{
			pdata = (CDrawMarker*)theApp.m_pCurrentFnc->GetParam(i);
			theApp.ClearUserOverlayInfo(pdata->m_nWndId, pdata->m_nLayerId + 1);
		}
	}
	else
	{
		pdata = (CDrawMarker*)theApp.m_pCurrentFnc->GetParam(m_nCurrent);
		theApp.ClearUserOverlayInfo(pdata->m_nWndId, pdata->m_nLayerId + 1);
	}
}


void CDrawLabelDlg::OnBnClickedButtonAdd()
{
	// TODO:  在此添加控件通知处理程序代码
	CDrawMarker dm_data;
	if (m_nCurrent < 0)
		theApp.m_pCurrentFnc->AddParam();
	else
		theApp.m_pCurrentFnc->InsertParam(m_nCurrent, &dm_data);
	PostMessage(WM_USER_UPDATEUI);
}


void CDrawLabelDlg::OnBnClickedButtonDelet()
{
	// TODO:  在此添加控件通知处理程序代码
	if (m_nCurrent>=0)
	{
		theApp.m_pCurrentFnc->DelParam(m_nCurrent);
		PostMessage(WM_USER_UPDATEUI);
	}
}


void CDrawLabelDlg::OnBnClickedButtonPreview()
{
	// TODO:  在此添加控件通知处理程序代码
	theApp.DrawFncProcessing(theApp.m_taskEdit, (CDrawLabelFncParam*)theApp.m_pCurrentFnc);
	theApp.ReflashDisplay();
}


void CDrawLabelDlg::OnBnClickedCheckDisable()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x01;
}

void CDrawLabelDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(pItem->iRow, pItem->iColumn);
	int nflag = pCell->GetCurSel();
	nflag = (nflag < 0) ? 0 : nflag;
	CDrawMarker* pdata = (CDrawMarker*)theApp.m_pCurrentFnc->GetParam(pItem->iRow - 1);
	szNo = m_listData.GetItemText(pItem->iRow, pItem->iColumn);
	switch (pItem->iColumn)
	{
	case 1://动作
		pdata->m_bActType = nflag;
		PostMessage(WM_USER_UPDATEUI, 0, 0);
		break;
	case 2://窗口
		pdata->m_nWndId = nflag;
		break;
	case 3://组号
		pdata->m_nLayerId = nflag;
		break;
	case 4://类型
		pdata->SetType(nflag);
		break;
	default:
		return;
	}
	*pResult = 0;

}

void CDrawLabelDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow >0)
	{
		m_nCurrent = pItem->iRow-1;
		GetDlgItem(IDC_BUTTON_SETDETAIL)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_DELET)->EnableWindow(TRUE);
		return;
	}
	m_nCurrent = -1;
	GetDlgItem(IDC_BUTTON_SETDETAIL)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON_DELET)->EnableWindow(FALSE);
}

void CDrawLabelDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	CreateList();
	PostMessage(WM_USER_UPDATEUI, 0, 0);
}

LRESULT CDrawLabelDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	switch (wParam)
	{
	case 0:
		UpdateList(FALSE);
		break;
	case 1:
		break;
	case 2:
		break;
	default: break;
	}
	return 0;

}

void CDrawLabelDlg::CreateList()
{
	CString szNo;
	CRect rect;
	m_listData.GetClientRect(rect);
	m_listData.SetListMode();
	m_listData.SetAutoSizeStyle();
	m_listData.SetRowResize(FALSE);
	m_listData.SetColumnResize(FALSE);
	m_listData.SetGridBkColor(theApp.LightSteelBlue);
	m_listData.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listData.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listData.SetColumnCount(5);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(TRUE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("序号"));
	m_listData.SetColumnWidth(0, 35);
	m_listData.SetItemText(0, 1, _T("动作"));
	m_listData.SetColumnWidth(1, 60);
	m_listData.SetItemText(0, 2, _T("窗口"));
	m_listData.SetColumnWidth(2, 60);
	m_listData.SetItemText(0, 3, _T("组号"));
	m_listData.SetColumnWidth(3, 60);
	m_listData.SetItemText(0, 4, _T("类型"));
	m_listData.SetColumnWidth(4, 100);
	m_listData.SetDefCellWidth(25);
	m_listData.EnableTitleTips(FALSE);

//	m_listData.SetDefaultCellType(RUNTIME_CLASS(CGridCellCombo));
}

void CDrawLabelDlg::UpdateList(BOOL bSaveAndValidate /*= FALSE*/)
{
	UINT nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
	if (!bSaveAndValidate)
	{
		GetDlgItem(IDC_BUTTON_SETDETAIL)->EnableWindow(m_nCurrent >= 0);
		GetDlgItem(IDC_BUTTON_DELET)->EnableWindow(m_nCurrent >= 0);
		((CButton*)GetDlgItem(IDC_CHECK_DISABLE))->SetCheck(theApp.m_pCurrentFnc->m_TaskNode.nMark&0x01);
		m_listData.SetRowCount(theApp.m_pCurrentFnc->GetParamSize() + 1);
		for (nIndex = 0; nIndex < theApp.m_pCurrentFnc->GetParamSize(); nIndex++)
		{
			CStringArray options;
			CDrawMarker* pdata = (CDrawMarker*)theApp.m_pCurrentFnc->GetParam(nIndex);
			//调整高度
			//m_listVar.SetRowHeight(nIndex, 35);
			//序号
			szNo.Format(_T("%02d"), nIndex + 1);
			m_listData.SetItemText(nIndex + 1, 0, szNo);
			//动作
			m_listData.SetCellType(nIndex + 1, 1, RUNTIME_CLASS(CGridCellCombo));
			options.Add(_T("更新"));
			options.Add(_T("清除"));
			CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(pdata->m_bActType);
			//窗口
			options.RemoveAll();
			options.Add(_T("实时图像1"));
			options.Add(_T("实时图像2"));
			options.Add(_T("实时图像3"));
			options.Add(_T("实时图像4"));
			options.Add(_T("处理图像"));
			m_listData.SetCellType(nIndex + 1, 2, RUNTIME_CLASS(CGridCellCombo));
			pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 2);
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(pdata->m_nWndId);
			//组号
			options.RemoveAll();
			for (size_t i = 1; i < 65; i++)
			{
				szNo.Format(_T("%d"), i);
				options.Add(szNo);
			}
			m_listData.SetCellType(nIndex + 1, 3, RUNTIME_CLASS(CGridCellCombo));
			pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 3);
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(pdata->m_nLayerId);
			//类型
			options.RemoveAll();
			if (pdata->m_bActType == 0)
			{
				for (size_t i = 0; i < theApp.m_pCurrentFnc->GetSubTypeCount(); i++)
					options.Add(theApp.m_pCurrentFnc->GetSubTypeName(i));
			}
			m_listData.SetCellType(nIndex + 1, 4, RUNTIME_CLASS(CGridCellCombo));
			pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 4);
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(pdata->GetType());
		}
		m_listData.ExpandLastColumn();
		m_listData.Invalidate();
	}
}
