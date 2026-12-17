
// DrawMapView.cpp : CDrawMapView 类的实现
//

#include "stdafx.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "DABM.h"
#endif

#include "DABMDoc.h"
#include "DrawMapView.h"

#include "DrawTool.h"
#include "MainFrm.h"
#include "ObjPropertyDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// private clipboard format (list of Draw objects)
CLIPFORMAT CDrawMapView::m_cfDraw = (CLIPFORMAT)
::RegisterClipboardFormat(_T("Drawable-Object"));
CLIPFORMAT CDrawMapView::m_cfDrawObjectFile = NULL;

// CDrawMapView

IMPLEMENT_DYNCREATE(CDrawMapView, CScrollView)

BEGIN_MESSAGE_MAP(CDrawMapView, CScrollView)
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()

	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_SETFOCUS()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
//	ON_WM_CONTEXTMENU()
	ON_WM_LBUTTONDBLCLK()

	ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
	ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnEditSelectAll)
	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_EDIT_PROPERTIES, OnEditProperties)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, OnUpdateEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEAR, OnUpdateAnySelect)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PROPERTIES, OnUpdateEditProperties)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, OnUpdateRedo)

	ON_COMMAND(ID_POP_MOVETO, OnPopMoveto)
	ON_UPDATE_COMMAND_UI(ID_POP_MOVETO, OnUpdatePopMoveto)
// 	ON_COMMAND(ID_BUTTON_DRAWLINE, OnButtonDrawLine)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_DRAWLINE, OnUpdateDrawLine)
// 	ON_COMMAND(ID_BUTTON_DRAWRECT, OnButtonDrawRect)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_DRAWRECT, OnUpdateDrawRect)
// 	ON_COMMAND(ID_BUTTON_DRAWELLIPSE, OnButtonDrawEllipse)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_DRAWELLIPSE, OnUpdateDrawEllipse)
// 	ON_COMMAND(ID_BUTTON_DRAWPOLYGON,OnButtonDrawPolygon)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_DRAWPOLYGON, OnUpdateDrawPolygon)
// 
// 	ON_COMMAND(ID_BUTTON_ORG, OnButtonOrg)
// 	ON_COMMAND(ID_BUTTON_MOVE_FORWARD, OnButtonMoveForward)
// 	ON_COMMAND(ID_BUTTON_MOVE_BACKWARD, OnButtonMoveBackward)
// 	ON_COMMAND(ID_BUTTON_FRONT, OnButtonMoveToFront)
// 	ON_COMMAND(ID_BUTTON_BACK, OnButtonMoveToBack)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_MOVE_FORWARD, OnUpdateSingleSelect)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_MOVE_BACKWARD, OnUpdateSingleSelect)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_BACK, OnUpdateSingleSelect)
// 	ON_UPDATE_COMMAND_UI(ID_BUTTON_FRONT, OnUpdateSingleSelect)

	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)

	ON_WM_CLOSE()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

// CDrawMapView 构造/析构

CDrawMapView::CDrawMapView()
{
	// TODO:  在此处添加构造代码
	m_bIsRDrag = FALSE;
	m_bIsEnableEdit = FALSE;
	m_bMemDC = FALSE;
	m_pOldBitmap = NULL;
	m_bIsDrawing = FALSE;
	m_gridColor = RGB(0, 0, 128);
	m_bActive = FALSE;
	m_bRmouseActive = FALSE;
	m_fScale = 10;
	m_TableRc.left = -500000;
	m_TableRc.top = 500000;
	m_TableRc.bottom = -500000;
	m_TableRc.right = 500000;
	// new
	if (m_cfDrawObjectFile == NULL)
		m_cfDrawObjectFile = (CLIPFORMAT)::RegisterClipboardFormat(_T("Visual Processing Data"));
	m_prevDropEffect = DROPEFFECT_NONE;
	SetScrollSizes(MM_TEXT, CSize(1,1));
	m_dCurrentPt.x = 0.0;
	m_dCurrentPt.y = 0.0;
	CDrawObj::SetDrawScale(m_fScale);
}

CDrawMapView::~CDrawMapView()
{
	if (m_bMemDC)
		m_DrawMemDC.SelectObject(m_pOldBitmap);
	m_DrawMemDC.DeleteDC();
	m_bitmap.DeleteObject();
	m_font[0].DeleteObject();
	m_font[1].DeleteObject();
	if (m_pDocument)
		m_pDocument->RemoveView(this);

}

void CDrawMapView::DoDataExchange(CDataExchange* pDX)
{
	CScrollView::DoDataExchange(pDX);
}

BOOL CDrawMapView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO:  在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式
	return CScrollView::PreCreateWindow(cs);
}

void CDrawMapView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();
	CRect rect;
	GetClientRect(rect);
	CSize pagesize(100000000, 100000000);
	ReconstructFont();
// 	SetScrollSizes(MM_TEXT, pagesize, CSize(100, 100), CSize(10, 10));
	pagesize.cx -= (m_fScale - 1)*(rect.Width()-18);
	pagesize.cy -= (m_fScale - 1)*(rect.Height() - 18);
	SetScrollSizes(MM_TEXT, pagesize, CSize(m_fScale * 10, m_fScale * 10), CSize(m_fScale, m_fScale));

	SCROLLINFO ScrollInfo;
	BOOL bSuccess=GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = 50000000 - ScrollInfo.nPage / 2 * m_fScale;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_HORZ, &ScrollInfo, TRUE);
	}
	bSuccess = GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = 50000000 - ScrollInfo.nPage / 2 * m_fScale;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_VERT, &ScrollInfo, TRUE);
	}

	CClientDC dc(this);
	CreateDrawDC(&dc);
	rect.left = theApp.m_cParam.dSoftLimit[0][0] * 10000;
	rect.right = theApp.m_cParam.dSoftLimit[0][1] * 10000;
	rect.top = theApp.m_cParam.dSoftLimit[1][1] * 10000;
	rect.bottom = theApp.m_cParam.dSoftLimit[1][0] * 10000;
	SetTable(rect);
	m_hAccel = LoadAccelerators(AfxGetResourceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
}

// CDrawMapView 诊断

#ifdef _DEBUG
void CDrawMapView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CDrawMapView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CDABMDoc* CDrawMapView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDABMDoc)));
	return (CDABMDoc*)m_pDocument;
}
#endif //_DEBUG


// CDrawMapView 消息处理程序

void CDrawMapView::OnDestroy()
{
	// 析构时停用此项；这在
	// 使用拆分视图时非常重要 
	// deactivate the inplace active item on this view
	CScrollView::OnDestroy();
}

void CDrawMapView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	SCROLLINFO ScrollInfo;
	GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_TRACKPOS);
	if (nSBCode == SB_THUMBTRACK)
	{
		nPos = ScrollInfo.nTrackPos;
	}
	if (nSBCode == SB_THUMBPOSITION)
	{
		nPos = ScrollInfo.nPos;
	}

	CScrollView::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CDrawMapView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	SCROLLINFO ScrollInfo;
	GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
// 	TraceMsg(_T("nSBCode:%d;nPos:%d,OnVScroll: cbSize=%d;fMask=%d;nMin=%d;nMax=%d;nPage=%d;nPos=%d;nTrackPos=%d;\r\n"), nSBCode, nPos,
// 		ScrollInfo.cbSize, ScrollInfo.fMask, ScrollInfo.nMin, ScrollInfo.nMax, ScrollInfo.nPage, ScrollInfo.nPos, ScrollInfo.nTrackPos);
	if (nSBCode == SB_THUMBTRACK)
	{
		nPos = ScrollInfo.nTrackPos;
	}
	if (nSBCode == SB_THUMBPOSITION)
	{
		nPos = ScrollInfo.nPos;
	}

	CScrollView::OnVScroll(nSBCode, nPos, pScrollBar);
}

BOOL CDrawMapView::OnScrollBy(CSize sizeScroll, BOOL bDoScroll)
{
	// TODO:  在此添加专用代码和/或调用基类
	if (!CScrollView::OnScrollBy(sizeScroll, bDoScroll))
		return FALSE;
	// update the position of any in-place active item
	if (bDoScroll)
	{
		UserDraw();
// 		UpdateWindow();
	}
	return TRUE;
}


void CDrawMapView::GetDrawCenter()
{
	SCROLLINFO HScrollInfo = { 0 };
	SCROLLINFO VScrollInfo = { 0 };
	CRect rect;
	GetClientRect(rect);
	int nscale = m_fScale;
	BOOL bSuccess = GetScrollInfo(SB_HORZ, &HScrollInfo, SIF_ALL);
	if ((HScrollInfo.nPos + HScrollInfo.nPage*nscale ) > 100000000)
	{
		HScrollInfo.nPos = 100000000 - HScrollInfo.nPage*nscale;
		HScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_HORZ, &HScrollInfo, TRUE);
	}
	if (bSuccess)
		m_centerPt.x = (HScrollInfo.nPos  - 50000000);
	else
		m_centerPt.x = -rect.Width() / 2;

	bSuccess = GetScrollInfo(SB_VERT, &VScrollInfo, SIF_ALL);
	if ((VScrollInfo.nPos + VScrollInfo.nPage*nscale ) > 100000000)
	{
		VScrollInfo.nPos = 100000000 - VScrollInfo.nPage*nscale ;
		VScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_VERT, &VScrollInfo, TRUE);
	}
	if (bSuccess)
		m_centerPt.y = (50000000 - VScrollInfo.nPos);
	else
		m_centerPt.y = rect.Height() / 2;

}
void CDrawMapView::DrawGrid()
{
// 	CEjCADDoc* pDoc = GetDocument();
	CRect rc;
	CSize Viewsize = { m_DrawMemDC.GetDeviceCaps(HORZRES), m_DrawMemDC.GetDeviceCaps(VERTRES) };
	int cx, cy;
	cx = m_centerPt.x;
	cy = m_centerPt.y;
	CRect rect(cx, cy, cx + Viewsize.cx*m_fScale, cy - Viewsize.cy*m_fScale);

	// paint background
	m_DrawMemDC.FillSolidRect(rect, GhostWhite);
	// Center lines
	CPen penDash;
	penDash.CreatePen(PS_DASH, 1, DarkRed);
	CPen* pOldPen = m_DrawMemDC.SelectObject(&penDash);

	m_DrawMemDC.MoveTo(0,rect.bottom );
	m_DrawMemDC.LineTo(0, rect.top);
	m_DrawMemDC.MoveTo(rect.left, 0);
	m_DrawMemDC.LineTo(rect.right, 0);

	int nGap = 100 ;
	// Major unit lines
	CPen penDot;
	penDot.CreatePen(PS_DOT, 1, SoftGray);
	m_DrawMemDC.SelectObject(&penDot);
	if (m_fScale< 20)
	{
		for (int x = (rect.left / nGap) * nGap; x < rect.right; x += nGap)
		{
			if (x != 0)
			{
				m_DrawMemDC.MoveTo(x, rect.top);
				m_DrawMemDC.LineTo(x, rect.bottom);
			}
		}

		for (int y = rect.bottom / nGap * nGap; y < rect.top; y += nGap)
		{
			if (y != 0)
			{
				m_DrawMemDC.MoveTo(rect.left, y);
				m_DrawMemDC.LineTo(rect.right, y);
			}
		}
	}
	m_DrawMemDC.SelectObject(pOldPen);
	penDash.DeleteObject();
	penDot.DeleteObject();
}

void CDrawMapView::DrawTable(CDC* pDC)
{
	CPen penDash;
	CBrush* pOldBrush;
	penDash.CreatePen(PS_DASHDOTDOT, 1, DarkRed);
	pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	CPen* pOldPen = pDC->SelectObject(&penDash);
	pDC->Rectangle(m_TableRc);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
	penDash.DeleteObject();
}

void CDrawMapView::DrawRulers(CDC* pDC)
{
	pDC->SetWindowExt(1, -1);
	CPoint pt = pDC->GetWindowOrg();
	CString str;
	CSize text_size;
	std::vector<MySacle> scalelabel_X;
	std::vector<MySacle> scalelabel_Y;
	scalelabel_X.reserve(10);
	scalelabel_Y.reserve(10);
	CRect rectAxisX, rectAxisY, clienrc;
	GetClientRect(clienrc);
	rectAxisX.left = pt.x;
	rectAxisX.top = pt.y;
	rectAxisX.bottom = pt.y - 25;
	rectAxisX.right = pt.x + clienrc.Width();

	rectAxisY.left = pt.x;
	rectAxisY.top = pt.y;
	rectAxisY.bottom = pt.y - clienrc.Height();
	rectAxisY.right = pt.x + 25 ;

	CPen penSolid;
	penSolid.CreatePen(PS_SOLID, 1, DarkSlateGray);
	CPen* pOldPen = pDC->SelectObject(&penSolid);
	pDC->FillSolidRect(rectAxisX, FloralWhite);
	pDC->FillSolidRect(rectAxisY, FloralWhite);
	rectAxisX.left = rectAxisY.right;
	rectAxisY.top = rectAxisX.bottom;



	pDC->MoveTo(rectAxisX.right, rectAxisX.bottom);
	pDC->LineTo(rectAxisX.left, rectAxisX.bottom);
	pDC->LineTo(rectAxisY.right, rectAxisY.bottom);
	str.Format(_T("坐标：%.4f，%.4f"), m_dCurrentPt.x / 10000, m_dCurrentPt.y / 10000);
	pDC->TextOut(rectAxisY.right+10, rectAxisX.bottom- 10, str);
	int n = m_fScale*10;
	int nMark;
	nMark = (pt.x + int(25 * m_fScale));
	if ((nMark%n)&&nMark>0)
		nMark = nMark / n*n + n;//起始刻度值
	else
		nMark = nMark / n*n;
	for (int x = (nMark - pt.x) / m_fScale - 25; x < clienrc.Width() - 25; x += 10)
	{
		CPoint crd;
		crd.x = x + pt.x+25;
		crd.y = rectAxisX.bottom;
		pDC->MoveTo(crd);
		int nAct = (nMark + (x / 10)*n);
		if(nAct%(10*n))
			pDC->LineTo(crd.x, crd.y - rectAxisX.Height() / 4);
		else
		{
			MySacle ms;
			ms.nIndex = nAct / 10000.0;
			crd.y -= rectAxisX.Height() / 2;
			pDC->LineTo(crd);
			ms.x = crd.x;
			ms.y = crd.y;
			scalelabel_X.push_back(ms);
		}
	}
	nMark = (pt.y - int(25 * m_fScale));
	if ((nMark%n)&&nMark<0)
		nMark = nMark / n*n - n;//起始刻度值
	else
		nMark = nMark / n*n;
	for (int y = (pt.y-nMark)/m_fScale-25; y < clienrc.Height(); y += 10)
	{
		CPoint crd;
		crd.x = rectAxisY.right;
		crd.y = pt.y - y-25;
		pDC->MoveTo(crd);
		int nAct = (nMark - (y / 10)*n);
		if (nAct % (10*n))
			pDC->LineTo(crd.x - rectAxisY.Width() / 4, crd.y);
		else
		{
			MySacle ms;
			ms.nIndex = nAct / 10000.0;
			crd.x -= rectAxisY.Width() / 2;
			pDC->LineTo(crd);
			ms.x = crd.x;
			ms.y = crd.y;
			scalelabel_Y.push_back(ms);
		}
	}
	//X刻度标签
	CFont *pOldFont = pDC->SelectObject(&m_font[0]);
	for (int i = 0; i < int(scalelabel_X.size()); i++)
	{
		str.Format(_T("%.3f"), scalelabel_X.at(i).nIndex );
		text_size = pDC->GetTextExtent(str);

		pDC->TextOut(scalelabel_X.at(i).x - text_size.cx / 2, scalelabel_X.at(i).y + 12, str);
	}
	//Y刻度标签
	pDC->SelectObject(&m_font[1]);
	for (int i = 0; i < int(scalelabel_Y.size()); i++)
	{
		str.Format(_T("%.3f"), scalelabel_Y.at(i).nIndex);
		text_size = pDC->GetTextExtent(str);

		pDC->TextOut(scalelabel_Y.at(i).x - 12 , scalelabel_Y.at(i).y - text_size.cx / 2, str);
	}

 	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldFont);
	penSolid.DeleteObject();
}

void CDrawMapView::DrawMsg(CDC * pDC, CString info)
{
	if (pDC == NULL || info.IsEmpty())
		return;
	CPen NewPen(PS_SOLID, 1, RGB(255, 0, 0));
	CPen* oldPen = pDC->SelectObject(&NewPen);
	CFont *pOldFont = pDC->SelectObject(&m_font[0]);
	UINT nMode = pDC->SetBkMode(TRANSPARENT);

	pDC->SetTextColor(DarkOrange);
	CSize text_size1 = pDC->GetTextExtent(info);
	text_size1.cy += 2;
	CRect rc(POINT{ 20, 20 }, text_size1);
	pDC->DrawText(info, rc, DT_LEFT);
	pDC->SelectObject(pOldFont);
	pDC->SelectObject(oldPen);
	pDC->SetBkMode(nMode);

	NewPen.DeleteObject();
	return;
}

BOOL CDrawMapView::ReconstructFont()
{
	LOGFONT			lf;
	CFont* cf = GetFont();
	if (cf != NULL)
	{
		cf->GetObject(sizeof(lf), &lf);
	}
	else
	{
		GetObject(GetStockObject(SYSTEM_FONT), sizeof(lf), &lf);
	}
	_tcscpy_s(lf.lfFaceName, _T("Arial"));
	lf.lfHeight = 9;
	lf.lfWeight = FW_NORMAL;
	m_font[0].DeleteObject();
	BOOL bCreated = m_font[0].CreateFontIndirect(&lf);
	ASSERT(bCreated);
	lf.lfEscapement = lf.lfOrientation = 2700;
	m_font[1].DeleteObject();
	bCreated = m_font[1].CreateFontIndirect(&lf);
	return bCreated;
}

void CDrawMapView::ActClientToDoc(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(&point);
}

void CDrawMapView::ActClientToDoc(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.DPtoLP(rect);
// 	ASSERT(rect.left <= rect.right);
// 	ASSERT(rect.bottom <= rect.top);
}

void CDrawMapView::DocToActClient(CPoint& point)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(&point);
}

void CDrawMapView::DocToActClient(CRect& rect)
{
	CClientDC dc(this);
	OnPrepareDC(&dc, NULL);
	dc.LPtoDP(rect);
	rect.NormalizeRect();
}

void CDrawMapView::MemClientToDoc(CPoint& point)
{
	PrepareMemDC();
	m_DrawMemDC.DPtoLP(&point);
}

void CDrawMapView::MemClientToDoc(CRect& rect)
{
	PrepareMemDC();
	m_DrawMemDC.DPtoLP(rect);
}

void CDrawMapView::DocToMemClient(CPoint& point)
{
	PrepareMemDC();
	m_DrawMemDC.LPtoDP(&point);
}

void CDrawMapView::AdjustScalView()
{
	CRect wndrect;
	GetWindowRect(wndrect);
//	GetClientRect(wndrect);
	FLOAT fx(1);
	FLOAT fy(1);
	int nscale(1);
	int nWidth(0);
	int nHeight(0);
	CRect rc= m_TableRc;
//	MemClientToDoc(wndrect);
	fx = abs((FLOAT)rc.Width() /wndrect.Width() );
	fy = abs((FLOAT)rc.Height()/wndrect.Height() );
	nscale = fx > fy ? fx: fy;
	nscale += nscale / 5;

	if (nscale<1)
		nscale = 1;
	m_fScale = nscale;
	CDrawObj::SetDrawScale(m_fScale);
	OnButtonOrg();
}

void CDrawMapView::DocToMemClient(CRect& rect)
{
	PrepareMemDC();
	m_DrawMemDC.LPtoDP(rect);
	rect.NormalizeRect();
}

void CDrawMapView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO:  在此添加专用代码和/或调用基类
	CScrollView::OnPrepareDC(pDC, pInfo);

	return;
}

void CDrawMapView::PrepareMemDC()
{
	if (!m_bMemDC)
		return;
	m_DrawMemDC.SetMapMode(MM_ANISOTROPIC);
	m_DrawMemDC.SetViewportExt(1, 1);
	m_DrawMemDC.SetWindowExt(m_fScale, -m_fScale);
	// is in logical coordinates
	GetDrawCenter();
	int cx, cy;
	cx = m_centerPt.x;
	cy = m_centerPt.y;
	m_DrawMemDC.SetWindowOrg(cx, cy);

}
void CDrawMapView::UserDraw()
{
	if (!m_bMemDC)
		return;
	PrepareMemDC();
	DrawGrid();
	PostMessage(WM_USER_UPDATEUI, 0, 0);
}

void CDrawMapView::OnDraw(CDC* pDC)
{
	// TODO:  在此添加专用代码和/或调用基类
	CString str;
	CRect rect;
	GetClientRect(rect);
	if (m_bMemDC)
	{
		m_DrawMemDC.SetViewportOrg(0, 0);
		m_DrawMemDC.SetWindowOrg(0, 0);
		m_DrawMemDC.SetMapMode(MM_TEXT);
		CDC dc;
		CDC* pDrawDC = &m_DrawMemDC;
		CBitmap bitmap;
		CBitmap* pOldBitmap = 0;
		// draw to offscreen bitmap for fast looking repaints
		if (dc.CreateCompatibleDC(pDC))
		{
			if (bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height()))
			{

				pOldBitmap = dc.SelectObject(&bitmap);
				dc.BitBlt(0, 0, rect.Width(), rect.Height(),
					&m_DrawMemDC, 0, 0, SRCCOPY);
			}
			dc.SetMapMode(MM_ANISOTROPIC);
			dc.SetViewportExt(1, 1);
			dc.SetWindowExt(m_fScale, -m_fScale);
			dc.SetWindowOrg(m_centerPt.x, m_centerPt.y);
			dc.SetBrushOrg(rect.left % 8, rect.top % 8);
// 			dc.SetGraphicsMode(GM_ADVANCED);
			DrawTable(&dc);
			GetDocument()->Draw(&dc, this);
			DrawRulers(&dc);

			dc.SetViewportOrg(0, 0);
			dc.SetWindowOrg(0, 0);
			dc.SetMapMode(MM_TEXT);
			pDrawDC = &dc;
// 			TraceMsg(_T("OnDraw：%d,%d\r\n"), m_centerPt.x, m_centerPt.y);
		}

		ActClientToDoc(rect);
		pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(),
			pDrawDC, 0, 0, SRCCOPY);
		if (pDrawDC != &m_DrawMemDC)
			dc.SelectObject(pOldBitmap);
		dc.DeleteDC();
	}

}


BOOL CDrawMapView::OnEraseBkgnd(CDC* pDC)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	return TRUE;

	return CScrollView::OnEraseBkgnd(pDC);
}

BOOL CDrawMapView::CreateDrawDC(CDC* pDC)
{
	CPoint pt;
	if (!m_bMemDC)
	{
		if (m_DrawMemDC.CreateCompatibleDC(pDC))
		{
			CRect rect = { 0, 0, pDC->GetDeviceCaps(HORZRES), pDC->GetDeviceCaps(VERTRES) };
			if (m_bitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height()))
			{
				m_DrawMemDC.SetMapMode(MM_ANISOTROPIC);
				m_DrawMemDC.SetViewportExt(1, 1);
				m_DrawMemDC.SetWindowExt(1, -1);

				if (m_pOldBitmap)
				{
					m_pOldBitmap->DeleteObject();
					m_pOldBitmap = NULL;
				}
				m_pOldBitmap = m_DrawMemDC.SelectObject(&m_bitmap);
				m_DrawMemDC.SetBrushOrg(rect.left % 8, rect.top % 8);
				// paint background
				m_DrawMemDC.FillSolidRect(0, 0, rect.Width(), -rect.Height(), GhostWhite);
				m_bMemDC = TRUE;
			}
		}
	}
	return m_bMemDC;
}

LRESULT CDrawMapView::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	BOOL	bEnable = theApp.GetUserType() != 0 && !theApp.m_nCurrentRunMode;
	CRect rect;
	GetClientRect(rect);
	switch (wParam)
	{
	case 0:
	case 1:
	case 2:
	case 3:
		OnUpdate(NULL, wParam, (CObject*)lParam);
		break;
	case 4:
		break;
	default:break;
	}
	return 1;
}

// OLE 客户端支持和命令

BOOL CDrawMapView::IsSelected(const CObject* pDocItem) const
{
	// 如果所选内容只包括
	//  CDrawTestCntrItem 对象，则以下实现就足够了。若要处理其他选择机制，
	//  则应替换此处的实现

	// TODO:  实现对所选 OLE 客户端项进行测试的函数

	CDrawObj* pDrawObj = (CDrawObj*)pDocItem;
	return m_selection.Find(pDrawObj) != NULL;
}

// 以下命令处理程序提供了标准键盘
//  用户界面以取消就地编辑会话。  此处，
//  容器(而不是服务器)将导致停用
void CDrawMapView::OnCancelEditCntr()
{
	// escape also brings us back into select mode
	if(GetCapture()==this)
		ReleaseCapture();

	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnCancel();
	}

	CDrawTool::c_drawShape = selection;
}

// 在就地编辑一个对象时，容器需要对 OnSetFocus 和 OnSize 
//  进行特殊处理
void CDrawMapView::OnSetFocus(CWnd* pOldWnd)
{
	CScrollView::OnSetFocus(pOldWnd);
}

void CDrawMapView::OnSize(UINT nType, int cx, int cy)
{
	CScrollView::OnSize(nType, cx, cy);
	if (m_bMemDC)
	{
		AdjustScalView();
	}

	// TODO:  在此处添加消息处理程序代码
}

void CDrawMapView::OnActivateView(BOOL bActivate, CView* pActiveView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActiveView, pDeactiveView);

	// invalidate selections when active status changes
	if (m_bActive != bActivate)
	{
		if (bActivate)  // if becoming active update as if active
			m_bActive = bActivate;
		if (!m_selection.IsEmpty())
			OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
		m_bActive = bActivate;
	}

}

void CDrawMapView::InvalObj(CDrawObj* pObj)
{
	int i = 0, j=1;
	CRect rect[2] = {pObj->m_position,pObj->m_oldposition};
	if (rect[0] != rect[1])
	{
		pObj->m_oldposition = rect[0];
		j = 2;
	}
	for (int i = 0; i < j; i++)
	{
		DocToMemClient(rect[i]);
		if (1||m_bActive && IsSelected(pObj))
		{
			rect[i].left -= 50;
			rect[i].top -= 50;
			rect[i].right += 50;
			rect[i].bottom += 50;
		}
		rect[i].InflateRect(1, 1); // handles CDrawOleObj objects

		InvalidateRect(rect[i], FALSE);
	}
}

void CDrawMapView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
	switch (lHint)
	{
	case HINT_UPDATE_WINDOW:    // redraw entire window
		Invalidate(FALSE);
		break;

	case HINT_UPDATE_DRAWOBJ:   // a single object has changed
		InvalObj((CDrawObj*)pHint);
		break;

	case HINT_UPDATE_SELECTION: // an entire selection has changed
	{
		CDrawObjList* pList = pHint != NULL ?
			(CDrawObjList*)pHint : &m_selection;
		POSITION pos = pList->GetHeadPosition();
		while (pos != NULL)
			InvalObj(pList->GetNext(pos));
	}
	break;

	case HINT_DELETE_SELECTION: // an entire selection has been removed
		if (pHint != &m_selection)
		{
			CDrawObjList* pList = (CDrawObjList*)pHint;
			POSITION pos = pList->GetHeadPosition();
			while (pos != NULL)
			{
				CDrawObj* pObj = pList->GetNext(pos);
				InvalObj(pObj);
				Remove(pObj);   // remove it from this view's selection
			}
		}
		break;

	break;

	default:
		ASSERT(FALSE);
		break;
	}
}


void CDrawMapView::Remove(CDrawObj* pObj)
{
	POSITION pos = m_selection.Find(pObj);
	if (pos != NULL)
	{
		m_selection.RemoveAt(pos);
	}
}


void CDrawMapView::PasteNative(COleDataObject& dataObject)
{
	// get file refering to clipboard data
	CFile* pFile = dataObject.GetFileData(m_cfDraw);
	if (pFile == NULL)
		return;

	// connect the file to the archive
	CArchive ar(pFile, CArchive::load);
	TRY
	{
		ar.m_pDocument = GetDocument(); // set back-pointer in archive

		// read the selection
		m_selection.Serialize(ar);
	}
		CATCH_ALL(e)
	{
		ar.Close();
		delete pFile;
		THROW_LAST();
	}
	END_CATCH_ALL

		ar.Close();
	delete pFile;
}

CRect CDrawMapView::GetInitialPosition()
{
	CRect rect(10, 10, 10, 10);
	MemClientToDoc(rect);
	return rect;
}

void CDrawMapView::Select(CDrawObj* pObj, BOOL bAdd)
{
	if (!bAdd)
	{
		if (m_selection.GetCount())
		{
			OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
			m_selection.RemoveAll();
		}
	}

	if (pObj == NULL || IsSelected(pObj))
		return;

	m_selection.AddTail(pObj);
	InvalObj(pObj);
}

void CDrawMapView::SelectIndex(UINT nindex, BOOL bAdd /*= FALSE*/)
{
	UINT i = 0;
	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION pos = pObList->GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj=pObList->GetNext(pos);
		if (nindex == i)
		{
			m_bActive=TRUE;
			Select(pObj, bAdd);
			break;
		}
		i++;
	}
}

// rect is in device coordinates
void CDrawMapView::SelectWithinRect(CRect rect, BOOL bAdd)
{
	if (!bAdd)
		Select(NULL);

	MemClientToDoc(rect);
	if (!GetDocument())
	{
		return;
	}

	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION posObj = pObList->GetHeadPosition();
	while (posObj != NULL)
	{
		CDrawObj* pObj = pObList->GetNext(posObj);
		if (pObj->Intersects(rect,2))
			Select(pObj, TRUE);
	}
}

BOOL CDrawMapView::UpdateActiveItem(BYTE bSelect)
{
	TrackPoint mp;
	CPoint pt = { 0 };
	ZeroMemory(&mp,sizeof(mp));
	CDrawObjList* pObList;
	if (bSelect)
		pObList = &m_selection;
	else
		pObList = GetDocument()->GetObjects();
	POSITION pos = pObList->GetHeadPosition();
	while (pos != NULL)
	{
		VisionGrp vg;
		ZeroMemory(&vg,sizeof(vg));
		CDrawObj* pObj = pObList->GetNext(pos);
		if (pObj->GetDisabled())
			continue;
		pObj->GetCenterOfGravityPoint(pt);
		switch (pObj->GetObjType())
		{
		case DRAWTYPE_BASE:
			if (pObj->m_extData.RefMark)
			{
			}
			break;
		case DRAWTYPE_REF:
			mp.EndPoint[0] = pt.x / 10000.0;
			mp.EndPoint[1] = pt.y / 10000.0;
			mp.EndPoint[2] = pObj->m_extData.dZ+theApp.m_cParam.m_PrjCfg.dZPosition[2];
			if (pObj->m_extData.RefMark)
			{
			}
			break;
		case DRAWTYPE_TARGET:
		{	
			CTrackLine tl = {0};
			switch (pObj->GetShapeType()) {
			case CDrawObj::Shape_Point:
				break;
			case CDrawObj::Shape_LinePoly:
			case CDrawObj::Shape_Line:
			case CDrawObj::Shape_LineArrow:

			default:
				break;
			}
		}
			break;
		}
	}
	return TRUE;
}

void CDrawMapView::Deselect(CDrawObj* pObj)
{
	POSITION pos = m_selection.Find(pObj);
	if (pos != NULL)
	{
		InvalObj(pObj);
		m_selection.RemoveAt(pos);
	}
}

void CDrawMapView::CloneSelection()
{
	POSITION pos = m_selection.GetHeadPosition();
	int ncount = 0;
	CDrawObjList _selection;
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (pObj->m_hContainer)
		{
			// copies object and adds it to the document
			_selection.AddTail(pObj->Clone(pObj->m_hContainer));
			ncount++;
		}
	}
	for (; _selection.IsEmpty()==0;)
	{
		m_selection.RemoveHead();
		Select(_selection.RemoveHead(), TRUE);
	}
}

CDrawObj* CDrawMapView::ObjectAtClient(const CPoint& point, CSize size)
{
	CRect rc;
	rc.left = point.x - size.cx;
	rc.right = point.x + size.cx;
	rc.top = point.y - size.cy;
	rc.bottom = point.y + size.cy;
	MemClientToDoc(rc);
	return GetDocument()->ObjectAt(rc);
}

void CDrawMapView::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ((!m_bActive) )
		return;
	SetCapture();
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnLButtonDown(this, nFlags, point);
	}
}

void CDrawMapView::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ((!m_bActive) )
		return;
	ReleaseCapture();
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnLButtonUp(this, nFlags, point);
}

void CDrawMapView::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	SetCapture();
	CScrollView::OnRButtonDown(nFlags, point);
	m_bRmouseActive = TRUE;
	m_RdPt = point;
	m_RdPt2 = point;
	MemClientToDoc(m_RdPt);
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnRButtonDown(this, nFlags, point);

}

void CDrawMapView::OnRButtonUp(UINT  nFlags , CPoint point)
{
	ReleaseCapture();
	CScrollView::OnRButtonUp(nFlags, point);
	m_bRmouseActive = FALSE;
	if (m_bIsRDrag==0)
	{
		ClientToScreen(&point);
		OnContextMenu(this, point);
	}
	else
		m_bIsRDrag = 0;
}

void CDrawMapView::OnMouseMove(UINT nFlags, CPoint point)
{
	CScrollView::OnMouseMove(nFlags, point); 
	if (!m_bActive)
		return;

	if (m_bRmouseActive&&point!= m_RdPt2)
		m_bIsRDrag = TRUE;
	if (theApp.GetUserType()&&!theApp.m_nCurrentRunMode)
	{
		CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
		if (pTool != NULL)
			pTool->OnMouseMove(this, nFlags, point);
	}
	// 	TraceMsg(_T("客户区域坐标值：%d，%d\r\n"), point.x, point.y);
	MemClientToDoc(point);
	m_dCurrentPt.x = point.x;
	m_dCurrentPt.y = point.y;
// 	::PostMessage(AfxGetMainWnd()->GetSafeHwnd(), WM_USER_UPDATEUI, 1, 0);?
	if (m_bRmouseActive)
	{
		CSize sz=m_RdPt-point;
		SCROLLINFO ScrollInfo;
		int nscale = m_fScale;
		BOOL bSuccess = GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_ALL);
		if (bSuccess)
		{
			ScrollInfo.nPos += sz.cx;
			if ((ScrollInfo.nPos + int(ScrollInfo.nPage)) > ScrollInfo.nMax)
				ScrollInfo.nPos = ScrollInfo.nMax - ScrollInfo.nPage;
			else if (ScrollInfo.nPos < 0)
				ScrollInfo.nPos = 0;
			ScrollInfo.fMask = SIF_POS;
			SetScrollInfo(SB_HORZ, &ScrollInfo, TRUE);
		}
		bSuccess = GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
		if (bSuccess)
		{
			ScrollInfo.nPos -= sz.cy;
			if ((ScrollInfo.nPos + int(ScrollInfo.nPage)) > ScrollInfo.nMax)
				ScrollInfo.nPos = ScrollInfo.nMax - ScrollInfo.nPage;
			else if (ScrollInfo.nPos < 0)
				ScrollInfo.nPos = 0;
			ScrollInfo.fMask = SIF_POS;
			SetScrollInfo(SB_VERT, &ScrollInfo, TRUE);
		}
		UserDraw();

	}
	else
		Invalidate();
}

BOOL CDrawMapView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值

	static UINT nFactor[3] = { 1, 2, 5 };
	int noldscale = m_fScale;
	int nscale = 1;
	UINT nbase = 0;
	if (noldscale > 9999)
		nbase =12 + noldscale / 10000 / 2;
	else if (noldscale > 999)
		nbase = 9 + noldscale / 1000 / 2;
	else if (noldscale > 99)
		nbase =  6 + noldscale / 100 / 2;
	else  if (noldscale > 9)
		nbase = 3 + noldscale / 10 / 2;
	else
		nbase = noldscale % 10 / 2;

	// 	TraceMsg(_T("CDrawMapView::OnMouseWheel:%d ,%d,%d,%d\r\n"), nFlags, zDelta, pt.x, pt.y);
	if (zDelta > 0)
	{
		if (noldscale < 9999)
		{
			nbase++;
			nscale = pow(10, nbase / 3)*nFactor[nbase % 3];
		}
		else
			nscale = 10000;
	}
	else{
		if (noldscale >1)
		{
			nbase--;
			nscale = pow(10, nbase / 3)*nFactor[nbase % 3];
		}
	}
	if (!(nscale^noldscale))
		return 1;
	ScreenToClient(&pt);
	SCROLLINFO ScrollInfo = { 0 };
	CSize pagesize;
	if (!GetDocument())
	{
		return 1;
	}
	pagesize = GetDocument()->GetSize();

	BOOL bSuccess = GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_ALL);
	if (bSuccess&&ScrollInfo.nPos)
	{
		ScrollInfo.nPos -= (nscale - m_fScale)*pt.x;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_HORZ, &ScrollInfo, TRUE);
		pagesize.cx -= (nscale-1)*ScrollInfo.nPage;
	}
	bSuccess = GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
	if (bSuccess&&ScrollInfo.nPos)
	{
		ScrollInfo.nPos -= (nscale - m_fScale)*pt.y;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_VERT, &ScrollInfo, TRUE);
		pagesize.cy -= (nscale-1)*ScrollInfo.nPage;
		SetScrollSizes(MM_TEXT, pagesize, CSize(nscale*10, nscale*10), CSize(nscale, nscale));
	}

	m_fScale = nscale;
	CDrawObj::SetDrawScale(m_fScale);
	UserDraw();
	::PostMessage(AfxGetMainWnd()->GetSafeHwnd(), WM_USER_UPDATEUI, 0, 0);
// 	TraceMsg(_T("窗口区域坐标值：%d，%d\r\n"), pt.x, pt.y);
	MemClientToDoc(pt);
	m_dCurrentPt.x = pt.x;
	m_dCurrentPt.y = pt.y;

// 	::PostMessage(AfxGetMainWnd()->GetSafeHwnd(), WM_USER_UPDATEUI, 1, 0);?
	return 1;
}

void CDrawMapView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if (!m_bActive)
		return;
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
		pTool->OnLButtonDblClk(this, nFlags, point);
}

void CDrawMapView::OnUpdateDrawEllipse(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == ellipse);
}

void CDrawMapView::OnUpdateDrawLine(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == line);
}

void CDrawMapView::OnUpdateDrawRect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == rect);
}

void CDrawMapView::OnUpdateDrawRoundRect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == roundRect);
}

void CDrawMapView::OnUpdateDrawSelect(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == selection);
}

void CDrawMapView::OnEditSelectAll()
{
	if (!GetDocument())
	{
		return;
	}
	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION pos = pObList->GetHeadPosition();
	while (pos != NULL)
		Select(pObList->GetNext(pos), TRUE);
}

void CDrawMapView::OnUpdateEditSelectAll(CCmdUI* pCmdUI)
{
	if (!GetDocument())
	{
		return;
	}
	pCmdUI->Enable(GetDocument()->GetObjects()->GetCount() != 0);
}

void CDrawMapView::OnEditClear()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
		// update all the views before the selection goes away
	GetDocument()->UpdateAllViews(NULL, HINT_DELETE_SELECTION, &m_selection);
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);

	// now remove the selection from the document
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
		CDrawObj* pObj = m_selection.GetNext(pos);
		if (GetDocument())
			GetDocument()->Remove(pObj);
		pObj->Remove();

	}
	//Cleanup Tool members such as CPolyTool::m_pDrawObj, that should be NULL at this point.
	CDrawTool* pTool = CDrawTool::FindTool(CDrawTool::c_drawShape);
	if (pTool != NULL)
	{
		pTool->OnCancel();
	}
	m_selection.RemoveAll();
}

void CDrawMapView::OnUpdateAnySelect(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(theApp.GetUserType() && !m_selection.IsEmpty() && !theApp.m_nCurrentRunMode);
}

void CDrawMapView::OnUpdateDrawPolygon(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio((CDrawTool::c_drawShape&0xff) == poly);
}

void CDrawMapView::OnEditCopy()
{
	ASSERT_VALID(this);
	ASSERT(m_cfDraw != NULL);
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;

	// Create a shared file and associate a CArchive with it
	CSharedFile file;
	CArchive ar(&file, CArchive::store);

	// Serialize selected objects to the archive
	m_selection.Serialize(ar);
	ar.Close();

	COleDataSource* pDataSource = NULL;
	TRY
	{
		pDataSource = new COleDataSource;
		// put on local format instead of or in addation to
		pDataSource->CacheGlobalData(m_cfDraw, file.Detach());
		pDataSource->SetClipboard();

	}
	CATCH_ALL(e)
	{
		delete pDataSource;
		THROW_LAST();
	}
	END_CATCH_ALL
}

void CDrawMapView::OnUpdateEditCopy(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(theApp.GetUserType() && !m_selection.IsEmpty() && !theApp.m_nCurrentRunMode);
}

void CDrawMapView::OnEditCut()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	OnEditCopy();
	OnEditClear();
}

void CDrawMapView::OnUpdateEditCut(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(theApp.GetUserType()&&!m_selection.IsEmpty() && !theApp.m_nCurrentRunMode);
}

void CDrawMapView::OnUpdateUndo(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(theApp.GetUserType() && GetDocument()->IsUndoEnable() && !theApp.m_nCurrentRunMode);
}

void CDrawMapView::OnUpdateRedo(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(theApp.GetUserType() && GetDocument()->IsRedoEnable() && !theApp.m_nCurrentRunMode);
}

void CDrawMapView::OnEditPaste()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return;
	COleDataObject dataObject;
	dataObject.AttachClipboard();
	if (!dataObject.IsDataAvailable(m_cfDraw))
		return;
	// invalidate current selection since it will be deselected
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
	m_selection.RemoveAll();
	PasteNative(dataObject);
	MoveBufObjToPos(CPoint(m_dCurrentPt.x,m_dCurrentPt.y));
	// now add all items in m_selection to document
	POSITION pos = m_selection.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = m_selection.GetNext(pos);
		GetDocument()->Add(pObj);
	}

	GetDocument()->SetModifiedFlag();

	// invalidate new pasted stuff
	GetDocument()->UpdateAllViews(NULL, HINT_UPDATE_SELECTION, &m_selection);
}

void CDrawMapView::OnUpdateEditPaste(CCmdUI* pCmdUI)
{
	// determine if private or standard OLE formats are on the clipboard
	COleDataObject dataObject;
	BOOL bEnable = theApp.GetUserType() && dataObject.AttachClipboard() && dataObject.IsDataAvailable(m_cfDraw) && !theApp.m_nCurrentRunMode;

	// enable command based on availability
	pCmdUI->Enable(bEnable);
}

void CDrawMapView::OnEditProperties()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (m_selection.GetCount() == 1 && CDrawTool::c_drawShape == selection)
	{
		CDrawObj* pold = m_selection.GetHead();
		CDrawObj* pnew = pold->Clone();
		CObjPropertyDlg dlg(pnew, theApp.GetUserType());
		if (dlg.DoModal() == IDOK&&dlg.IsModified())
		{
			int i = GetDocument()->GetObjIndex(pold);
			if (i >= 0)
			{
// 				std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionChange,i , pold->Clone());
// 				GetDocument()->AddUndoable(p);
// 				std::shared_ptr<CUndoActionData> p2 = CUndoActionData::CreateData(ActionChange, i, pnew->Clone());
// 				GetDocument()->AddUndoable(p2);
				pold->AddCheckPoint(ActionChange, {i,i});
// 				pnew->AddCheckPoint(ActionChange, { i, i });
			}
			pold->Set(pnew);
			InvalObj(pold);
		}
		pnew->Remove();
	}
}

void CDrawMapView::OnUpdateEditProperties(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_selection.GetCount() == 1 &&
		CDrawTool::c_drawShape == selection);
}

void CDrawMapView::OnPopMoveto()
{
	// TODO: 在此添加命令处理程序代码
	if (m_selection.GetCount() != 1)
		return;
	CDrawObj* pObj = m_selection.GetHead();
	std::vector<TrackPoint> list_pt;
	list_pt.reserve(2);
	TrackPoint tempPoint;
	ZeroMemory(&tempPoint, sizeof(TrackPoint));
	theApp.m_GgMotion.RuninConfig(0, 3, 0, 1, 2);

	if (theApp.m_cParam.bSafetyHeight)
	{
		if (theApp.m_GgMotion.m_dAxisCurPos[2] > theApp.m_cParam.m_PrjCfg.dZPosition[1])//须走安全高度
		{
			tempPoint.EndPoint[0] = theApp.m_GgMotion.m_dAxisCurPos[0];
			tempPoint.EndPoint[1] = theApp.m_GgMotion.m_dAxisCurPos[1];
			tempPoint.EndPoint[2] = theApp.m_cParam.m_PrjCfg.dZPosition[1];
			list_pt.push_back(tempPoint);
		}
	}
	if (pObj->GetObjType() == DRAWTYPE_REF)
	{
		tempPoint.EndPoint[0] = pObj->m_position.CenterPoint().x / 10000.0 + theApp.m_cParam.dCCDOffset[0];
		tempPoint.EndPoint[1] = pObj->m_position.CenterPoint().y / 10000.0 + theApp.m_cParam.dCCDOffset[1];
		tempPoint.EndPoint[2] = pObj->m_extData.dZ + theApp.m_cParam.m_PrjCfg.dZPosition[2];
	}
	else
	{
		tempPoint.EndPoint[0] = pObj->m_position.CenterPoint().x / 10000.0;
		tempPoint.EndPoint[1] = pObj->m_position.CenterPoint().y / 10000.0;
		tempPoint.EndPoint[2] = pObj->m_extData.dZ + theApp.m_cParam.m_PrjCfg.dZPosition[1];
	}
	list_pt.push_back(tempPoint);
	theApp.AddedPointMove(0,list_pt, TRUE);
}

void CDrawMapView::OnUpdatePopMoveto(CCmdUI *pCmdUI)
{
	// TODO: 在此添加命令更新用户界面处理程序代码
	pCmdUI->Enable(m_selection.GetCount() == 1 &&
		theApp.GetUserType()&&!theApp.m_nCurrentRunMode&&theApp.m_nIsHomeEnd&0x01);
}

/////////////////////////////////////////////////////////////////////////////
// new
// support for drag/drop

int CDrawMapView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CScrollView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// register drop target
	if (m_dropTarget.Register(this))
		return 0;
	else
		return -1;
}

BOOL CDrawMapView::GetObjectInfo(COleDataObject* pDataObject,
	CSize* pSize, CSize* pOffset)
{
	ENSURE(pSize != NULL);

	// get object descriptor data
	HGLOBAL hObjDesc = pDataObject->GetGlobalData(m_cfDrawObjectFile);
	if (hObjDesc == NULL)
	{
		if (pOffset != NULL)
			*pOffset = CSize(0, 0); // fill in defaults instead
		*pSize = CSize(0, 0);
		return FALSE;
	}
	ASSERT(hObjDesc != NULL);

	// otherwise, got CF_OBJECTDESCRIPTOR ok.  Lock it down and extract size.
	LPOBJECTDESCRIPTOR pObjDesc = (LPOBJECTDESCRIPTOR)GlobalLock(hObjDesc);
	ENSURE(pObjDesc != NULL);
	pSize->cx = (int)pObjDesc->sizel.cx;
	pSize->cy = (int)pObjDesc->sizel.cy;
	if (pOffset != NULL)
	{
		pOffset->cx = (int)pObjDesc->pointl.x;
		pOffset->cy = (int)pObjDesc->pointl.y;
	}
	GlobalUnlock(hObjDesc);
	GlobalFree(hObjDesc);

	// successfully retrieved pSize & pOffset info
	return TRUE;
}

DROPEFFECT CDrawMapView::OnDragEnter(COleDataObject* pDataObject,
	DWORD grfKeyState, CPoint point)
{
	ASSERT(m_prevDropEffect == DROPEFFECT_NONE);
	m_bDragDataAcceptable = FALSE;
	if (!COleClientItem::CanCreateFromData(pDataObject))
		return DROPEFFECT_NONE;

	m_bDragDataAcceptable = TRUE;
	GetObjectInfo(pDataObject, &m_dragSize, &m_dragOffset);
	CClientDC dc(NULL);
	dc.HIMETRICtoDP(&m_dragSize);
	dc.HIMETRICtoDP(&m_dragOffset);

	return OnDragOver(pDataObject, grfKeyState, point);
}

DROPEFFECT CDrawMapView::OnDragOver(COleDataObject*,
	DWORD grfKeyState, CPoint point)
{
	if (m_bDragDataAcceptable == FALSE)
		return DROPEFFECT_NONE;

	point -= m_dragOffset;  // adjust target rect by original cursor offset

	// check for point outside logical area -- i.e. in hatched region
	// GetTotalSize() returns the size passed to SetScrollSizes
	CRect rectScroll(CPoint(0, 0), GetTotalSize());

	CRect rectItem(point, m_dragSize);
	rectItem.OffsetRect(GetDeviceScrollPosition());

	DROPEFFECT de = DROPEFFECT_NONE;
	CRect rectTemp;
	if (rectTemp.IntersectRect(rectScroll, rectItem))
	{
		// check for force link
		if ((grfKeyState & (MK_CONTROL | MK_SHIFT)) == (MK_CONTROL | MK_SHIFT))
			de = DROPEFFECT_NONE; // DRAWCLI isn't a linking container
		// check for force copy
		else if ((grfKeyState & MK_CONTROL) == MK_CONTROL)
			de = DROPEFFECT_COPY;
		// check for force move
		else if ((grfKeyState & MK_ALT) == MK_ALT)
			de = DROPEFFECT_MOVE;
		// default -- recommended action is move
		else
			de = DROPEFFECT_MOVE;
	}

	if (point == m_dragPoint)
		return de;

	// otherwise, cursor has moved -- need to update the drag feedback
	CClientDC dc(this);
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		// erase previous focus rect
		dc.DrawFocusRect(CRect(m_dragPoint, m_dragSize));
	}
	m_prevDropEffect = de;
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		m_dragPoint = point;
		dc.DrawFocusRect(CRect(point, m_dragSize));
	}
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	return de;
}

BOOL CDrawMapView::OnDrop(COleDataObject* pDataObject,
	DROPEFFECT /*dropEffect*/, CPoint point)
{
	ASSERT_VALID(this);

	// clean up focus rect
	OnDragLeave();

	// offset point as appropriate for dragging
	GetObjectInfo(pDataObject, &m_dragSize, &m_dragOffset);
	CClientDC dc(NULL);
	dc.HIMETRICtoDP(&m_dragSize);
	dc.HIMETRICtoDP(&m_dragOffset);
	point -= m_dragOffset;

	// invalidate current selection since it will be deselected
	OnUpdate(NULL, HINT_UPDATE_SELECTION, NULL);
	m_selection.RemoveAll();
	// update the document and views
	GetDocument()->SetModifiedFlag();
	GetDocument()->UpdateAllViews(NULL, 0, NULL);      // including this view

	return TRUE;
}

void CDrawMapView::OnDragLeave()
{
	CClientDC dc(this);
	if (m_prevDropEffect != DROPEFFECT_NONE)
	{
		dc.DrawFocusRect(CRect(m_dragPoint, m_dragSize)); // erase previous focus rect
		m_prevDropEffect = DROPEFFECT_NONE;
	}
}

void CDrawMapView::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	// make sure window is active
	GetParentFrame()->ActivateFrame();
	CSize size;
	size.cx =10*(m_fScale);
	size.cy = 10 * (m_fScale);
	CPoint local = point;
	ScreenToClient(&local);
	MemClientToDoc(local);

	CDrawObj* pObj(NULL);
	if (!GetDocument())
	{
		return;
	}
	pObj = GetDocument()->ObjectAt(local,size);
	if (pObj != NULL)
	{
		if (!IsSelected(pObj))
			Select(pObj, FALSE);          // reselect item if appropriate
		UpdateWindow();

	}
//	else
//		return;
	CMenu menu;
	if (menu.LoadMenu(IDR_CONTEXT_PRODUCT))
	{
		CMenu* pPopup = menu.GetSubMenu(0);
		ENSURE(pPopup != NULL);

		pPopup->TrackPopupMenu(TPM_RIGHTBUTTON | TPM_LEFTALIGN,
			point.x, point.y,
			AfxGetMainWnd()); // route commands through main window
	}
}

void CDrawMapView::OnButtonSelect()
{
	// TODO:  在此添加命令处理程序代码
	CDrawTool::c_drawShape = selection;
}


void CDrawMapView::OnButtonDrawLine()
{
	// TODO:  在此添加命令处理程序代码
	CDrawTool::c_drawShape = DrawShape((m_currentType << 8) | line);
}

void CDrawMapView::OnButtonDrawRect()
{
	// TODO:  在此添加命令处理程序代码
	CDrawTool::c_drawShape = DrawShape((m_currentType << 8) | rect);
}

void CDrawMapView::OnButtonDrawEllipse()
{
	// TODO:  在此添加命令处理程序代码
	CDrawTool::c_drawShape = DrawShape((m_currentType << 8) | ellipse);

}

void CDrawMapView::OnButtonDrawPolygon()
{
	// TODO:  在此添加命令处理程序代码
	CDrawTool::c_drawShape = DrawShape((m_currentType << 8) | poly);
}

void CDrawMapView::OnButtonMoveForward()
{
	// TODO:  在此添加命令处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (m_selection.IsEmpty()||!GetDocument())
	{
		return;
	}
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = GetDocument()->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetTailPosition())
	{
		COrderData od;
		od.nBefore = GetDocument()->GetObjIndex(pObj);
		od.nAfter = od.nBefore + 1;
		std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionSort, od, NULL);
		GetDocument()->AddUndoable(p);
		POSITION posNext = pos;
		pObjects->GetNext(posNext);
		pObjects->RemoveAt(pos);
		pObjects->InsertAfter(posNext, pObj);
		InvalObj(pObj);
	}
}

void CDrawMapView::OnButtonMoveBackward()
{
	// TODO:  在此添加命令处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (m_selection.IsEmpty()||!GetDocument())
	{
		return;
	}
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = GetDocument()->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetHeadPosition())
	{
		COrderData od;
		od.nBefore = GetDocument()->GetObjIndex(pObj);
		od.nAfter = od.nBefore-1;
		std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionSort, od, NULL);
		GetDocument()->AddUndoable(p);
		POSITION posPrev = pos;
		pObjects->GetPrev(posPrev);
		pObjects->RemoveAt(pos);
		pObjects->InsertBefore(posPrev, pObj);
		InvalObj(pObj);
	}
}

void CDrawMapView::OnButtonMoveToFront()
{
	// TODO:  在此添加命令处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (m_selection.IsEmpty() || !GetDocument())
	{
		return;
	}
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = GetDocument()->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetTailPosition())
	{
		COrderData od;
		od.nBefore = GetDocument()->GetObjIndex(pObj);
		od.nAfter = pObjects->GetCount() - 1;
		std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionSort, od, NULL);
		GetDocument()->AddUndoable(p);
		pObjects->RemoveAt(pos);
		pObjects->AddTail(pObj);
		InvalObj(pObj);
	}
}

void CDrawMapView::OnButtonMoveToBack()
{
	// TODO:  在此添加命令处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	if (m_selection.IsEmpty() || !GetDocument())
	{
		return;
	}
	CDrawObj* pObj = m_selection.GetHead();
	CDrawObjList* pObjects = GetDocument()->GetObjects();
	POSITION pos = pObjects->Find(pObj);
	ASSERT(pos != NULL);
	if (pos != pObjects->GetHeadPosition())
	{
		COrderData od;
		od.nBefore = GetDocument()->GetObjIndex(pObj);
		od.nAfter = 0;
		std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActionSort, od, NULL);
		GetDocument()->AddUndoable(p);
		pObjects->RemoveAt(pos);
		pObjects->AddHead(pObj);
		InvalObj(pObj);
	}
}

void CDrawMapView::OnButtonOrg()
{
	// TODO:  在此添加命令处理程序代码
	SCROLLINFO ScrollInfo;
	int nscale = m_fScale;
	BOOL bSuccess = GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = 50000000 - ScrollInfo.nPage/2*nscale;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_HORZ, &ScrollInfo, TRUE);
	}
	bSuccess = GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = 50000000 - ScrollInfo.nPage / 2 * nscale;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_VERT, &ScrollInfo, TRUE);
	}
	UserDraw();
}

void CDrawMapView::UpdateObjColor()
{
	CDrawObjList* pObList = GetDocument()->GetObjects();
	POSITION pos = pObList->GetHeadPosition();
	COLORREF color;
	while (pos != NULL)
	{
		CDrawObj* pObj = pObList->GetNext(pos);
		if ((pObj->GetObjType()==DRAWTYPE_TARGET)&&(pObj->m_extData.Pen_No<64))
		{
			if(pObj->GetShapeType()== CDrawObj::Shape_Point)
				pObj->SetFillColor(0);
			pObj->SetLineColor(0);
		}
	}
}

void CDrawMapView::UpdateObjProps()
{
	if (m_selection.GetCount() == 1 && CDrawTool::c_drawShape == selection)
	{
		CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
		::PostMessage(pFrame->GetSafeHwnd(), WM_USER_UPDATEUI, 2, (LPARAM)m_selection.GetHead());
	}
}

void CDrawMapView::OnClose()
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
		CScrollView::OnClose();
}

void CDrawMapView::ViewObjCenter(BOOL bAll)
{
	CDrawObjList* pObList = NULL;
	POSITION pos;
	CRect rc;
	rc.SetRectEmpty();
	if (m_selection.GetCount()==0||bAll)
	{
		pObList = GetDocument()->GetObjects();
	} 
	else
	{
		pObList=&m_selection;
	}
	if (pObList->GetCount() == 0)
		return;
	pos = pObList->GetHeadPosition();
	while (pos != NULL)
	{
		CDrawObj* pObj = pObList->GetNext(pos);
		if (rc.Width()==0&& rc.Height() == 0)
		{
			rc = pObj->m_position;
		}
		else
		{
			rc.left = min(pObj->m_position.left, rc.left);
			rc.right = max(pObj->m_position.right, rc.right);
			rc.top = max(pObj->m_position.top, rc.top);
			rc.bottom = min(pObj->m_position.bottom, rc.bottom);
		}
	}
	CRect wndrect;
	GetClientRect(wndrect);
	FLOAT fx(1);
	FLOAT fy(1);
	int nscale(1);
	fx = abs((FLOAT)rc.Width() / wndrect.Width());
	fy = abs((FLOAT)rc.Height() / wndrect.Height());
	nscale = fx > fy ? fx : fy;
	nscale += nscale / 5;

	SCROLLINFO ScrollInfo;
	if(nscale<1)
		nscale = 1;
	m_fScale = nscale;
	BOOL bSuccess = GetScrollInfo(SB_HORZ, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = rc.CenterPoint().x+50000000 - ScrollInfo.nPage / 2 * nscale;
		if ((ScrollInfo.nPos + int(ScrollInfo.nPage)) > ScrollInfo.nMax)
			ScrollInfo.nPos = ScrollInfo.nMax - ScrollInfo.nPage;
		else if (ScrollInfo.nPos < 0)
			ScrollInfo.nPos = 0;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_HORZ, &ScrollInfo, TRUE);
	}
	bSuccess = GetScrollInfo(SB_VERT, &ScrollInfo, SIF_ALL);
	if (bSuccess)
	{
		ScrollInfo.nPos = 50000000-rc.CenterPoint().y - ScrollInfo.nPage / 2 * nscale;
		if ((ScrollInfo.nPos + int(ScrollInfo.nPage)) > ScrollInfo.nMax)
			ScrollInfo.nPos = ScrollInfo.nMax - ScrollInfo.nPage;
		else if (ScrollInfo.nPos < 0)
			ScrollInfo.nPos = 0;
		ScrollInfo.fMask = SIF_POS;
		SetScrollInfo(SB_VERT, &ScrollInfo, TRUE);
	}
	 CDrawObj::SetDrawScale(m_fScale);
	UserDraw();
}

void CDrawMapView::MoveObjToOrg()
{
	CRect rc;
	rc.SetRectEmpty();
	CDrawObjList* pObList=NULL;
	POSITION pos;
	int nindex(0);
	if (m_selection.GetCount() == 0 )
	{
		pObList = GetDocument()->GetObjects();
	}
	else
	{
		pObList = &m_selection;
	}
	if (pObList->GetCount() == 0)
		return;
	pos = pObList->GetHeadPosition();
	if (pObList->GetCount() == 1)
	{
		CDrawObj* pObj = pObList->GetNext(pos);
		CRect position = pObj->m_position;
		CPoint pt(0,0);

		nindex = GetDocument()->GetObjIndex(pObj);
		pObj->AddCheckPoint(ActionChange, {nindex,nindex});
		pObj->GetPosPoint(pt);
		position.OffsetRect(-pt.x, -pt.y);
		pObj->MoveTo(position, this);
	}
	else
	{
		while (pos != NULL)
		{
			CDrawObj* pObj = pObList->GetNext(pos);
			if (rc.Width() == 0 && rc.Height() == 0)
			{
				rc = pObj->m_position;
			}
			else
			{
				rc.left = min(pObj->m_position.left, rc.left);
				rc.right = max(pObj->m_position.right, rc.right);
				rc.top = max(pObj->m_position.top, rc.top);
				rc.bottom = min(pObj->m_position.bottom, rc.bottom);
			}
		}
		CPoint delta = rc.CenterPoint();
		pos = pObList->GetHeadPosition();
		while (pos != NULL)
		{
			CDrawObj* pObj = pObList->GetNext(pos);
			nindex = GetDocument()->GetObjIndex(pObj);
			pObj->AddCheckPoint(ActionChange, { nindex, nindex });
			CRect position = pObj->m_position;
			position.OffsetRect(-rc.CenterPoint().x, -rc.CenterPoint().y);
			pObj->MoveTo(position, this);
		}
	}
	OnButtonOrg();
}

void CDrawMapView::MoveBufObjToPos(CPoint pt)
{
	CRect rc;
	rc.SetRectEmpty();
	CDrawObjList* pObList = NULL;
	POSITION pos;
	int nindex(0);
	if (m_selection.IsEmpty())
	{
		return;
	}
	pObList = &m_selection;
	pos = pObList->GetHeadPosition();
	if (pObList->GetCount() == 1)
	{
		CDrawObj* pObj = pObList->GetHead();
		CRect position = pObj->m_position;
		CPoint old_pt(0, 0);

		pObj->GetPosPoint(old_pt);
		position.OffsetRect(pt.x-old_pt.x, pt.y-old_pt.y);
		pObj->MoveTo(position);
	}
	else
	{
		while (pos != NULL)
		{
			CDrawObj* pObj = pObList->GetNext(pos);
			if (rc.Width() == 0 && rc.Height() == 0)
			{
				rc = pObj->m_position;
			}
			else
			{
				rc.left = min(pObj->m_position.left, rc.left);
				rc.right = max(pObj->m_position.right, rc.right);
				rc.top = max(pObj->m_position.top, rc.top);
				rc.bottom = min(pObj->m_position.bottom, rc.bottom);
			}
		}
		CPoint delta = rc.CenterPoint();
		pos = pObList->GetHeadPosition();
		while (pos != NULL)
		{
			CDrawObj* pObj = pObList->GetNext(pos);
			CRect position = pObj->m_position;
			position.OffsetRect(pt.x-rc.CenterPoint().x, pt.y-rc.CenterPoint().y);
			pObj->MoveTo(position);
		}
	}
}

void CDrawMapView::OnEditUndo()
{
	if(theApp.GetUserType() && GetDocument()->IsUndoEnable() && !theApp.m_nCurrentRunMode)
		GetDocument()->Undo();
//	theApp.AddedProcessMsg(_T("CDrawMapView::OnEditUndo"));
	return;
}

void CDrawMapView::OnEditRedo()
{
	if(theApp.GetUserType() && GetDocument()->IsRedoEnable() && !theApp.m_nCurrentRunMode)
		GetDocument()->Redo();
//	theApp.AddedProcessMsg(_T("CDrawMapView::OnEditUndo"));
	return;
}

BOOL CDrawMapView::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if (NULL != m_hAccel &&
		pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST)
	{
		return TranslateAccelerator(m_hWnd, m_hAccel, pMsg);
	}
	else
	return CScrollView::PreTranslateMessage(pMsg);
}
