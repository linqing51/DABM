// drawtool.cpp - implementation for drawing tools
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.


#include "stdafx.h"
#include "DABM.h"
#include "DABMDoc.h"
#include "DrawTool.h"
#include "DrawMapView.h"
/////////////////////////////////////////////////////////////////////////////
// CDrawTool implementation

CPtrList CDrawTool::c_tools;

static CSelectTool selectTool;
static CPolyTool polyTool;
static CPointTool pointTool(point);
static CRectTool LineTool(line);
static CRectTool LineArcTool(lineArc);
static CRectTool LineArrowTool(lineArrow);
static CRectTool LineArrow2Tool(lineArrow2);
static CRectTool RectTool(rect);
static CRectTool RoundRectTool(roundRect);
static CRectTool CircleTool(circle);
static CRectTool EllipseTool(ellipse);

CPoint CDrawTool::c_down = {0,0};
UINT CDrawTool::c_nDownFlags=0;
CPoint CDrawTool::c_last=c_down;
DrawShape CDrawTool::c_drawShape = selection;

CDrawTool::CDrawTool(DrawShape drawShape)
{
	m_drawShape = drawShape;
	c_tools.AddTail(this);
}

CDrawTool* CDrawTool::FindTool(DrawShape drawShape)
{
	POSITION pos = c_tools.GetHeadPosition();
	while (pos != NULL)
	{
		CDrawTool* pTool = (CDrawTool*)c_tools.GetNext(pos);
		int nshape = pTool->m_drawShape ^ drawShape;
		if (!nshape)
			return pTool;
		if (!(nshape & 0xff))
		{
			pTool->m_drawShape = DrawShape((pTool->m_drawShape & 0xff) | (drawShape & 0xf00));
			return pTool;
		}
	}
	return NULL;
}

void CDrawTool::OnLButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	// deactivate any in-place active item on this view!
//	CDrawMapView* pDrawView = (CDrawMapView*)pView;

	pView->SetCapture();
	c_nDownFlags = nFlags;
	c_nMoveFlags = 0;
	c_down = point;
	c_last = point;
}

void CDrawTool::OnLButtonDblClk(CView* /*pView*/, UINT /*nFlags*/, const CPoint& /*point*/)
{
}

void CDrawTool::OnLButtonUp(CView* pView, UINT /*nFlags*/, const CPoint& point)
{
	ReleaseCapture();

	if (point == c_down)
		c_drawShape = selection;
	c_nMoveFlags = 0;
	c_nDownFlags = 0;
}

void CDrawTool::OnMouseMove(CView* /*pView*/, UINT /*nFlags*/, const CPoint& point)
{
	c_last = point;
	SetCursor(AfxGetApp()->LoadStandardCursor(IDC_ARROW));
}

void CDrawTool::OnEditProperties(CView* /*pView*/)
{
}

void CDrawTool::OnCancel()
{
	c_drawShape = selection;
}

void CDrawTool::OnRButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	OnCancel();
}

////////////////////////////////////////////////////////////////////////////
// CResizeTool

SelectMode g_selectMode = none;
int g_nDragHandle=0;

CPoint lastPoint;

CSelectTool::CSelectTool()
	: CDrawTool(selection)
{
}

void CSelectTool::OnLButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CPoint local = point;
	pDrawView->MemClientToDoc(local);

	CDrawObj* pObj;
	g_selectMode = none;
	if (0){

		// Check for resizing (only allowed on single selections)
		if (pDrawView->m_selection.GetCount() == 1)
		{
			pObj = pDrawView->m_selection.GetHead();
			g_nDragHandle = pObj->HitTest(local, pView, TRUE);
			if (g_nDragHandle != 0)
				g_selectMode = sizing;
		}

		// See if the click was on an object, select and start move if so
		if (g_selectMode == none)
		{
			CSize size;
			size.cx = 10 * (CDrawObj::GetDrawScale());
			size.cy = 10 * (CDrawObj::GetDrawScale());
			pObj = pDrawView->GetDocument()->ObjectAt(local, size);

			if (pObj != NULL)
			{
				g_selectMode = SelectMode::move;

				if (!pDrawView->IsSelected(pObj))
					pDrawView->Select(pObj, (nFlags & MK_SHIFT) != 0);

			}
			else// Click on background, start a net-selection
			{
				if ((nFlags & MK_SHIFT) == 0)
					pDrawView->Select(NULL);

				g_selectMode = netSelect;

				CClientDC dc(pView);
				CRect rect(point.x, point.y, point.x, point.y);
				rect.NormalizeRect();
				dc.DrawFocusRect(rect);

			}
		}
	}
	else
	{
		// Check for resizing (only allowed on single selections)
		if (pDrawView->m_selection.GetCount() == 1)
		{
			pObj = pDrawView->m_selection.GetHead();
			g_nDragHandle = pObj->ClientHitTest(point, pView, TRUE);
			if (g_nDragHandle != 0)
				g_selectMode = SelectMode::sizing;
		}

		// See if the click was on an object, select and start move if so
		if (g_selectMode == none)
		{
			CSize test_size;
			test_size.cx = 5;
			test_size.cy = 5;
			pObj = pDrawView->ObjectAtClient(point, test_size);

			if (pObj != NULL)
			{
				g_selectMode = SelectMode::move;
				if (!pDrawView->IsSelected(pObj))
					pDrawView->Select(pObj, (nFlags & MK_SHIFT) != 0);
			}
			else// Click on background, start a net-selection
			{
				if ((nFlags & MK_SHIFT) == 0)
					pDrawView->Select(NULL);

				g_selectMode = SelectMode::netSelect;

				CClientDC dc(pView);
				CRect rect(point.x, point.y, point.x, point.y);
				rect.NormalizeRect();
				dc.DrawFocusRect(rect);
			}
		}
	}

	lastPoint = local;
	CDrawTool::OnLButtonDown(pView, nFlags, point);
}

void CSelectTool::OnLButtonDblClk(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	if ((nFlags & MK_SHIFT) != 0)
	{
		// Shift+DblClk deselects object...
		CPoint local = point;
		pDrawView->MemClientToDoc(local);
		CSize size;
		size.cx = 10 * (CDrawObj::GetDrawScale() );
		size.cy = 10 * (CDrawObj::GetDrawScale());
		CDrawObj* pObj = pDrawView->GetDocument()->ObjectAt(local, size);
		if (pObj != NULL)
			pDrawView->Deselect(pObj);
	}
	else
	{
		// "Normal" DblClk opens properties, or OLE server...
		if (pDrawView->m_selection.GetCount() == 1)
			pDrawView->m_selection.GetHead()->OnOpen(pView);
	}

	CDrawTool::OnLButtonDblClk(pView, nFlags, point);
}

void CSelectTool::OnEditProperties(CView* pView)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	if (pDrawView->m_selection.GetCount() == 1)
		pDrawView->m_selection.GetHead()->OnEditProperties();
}

void CSelectTool::OnLButtonUp(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	if (pView->GetCapture() == pView)
	{
		if (g_selectMode == netSelect)
		{
			CClientDC dc(pView);
			CRect rect(c_down.x, c_down.y, c_last.x, c_last.y);
			rect.NormalizeRect();
			dc.DrawFocusRect(rect);

			pDrawView->SelectWithinRect(rect, TRUE);
		}
		else if (g_selectMode != none)
		{
			if (c_nMoveFlags)
			{
				POSITION pos = pDrawView->m_selection.GetHeadPosition();
			//	int i;
				while (pos != NULL)
				{
					CDrawObj* pObj = pDrawView->m_selection.GetNext(pos);
					pObj->SetUndoable(TRUE);
					//i = pDrawView->GetDocument()->GetObjIndex(pObj);
					//pObj->AddCheckPoint(ActionChange, { i, i } );//¹ýÊ±
				}
			}
			pDrawView->GetDocument()->UpdateAllViews(pView);
		}
	}

	CDrawTool::OnLButtonUp(pView, nFlags, point);
}

void CSelectTool::OnMouseMove(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CString str;
	if (pView->GetCapture() != pView)
	{
		if (c_drawShape == selection && pDrawView->m_selection.GetCount() == 1)
		{
			CDrawObj* pObj = pDrawView->m_selection.GetHead();
			CPoint local = point;
			pDrawView->MemClientToDoc(local);
			int nHandle = pObj->HitTest(local, pView, TRUE);
			if (nHandle != 0)
			{
				SetCursor(pObj->GetHandleCursor(nHandle));
				return; // bypass CDrawTool
			}
		}
		if (c_drawShape == selection)
			CDrawTool::OnMouseMove(pView, nFlags, point);
		return;
	}
	c_nMoveFlags = TRUE;
	if (g_selectMode == netSelect)
	{
		CClientDC dc(pView);
		CRect rect(c_down.x, c_down.y, c_last.x, c_last.y);
		rect.NormalizeRect();
		dc.DrawFocusRect(rect);
		rect.SetRect(c_down.x, c_down.y, point.x, point.y);
		rect.NormalizeRect();
		dc.DrawFocusRect(rect);

		CDrawTool::OnMouseMove(pView, nFlags, point);
		return;
	}
	// Ctrl+Click clones the selection...
	if ((nFlags & MK_CONTROL&c_nDownFlags) != 0)
	{
		pDrawView->CloneSelection();
		c_nDownFlags &= ~MK_CONTROL;
	}
	else
	{
		CPoint local = point;
		pDrawView->MemClientToDoc(local);
		CPoint delta = (CPoint)(local - lastPoint);
		int i;
		POSITION pos = pDrawView->m_selection.GetHeadPosition();
		while (pos != NULL)
		{
			CDrawObj* pObj = pDrawView->m_selection.GetNext(pos);
			CRect position = pObj->m_position;
			i = pDrawView->GetDocument()->GetObjIndex(pObj);

			if (g_selectMode == SelectMode::move)
			{
				position += delta;
				pObj->AddCheckPoint(ActionChange, { i, i });
				pObj->MoveTo(position, pView);
			}
			else if (g_nDragHandle != 0)
			{
				pObj->AddCheckPoint(ActionChange, { i, i });
				pObj->MoveHandleTo(g_nDragHandle, local, pView);
			}
			else
			{
				str.Format(_T("nFlags=%d,g_selectMode=%d\r\n"), nFlags, g_selectMode);
				TraceMsg(str);
			}
			pObj->SetUndoable(FALSE);
		}

		lastPoint = local;
	}
	CDrawTool::OnMouseMove(pView, nFlags, point);
	if (g_selectMode == sizing &&!pDrawView->m_selection.IsEmpty())
		SetCursor(pDrawView->m_selection.GetHead()->GetHandleCursor(g_nDragHandle));
}

////////////////////////////////////////////////////////////////////////////
// CPointTool 

CPointTool::CPointTool(DrawShape drawShape)
	: CDrawTool(drawShape)
{
}

void CPointTool::OnLButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CDrawTool::OnLButtonDown(pView, nFlags, point);

	CPoint local = point;
	pDrawView->MemClientToDoc(local);

	CDrawPoint* pObj = new CDrawPoint(CRect(local.x-50, local.y + 50, local.x + 50, local.y - 50));
	g_nDragHandle = pObj->GetHandleCount();
	pObj->SetObjType(ObjType(m_drawShape >> 8));
	pDrawView->GetDocument()->Add(pObj);
	pDrawView->Select(pObj);
	SetCursor(AfxGetApp()->LoadStandardCursor(IDC_CROSS));

	g_selectMode = SelectMode::move;
	lastPoint = local;
}

void CPointTool::OnLButtonDblClk(CView* pView, UINT nFlags, const CPoint& point)
{
	c_drawShape = selection;
	CDrawTool::OnLButtonDblClk(pView, nFlags, point);
}

void CPointTool::OnLButtonUp(CView* pView, UINT nFlags, const CPoint& point)
{
	selectTool.OnLButtonUp(pView, nFlags, point);
}

void CPointTool::OnMouseMove(CView* pView, UINT nFlags, const CPoint& point)
{
	selectTool.OnMouseMove(pView, nFlags, point);
}

////////////////////////////////////////////////////////////////////////////
// CRectTool (does rectangles, round-rectangles, and ellipses)

CRectTool::CRectTool(DrawShape drawShape)
	: CDrawTool(drawShape)
{
}

void CRectTool::OnLButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CDrawTool::OnLButtonDown(pView, nFlags, point);

	CPoint local = point;
	pDrawView->MemClientToDoc(local);

	CDrawRect* pObj = new CDrawRect(CRect(local, CSize(0, 0)));
	g_nDragHandle = 5;
	switch (m_drawShape & 0xff)
	{
	default:
		ASSERT(FALSE); // unsuported shape!

	case rect:
		pObj->m_nShape = CDrawRect::Shape_Rect;
		break;

	case roundRect:
		pObj->m_nShape = CDrawRect::Shape_RoundRect;
		break;

	case ellipse:
		pObj->m_nShape = CDrawRect::Shape_Ellipse;
		break;

	case line:
		pObj->m_nShape = CDrawRect::Shape_Line;
		break;
	case lineArrow:
		pObj->m_nShape = CDrawRect::Shape_LineArrow;
		break;
	case lineArrow2:
		pObj->m_nShape = CDrawRect::Shape_LineArrow2;
		break;
	case circle:
		pObj->m_nShape = CDrawRect::Shape_Circle;
		break;
	case rotateRect:
		pObj->m_nShape = CDrawRect::Shape_RotateRect;
		break;
	}
	pObj->SetObjType(ObjType(m_drawShape >> 8));
	pObj->SetUndoable(FALSE);
	pDrawView->GetDocument()->Add(pObj);
	pDrawView->Select(pObj);
	SetCursor(AfxGetApp()->LoadStandardCursor(IDC_CROSS));

	g_selectMode = sizing;
	lastPoint = local;
}

void CRectTool::OnLButtonDblClk(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawTool::OnLButtonDblClk(pView, nFlags, point);
}

void CRectTool::OnLButtonUp(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CDrawObj *pObj = NULL;
	if(pDrawView->m_selection.IsEmpty()==FALSE)
		pObj = pDrawView->m_selection.GetTail();
	if (point == c_down)
	{
		// Don't create empty objects...
		if (pObj != NULL)
		{
			pDrawView->GetDocument()->Remove(pObj);
			pObj->Remove();
		}
		selectTool.OnLButtonDown(pView, nFlags, point); // try a select!
	}
	else
	{
		if (pObj != NULL)
		{
			pObj->SetUndoable(TRUE); 
			int i=pDrawView->GetDocument()->GetObjIndex(pObj);
			pObj->AddCheckPoint(ActionAdd, { i, i });
		}
	}

	selectTool.OnLButtonUp(pView, nFlags, point);
}

void CRectTool::OnMouseMove(CView* pView, UINT nFlags, const CPoint& point)
{
	selectTool.OnMouseMove(pView, nFlags, point);
}
////////////////////////////////////////////////////////////////////////////
// CPolyTool

CPolyTool::CPolyTool()
	: CDrawTool(poly)
{
	m_pDrawObj = NULL;
}

void CPolyTool::OnLButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	CDrawTool::OnLButtonDown(pView, nFlags, point);
	c_nDownFlags &= ~MK_CONTROL;

	CPoint local = point;
	pDrawView->MemClientToDoc(local);

	if (m_pDrawObj == NULL)
	{
		pView->SetCapture();

		m_pDrawObj = new CDrawPoly(CRect(local, CSize(0, 0)));
		m_pDrawObj->SetObjType(ObjType(m_drawShape >> 8));
		m_pDrawObj->SetUndoable(FALSE);
		pDrawView->GetDocument()->Add(m_pDrawObj);
		pDrawView->Select(m_pDrawObj);
		m_pDrawObj->AddPoint(local, pView);
		SetCursor(AfxGetApp()->LoadStandardCursor(IDC_CROSS));
	}
	else if (local == m_pDrawObj->m_points[0])
	{
		// Stop when the first point is repeated...
		m_pDrawObj->m_nPoints -= 1;
		OnLButtonDblClk(pView, nFlags, point);
		return;
	}

	local.x += 1; // adjacent points can't be the same!
	m_pDrawObj->AddPoint(local, pView);

	g_selectMode = sizing;
	g_nDragHandle = m_pDrawObj->GetHandleCount();
	lastPoint = local;
}

void CPolyTool::OnLButtonUp(CView* /*pView*/, UINT /*nFlags*/, const CPoint& /*point*/)
{
	// Don't release capture yet!
}

void CPolyTool::OnMouseMove(CView* pView, UINT nFlags, const CPoint& point)
{
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	if (m_pDrawObj != NULL && ((nFlags & MK_SHIFT) != 0))
	{
		CPoint local = point;
		pDrawView->MemClientToDoc(local);
		m_pDrawObj->AddPoint(local);
		g_nDragHandle = m_pDrawObj->GetHandleCount();
		lastPoint = local;
		c_last = point;
		SetCursor(AfxGetApp()->LoadCursor(IDC_HAND));
	}
	else
	{
		selectTool.OnMouseMove(pView, nFlags, point);
	}
}

void CPolyTool::OnLButtonDblClk(CView* pView, UINT , const CPoint& )
{
	ReleaseCapture();
	CDrawMapView* pDrawView = (CDrawMapView*)pView;
	if (m_pDrawObj != NULL){
		int nPoints = m_pDrawObj->m_nPoints;
		if (nPoints > 2 &&
			(m_pDrawObj->m_points[nPoints - 1] == m_pDrawObj->m_points[nPoints - 2] ||
			m_pDrawObj->m_points[nPoints - 1].x - 1 == m_pDrawObj->m_points[nPoints - 2].x &&
			m_pDrawObj->m_points[nPoints - 1].y == m_pDrawObj->m_points[nPoints - 2].y))

		{
			// Remove the last point if it's the same as the next to last...
			m_pDrawObj->m_nPoints -= 1;
		}
		if (m_pDrawObj->m_nPoints < 3)
		{
			pDrawView->GetDocument()->Remove(m_pDrawObj);
			m_pDrawObj->Remove();
		}
		else
		{
			m_pDrawObj->SetUndoable(TRUE); 
			int i=pDrawView->GetDocument()->GetObjIndex(m_pDrawObj);
			m_pDrawObj->AddCheckPoint(ActionAdd, { i, i } );
			pDrawView->InvalObj(m_pDrawObj);
		}
	}

	CDrawTool::OnCancel();
}

void CPolyTool::OnCancel()
{
	CDrawTool::OnCancel();
	m_pDrawObj = NULL;
}

void CPolyTool::OnRButtonDown(CView* pView, UINT nFlags, const CPoint& point)
{
	OnLButtonDblClk( pView, nFlags, point);
}

