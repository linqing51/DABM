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
#include "LeftTabbedView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CleftTabbedView

IMPLEMENT_DYNCREATE(CleftTabbedView, CTabViewEx)

BEGIN_MESSAGE_MAP(CleftTabbedView, CTabViewEx)
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_CONTEXTMENU()
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_MESSAGE(WM_USER_CLOSEWND, OnCloseTab)

	ON_WM_PAINT()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CleftTabbedView construction/destruction

CleftTabbedView::CleftTabbedView()
{
	m_pMainDlg = NULL;
	m_pDebugDlg = NULL;
	m_pPPDlg = NULL;
	m_nSettingViewTabNum = -1;
}

CleftTabbedView::~CleftTabbedView()
{
}

BOOL CleftTabbedView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL);
	return CTabViewEx::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CleftTabbedView drawing

void CleftTabbedView::OnDraw(CDC* /*pDC*/)
{
//	CTabbedViewDoc* pDoc = GetDocument();
//	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CleftTabbedView diagnostics

#ifdef _DEBUG
void CleftTabbedView::AssertValid() const
{
	CTabViewEx::AssertValid();
}

void CleftTabbedView::Dump(CDumpContext& dc) const
{
	CTabViewEx::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CleftTabbedView message handlers

void CleftTabbedView::OnContextMenu(CWnd*, CPoint point)
{
}

int CleftTabbedView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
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
	m_wndTabs.AutoDestroyWindow();

	int nId = AddView(RUNTIME_CLASS(CMainCtrlDlg), _T("主视图")/*, -1, &context*/);
	nId = AddView(RUNTIME_CLASS(CProcessPackageDlg), _T("工艺包"));
	nId = AddView(RUNTIME_CLASS(CMainDlg), _T("焊接头")/*, -1, &context*/);
	nId = AddView(RUNTIME_CLASS(CDebugDlg), _T("调试")/*, -1, &context*/);
	m_pMainDlg = (CMainCtrlDlg*)m_wndTabs.GetTabWnd(0);
	m_pPPDlg = (CProcessPackageDlg*)m_wndTabs.GetTabWnd(1);
	m_pReBallingDlg = (CMainDlg*)m_wndTabs.GetTabWnd(2);
	m_pDebugDlg = (CDebugDlg*)m_wndTabs.GetTabWnd(3);
	//	m_wndTabs.ShowTab(1, FALSE);
	m_wndTabs.ShowTab(3, FALSE);
	EnableSwitch(FALSE);
	return 0;
}

BOOL CleftTabbedView::OnEraseBkgnd(CDC* pDC) 
{
	return FALSE;
}

LRESULT CleftTabbedView::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL	bEnable = theApp.GetUserType()==2 ||(theApp.GetUserType()&& !theApp.m_nCurrentRunMode);
	int nWnd = wParam >> 4;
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
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			m_wndTabs.ShowTab(wParam, lParam);
			if(lParam)
				m_wndTabs.SetActiveTab(wParam);
			break;
		case 10:
			for (short i = 0; i < m_wndTabs.GetTabsNum();i++)
			{
				::PostMessage(m_wndTabs.GetTabWnd(i)->GetSafeHwnd(), WM_USER_UPDATEUI, 0,lParam );
			}
			if (m_wndTabs.GetTabsNum() < 7)
				EnableSwitch(bEnable);
			if (!m_wndTabs.IsTabVisible(3))
			{
				m_wndTabs.ShowTab(3, lParam);
			}
			break;
		}
	}
	return 0;
}


void CleftTabbedView::OnInitialUpdate()
{
	CTabViewEx::OnInitialUpdate();
	m_wndTabs.AutoSizeWindow();
	m_wndTabs.SetResizeMode(CMFCTabCtrl::RESIZE_NO);

	// TODO:  在此添加专用代码和/或调用基类
}

BOOL CleftTabbedView::CreatSettingView(UINT nType)
{
	RemoveView(m_nSettingViewTabNum);
	switch (nType)
	{
	case 0:
		break;
	case 1:
		break;
	case 2:
		break;
	case 3:
		break;
	case 4:
		break;
	default:
		m_nSettingViewTabNum = -1;
		return FALSE;
	}
	if (m_nSettingViewTabNum == -1)
		return -1;
	CFormView* pView = (CFormView*)m_wndTabs.GetTabWnd(m_nSettingViewTabNum);
	pView->OnInitialUpdate();
	SetActiveView(m_nSettingViewTabNum);
	EnableSwitch(FALSE);
	
	return TRUE;
}

void CleftTabbedView::OnViewSetting()
{

}

LRESULT CleftTabbedView::OnCloseTab(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL bSuccess(FALSE);
	EnableSwitch(TRUE);
	if (wParam)
	{
		SetActiveView(0);
		RemoveView(wParam);
		bSuccess = !m_wndTabs.IsAutoDestroyWindow();
	}
	return bSuccess;
}

void CleftTabbedView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO:  在此处添加消息处理程序代码
	// 不为绘图消息调用 CTabViewEx::OnPaint()
// 	CWnd* m_wnd = m_wndTabs.GetActiveWnd();//得到活动窗体的句柄
// 	m_wnd->RedrawWindow();//使窗体重画
}

void CleftTabbedView::OnActivateView(CView* pView)
{

}
