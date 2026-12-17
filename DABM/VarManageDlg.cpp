// VarManageDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "VarManageDlg.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"
#include "newcelltypes/GridCellNumeric.h"
#include "newcelltypes/GridCellButton.h"


// CVarManageDlg

IMPLEMENT_DYNCREATE(CVarManageDlg, CFormView)

CVarManageDlg::CVarManageDlg()
	: CFormView(CVarManageDlg::IDD)
{
	m_nCurrentVar = 0;
}

CVarManageDlg::~CVarManageDlg()
{
}

void CVarManageDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}

BEGIN_MESSAGE_MAP(CVarManageDlg, CFormView)
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_BN_CLICKED(IDC_CHECK_DISABLE, OnCheckDisable)
// 	ON_BN_CLICKED(IDC_CHECK_NOERROR, OnCheckNoError)
	ON_BN_CLICKED(IDOK, &CVarManageDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_TEST, &CVarManageDlg::OnBnClickedButtonTest)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_CBN_SELCHANGE(IDC_COMBO_TYPE, &CVarManageDlg::OnCbnSelchangeComboType)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CVarManageDlg 诊断

#ifdef _DEBUG
void CVarManageDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CVarManageDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

#endif
#endif //_DEBUG

void CVarManageDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	CreateVarList();
	m_mVm = *((VarManage*)theApp.m_pCurrentFnc->GetParam(0));
	v4ExchangeParams = theApp.m_pCurrentFnc->v4ExchangeParams;
	if ((m_mVm.bType == 0) && m_mVm.m_Data.size() != v4ExchangeParams.size())
		v4ExchangeParams.resize(m_mVm.m_Data.size());
	PostMessage(WM_USER_UPDATEUI, 2, 0);
}

LRESULT CVarManageDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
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

void CVarManageDlg::CreateVarList()
{
	CString szNo;
	m_listData.SetListMode();
	m_listData.SetAutoSizeStyle();
	m_listData.SetRowResize(FALSE);
	m_listData.SetColumnResize(FALSE);
	m_listData.SetGridBkColor(theApp.LightSteelBlue);
	m_listData.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listData.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listData.SetColumnCount(3);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(FALSE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("变量"));
	m_listData.SetColumnWidth(0, 130);
	m_listData.SetItemText(0, 1, _T("类型"));
	m_listData.SetColumnWidth(1, 100);
	m_listData.SetItemText(0, 2, _T("数据"));
	m_listData.SetColumnWidth(2, 60);
	m_listData.EnableTitleTips(FALSE);

	m_listData.SetDefaultCellType(RUNTIME_CLASS(CGridCellCombo));
}

void CVarManageDlg::UpdateVarList(BOOL bSaveAndValidate /*= FALSE*/)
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
		if (theApp.m_pCurrentFnc && (TYPE_VARMANAGE == theApp.m_pCurrentFnc->GetType()))
		{
			((CButton*)GetDlgItem(IDC_CHECK_DISABLE))->SetCheck(theApp.m_pCurrentFnc->m_TaskNode.nMark & 0x01);
// 			((CButton*)GetDlgItem(IDC_CHECK_NOERROR))->SetCheck((theApp.m_pCurrentFnc->m_TaskNode.nMark >> 3) & 0x01);
			switch (theApp.m_pCurrentFnc->m_TaskNode.uSubType)
			{
			case 1:
				pComboBox->AddString(_T("比较=="));
				pComboBox->AddString(_T("比较!="));
				pComboBox->AddString(_T("比较>"));
				pComboBox->AddString(_T("比较<"));
				pComboBox->AddString(_T("比较>="));
				pComboBox->AddString(_T("比较<="));
				szNo = _T("提示:\r\n1、操作数只能为3个\r\n2、第三个操作数接收前两个操作数的比较结果，且其关联为全局变量此步骤才有意义");
				break;
			case 2:
				pComboBox->AddString(_T("相加"));
				pComboBox->AddString(_T("相减"));
				pComboBox->AddString(_T("相乘"));
				pComboBox->AddString(_T("相除"));
				szNo = _T("提示:\r\n1、操作数至少为3个\r\n1、第N个操作数接收前N-1个操作数的运算结果，且其关联为全局变量此步骤才有意义");
				break;
			case 0:
			default:
				pComboBox->AddString(_T("赋值"));
				break;
			}
			SetDlgItemText(IDC_STATIC_TIPS,szNo);
			pComboBox->SetCurSel(m_mVm.nDir);
			m_listData.SetRowCount(m_mVm.m_Data.size() + 1);
			std::vector<MyParamData>::iterator it;
			for (it = m_mVm.m_Data.begin(); it != m_mVm.m_Data.end(); it++){
				CStringArray options;
				//变量
				CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 0);
				switch (m_mVm.bType)
				{
				case 0://赋值
					pCell->SetOptions(m_strVarNameList);
					pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST
					pCell->SetCurSel(it->nID);

					//类型
					pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
					it->type = theApp.m_ExchangeData[it->nID].type;
					switch (it->type)
					{
					case 0:
						options.Add(_T("浮点"));
						szNo.Format(_T("%.3f"), it->resultVal.dVal);
						break;
					case 1:
						options.Add(_T("整型"));
						szNo.Format(_T("%d"), it->resultVal.intVal);
						break;
					case 2:
						options.Add(_T("字符串"));
						szNo.Format(_T("%s"), it->resultVal.strVal);
						break;
					default:
						szNo = _T("");
						break;
					}
					pCell->SetOptions(options);
					pCell->SetStyle(CBS_DROPDOWNLIST);
					pCell->SetCurSel(0);
					//数据
					pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 2);
					pCell->SetOptions(m_strVarNameList);
					pCell->SetStyle(CBS_DROPDOWN); //CBS_DROPDOWNLIST
					if (v4ExchangeParams.at(nIndex).nResultIndex == (nIndex + 1))
					{
						pCell->SetCurSel(v4ExchangeParams.at(nIndex).nExchangeIndex);
					}else
						m_listData.SetItemText(nIndex + 1, 2, szNo);

					break;
				case 1://比较
				case 2://运算
					pCell->SetOptions(m_strVarNameList);
					pCell->SetStyle(CBS_DROPDOWN); //CBS_DROPDOWNLIST
					if (it->nID)
					{
						pCell->SetCurSel(it->nID-1);
						it->type = theApp.m_ExchangeData[it->nID - 1].type;
						it->resultVal = theApp.m_ExchangeData[it->nID - 1].resultVal;
						//类型
						pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
						switch (it->type)
						{
						case 0:
							options.Add(_T("浮点"));
							szNo.Format(_T("%.3f"), it->resultVal.dVal);
							break;
						case 1:
							options.Add(_T("整型"));
							szNo.Format(_T("%d"), it->resultVal.intVal);
							break;
						case 2:
							options.Add(_T("字符串"));
							szNo.Format(_T("%s"), it->resultVal.strVal);
							break;
						}
						pCell->SetOptions(options);
						pCell->SetStyle(CBS_DROPDOWNLIST);
						pCell->SetCurSel(0);
					}
					else{
						m_listData.SetItemText(nIndex + 1, 0, it->resultName);
					//类型
						pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
						options.Add(_T("浮点"));
						options.Add(_T("整型"));
						options.Add(_T("字符串"));
						pCell->SetOptions(options);
						pCell->SetStyle(CBS_DROPDOWNLIST);
						pCell->SetCurSel(it->type);
						switch (it->type)
						{
						case 0:
							szNo.Format(_T("%.3f"), it->resultVal.dVal);
							break;
						case 1:
							szNo.Format(_T("%d"), it->resultVal.intVal);
							break;
						case 2:
							szNo.Format(_T("%s"), it->resultVal.strVal);
							break;
						}

					}
					//数据
					m_listData.SetCellType(nIndex + 1, 2, RUNTIME_CLASS(CGridCell));
					m_listData.SetItemText(nIndex + 1, 2, szNo);
					break;
				default:
					break;
				}
				nIndex++;
			}
			m_listData.ExpandLastColumn();
			m_listData.Invalidate();

		}
	}
}

void CVarManageDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow < 0)
	{
		m_nCurrentVar = 0;
	}else
	m_nCurrentVar = pItem->iRow;
}

void CVarManageDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CGridCellBase* pCell  = m_listData.GetCell(pItem->iRow, pItem->iColumn);
	int nflag = -1;
	
	if(pCell&&pCell->IsKindOf(RUNTIME_CLASS(CGridCellCombo)))
		nflag = ((CGridCellCombo*)pCell)->GetCurSel();
	szNo = m_listData.GetItemText(pItem->iRow, pItem->iColumn);
	switch (theApp.m_pCurrentFnc->m_TaskNode.uSubType)
	{
	case 0://赋值
		switch (pItem->iColumn)
		{
		case 0://变量
			m_mVm.m_Data.at(pItem->iRow - 1).nID = nflag;
			break;
		case 1://类型
			break;
		case 2://数据
			if (nflag == -1)
			{
				v4ExchangeParams.at(pItem->iRow - 1).nResultIndex = 0;
				switch (m_mVm.m_Data.at(pItem->iRow - 1).type)
				{
				case 0:
					m_mVm.m_Data.at(pItem->iRow - 1).resultVal.dVal = STR_DOUBLE(szNo);
					break;
				case 1:
					m_mVm.m_Data.at(pItem->iRow - 1).resultVal.intVal = STR_INT(szNo);
					break;
				case 2:
					_tcsncpy_s(m_mVm.m_Data.at(pItem->iRow - 1).resultVal.strVal, _countof(m_mVm.m_Data.at(pItem->iRow - 1).resultVal.strVal), szNo, _TRUNCATE);
					break;
				}
			}
			else
			{
				v4ExchangeParams.at(pItem->iRow - 1).nResultIndex = pItem->iRow;
				v4ExchangeParams.at(pItem->iRow - 1).nExchangeIndex = nflag;
			}

			break;
		default:
			break;
		}

		break;
	case 1:
	case 2:
		switch (pItem->iColumn)
		{
		case 0://变量
			m_mVm.m_Data.at(pItem->iRow - 1).nID = nflag + 1;
			break;
		case 1://类型
			if(m_mVm.m_Data.at(pItem->iRow - 1).nID==0)
				m_mVm.m_Data.at(pItem->iRow - 1).type = nflag;
			else
			{
//				pCell = (CGridCellCombo*)m_listData.GetCell(pItem->iRow, 1);
//				pCell->SetCurSel(theApp.m_ExchangeData[m_mVm.m_Data.at(pItem->iRow - 1).nID - 1].type);
			}
			break;
		case 2://数据
			if (m_mVm.m_Data.at(pItem->iRow - 1).nID == 0)
			{
				switch (m_mVm.m_Data.at(pItem->iRow - 1).type)
				{
				case 0:
					m_mVm.m_Data.at(pItem->iRow - 1).resultVal.dVal = STR_DOUBLE(szNo);
					break;
				case 1:
					m_mVm.m_Data.at(pItem->iRow - 1).resultVal.intVal = STR_INT(szNo);
					break;
				case 2:
					_tcsncpy_s(m_mVm.m_Data.at(pItem->iRow - 1).resultVal.strVal, _countof(m_mVm.m_Data.at(pItem->iRow - 1).resultVal.strVal), szNo, _TRUNCATE);
					break;
				}
			}
			break;
		default:
			break;
		}
		break;
	}
	PostMessage(WM_USER_UPDATEUI,1,0);
	*pResult = 0;
}

void CVarManageDlg::OnBnClickedButtonAdd()
{
	MyParamData mpd ;
	IVA_Results4Exchange r4e = { 0 };
	mpd.nID = 0;
	mpd.type = 1;
	mpd.resultName = _T("操作数");
	mpd.resultVal.intVal = 0;
	if (m_mVm.m_Data.size())
		mpd.type = m_mVm.m_Data.at(0).type;
	if (m_nCurrentVar)
	{
		m_mVm.m_Data.insert(m_mVm.m_Data.begin() + m_nCurrentVar - 1, mpd);
		if (m_mVm.bType == 0)
			v4ExchangeParams.insert(v4ExchangeParams.begin() + m_nCurrentVar - 1,r4e );
	}
	else
	{
		m_mVm.m_Data.push_back(mpd);
		if (m_mVm.bType == 0)
			v4ExchangeParams.push_back(r4e);

	}
	PostMessage(WM_USER_UPDATEUI, 1, 0);
}

void CVarManageDlg::OnBnClickedButtonDelete()
{
	if (m_nCurrentVar)
	{
		m_mVm.m_Data.erase(m_mVm.m_Data.begin() + m_nCurrentVar - 1);
		if (m_mVm.bType == 0)
			v4ExchangeParams.erase(v4ExchangeParams.begin() + m_nCurrentVar-1);
		if (m_nCurrentVar > m_mVm.m_Data.size())
			m_nCurrentVar = m_mVm.m_Data.size();
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
}

void CVarManageDlg::OnBnClickedOk()
{
	if (CheckRight())
	{
		*((VarManage*)theApp.m_pCurrentFnc->GetParam(0))= m_mVm ;
		theApp.m_pCurrentFnc->v4ExchangeParams = v4ExchangeParams;
		CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
		ASSERT_VALID(pTabWnd);
		::PostMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_UPDATEUI, 0x24, 0);
		if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
			CScrollView::OnClose();
	}
	else
		AfxMessageBox(_T("配置有误，请检查"));
}

BOOL CVarManageDlg::CheckRight()
{
	BOOL bRight(TRUE);
	UINT i(0);
	int nSel(0);
	switch (m_mVm.bType)
	{
	case 2: //运算
		if (m_mVm.m_Data.size() <3)
			bRight = FALSE;
		if (bRight&&(m_mVm.m_Data.back().nID==0))
			bRight = FALSE;
		break;
	case 1: //比较
		if (m_mVm.m_Data.size() != 3)
			bRight = FALSE;
		if (bRight && (m_mVm.m_Data.back().nID == 0))
			bRight = FALSE;
		break;
	default:
	case 0://赋值
		break;
	}
	return bRight;
}


// CVarManageDlg 消息处理程序


void CVarManageDlg::OnBnClickedButtonTest()
{
	// TODO:  在此添加控件通知处理程序代码
	if (CheckRight())
	{
		*((VarManage*)theApp.m_pCurrentFnc->GetParam(0)) = m_mVm;
		theApp.m_pCurrentFnc->v4ExchangeParams = v4ExchangeParams;
		theApp.StartSlaveThread(theApp.SLAVE_TASK_TEST);
		SetTimer(1, 100, NULL);
	}
	else
		AfxMessageBox(_T("配置有误，请检查"));
}

void CVarManageDlg::OnCbnSelchangeComboType()
{
	// TODO:  在此添加控件通知处理程序代码
	CComboBox* pComboBox;
	pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO_TYPE);
	m_mVm.nDir=pComboBox->GetCurSel();
}

void CVarManageDlg::OnCheckDisable()
{
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x01;
}

void CVarManageDlg::OnCheckNoError()
{
	if (theApp.m_pCurrentFnc)
		theApp.m_pCurrentFnc->m_TaskNode.nMark ^= 0x08;
}




void CVarManageDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		if (!theApp.m_bAutoThreadAlive)
		{
			GetDlgItem(IDC_BUTTON_TEST)->EnableWindow(TRUE);
			PostMessage(WM_USER_UPDATEUI, 1, 0);

			KillTimer(nIDEvent);
		}
		break;
	}

	CFormView::OnTimer(nIDEvent);
}
