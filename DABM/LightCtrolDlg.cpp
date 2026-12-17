// VarManageDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "LightCtrolDlg.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"
#include "newcelltypes/GridCellNumeric.h"
#include "newcelltypes/GridCellButton.h"


// CLightCtrolDlg

IMPLEMENT_DYNCREATE(CLightCtrolDlg, CFormView)

CLightCtrolDlg::CLightCtrolDlg()
	: CFormView(CLightCtrolDlg::IDD)
{
	m_nCurrentVar = 0;
}

CLightCtrolDlg::~CLightCtrolDlg()
{
}

void CLightCtrolDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}

BEGIN_MESSAGE_MAP(CLightCtrolDlg, CFormView)
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_BN_CLICKED(IDC_CHECK_DISABLE, OnCheckDisable)
// 	ON_BN_CLICKED(IDC_CHECK_NOERROR, OnCheckNoError)
	ON_BN_CLICKED(IDOK, &CLightCtrolDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_TEST, &CLightCtrolDlg::OnBnClickedButtonTest)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &CLightCtrolDlg::OnCbnSelchangeComboType)
END_MESSAGE_MAP()


// CLightCtrolDlg 诊断

#ifdef _DEBUG
void CLightCtrolDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CLightCtrolDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

#endif
#endif //_DEBUG

void CLightCtrolDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	CreateVarList();

	PostMessage(WM_USER_UPDATEUI, 2, 0);
}

LRESULT CLightCtrolDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	CStringArray options;
	switch (wParam)
	{
	case 0:
		if (theApp.GetUserType() && !theApp.m_bAutoThreadAlive)
		{
			m_listData.SetItemState(CCellRange(), GVIS_EDITABLE, MODIFY_ADD);
			GetDlgItem(IDOK)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(TRUE);
		}
		else
		{
			m_listData.SetItemState(CCellRange(), GVIS_EDITABLE, MODIFY_SUB);
			GetDlgItem(IDOK)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);
		}
		break;
	case 2:
		options.Add(_T("浮点"));
		options.Add(_T("整型"));
		options.Add(_T("字符串"));
		for (UINT ncount=0; ncount < theApp.m_ExchangeData.size(); ncount++)
		{
			str.Format(_T("%03d(%s):%s"), ncount + 1, options.GetAt(theApp.m_ExchangeData[ncount].type), theApp.m_ExchangeData[ncount].resultName);
			m_strVarNameList.Add(str);
		}
	case 1:
		UpdateVarList(FALSE);
		break;
	default: break;
	}
	return 0;
}

void CLightCtrolDlg::CreateVarList()
{
	CString szNo;
	m_listData.SetListMode();
	m_listData.SetAutoSizeStyle();
	m_listData.SetRowResize(FALSE);
	m_listData.SetColumnResize(FALSE);
	m_listData.SetGridBkColor(LightSteelBlue);
	m_listData.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listData.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listData.SetColumnCount(4);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(FALSE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("控制器"));
	m_listData.SetColumnWidth(0, 60);
	m_listData.SetItemText(0, 1, _T("动作"));
	m_listData.SetColumnWidth(1, 130);
	m_listData.SetItemText(0, 2, _T("通道"));
	m_listData.SetColumnWidth(2, 130);
	m_listData.SetItemText(0, 3, _T("数据"));
	m_listData.SetColumnWidth(3, 130);
	m_listData.EnableTitleTips(FALSE);

	m_listData.SetDefaultCellType(RUNTIME_CLASS(CGridCellCombo));
}

void CLightCtrolDlg::UpdateVarList(BOOL bSaveAndValidate /*= FALSE*/)
{
	UINT nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo(_T(""));
	CComboBox* pComboBox;
	if (!bSaveAndValidate)
	{
		pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
		pComboBox->ResetContent();
		// 
		if (theApp.m_pCurrentFnc && (TYPE_LIGHTMANAGE == theApp.m_pCurrentFnc->GetType()))
		{
			((CButton*)GetDlgItem(IDC_CHECK_DISABLE))->SetCheck(theApp.m_pCurrentFnc->m_TaskNode.nMark & 0x01);
			m_listData.SetRowCount(theApp.m_pCurrentFnc->GetParamSize() + 1);
			LightData* it;
			for (size_t i = 0; i <theApp.m_pCurrentFnc->GetParamSize(); i++){
				CStringArray options;
				it = (LightData*)theApp.m_pCurrentFnc->GetParam(i);
				//设备
				CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 0);
				pCell->SetOptions(m_strVarNameList);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWNLIST
				pCell->InsertString(0, _T("1"));
				pCell->SetCurSel(it->nDevID);
				//动作
				pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
				pCell->SetOptions(m_strVarNameList);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWNLIST
				pCell->InsertString(0, _T("打开"));
				pCell->InsertString(1, _T("关闭"));
				pCell->InsertString(2, _T("设置"));
				pCell->InsertString(3, _T("读取"));
				pCell->SetCurSel(it->bAction);
				//通道
				pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 2);
				pCell->SetOptions(m_strVarNameList);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWNLIST
				pCell->InsertString(0, _T("1"));
				pCell->InsertString(1, _T("2"));
				pCell->InsertString(2, _T("3"));
				pCell->InsertString(3, _T("4"));
				pCell->InsertString(4, _T("5"));
				pCell->InsertString(5, _T("6"));
				pCell->InsertString(6, _T("7"));
				pCell->InsertString(7, _T("8"));
				pCell->SetCurSel(it->nChn);
				//数据
				pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 3);
				pCell->SetOptions(m_strVarNameList);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWNLIST
				for (size_t j = 0; j < 256; j++)
				{
					szNo.Format(_T("%2d"), j);
					pCell->InsertString(j, szNo);
				}
				pCell->SetCurSel(it->nValue);
				nIndex++;
			}
			m_listData.ExpandLastColumn();
			m_listData.Invalidate();
		}
	}
}

void CLightCtrolDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow < 0)
	{
		m_nCurrentVar = 0;
	}else
	m_nCurrentVar = pItem->iRow;
}

void CLightCtrolDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(pItem->iRow, pItem->iColumn);
	int nflag = pCell->GetCurSel();
//	szNo = m_listData.GetItemText(pItem->iRow, pItem->iColumn);
	LightData* it = (LightData*)theApp.m_pCurrentFnc->GetParam(pItem->iRow-1);
	if (!it)
		return;
	switch (pItem->iColumn)
	{
	case 0://控制器
		it->nDevID = nflag ;
		break;
	case 1://动作
		it->bAction = nflag;
		break;
	case 2://通道
		it->nChn = nflag;
		break;
	case 3://数据
		it->nValue = nflag;
		break;
	default:
		break;
	}
	*pResult = 0;
}

void CLightCtrolDlg::OnBnClickedButtonAdd()
{
	LightData jp;
	jp.nDevID = 0;
	jp.bAction = 0;
	jp.nChn = 0;
	jp.nValue = 128;
	jp.nReserve = 0;
	if (m_nCurrentVar)
	{
		theApp.m_pCurrentFnc->InsertParam(m_nCurrentVar - 1, &jp);
	}
	else
	{
		theApp.m_pCurrentFnc->AddParam();
	}
	PostMessage(WM_USER_UPDATEUI, 1, 0);
}

void CLightCtrolDlg::OnBnClickedButtonDelete()
{
	if (m_nCurrentVar)
	{
		theApp.m_pCurrentFnc->DelParam(m_nCurrentVar - 1);
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
}

void CLightCtrolDlg::OnBnClickedOk()
{
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	::PostMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_UPDATEUI, 4, 0);
	if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
		CScrollView::OnClose();
}

// CLightCtrolDlg 消息处理程序


void CLightCtrolDlg::OnBnClickedButtonTest()
{
	// TODO:  在此添加控件通知处理程序代码
	theApp.StartSlaveThread(theApp.SLAVE_TASK_TEST);
}

void CLightCtrolDlg::OnCbnSelchangeComboType()
{
	// TODO:  在此添加控件通知处理程序代码
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
}

void CLightCtrolDlg::OnCheckDisable()
{
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x01;
}

void CLightCtrolDlg::OnCheckNoError()
{
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x08;
}


