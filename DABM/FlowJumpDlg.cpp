// FlowJumpDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "FlowJumpDlg.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"


// CFlowJumpDlg

IMPLEMENT_DYNCREATE(CFlowJumpDlg, CFormView)

CFlowJumpDlg::CFlowJumpDlg()
	: CFormView(CFlowJumpDlg::IDD)
{
	m_nCurrentVar = 0;
}

CFlowJumpDlg::~CFlowJumpDlg()
{
}

void CFlowJumpDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}

BEGIN_MESSAGE_MAP(CFlowJumpDlg, CFormView)
	ON_BN_CLICKED(IDOK, &CFlowJumpDlg::OnBnClickedOk)
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
	ON_CBN_KILLFOCUS(IDC_COMBO_STEP, &CFlowJumpDlg::OnCbnKillfocusComboStep)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &CFlowJumpDlg::OnCbnSelchangeComboType)
END_MESSAGE_MAP()


// CFlowJumpDlg 诊断

#ifdef _DEBUG
void CFlowJumpDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CFlowJumpDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CFlowJumpDlg 消息处理程序


void CFlowJumpDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	CreateVarList();
	PostMessage(WM_USER_UPDATEUI, 1, 0);

	// TODO:  在此添加专用代码和/或调用基类
}

void CFlowJumpDlg::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	::PostMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_UPDATEUI, 0x24, 0);//刷新任务显示概览
	if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
		CScrollView::OnClose();
}

LRESULT CFlowJumpDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	CStringArray options;
	CComboBox* pComboBox;
	switch (wParam)
	{
	case 1:
		options.Add(_T("浮点"));
		options.Add(_T("整型"));
		options.Add(_T("字符串"));
		pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_STEP);
		for (UINT ncount=0; ncount < theApp.m_ExchangeData.size(); ncount++)
		{
			str.Format(_T("%03d(%s):%s"), ncount + 1, options.GetAt(theApp.m_ExchangeData[ncount].type), theApp.m_ExchangeData[ncount].resultName);
			m_strVarNameList.Add(str);
			pComboBox->AddString(str);
		}
	case 0:
		UpdateVarList(FALSE);
		break;
	case 2:
		break;
	default: break;
	}
	return 0;
}

void CFlowJumpDlg::CreateVarList()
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
	m_listData.SetColumnCount(1);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(FALSE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("全局变量"));
	m_listData.SetColumnWidth(0, 100);
	m_listData.EnableTitleTips(FALSE);

	m_listData.SetDefaultCellType(RUNTIME_CLASS(CGridCellCombo));
}

void CFlowJumpDlg::UpdateVarList(BOOL bSaveAndValidate /*= FALSE*/)
{
	UINT nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
	if (!bSaveAndValidate)
	{
		CComboBox* pComboBox;
		pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
		pComboBox->ResetContent();
		JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
		for (size_t i = 0; i < theApp.m_pCurrentFnc->GetSubTypeCount(); i++)
			pComboBox->AddString(theApp.m_pCurrentFnc->GetSubTypeName(i));
		((CButton*)GetDlgItem(IDC_CHECK_DISABLE))->SetCheck(theApp.m_pCurrentFnc->m_TaskNode.nMark & 0x01);
		if (pdata)
		{
			pComboBox->SetCurSel(pdata->bType);
			pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_STEP);
			szNo.Format(_T("%d"), pdata->nStep+1);
			pComboBox->SetWindowText(szNo);
			for (IVA_Results4Exchange r4e : theApp.m_pCurrentFnc->v4ExchangeParams)
			{
				if ((r4e.nResultIndex == 1) && (theApp.m_ExchangeData[r4e.nExchangeIndex].type == 1))
				{
					pdata->nStep = theApp.m_ExchangeData[r4e.nExchangeIndex].resultVal.intVal;
					pComboBox->SetCurSel(r4e.nExchangeIndex);
				}
			}
			m_listData.SetRowCount(pdata->vContext.size()+1);
			for (UINT i:pdata->vContext)
			{
				CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 0);
				pCell->SetOptions(m_strVarNameList);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
				pCell->SetCurSel(i);
				nIndex++;
			}
			m_listData.ExpandLastColumn();
			m_listData.Invalidate();
		}
	}
}

void CFlowJumpDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(pItem->iRow, pItem->iColumn);
	int nflag = pCell->GetCurSel();
	nflag = (nflag < 0) ? 0 : nflag;
	JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
	// 	szNo = m_listData.GetItemText(pItem->iRow, pItem->iColumn);
	switch (pItem->iColumn)
	{
	case 0://变量
		pdata->vContext.at(pItem->iRow-1) = nflag;
		break;
	default:
		return;
	}
	*pResult = 0;
}

void CFlowJumpDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow < 1)
	{
		m_nCurrentVar = 0;
		return;
	}
	m_nCurrentVar = pItem->iRow;
}

void CFlowJumpDlg::OnBnClickedButtonAdd()
{
	// TODO:  在此添加控件通知处理程序代码
	JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
	if (m_nCurrentVar)
		pdata->vContext.insert(pdata->vContext.begin() + m_nCurrentVar - 1, 0);
	else
		pdata->vContext.push_back(0);
	PostMessage(WM_USER_UPDATEUI);
}

void CFlowJumpDlg::OnBnClickedButtonDelete()
{
	// TODO:  在此添加控件通知处理程序代码
	JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
	if (m_nCurrentVar)
	{
		pdata->vContext.erase(pdata->vContext.begin() + m_nCurrentVar - 1);
		if (m_nCurrentVar > pdata->vContext.size())
			m_nCurrentVar = pdata->vContext.size();
		PostMessage(WM_USER_UPDATEUI);
	}
}

void CFlowJumpDlg::OnCbnKillfocusComboStep()
{
	// TODO:  在此添加控件通知处理程序代码
	BOOL bNew(1);
	CString str;
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_STEP);
	int nCur = pComboBox->GetCurSel();
	if (nCur == -1)
	{
		JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
		pComboBox->GetWindowText(str);
		pdata->nStep = STR_INT(str);
		if (pdata->nStep)
			pdata->nStep -= 1;
		for (size_t i = 0; i< theApp.m_pCurrentFnc->v4ExchangeParams.size();)
		{
			if (theApp.m_pCurrentFnc->v4ExchangeParams.at(i).nResultIndex == 1)
			{
				theApp.m_pCurrentFnc->v4ExchangeParams.erase(theApp.m_pCurrentFnc->v4ExchangeParams.begin() + i);
			}
			else
				i++;
		}

	}
	else
	{
		for (IVA_Results4Exchange r4e : theApp.m_pCurrentFnc->v4ExchangeParams)
		{
			if (r4e.nResultIndex == 1)
			{
				r4e.nExchangeIndex = nCur;
				bNew = FALSE;
			}
		}
		if (bNew)
		{
			IVA_Results4Exchange r4e = { 0 };
			r4e.nResultIndex = 1;
			r4e.nExchangeIndex = nCur;
			theApp.m_pCurrentFnc->v4ExchangeParams.push_back(r4e);
		}
	}
}


void CFlowJumpDlg::OnCbnSelchangeComboType()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
	JumpParam* pdata = (JumpParam*)theApp.m_pCurrentFnc->GetParam(0);
	pdata->bType= pComboBox->GetCurSel();
}

void CFlowJumpDlg::OnCheckDisable()
{
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x01;
}
