// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include "DABM.h"
#include "RightTabbedView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRightTabbedView

IMPLEMENT_DYNCREATE(CRightTabbedView, CTabViewEx)

BEGIN_MESSAGE_MAP(CRightTabbedView, CTabViewEx)
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_CONTEXTMENU()
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)

	ON_WM_SIZE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRightTabbedView construction/destruction

CRightTabbedView::CRightTabbedView()
{
	m_pMotionDlg = NULL;
	m_pDlgMsg = NULL;
}

CRightTabbedView::~CRightTabbedView()
{
}

BOOL CRightTabbedView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL);
	return CTabViewEx::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CRightTabbedView drawing

void CRightTabbedView::OnDraw(CDC* /*pDC*/)
{
//	CTabbedViewDoc* pDoc = GetDocument();
//	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CRightTabbedView diagnostics

#ifdef _DEBUG
void CRightTabbedView::AssertValid() const
{
	CTabViewEx::AssertValid();
}

void CRightTabbedView::Dump(CDumpContext& dc) const
{
	CTabViewEx::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CRightTabbedView message handlers

void CRightTabbedView::OnContextMenu(CWnd*, CPoint point)
{

}

int CRightTabbedView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// Create tabs window:
	if (!m_wndTabs.Create(IsScrollBar() ? CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL : CMFCTabCtrl::STYLE_3D, rectDummy, this, 1))
	{
		TRACE0("Failed to create tab window\n");
		return -1;      // fail to create
	}

	m_wndTabs.SetFlatFrame();
	m_wndTabs.SetTabBorderSize(0);
	m_wndTabs.AutoDestroyWindow(FALSE);//Must Be
	m_wndTabs.HideSingleTab();
	int nId = AddView(RUNTIME_CLASS(CMsgOutPutDlg), _T("消息日志")/*,-1,&context*/);
	if (nId == -1)
		return -1;
	m_pDlgMsg = (CMsgOutPutDlg*)m_wndTabs.GetTabWnd(nId);
	nId = AddView(RUNTIME_CLASS(CMotionDlg), _T("平台手动"));
	if (nId == -1)
		return -1;
	m_pMotionDlg = (CMotionDlg*)m_wndTabs.GetTabWnd(nId);
	EnableSwitch(FALSE);
	return 0;
}

BOOL CRightTabbedView::OnEraseBkgnd(CDC* pDC) 
{
	return FALSE;
}

LRESULT CRightTabbedView::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL	bEnable = theApp.GetUserType() == 2 || (theApp.GetUserType() && !theApp.m_nCurrentRunMode);
	int nWnd=wParam>>4;
	if (nWnd)
	{
		nWnd--;
		if (nWnd < m_wndTabs.GetTabsNum())
			::PostMessage(m_wndTabs.GetTabWnd(nWnd)->GetSafeHwnd(), WM_USER_UPDATEUI, wParam & 0x0f, lParam);
	}
	else
	{
		switch (wParam)
		{
		case 0:
		case 1:
			m_wndTabs.ShowTab(wParam, lParam);
			if (lParam)
				SetActiveView(wParam);
			break;
		case 0x0A:
			for (short i = 0; i < m_wndTabs.GetTabsNum(); i++)
			{
				::PostMessage(m_wndTabs.GetTabWnd(i)->GetSafeHwnd(), WM_USER_UPDATEUI, 0, lParam);
			}
			EnableSwitch(bEnable);
			break;
		}
	}
	return 0;
}


void CRightTabbedView::OnInitialUpdate()
{
	CTabViewEx::OnInitialUpdate();
	m_wndTabs.AutoSizeWindow();
// 	m_wndTabs.SetResizeMode(CMFCTabCtrl::RESIZE_NO);

	// TODO:  在此添加专用代码和/或调用基类
}


void CRightTabbedView::OnSize(UINT nType, int cx, int cy)
{
	CTabViewEx::OnSize(nType, cx, cy);
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
	GetWindowRect(rc);
	if (!::IsWindow(m_hWnd))
		return;
	if (IsWindow(m_pDlgMsg->m_hWnd))
	{
		m_pDlgMsg->GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - rc.left;
		int y = ClientRc.bottom;
// 		m_pDlgMsg->MoveWindow(rc.left, rc.top, x, y);
	}

	// TODO:  在此处添加消息处理程序代码
}
