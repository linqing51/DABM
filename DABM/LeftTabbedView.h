// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#pragma once
#include "TabViewEx.h"
#include "DebugDlg.h"
#include "MainCtrlDlg.h"
#include "ProcessPackageDlg.h"
#include "ReBallingDlg.h"


class CleftTabbedView : public CTabViewEx
{
protected: // create from serialization only
public:
	CleftTabbedView();
	DECLARE_DYNCREATE(CleftTabbedView)

// Attributes
public:
	CMainCtrlDlg*			m_pMainDlg;
	CDebugDlg*			m_pDebugDlg;
// 	CVisionTaskDlg*		m_pTaskDlg;
	CMainDlg*		          m_pReBallingDlg;
	CProcessPackageDlg*			m_pPPDlg;
	int					m_nSettingViewTabNum;
	// Operations
public:
	BOOL CreatSettingView(UINT nType);
	// Overrides
public:
	afx_msg void OnViewSetting();
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnCloseTab(WPARAM wParam = 0, LPARAM lParam = 0);

	BOOL IsScrollBar () const
	{
		return FALSE;
	}
	virtual void OnActivateView(CView* /*pView*/);
// Implementation
public:
	virtual ~CleftTabbedView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnContextMenu(CWnd*, CPoint point);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnPaint();
};
