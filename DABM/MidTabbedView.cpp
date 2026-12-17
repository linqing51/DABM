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
#include "MidTabbedView.h"
#include "ImageView.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMidTabbedView

IMPLEMENT_DYNCREATE(CMidTabbedView, CTabViewEx)

BEGIN_MESSAGE_MAP(CMidTabbedView, CTabViewEx)
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_ERASEBKGND()
	ON_WM_CONTEXTMENU()
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_MESSAGE(WM_USER_CLOSEWND, OnCloseTab)
	ON_MESSAGE(WM_USER_SHOWIMAGE, OnUpdateDisplay)
	ON_MESSAGE(WM_USER_ROI,OnUpdateROI)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMidTabbedView construction/destruction

CMidTabbedView::CMidTabbedView()
{
//	m_pBotCCDWnd = NULL;
	m_nExcActivated = 0;
}

CMidTabbedView::~CMidTabbedView()
{
	m_vpDisplayWnd.clear();
//	m_pBotCCDWnd = NULL;
}

BOOL CMidTabbedView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL);

	return CTabViewEx::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CMidTabbedView drawing

void CMidTabbedView::OnDraw(CDC* /*pDC*/)
{
//	CTabbedViewDoc* pDoc = GetDocument();
//	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CMidTabbedView diagnostics

#ifdef _DEBUG
void CMidTabbedView::AssertValid() const
{
	CTabViewEx::AssertValid();
}

void CMidTabbedView::Dump(CDumpContext& dc) const
{
	CTabViewEx::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMidTabbedView message handlers

void CMidTabbedView::OnContextMenu(CWnd*, CPoint point)
{
}

int CMidTabbedView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// Create tabs window:
	if (!m_wndTabs.Create(IsScrollBar() ? CMFCTabCtrl::STYLE_FLAT_SHARED_HORZ_SCROLL : CMFCTabCtrl::STYLE_3D, rectDummy, this, 2))
	{
		TRACE0("Failed to create tab window\n");
		return -1;      // fail to create
	}

	m_wndTabs.SetFlatFrame();
	m_wndTabs.SetTabBorderSize(0);
	m_wndTabs.AutoDestroyWindow(FALSE);//Must Be
	m_wndTabs.HideSingleTab();
	int nId;
	nId = AddView(RUNTIME_CLASS(CImageView), _T("视觉图像")/*,-1,&context*/);
	if (nId == -1)
		return -1;
	m_vpDisplayWnd.push_back((CImageView*)m_wndTabs.GetTabWnd(nId));
	return 0;
}

BOOL CMidTabbedView::OnEraseBkgnd(CDC* /*pDC*/) 
{
	return FALSE ;
}

LRESULT CMidTabbedView::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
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
			AddSettingView(lParam);
			break;
		case 1:
			m_wndTabs.ShowTab(lParam >> 4, lParam & 0x01);
			break;
		case 2:
			break;
		case 3:
			break;
		case 10:
			for (short i = 0; i < m_wndTabs.GetTabsNum(); i++)
			{
				::PostMessage(m_wndTabs.GetTabWnd(i)->GetSafeHwnd(), WM_USER_UPDATEUI, 0, lParam);
			}
			break;

		}
	}
	return 0;
}

void CMidTabbedView::OnInitialUpdate()
{
	CTabViewEx::OnInitialUpdate();
 	m_wndTabs.AutoSizeWindow();
// 	m_wndTabs.SetResizeMode(CMFCTabCtrl::RESIZE_NO);
	m_wndTabs.EnableTabSwap(FALSE);
	// TODO:  在此添加专用代码和/或调用基类
}

void CMidTabbedView::OnSize(UINT nType, int cx, int cy)
{
	CTabViewEx::OnSize(nType, cx, cy);
	// TODO:  在此处添加消息处理程序代码
}

LRESULT CMidTabbedView::OnCloseTab(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL bSuccess(FALSE);
	EnableSwitch(TRUE);
	if (wParam)
	{
		SetActiveView(0);
		RemoveView(wParam);
		bSuccess = !m_wndTabs.IsAutoDestroyWindow();
		if (m_nExcActivated == wParam)
			m_nExcActivated = 0;
	}
	return bSuccess;
}

LRESULT CMidTabbedView::OnUpdateDisplay(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	for (auto&p:m_vpDisplayWnd)
	{
		if (p&&p->GetSafeHwnd())
			p->PostMessage(WM_USER_SHOWIMAGE, wParam, lParam);
	}
	CString str;
	switch (lParam)
	{
	case 0:
		break;
	case 1:
		break;
	case 2:
		break;
	case 3:
		str.Format(_T("相机%d：停止实时采集"),wParam+1);
		theApp.AddedProcessMsg(LOG_WARN, str);
		break;

	}
	return 0;
}

LRESULT CMidTabbedView::OnUpdateROI(WPARAM wParam, LPARAM lParam)
{
	BYTE num(0);

	CImageView* p=(CImageView*)m_wndTabs.GetTabWnd(wParam);
	if (p)
	{
		num = p->GetViewNum();
		if (!num)
			return FALSE;

		Container_Cfg* pContain(NULL);
		pContain = p->GetViewContainer(lParam);
		if (!pContain || !pContain->pWnd)
			return FALSE;
		auto&c= pContain->pWnd->GetViewTracker();
		for (auto& it : c)
		{
			UINT j = (wParam << 16)|(lParam <<8)|it.first;
			theApp.m_cParam.vMark[j] = it.second;
		}
	}
	return 1;
}


BOOL CMidTabbedView::SetViewNum(BYTE num, BYTE nTab)
{
	CImageView* p = (CImageView*)m_wndTabs.GetTabWnd(nTab);
	if (!p)
		return FALSE;
	p->SetViewNum(num);
	return TRUE;
}

BOOL CMidTabbedView::SetImgWndDocked(BYTE num, BYTE nCamid, BYTE nTab)
{
	CImageView* p = (CImageView*)m_wndTabs.GetTabWnd(nTab);
	if (!p)
		return FALSE;
	p->SetViewId(num, nCamid);
	return TRUE;
}

BOOL CMidTabbedView::SetMainCCD(BYTE nId, BYTE nTab)
{
	CImageView* p = (CImageView*)m_wndTabs.GetTabWnd(nTab);
	if (!p)
		return FALSE;
	p->ModifyView(nId);
	return TRUE;
}

void CMidTabbedView::EnableUpdate(short bEn)
{
	static BYTE nPriority = 0;
	CImageView* p = (CImageView*)m_wndTabs.GetTabWnd(0);
	if (!p || (nPriority&& 0==(bEn >> 1)))
		return;
	p->EnableUpdate(bEn);
	nPriority = (bEn >> 1)&0x01;
}
BOOL CMidTabbedView::SetCCDViewStyle(BYTE nId, BYTE nTab)
{
	CImageView* p = (CImageView*)m_wndTabs.GetTabWnd(nTab);
	if (!p)
		return FALSE;
	p->SetViewStyle(nId);
	p->RecalcuView();
	return TRUE;
}

BOOL CMidTabbedView::EnableImageViewBasicInfo(BYTE bOn, BYTE nTab)
{
	CImageView* pView = (CImageView*)m_wndTabs.GetTabWnd(nTab);
	if (!pView)
		return FALSE;
	BYTE num = pView->GetViewNum();
	if (!num)
		return FALSE;
	Container_Cfg* pContain(NULL);
	for (BYTE i = 0; i < num; i++)
	{
		pContain= pView->GetViewContainer(i);
		if (!pContain||!pContain->pWnd)
			continue;
		if (i < theApp.m_cParam.vImgViewZoom.size())
		{
			ImgViewZoom& ivz= theApp.m_cParam.vImgViewZoom.at(i);
			pView->SetViewZoomStyle(i,ivz);
		}
		std::shared_ptr<CLightDrawObj>& p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
		if (p==NULL)
			p = std::make_shared<CLightDrawObj>();
		p->SetVisible(bOn);
		Obj_Cfg* pCfg = p->GetDrawObj(0);
		if (pCfg == NULL)
		{
			p->SetDrawObj(0, NULL);
			pCfg = p->GetDrawObj(0);
		}
		pCfg->color = Green;
		pCfg->TextAlign = DT_WORDBREAK ;
		pCfg->nFontWidth = theApp.m_cParam.nDefaultFontSize;
		pCfg->obj.point.x = theApp.m_cParam.nDefaultFontSize*0.5;
		pCfg->obj.point.y = theApp.m_cParam.nDefaultFontSize*0.5;

		pCfg = p->GetDrawObj(1);
		if (pCfg == NULL)
		{
			p->SetDrawObj(1, NULL);
			pCfg = p->GetDrawObj(1);
		}
		pCfg->color = Orange;
		pCfg->TextAlign = DT_WORDBREAK | DT_BOTTOM;
		pCfg->nFontWidth = theApp.m_cParam.nDefaultFontSize;
		pCfg->obj.point.x = pCfg->nFontWidth*0.5;
		//roi_shape
		for (auto c : theApp.m_cParam.vMark)
		{
			UINT j = c.first >> 16;
			if(j<nTab)
				continue;
			if (j^nTab)
				break;
			j = (c.first >> 8)&0xff;
			if (j < i)
				continue;
			if (j > i)
				break;
			c.second.SetFlag(CFlags::FlagUpdate);
			c.second.DelFlag(CFlags::FlagDisble);
			pContain->pWnd->EnableViewTracker(TRUE, &c.second, c.first & 0xff);
		}

	}
	return TRUE;
}

BOOL CMidTabbedView::EnableLMoveFromImageInfo(BYTE bOn, BYTE nIndex)
{
	CImageView* pView = (CImageView*)m_wndTabs.GetTabWnd(0);
	if (!pView)
		return FALSE;
	BYTE num = pView->GetViewNum();
	if (!num)
		return FALSE;
	Container_Cfg* pContain(NULL);
	pContain = pView->GetViewContainer(nIndex);
	if (!pContain || !pContain->pWnd)
		return FALSE;
	pContain->pWnd->EnableLMMove(bOn);
	return TRUE;
}

BOOL CMidTabbedView::EnableRMoveFromImageInfo(BYTE bOn, BYTE nIndex)
{
	CImageView* pView = (CImageView*)m_wndTabs.GetTabWnd(0);
	if (!pView)
		return FALSE;
	BYTE num = pView->GetViewNum();
	if (!num)
		return FALSE;
	Container_Cfg* pContain(NULL);
	pContain = pView->GetViewContainer(nIndex);
	if (!pContain || !pContain->pWnd)
		return FALSE;
	pContain->pWnd->EnableRMMove(bOn);
	return TRUE;
}

BOOL CMidTabbedView::CreatProcessImageView()
{
	int nId = AddView(RUNTIME_CLASS(CImageView), _T("底部相机")/*,-1,&context*/);
	if (nId == -1)
		return -1;
	CImageView* pView = (CImageView*)m_wndTabs.GetTabWnd(nId);
	pView->OnInitialUpdate();
	m_vpDisplayWnd.push_back(pView);

	return TRUE;
}

int CMidTabbedView::AddSettingView(int nIndex)
{
	int nId(-1);
	if (m_nExcActivated == FALSE)
	{
		switch (nIndex)
		{
		case 0:
		case 1:
			nId = AddView(RUNTIME_CLASS(CTuningDlg), _T("压差曲线"));
			break;
		case 2:
			break;
		}
	}
	if (nId == -1)
		return -1;
	SetActiveView(nId);
	CFormView* pView = (CFormView*)m_wndTabs.GetTabWnd(nId);
	pView->OnInitialUpdate();
	EnableSwitch(FALSE);
	m_nExcActivated = nId;
	pView->PostMessageW(WM_USER_UPDATEUI,4, nIndex);
	return nId;
}

BOOL CMidTabbedView::UpdateActiveItem(BYTE bSelect)
{
	BOOL bSuccess(FALSE);
	return bSuccess;
}

void CMidTabbedView::UpdateObjColor()
{
}

void CMidTabbedView::OnActivateView(CView* pView)
{
	CTabViewEx::OnActivateView(pView);
}


void CMidTabbedView::OnDestroy()
{
	CTabViewEx::OnDestroy();

	// TODO: 在此处添加消息处理程序代码
}


BOOL CMidTabbedView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: 在此添加专用代码和/或调用基类

	CSize imgsize;
	CPoint pt;
	BYTE num(0);
	CImageView* p(NULL);
	Container_Cfg* pContain(NULL);
	if (!m_vpDisplayWnd.size())
		goto sendnotify;
	p = m_vpDisplayWnd.at(0);
	if (p)
	{
		num = p->GetViewNum();
		if (!num)
			goto sendnotify;

		for (BYTE i = 0; i < num; i++)
		{
			pContain = p->GetViewContainer(i);
			if (!pContain || !pContain->pWnd)
				continue;
			if (pContain->pWnd->GetDlgCtrlID() ^ wParam)
				continue;
			NMIMAGEDISPLAYER nm = *(NMIMAGEDISPLAYER*)lParam;
			if (pContain->pWnd->GetSafeHwnd() != nm.hdr.hwndFrom)
				continue;
			switch (nm.hdr.code)
			{
			case VD_ROICHANGE:

				break;
			case VD_ZOOMTYPECHANGE:
				if (i<theApp.m_cParam.vImgViewZoom.size())
					theApp.m_cParam.vImgViewZoom.at(i).nZoomType = pContain->pWnd->IsAutoAdjust();
				break;
			case VD_OFFSETCHANGE:
			case VD_ZOOMCHANGE:
				if (i < theApp.m_cParam.vImgViewZoom.size())
					pContain->pWnd->GetZoomAndOffset(theApp.m_cParam.vImgViewZoom.at(i).fZoom, theApp.m_cParam.vImgViewZoom.at(i).offset);
				break;
			case VD_LMMOVE:
/*
				imgsize=pContain->pWnd->GetImgSize();
				pt.x=nm.ptAction.x - (imgsize.cx*0.5);
				pt.y = nm.ptAction.y - (imgsize.cy*0.5);
*/
				theApp.MoveFromCCD(pContain->nCameraID, nm.ptAction,0);
				break;
			case VD_RMMOVE:
/*
				imgsize = pContain->pWnd->GetImgSize();
				pt.x = nm.ptAction.x - (imgsize.cx*0.5);
				pt.y = nm.ptAction.y - (imgsize.cy*0.5);
*/
				theApp.MoveFromCCD(pContain->nCameraID, nm.ptAction, 1);
				break;
			case NM_DBLCLK:
				theApp.DbClickFromCCD(pContain->nCameraID, nm.ptAction);
				break;
			case NM_CLICK:
				break;
			}
			goto sendnotify;
		}
	}
sendnotify:
	return CTabViewEx::OnNotify(wParam, lParam, pResult);
}
