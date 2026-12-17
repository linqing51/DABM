// DrawToolDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "DrawToolDlg.h"
#include "MainFrm.h"
#include "DABMDoc.h"
#include "DrawTool.h"
#include "DrawMapView.h"
#include "ArrayDlg.h"
// CDrawToolDlg

IMPLEMENT_DYNCREATE(CDrawToolDlg, CFormView)

CDrawToolDlg::CDrawToolDlg()
	: CFormView(CDrawToolDlg::IDD)
{

}

CDrawToolDlg::~CDrawToolDlg()
{
}

void CDrawToolDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_OBJ, m_listObj);
}

BEGIN_MESSAGE_MAP(CDrawToolDlg, CFormView)
	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_WM_SIZE()
	ON_NOTIFY(NM_CLICK, IDC_LIST_OBJ, OnNMClickListData)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_OBJ, &CDrawToolDlg::OnNMDblclkListObj)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDC_BUTTON_VISION, OnBnClickedButtonVision)
	ON_BN_CLICKED(IDC_BUTTON_VISIONBASE, OnBnClickedButtonVisionBase)
	ON_BN_CLICKED(IDC_DRAW_PT, OnBnClickedDrawPt)
	ON_BN_CLICKED(IDC_DRAW_SEG,OnBnClickedDrawSeg)
	ON_BN_CLICKED(IDC_DRAW_PG, OnBnClickedDrawPg)

	ON_BN_CLICKED(IDC_BUTTON_MOVE_FORWARD, &CDrawToolDlg::OnBnClickedButtonMoveForward)
	ON_BN_CLICKED(IDC_BUTTON_MOVE_BACKWARD, &CDrawToolDlg::OnBnClickedButtonMoveBackward)
	ON_BN_CLICKED(IDC_BUTTON_MOVE_TOP, &CDrawToolDlg::OnBnClickedButtonMoveTop)
	ON_BN_CLICKED(IDC_BUTTON_MOVE_BOTTOM, &CDrawToolDlg::OnBnClickedButtonMoveBottom)
	ON_BN_CLICKED(IDC_BUTTON_SELECT, &CDrawToolDlg::OnBnClickedButtonSelect)
	ON_BN_CLICKED(IDC_BUTTON_SELOB, &CDrawToolDlg::OnBnClickedButtonSelob)
	ON_BN_CLICKED(IDC_BUTTON_ALLOB, &CDrawToolDlg::OnBnClickedButtonAllob)
	ON_BN_CLICKED(IDC_BUTTON_MOVEORG, &CDrawToolDlg::OnBnClickedButtonMoveorg)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_OBJ, &CDrawToolDlg::OnLvnKeydownListObj)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CDrawToolDlg::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_ARRAY, &CDrawToolDlg::OnBnClickedButtonArrayDlg)
	ON_BN_CLICKED(IDC_BUTTON_MOVE, &CDrawToolDlg::OnBnClickedButtonMove)
	ON_BN_CLICKED(IDC_BUTTON_DELE, &CDrawToolDlg::OnBnClickedButtonDele)
	ON_BN_CLICKED(IDC_BUTTON_ALLOB2, &CDrawToolDlg::OnBnClickedButtonAllob2)
	ON_BN_CLICKED(IDC_BUTTON_POS_UPDATE, &CDrawToolDlg::OnBnClickedButtonPosUpdate)
END_MESSAGE_MAP()


// CDrawToolDlg 诊断

#ifdef _DEBUG
void CDrawToolDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CDrawToolDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CDrawToolDlg 消息处理程序


void CDrawToolDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO:  在此添加专用代码和/或调用基类
	DWORD dwStyle = m_listObj.GetExtendedStyle();
	dwStyle |= LVS_EX_FULLROWSELECT;
	dwStyle |= LVS_EX_GRIDLINES;
	m_listObj.SetExtendedStyle(dwStyle);
	// TODO:  在此添加额外的初始化代码
	m_listObj.SetHeaderBackColor(theApp.FloralWhite, 0);
	m_listObj.InsertColumn(0, _T("序号"), LVCFMT_LEFT, 60);
	m_listObj.InsertColumn(1, _T("类型"), LVCFMT_CENTER, 100);
	m_listObj.InsertColumn(2, _T("作用"), LVCFMT_CENTER, 100);
	m_hAccel = LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
}

void CDrawToolDlg::OnNMClickListData(NMHDR *pNMHDR, LRESULT *pResult)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO:  在此添加控件通知处理程序代码
	NM_LISTVIEW*pNMListView = (NM_LISTVIEW*)pNMHDR;
	pNMListView->iItem;
	if (pNMListView->iItem != -1)
	{
		CString strtemp;
		strtemp.Format(_T("单击的是第%d行第%d列"),
			pNMListView->iItem, pNMListView->iSubItem);
		TraceMsg(strtemp);
		pFrame->m_pMidView->m_pCurrentDrawWnd->SelectIndex(pNMListView->iItem);
		if (!pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty())
		{
			CDrawObj* pObj = pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetHead();
			CPoint pt;
			pObj->GetPosPoint(pt);
			strtemp.Format(_T("%.3f"), pt.x / 10000.0);
			SetDlgItemText(IDC_EDIT_POSX, strtemp);
			strtemp.Format(_T("%.3f"), pt.y / 10000.0);
			SetDlgItemText(IDC_EDIT_POSY, strtemp);
		}
	}
	else
	{
		pFrame->m_pMidView->m_pCurrentDrawWnd->Select(NULL);
	}
	*pResult = 0;
}

void CDrawToolDlg::OnNMDblclkListObj(NMHDR * pNMHDR, LRESULT * pResult)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	NM_LISTVIEW*pNMListView = (NM_LISTVIEW*)pNMHDR;
	pNMListView->iItem;
	if (pNMListView->iItem != -1 && theApp.GetUserType() && !theApp.m_bAutoThreadAlive)
	{
		CString strtemp;
		strtemp.Format(_T("双击的是第%d行第%d列"),
			pNMListView->iItem, pNMListView->iSubItem);
		TraceMsg(strtemp);
		if (!pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty())
		{
			CDrawObj* pObj = pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetHead();
			pObj->AddCheckPoint(ActionChange, { pNMListView->iItem ,pNMListView->iItem });
			if (pObj->GetDisabled())
			{
				pObj->SetDisabled(FALSE);
			}
			else
			{
				pObj->SetDisabled(TRUE);
			}
			PostMessage(WM_USER_UPDATEUI,1,0);
		}
	}
	*pResult = 0;
}

LRESULT CDrawToolDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	int nIndex;
	CString str;
	TCHAR sub_str[256] = _T("");
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	switch (wParam)
	{
	case 0:
		break;
	case 1:
		if (IsWindow(m_listObj.m_hWnd))
		{
			CDrawObjList* pObjects = ((CDABMDoc*)m_pDocument)->GetObjects();

			CString str;
			UINT i = 0;
			m_listObj.DeleteAllItems();
			POSITION pos = pObjects->GetHeadPosition();
			while (pos != NULL)
			{
				CDrawObj* pObj = pObjects->GetNext(pos);
				if (pObj->GetDisabled())
				{
					m_listObj.SetItemTextColor(0,i,  theApp.DarkGray);
					m_listObj.SetItemTextColor(1,i,  theApp.DarkGray);
					m_listObj.SetItemTextColor( 2,i, theApp.DarkGray);
				}
				else
				{
					m_listObj.DisSetItemTextColor( -1,i);
				}
				str.Format(_T("%03d"), i + 1);
				m_listObj.InsertItem(i, str);

				m_listObj.SetItemText(i, 1, pObj->GetShapeName());
				switch (pObj->GetObjType())
				{
				default:
					str = _T("默认");
					break;
				case 2:
					if (pObj->m_extData.RefMark)
						str.Format(_T("拍照位,视觉组%d"), pObj->m_extData.RefMark);
					else
						str = _T("拍照位,视觉组无");
					break;
				case 0:
					if (pObj->m_extData.RefMark)
						str.Format(_T("加工位,笔号%d,视觉组%d"), pObj->m_extData.Pen_No + 1, pObj->m_extData.RefMark);
					else
						str.Format(_T("加工位,笔号%d,视觉组无"), pObj->m_extData.Pen_No + 1);
					break;
				case 3:
					if (pObj->m_extData.RefMark)
						str.Format(_T("基准位,视觉组%d"), pObj->m_extData.RefMark);
					else
						str = _T("基准位,视觉组无");
					break;
				}
				m_listObj.SetItemText(i, 2, str);
				i++;
			}
		}
		break;
	case 2:
		{
			nIndex = 0;
			const CDrawObjList* pObList = ((CDABMDoc*)m_pDocument)->GetObjects();
			POSITION pos = pObList->GetHeadPosition();
			while (pos != NULL)
			{
				CDrawObj* pObj = pObList->GetNext(pos);
				if (pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.Find(pObj) != NULL)
				{
					m_listObj.SetItemState(nIndex, LVNI_FOCUSED | LVIS_SELECTED, LVNI_FOCUSED | LVIS_SELECTED);
					if (pObj->GetObjType() == DRAWTYPE_TARGET)
						pFrame->m_pLeftView->m_pPenDlg->PostMessage(WM_USER_UPDATEUI, 2, pObj->m_extData.Pen_No);
					if (pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty()==0&&pObj == pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetHead())
					{
						CPoint pt;
						pObj->GetPosPoint(pt);
						str.Format(_T("%.3f"), pt.x / 10000.0);
						SetDlgItemText(IDC_EDIT_POSX, str);
						str.Format(_T("%.3f"), pt.y / 10000.0);
						SetDlgItemText(IDC_EDIT_POSY, str);
					}
				}
				else
					m_listObj.SetItemState(nIndex, 0, LVNI_FOCUSED | LVIS_SELECTED);
				nIndex++;
			}
		}
		break;
	}
	return 0;
}

void CDrawToolDlg::OnEditClear()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnEditClear();
}

void CDrawToolDlg::OnEditUndo()
{
//	theApp.AddedProcessMsg(_T("CDrawToolDlg::OnEditUndo"));
//	return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnEditUndo();
}

void CDrawToolDlg::OnEditRedo()
{
//	theApp.AddedProcessMsg(_T("CDrawToolDlg::OnEditRedo"));
//	return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnEditRedo();
}

void CDrawToolDlg::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	if (!::IsWindow(m_hWnd))
		return;

	// TODO:  在此处添加消息处理程序代码
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
	if (IsWindow(m_listObj.m_hWnd))
	{
		m_listObj.GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - 2 * rc.left;
		GetDlgItem(IDC_EDIT_POSX)->GetWindowRect(ClientRc);
		ScreenToClient(ClientRc);
		int y = ClientRc.top - rc.top - 5;
		m_listObj.MoveWindow(rc.left, rc.top, x, y);
		m_listObj.SetColumnWidth(2, x > 350 ? x - 165 : 100);
	}

}

void CDrawToolDlg::OnBnClickedButtonVision()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CDrawTool::c_drawShape = DrawShape(DrawShape::point | DrawShape::mark_ref);
}

void CDrawToolDlg::OnBnClickedButtonVisionBase()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CDrawTool::c_drawShape = DrawShape(DrawShape::lineArrow2 | DrawShape::base);
}


void CDrawToolDlg::OnBnClickedDrawPt()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CDrawTool::c_drawShape = DrawShape::point;
}


void CDrawToolDlg::OnBnClickedDrawSeg()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CDrawTool::c_drawShape = DrawShape::lineArrow;
}


void CDrawToolDlg::OnBnClickedDrawPg()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CDrawTool::c_drawShape = DrawShape::poly ;
}

void CDrawToolDlg::OnBnClickedButtonMoveForward()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnButtonMoveForward();
}


void CDrawToolDlg::OnBnClickedButtonMoveBackward()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnButtonMoveBackward();
}

void CDrawToolDlg::OnBnClickedButtonMoveTop()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnButtonMoveToFront();
}


void CDrawToolDlg::OnBnClickedButtonMoveBottom()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->OnButtonMoveToBack();
}


void CDrawToolDlg::OnBnClickedButtonSelect()
{
	// TODO: 在此添加控件通知处理程序代码
	CDrawTool::c_drawShape = DrawShape::selection;

}


void CDrawToolDlg::OnBnClickedButtonSelob()
{
	// TODO:  在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->ViewObjCenter(FALSE);
}


void CDrawToolDlg::OnBnClickedButtonAllob()
{
	// TODO:  在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->ViewObjCenter(TRUE);
}

void CDrawToolDlg::OnBnClickedButtonAllob2()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pMidView->m_pCurrentDrawWnd->AdjustScalView();

}

void CDrawToolDlg::OnBnClickedButtonMoveorg()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetCount() == 0)
		return;
	if (IDYES == MessageBox(_T("该操作将改变对象位置坐标值，确认执行？"), _T("提示"), MB_YESNO))
	{
		pFrame->m_pMidView->m_pCurrentDrawWnd->MoveObjToOrg();
		SetDlgItemText(IDC_EDIT_POSX, _T("0.000"));
		SetDlgItemText(IDC_EDIT_POSY, _T("0.000"));
	}
}


void CDrawToolDlg::OnLvnKeydownListObj(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	int count = m_listObj.GetItemCount();  //你的列表多少行
	for (int i = 0; i<count; i++)
	{
		if (CDIS_SELECTED == m_listObj.GetItemState(i, CDIS_SELECTED))    //获得是否选中的行
		{
			TraceMsg(_T("键%d     行 %d\r\n"), pLVKeyDow->wVKey, i+1);
		}
	}
	*pResult = 0;
}

void CDrawToolDlg::OnBnClickedButtonApply()
{
	// TODO: 在此添加控件通知处理程序代码
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str;
	CPoint pt;
	GetDlgItemText(IDC_EDIT_POSX,str);
	pt.x = STR_DOUBLE(str)*10000;
	GetDlgItemText(IDC_EDIT_POSY, str);
	pt.y = STR_DOUBLE(str)*10000;
	
	if (IDYES == MessageBox(_T("该操作将改变对象位置坐标值，确认执行？"), _T("提示"), MB_YESNO))
	{
		if (!pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty())
		{
			CDrawObj* pObj = pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetHead();
			int i = ((CDABMDoc*)m_pDocument)->GetObjIndex(pObj);
			if (i >= 0)
			{
				pObj->AddCheckPoint(ActionChange, {i,i});
				pObj->SetPosPoint(pt);
// 				std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionChange, i, pold->Clone());
// 				GetDocument()->AddUndoable(p);
// 				std::shared_ptr<CUndoActionData> p2 = CUndoActionData::CreateData(ActionChange, i, pnew->Clone());
// 				GetDocument()->AddUndoable(p2);
				
			}
		}
	}
}

void CDrawToolDlg::OnBnClickedButtonArrayDlg()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (theApp.GetUserType()==0|| theApp.m_nCurrentRunMode)
		return;
	if (pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty())
	{
		AfxMessageBox(_T("请先选择或创建一个对象，以其阵列"));
		return;
	}
	CArrayDlg dlg;
	if (dlg.DoModal() != IDOK)
		return;
	CString str;
	CPoint pt;
	CDrawObj* pObj;
	if (!pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.IsEmpty())
	{
		pObj = pFrame->m_pMidView->m_pCurrentDrawWnd->m_selection.GetHead();
		pObj->GetPosPoint(pt);
		for (size_t i = 0; i < dlg.m_nRow; i++)
		{
			for (size_t j = 0; j < dlg.m_nCol; j++)
			{
				if (i == 0 && j == 0)
					continue;
				pObj = pObj->Clone();
				if (pObj)
				{
					if (j == 0)
					{
						pt.y += dlg.m_Offset.y;
						pObj->SetPosPoint(pt);
					}
					else
						pObj->m_position.OffsetRect(dlg.m_Offset.x, 0);
					((CDABMDoc*)GetDocument())->Add(pObj);
					pFrame->m_pMidView->m_pCurrentDrawWnd->InvalObj(pObj);
				}
			}
		}
	}
}


void CDrawToolDlg::OnBnClickedButtonMove()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (theApp.GetUserType() && !theApp.m_nCurrentRunMode&&theApp.m_nIsHomeEnd)
	{
		if (IDYES == MessageBox(_T("该操作将移动平台至对象位置，确认执行？"), _T("提示"), MB_YESNO))
		{
			pFrame->m_pMidView->m_pCurrentDrawWnd->OnPopMoveto();
		}
	}
	else
		AfxMessageBox(_T("当前状态不允许操作"));
}


void CDrawToolDlg::OnBnClickedButtonDele()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (theApp.GetUserType() && !theApp.m_nCurrentRunMode)
	{
		if (IDYES == MessageBox(_T("该操作将删除所选对象，确认执行？"), _T("提示"), MB_YESNO))
		{
			pFrame->m_pMidView->m_pCurrentDrawWnd->OnEditClear();
		}
	}
	else
		AfxMessageBox(_T("当前状态不允许操作"));
}



void CDrawToolDlg::OnBnClickedButtonPosUpdate()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (theApp.GetUserType() && !theApp.m_nCurrentRunMode&&theApp.m_nIsHomeEnd)
	{
		CString str;
		str.Format(_T("%.3f"), theApp.m_GgMotion.m_dAxisCurPos[0]);
		SetDlgItemText(IDC_EDIT_POSX, str);
		str.Format(_T("%.3f"), theApp.m_GgMotion.m_dAxisCurPos[1]);
		SetDlgItemText(IDC_EDIT_POSY, str);
	}
	else
		AfxMessageBox(_T("当前状态不允许操作"));
}


BOOL CDrawToolDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类

	if (NULL != m_hAccel &&
		pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST)
	{
		return TranslateAccelerator(m_hWnd, m_hAccel, pMsg);
	}
	else
		return CFormView::PreTranslateMessage(pMsg);
}
