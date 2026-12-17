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
#include "CameraView.h"
#include "ImageView.h"
#include "TunDlg.h"

class CMidTabbedView : public CTabViewEx
{
protected: 
	BYTE m_nExcActivated;
public:
	vector<CImageView*>		m_vpDisplayWnd;
	CTuningDlg*			m_pTunWnd;
	CMidTabbedView();
	DECLARE_DYNCREATE(CMidTabbedView)

// Attributes
public:
// Operations
public:
	BOOL SetViewNum(BYTE num, BYTE nTab = 0);
	BOOL	SetImgWndDocked(BYTE num, BYTE nCamid,BYTE nTab=0);
	BOOL	SetMainCCD(BYTE nId, BYTE nTab = 0);
	BOOL	SetCCDViewStyle(BYTE nId, BYTE nTab = 0);
	BOOL EnableImageViewBasicInfo(BYTE bOn, BYTE nTab = 0);
	BOOL EnableLMoveFromImageInfo(BYTE bOn, BYTE nIndex = 0);
	BOOL EnableRMoveFromImageInfo(BYTE bOn, BYTE nIndex = 0);
	BOOL	CreatProcessImageView();
	int		AddSettingView(int nIndex);
	BOOL	UpdateActiveItem(BYTE bSelect=FALSE);
	void	UpdateObjColor();
	void EnableUpdate(short bEn);

// Overrides
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnCloseTab(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateDisplay(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateROI(WPARAM wParam, LPARAM lParam);

	BOOL IsScrollBar () const
	{
		return FALSE;
	}

// Implementation
public:
	virtual ~CMidTabbedView();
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
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnActivateView(CView*);

	afx_msg void OnDestroy();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};
