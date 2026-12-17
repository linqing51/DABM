// drawobj.cpp - implementation for drawing objects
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
#include "DrawObj.h"

#include "DABMDoc.h"
#include "DrawMapView.h"
#include "MyPropertyWithButton.h"

IMPLEMENT_SERIAL(CDrawObj, CObject, 0 | VERSIONABLE_SCHEMA)

int CDrawObj::m_nBaseScale = 10000;
int CDrawObj::m_nDrawScale = 1;
COLORREF CDrawObj::m_basecolor[4] = { 0x0000FF, 0x00008B,0xA9A9A9,0xC0C0C0,};

CDrawObj::CDrawObj() :CUndoData()
{
	static UINT  Id(0);
	Id++;
	m_nIdentify=Id;
	Init();
	m_strLabel.Format(_T("%d"),Id);
}

CDrawObj::~CDrawObj()
{
}

#ifdef _DEBUG
void CDrawObj::AssertValid()
{
	ASSERT(m_position.left <= m_position.right);
	ASSERT(m_position.bottom <= m_position.top);
}

#endif

CDrawObj::CDrawObj(const CRect& position):CDrawObj()
{
	m_fAngle = 0;
	m_position = position;
	m_oldposition = position;
	m_logpen.lopnStyle = PS_INSIDEFRAME;
	m_logpen.lopnWidth.x = 1;
	m_logpen.lopnWidth.y = 1;
	m_logpen.lopnColor = RGB(0, 215,0 );

	m_bBrush = TRUE;
	m_logbrush.lbStyle = BS_SOLID;
	m_logbrush.lbColor = RGB(79, 79, 79);
	m_logbrush.lbHatch = HS_HORIZONTAL;
}

void CDrawObj::Init()
{
	ZeroMemory(&m_extData, sizeof(m_extData));
	m_nScale = 10000;
	m_nVersion = 0;
	m_hContainer = NULL;
	m_nPosType = 0;
	m_strFilePath = _T("");
//	m_nFlags = 0;
	m_strName.Format(_T("基础图元%d"),m_nIdentify+1);
	TraceMsg(_T("CDrawObj::Init\r\n"));
}

void CDrawObj::SetObjType(ObjType bType)
{
	BYTE nIndex=bType &0x01;
	m_objType = bType;
	switch (bType)
	{
	case DRAWTYPE_REF:
		if (m_logpen.lopnColor != m_basecolor[2 * nIndex])
			m_logpen.lopnColor = m_basecolor[2 * nIndex];
		if (m_logbrush.lbColor != m_basecolor[2 * nIndex + 1])
			m_logbrush.lbColor = m_basecolor[2 * nIndex + 1];
		m_bBrush = nIndex;
		break;
	case DRAWTYPE_BASE:
	case DRAWTYPE_TARGET:
	case DRAWTYPE_HOLDER:
	default:
		break;
	}
}

ObjType CDrawObj::GetObjType()
{
	return m_objType;
}

int CDrawObj::GetScale()
{
	return m_nScale;
}

void CDrawObj::SetScale(int nScale)
{
	if (nScale^m_nScale)
	{
		m_nScale = nScale;
	}
}

void CDrawObj::SetDrawScale(int nScale)
{
	if (nScale^m_nDrawScale)
	{
		m_nDrawScale = nScale;
	}
}

void CDrawObj::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << m_nVersion;
		ar << m_strName;
		ar << m_strFilePath;
		ar << m_nBaseScale;
		ar << m_nScale;
		ar << m_position;
		ar.Write(&m_logpen, sizeof(LOGPEN));
		ar << (WORD)m_bBrush;
		ar.Write(&m_logbrush, sizeof(LOGBRUSH));
		ar << m_nPosType;
		ar << (WORD)m_nShape;
		ar << (WORD)m_objType;
		ar << m_fAngle;
		ar.Write(&m_extData, sizeof(m_extData));

	}
	else
	{

		WORD wTemp;
		ar >> m_nVersion;
		ar >> m_strName;
		ar >> m_strFilePath;
		switch (m_nVersion)
		{
		case 0:
			ar >> m_nBaseScale;
			ar >> m_nScale;
			ar >> m_position;
			ar.Read(&m_logpen, sizeof(LOGPEN));
			ar >> wTemp; m_bBrush = (BOOL)wTemp;
			ar.Read(&m_logbrush, sizeof(LOGBRUSH));
			ar >> m_nPosType;
			ar >> wTemp; m_nShape = (Shape)wTemp;
			ar >> wTemp; m_objType = (ObjType)wTemp;
			ar >> m_fAngle;
			ar.Read(&m_extData, sizeof(m_extData));
			break;
		case 1:
			break;
		}
	}
}

void CDrawObj::Remove()
{
	delete this;
}

void CDrawObj::Draw(CDC*)
{
}

void CDrawObj::DrawTracker(CDC* pDC, TrackerState state)
{
	ASSERT_VALID(this);

	switch (state)
	{
	case normal:
		break;

	case selected:
	case active:
		{
			int nHandleCount = GetHandleCount();
			for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
			{
				CPoint handle = GetHandle(nHandle);
				if(nHandle==1&& nHandleCount!=1)
					pDC->PatBlt(handle.x - 5 * m_nDrawScale, handle.y - 5 * m_nDrawScale, 10 * m_nDrawScale + 1, 10 * m_nDrawScale + 1, PATPAINT);
				else
					pDC->PatBlt(handle.x - 5 * m_nDrawScale, handle.y - 5 * m_nDrawScale, 10 * m_nDrawScale + 1, 10 * m_nDrawScale + 1, DSTINVERT);
			}
			DrawCenterCross(pDC);
		}
		break;
	}
}

// position is in logical
void CDrawObj::MoveTo(const CRect& position, CView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

		m_oldposition = m_position;
		m_position = position;
	if (pView == NULL)
	{
// 		Invalidate();
		Invalidate();
	}
	else
	{
// 		((CDrawMapView*)pView)->InvalObj(this);
		((CDrawMapView*)pView)->InvalObj(this);
	}
// 	if (m_pDocument)
// 		m_pDocument->SetModifiedFlag();
	if (m_hContainer)
		((CDABMDoc*)m_hContainer)->SetModifiedFlag(); 
}

// Note: if bSelected, hit-codes start at one for the top-left
// and increment clockwise, 0 means no hit.
// If !bSelected, 0 = no hit, 1 = hit (anywhere)

// point is in logical coordinates
int CDrawObj::HitTest(CPoint point, CView* pView, BOOL bSelected)
{
	ASSERT_VALID(this);
	ASSERT(pView != NULL);

	if (bSelected)
	{
		int nHandleCount = GetHandleCount();
		for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
		{
			// GetHandleRect returns in logical coords
			CRect rc = GetHandleRect(nHandle,pView);
			if (point.x >= rc.left && point.x < rc.right &&
				point.y <= rc.top && point.y > rc.bottom)
				return nHandle;
		}
	}
	else
	{
		if (point.x >= m_position.left && point.x < m_position.right &&
			point.y <= m_position.top && point.y > m_position.bottom)
			return 1;
	}
	return 0;
}

// point is in logical coordinates
int CDrawObj::ClientHitTest(CPoint point, CView* pView, BOOL bSelected)
{
	ASSERT_VALID(this);
	ASSERT(pView != NULL);
	CRect rc;
	if (bSelected)
	{
		int nHandleCount = GetHandleCount();
		for (int nHandle = 1; nHandle <= nHandleCount; nHandle += 1)
		{
			// GetHandleRect returns in logical coords
			rc = GetHandleClientRect(nHandle, pView);
			if (point.x >= rc.left && point.x < rc.right &&
				point.y >= rc.top && point.y <= rc.bottom)
				return nHandle;
		}
	}
	else
	{
		rc = m_position;
		// convert to client/device coords
		((CDrawMapView*)pView)->DocToMemClient(rc);
		if (point.x >= rc.left && point.x <= rc.right &&
			point.y <= rc.top && point.y >= rc.bottom)
			return 1;
	}
	return 0;
}

// rect must be in logical coordinates
BOOL CDrawObj::Intersects(const CRect& rect, BYTE nMode)
{
	ASSERT_VALID(this);
	CRect fixed = m_position;
	fixed.NormalizeRect();
	CRect rectT = rect;
	rectT.NormalizeRect();
	BOOL bSuccess(FALSE);
	switch (nMode)
	{
	case 1:
		bSuccess = fixed.PtInRect(rectT.CenterPoint());
		break;
	case 2:
		bSuccess = rectT.PtInRect(fixed.CenterPoint());
		break;
	default:
		bSuccess = !(rectT & fixed).IsRectEmpty();
		break;
	}
	return bSuccess;
}

int CDrawObj::GetHandleCount()
{
	ASSERT_VALID(this);
	return 8;
}

// returns logical coords of center of handle
CPoint CDrawObj::GetHandle(UINT nHandle)
{
	ASSERT_VALID(this);
	int x, y, xCenter, yCenter;

	// this gets the center regardless of left/right and top/bottom ordering
	xCenter = m_position.left + m_position.Width() / 2;
	yCenter = m_position.top + m_position.Height() / 2;

	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		x = m_position.left;
		y = m_position.top;
		break;

	case 2:
		x = xCenter;
		y = m_position.top;
		break;

	case 3:
		x = m_position.right;
		y = m_position.top;
		break;

	case 4:
		x = m_position.right;
		y = yCenter;
		break;

	case 5:
		x = m_position.right;
		y = m_position.bottom;
		break;

	case 6:
		x = xCenter;
		y = m_position.bottom;
		break;

	case 7:
		x = m_position.left;
		y = m_position.bottom;
		break;

	case 8:
		x = m_position.left;
		y = yCenter;
		break;
	case 9:
		x = xCenter;
		y = yCenter;
		break;
	}

	return CPoint(x, y);
}

// return rectange of handle in logical coords
CRect CDrawObj::GetHandleRect(UINT nHandleID, CView* pView)
{
	ASSERT_VALID(this);
	ENSURE(pView != NULL);

	CRect rect;
	// get the center of the handle in logical coords
	CPoint point = GetHandle(nHandleID);
	// convert to client/device coords
	((CDrawMapView*)pView)->DocToMemClient(point);
	// return CRect of handle in device coords
	rect.SetRect(point.x - 10 , point.y - 10 , point.x + 10 , point.y + 10 );
	((CDrawMapView*)pView)->MemClientToDoc(rect);

	return rect;
}
// return rectange of handle in Window coords
CRect CDrawObj::GetHandleClientRect(UINT nHandleID, CView* pView)
{
	ASSERT_VALID(this);
	ENSURE(pView != NULL);

	CRect rect;
	// get the center of the handle in logical coords
	CPoint point = GetHandle(nHandleID);
	// convert to client/device coords
	((CDrawMapView*)pView)->DocToMemClient(point);
	// return CRect of handle in device coords
	float fsize = 5 /* m_nDrawScale*/;
	rect.SetRect(point.x - fsize, point.y - fsize, point.x + fsize, point.y + fsize);

	return rect;
}

HCURSOR CDrawObj::GetHandleCursor(int nHandle)
{
	ASSERT_VALID(this);

	LPCTSTR id;
	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
	case 5:
		id = IDC_SIZENWSE;
		break;

	case 2:
	case 6:
		id = IDC_SIZENS;
		break;

	case 3:
	case 7:
		id = IDC_SIZENESW;
		break;

	case 4:
	case 8:
		id = IDC_SIZEWE;
		break;
	}

	return AfxGetApp()->LoadStandardCursor(id);
}

// point must be in logical
void CDrawObj::MoveHandleTo(UINT nHandle, CPoint point, CView* pView)
{
	ASSERT_VALID(this);

	CRect position = m_position;
	switch (nHandle)
	{
	default:
		ASSERT(FALSE);

	case 1:
		position.left = point.x;
		position.top = point.y;
		break;

	case 2:
		position.top = point.y;
		break;

	case 3:
		position.right = point.x;
		position.top = point.y;
		break;

	case 4:
		position.right = point.x;
		break;

	case 5:
		position.right = point.x;
		position.bottom = point.y;
		break;

	case 6:
		position.bottom = point.y;
		break;

	case 7:
		position.left = point.x;
		position.bottom = point.y;
		break;

	case 8:
		position.left = point.x;
		break;
	}
	if (position.Height() == 0)
		position.bottom--;
	if (position.Width() == 0)
		position.right++;
	MoveTo(position, pView);
}

void CDrawObj::Invalidate(int ntype)
{
	ASSERT_VALID(this);
	if (m_hContainer)
		((CDABMDoc*)m_hContainer)->UpdateAllViews(NULL, HINT_UPDATE_WINDOW+ntype, this);
}

CDrawObj* CDrawObj::Clone(void* pDoc)
{
	ASSERT_VALID(this);

	CDrawObj* pClone = new CDrawObj(m_position);
	pClone->Set(this);
	ASSERT_VALID(pClone);
	if (pDoc != NULL)
		((CDABMDoc*)pDoc)->Add(pClone);

	return pClone;
}

void CDrawObj::Set(CDrawObj* p)
{
	m_position = p->m_position;
	m_logpen = p->m_logpen;
	m_bBrush = p->m_bBrush;
	m_logbrush = p->m_logbrush;
	m_nFlags = p->m_nFlags;
	m_nScale = p->m_nScale;
	m_nPosType = p->m_nPosType;
	m_objType = p->m_objType;
	m_nShape = p->m_nShape;
	m_hContainer = p->m_hContainer;
	m_strFilePath = p->m_strFilePath;
	m_strName = p->m_strName;
	m_fAngle = p->m_fAngle;//角度
	m_nVersion = p->m_nVersion;
	m_strLabel = p->m_strLabel;
	m_extData = p->m_extData;
}

UINT CDrawObj::OnGetPropsCount()
{
	return 3;
}

UINT CDrawObj::OnGetProperties(PropsList& pList)
{
	int i = 1;
	pList.nCount = 3;
	if (pList.pProps)
	{
		float fscale = m_nBaseScale;
		pList.pProps[0] = new CMFCPropertyGridProperty(_T("外观"));

		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(_T("类型"), _T("未定义"), _T("对象几何类型"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("边框线宽"), m_logpen.lopnWidth.x / fscale, _T("指定对象边框粗细"), i++));
		i += 2;//保留ID
		pProp = new CMFCPropertyGridProperty(_T("填充"), m_bBrush ? _T("有") : _T("无"), _T("选择无，无填充色"), i++);
		pProp->AddOption(_T("无"));
		pProp->AddOption(_T("有"));
		pProp->AllowEdit(FALSE);

		pList.pProps[0]->AddSubItem(pProp);

		CMFCPropertyGridColorProperty* pColorProp = new CMFCPropertyGridColorProperty(_T("边框颜色"), m_logpen.lopnColor, NULL, _T("指定对象边框填充颜色"), i++);
		pColorProp->EnableOtherButton(_T("其他..."));
		pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
		pList.pProps[0]->AddSubItem(pColorProp);

		pColorProp = new CMFCPropertyGridColorProperty(_T("填充颜色"), m_logbrush.lbColor, NULL, _T("指定对象内部填充颜色"), i++);
		pColorProp->EnableOtherButton(_T("其他..."));
		pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
		pList.pProps[0]->AddSubItem(pColorProp);


		pList.pProps[1] = new CMFCPropertyGridProperty(_T("对象位置大小"), i++, TRUE);
		pProp = new CMyPropertyWithButton(_T("对象位置基准"), (long)m_nPosType, _T("对象坐标的标识位置：外接矩形的4顶点、4边中点、中心及图形重心"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		CPoint pt(0, 0);
		GetPosPoint(pt);
		pProp = new CMFCPropertyGridProperty(_T("位置坐标X(mm)"), (double)pt.x / fscale, _T("表示对象位置坐标X"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("位置坐标Y(mm)"), (double)pt.y / fscale, _T("表示对象位置坐标Y"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("高度(mm)"), (double)-m_position.Height() / fscale, _T("对象的高度"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("宽度(mm)"), (double)m_position.Width() / fscale, _T("对象的宽度"), i++);
		pList.pProps[1]->AddSubItem(pProp);
		pProp = new CMFCPropertyGridProperty(_T("角度"), (double)m_fAngle, _T("对象的姿态角"), i++);
		pProp->AllowEdit(FALSE);
		pList.pProps[1]->AddSubItem(pProp);

		pList.pProps[2] = new CMFCPropertyGridProperty(_T("附加信息"));
		pProp = new CMFCPropertyGridProperty(_T("屏蔽"), GetFlag(FlagDisble) ? _T("是") : _T("否"), _T("对象是否可用"), i++);
		pProp->AddOption(_T("否"));
		pProp->AddOption(_T("是"));
		pList.pProps[2]->AddSubItem(pProp);
		pProp = new CMFCPropertyGridProperty(_T("笔号"), (short)(m_extData.Pen_No + 1), _T("对象的使用的笔号"), i++);
		pList.pProps[2]->AddSubItem(pProp);

	}
	return pList.nCount;
}

void CDrawObj::OnEditProperties()
{
	ASSERT_VALID(this);

}

void CDrawObj::OnOpen(CView* /*pView*/ )
{
	OnEditProperties();
}

void CDrawObj::SetLineColor(COLORREF color)
{
	ASSERT_VALID(this);
	if (m_logpen.lopnColor == color)
		return;
	m_logpen.lopnColor = color;
	Invalidate();
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

void CDrawObj::SetFillColor( COLORREF color)
{
	ASSERT_VALID(this);

	if (m_logbrush.lbColor == color)
		return;
	m_logbrush.lbColor = color;
	Invalidate();
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

void CDrawObj::SetLineWidth(int nSize)
{
	if (!nSize || m_logpen.lopnWidth.x == nSize)
		return;
	m_logpen.lopnWidth.x = nSize;
	m_logpen.lopnWidth.y = nSize;
	Invalidate();
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();

}

void CDrawObj::EnableFill(BOOL bEnable)
{
	if (m_bBrush == bEnable)
		return;
	m_bBrush = bEnable;
	Invalidate();
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

void CDrawObj::Refresh(CView* pView /*= NULL*/)
{
	if (pView == NULL)
	{
		Invalidate();
	}
	else
	{
		((CDrawMapView*)pView)->InvalObj(this);
	}
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

void CDrawObj::DrawCenterCross(CDC* pDC)
{
	CPoint pt;
	GetCenterOfGravityPoint(pt);
	pDC->MoveTo(pt.x - 5 * m_nDrawScale, pt.y);
	pDC->LineTo(pt.x + 5 * m_nDrawScale, pt.y);
	pDC->MoveTo(pt.x, pt.y - 5 * m_nDrawScale);
	pDC->LineTo(pt.x, pt.y + 5 * m_nDrawScale);
}

 BOOL CDrawObj::GetCenterOfGravityPoint(CPoint& pt)
{
	pt=m_position.CenterPoint();
	return TRUE;
}

 BOOL CDrawObj::GetPosPoint(CPoint& pt)
 {
	switch (m_nPosType)
	{
	case 0://重心.
		GetCenterOfGravityPoint(pt);
		break;
	default:
		pt = CDrawObj::GetHandle(m_nPosType);
		break;
	}
	return TRUE;
 }

 UINT CDrawObj::GetPosType()
 {
	 return m_nPosType;
 }

 void CDrawObj::SetPosType(UINT nType)
 {
	 m_nPosType = nType;
 }

 BOOL CDrawObj::SetPosPoint(CPoint& pt)
 {
	 CPoint oldpt(0);
	 GetPosPoint(oldpt);
	 m_position.OffsetRect(pt - oldpt);
	 Refresh();
	 return TRUE;
 }

 BOOL CDrawObj::SetSize(CSize& size)
 {
	 CRect rc(m_position);
	 switch (m_nPosType)
	 {
	 case 0://
	 case 9://
		 rc.left += (m_position.Width() - size.cx) / 2;
		 rc.right = rc.left + size.cx;
		 rc.top += (size.cy + m_position.Height()) / 2;
		 rc.bottom = rc.top - size.cy;
		 break;
	 case 1:
		 rc.right = rc.left + size.cx;
		 rc.bottom = rc.top - size.cy;
		 break;
	 case 2:
		 rc.left += (m_position.Width() - size.cx) / 2;
		 rc.right = rc.left + size.cx;
		 rc.bottom = rc.top - size.cy;
		 break;
	 case 3:
		 rc.left = rc.right - size.cx;
		 rc.bottom = rc.top - size.cy;

		 break;
	 case 4:
		 rc.left = rc.right - size.cx;
		 rc.top += (size.cy + m_position.Height()) / 2;
		 rc.bottom = rc.top - size.cy;
		 break;
	 case 5:
		 rc.left = rc.right - size.cx;
		 rc.top = size.cy + rc.bottom;

		 break;
	 case 6:
		 rc.left += (m_position.Width() - size.cx) / 2;
		 rc.right = rc.left + size.cx;
		 rc.top = size.cy + rc.bottom;
		 break;
	 case 7:
		 rc.right = rc.left + size.cx;
		 rc.top = size.cy + rc.bottom;

		 break;
	 case 8:
		 rc.right = rc.left + size.cx;
		 rc.top += (size.cy + m_position.Height()) / 2;
		 rc.bottom = rc.top - size.cy;
		 break;
	 }
	 m_position = rc;
	 Refresh();
	 return TRUE;
 }

 void CDrawObj::SetAssociatedFile(CString path)
 {
	 m_strFilePath=path;
 }

 CString CDrawObj::GetAssociatedFile()
 {
	 return m_strFilePath;
 }

 void CDrawObj::SetObjName(CString strname)
 {
	 m_strName=strname;
 }

 void CDrawObj::SetLabel(CString info)
 {
	 m_strLabel = info;
 }

 void CDrawObj::SetDisabled(BOOL bOn)
 {
	 bOn ? SetFlag(FlagDisble) : DelFlag(FlagDisble);
 }

 BOOL CDrawObj::GetDisabled()
 {
	 return GetFlag(FlagDisble);
 }

 void CDrawObj::SetVisible(BOOL bOn)
 {
	 bOn ? SetFlag(FlagDisVisible) : DelFlag(FlagDisVisible);
 }

 BOOL CDrawObj::GetVisible()
 {
	 return GetFlag(FlagDisVisible);
 }

 CString CDrawObj::GetShapeName()
 {
	 CString str[] = { _T("矩形"), _T("圆角矩形"), _T("旋转矩形"), _T("椭圆"), _T("正圆"), _T("圆弧"), _T("折线"), _T("线段"), _T("单点"), _T("箭头线"), _T("箭头线2") };
	 if (m_nShape < LAST)
		 return str[m_nShape];
	 else
		 return _T("未知");
 }

 bool CDrawObj::AddCheckPoint(ActionType ActType, COrderData nOrder, CUndoData*)
 {
	 if (m_hContainer&&IsUndoable() && ((CMyUndo*)m_hContainer)->IsUndoable())
	 {
		 std::shared_ptr<CUndoActionData> p = CUndoActionData::CreateData(ActType, nOrder, Clone());
		 ((CMyUndo*)m_hContainer)->AddUndoable(p);
		 return true;
	 }
	 return false;
 }
 //□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□//
 //描述：获得箭头坐标
 //参数：
 //		pStar	直线起始点
 //		pEnd	直线终点
 //		angle   箭头相对终点的夹角
 //		length	箭头长	
 //		Arrowlf 输出箭头左边坐标
 //		ArrowRt 输出箭头右边坐标
 //□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□//
 void CDrawObj::GetArrowPoint(CPoint pStar, CPoint pEnd, double angle, int length, POINT &Arrowlf, POINT &ArrowRt, BYTE nMode)
 {
	 double			theta;
	 double			Px, Py;
	 double			Px1, Py1, Px2, Py2;
	 double			len1, len2;

	 theta = angle *ARADIAN;	//角度转弧度

	 Px = pStar.x - pEnd.x;
	 Py = pStar.y - pEnd.y;
	 if (0)
	 {
		 //向量P旋转theta角得到向量P1
		 Px1 = Px * cos(theta) - Py * sin(theta);
		 Py1 = Px * sin(theta) + Py * cos(theta);

		 //向量P旋转-theta角得到向量P2
		 Px2 = Px * cos(-theta) - Py * sin(-theta);
		 Py2 = Px * sin(-theta) + Py * cos(-theta);

	 }
	 else
	 {
		 len1 = sin(theta);
		 len2 = cos(theta);

		 //向量P旋转theta角得到向量P1
		 Px1 = Px * len2 - Py *len1;
		 Py1 = Px * len1 + Py * len2;

		 //向量P旋转-theta角得到向量P2
		 Px2 = Px * len2 + Py * len1;
		 Py2 = -Px * len1 + Py * len2;

	 }

	 //伸缩向量至指定长度
//	 len2 = sqrt(Px2 * Px2 + Py2 * Py2);
	 if (nMode)
	 {
		 len1 = length *0.01;
		 Px1 = Px1 * len1;
		 Py1 = Py1 * len1 ;

		 Px2 = Px2 * len1 ;
		 Py2 = Py2 * len1;

	 }
	 else
	 {
		 len1 = sqrt(Px1 * Px1 + Py1 * Py1);
		 len2 = length / len1;
		 Px1 = Px1 * len2;
		 Py1 = Py1 * len2;

		 Px2 = Px2 *len2;
		 Py2 = Py2 * len2;
	 }

	 //平移变量至直线末端
	 Px1 = Px1 + pEnd.x;
	 Py1 = Py1 + pEnd.y;
	 Px2 = Px2 + pEnd.x;
	 Py2 = Py2 + pEnd.y;

	 Arrowlf.x = (int)Px1;
	 Arrowlf.y = (int)Py1;
	 ArrowRt.x = (int)Px2;
	 ArrowRt.y = (int)Py2;
 }
 ////////////////////////////////////////////////////////////////////////////
// CDrawRect

IMPLEMENT_SERIAL(CDrawRect, CDrawObj, 0 | VERSIONABLE_SCHEMA)

CDrawRect::CDrawRect()
{
	Init();
}

CDrawRect::CDrawRect(const CRect& position)
	: CDrawObj(position)
{
	ASSERT_VALID(this);
	Init();
}

void CDrawRect::Init()
{
	m_nShape = Shape_Rect;
	m_roundness.x = 16;
	m_roundness.y = 16;
	TraceMsg(_T("CDrawRect::Init\r\n"));
}

void CDrawRect::Serialize(CArchive& ar)
{
	ASSERT_VALID(this);

	CDrawObj::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << m_roundness;
	}
	else
	{
		WORD wTemp(0);
		switch (m_nVersion)
		{
		case 0: // 版本0
			ar >> m_roundness;
			break;
		case 1: // 版本1
		case 2:
			break;
		default: // 不可能出现别的版本号，以防万一手动抛出异常（也有可能读了错误类型的文件）
			AfxThrowArchiveException(CArchiveException::badSchema); // 框架函数，参数是异常类型
			break;
		}
	}
}

void CDrawRect::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_logpen.lopnWidth.x)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);
	XFORM xf = {0.0};
	CRect rect = m_position;
	CPoint				ptArrow[4]; 
	switch (m_nShape)
	{
	case Shape_Rect:
		pDC->Rectangle(rect);
// 		TraceMsg(_T("case rectangle:rect.left=%d,rect.top=%d,rect.right=%d,rect.bottom=%d\r\n"), rect.left, rect.top, rect.right, rect.bottom);
		break;

	case Shape_RoundRect:
		pDC->RoundRect(rect, m_roundness);
		break;
	case Shape_RotateRect:
		break;
	case Shape_Ellipse:
		pDC->Ellipse(rect);
		break;
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		if (m_logpen.lopnWidth.y > 1)
		{
			if (rect.top > rect.bottom)
			{
				rect.top -= m_logpen.lopnWidth.y / 2.0;
				rect.bottom += (m_logpen.lopnWidth.y) / 2.0;
			}
			else
			{
				rect.top += (m_logpen.lopnWidth.y) / 2.0;
				rect.bottom -= m_logpen.lopnWidth.y / 2.0;
			}
		}
		if (m_logpen.lopnWidth.x > 1)
		{
			if (rect.left > rect.right)
			{
				rect.left -= m_logpen.lopnWidth.x / 2;
				rect.right += (m_logpen.lopnWidth.x + 1) / 2;
			}
			else
			{
				rect.left += (m_logpen.lopnWidth.x + 1) / 2;
				rect.right -= m_logpen.lopnWidth.x / 2;
			}
		}
		pDC->MoveTo(rect.TopLeft());
		pDC->LineTo(rect.BottomRight());
		switch (m_nShape)
		{
		default:
			break;
		case Shape_LineArrow:
			ptArrow[1] = rect.BottomRight();
			GetArrowPoint(rect.TopLeft(), ptArrow[1], 30, 10* m_nDrawScale, ptArrow[0], ptArrow[2], 0);
			pDC->Polyline(ptArrow, 3);
			break;
		case Shape_LineArrow2:
			ptArrow[0] = rect.BottomRight();
			ptArrow[3] = ptArrow[0];
			GetArrowPoint(rect.TopLeft(), ptArrow[0], 30, 10* m_nDrawScale, ptArrow[1], ptArrow[2], 0);
			pDC->Polygon(ptArrow, 4);
			break;
		}
		break;

	}
	UINT nMode = pDC->SetBkMode(TRANSPARENT);

	CSize text_size1 = pDC->GetTextExtent(m_strLabel);
	text_size1.cy += 2;
	CRect rc(rect.CenterPoint(), text_size1);
	pDC->DrawText(m_strLabel, rc, DT_LEFT);
	pDC->SetBkMode(nMode);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}


int CDrawRect::GetHandleCount()
{
	int num = 8;
	ASSERT_VALID(this);
	switch (m_nShape)
	{
	case Shape_RoundRect:
	case Shape_RotateRect:
		num = 9;
		break;
	case Shape_Circle:
		num = 1;
		break;
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		num = 2;
		break;
	}
	return num;
}

// returns center of handle in logical coordinates
CPoint CDrawRect::GetHandle(UINT nHandle)
{
	ASSERT_VALID(this);
	switch (m_nShape)
	{
	case Shape_RoundRect:
		if (nHandle == 9){
			CRect rect = m_position;
			rect.NormalizeRect();
			CPoint point = rect.BottomRight();
			point.x -= m_roundness.x / 2;
			point.y -= m_roundness.y / 2;
			return point;
		}
		break;
	case Shape_RotateRect:
		if (nHandle == 9){
			CPoint point1 = CDrawObj::GetHandle(2);
			CPoint point2 = CDrawObj::GetHandle(6);
			point1.x = 3*point1.x - point2.x / 2.0;
			point1.y = 3*point1.y - point2.y / 2.0;
			return point1;
		}
		break;
	case Shape_Circle:
		nHandle = 4;
		break;
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		if (nHandle == 2) nHandle = 5;
		break;
	}
	return CDrawObj::GetHandle(nHandle);
}

HCURSOR CDrawRect::GetHandleCursor(int nHandle)
{
	ASSERT_VALID(this);
	switch (m_nShape)
	{
	case Shape_RoundRect:
	case Shape_RotateRect:
		if (nHandle == 9)
			return AfxGetApp()->LoadStandardCursor(IDC_SIZEALL);
			break;
	case Shape_Circle:
		nHandle = 4;
		break;
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		if (nHandle == 2) nHandle = 5;
		break;
	}

	return CDrawObj::GetHandleCursor(nHandle);
}

// point is in logical coordinates
void CDrawRect::MoveHandleTo(UINT nHandle, CPoint point, CView* pView)
{
	ASSERT_VALID(this);
	
	switch (m_nShape)
	{
	case Shape_RoundRect:
		if (nHandle == 9){
		CRect rect = m_position;
		rect.NormalizeRect();
		if (point.x > rect.right - 1)
			point.x = rect.right - 1;
		else if (point.x < rect.left + rect.Width() / 2)
			point.x = rect.left + rect.Width() / 2;
		if (point.y > rect.bottom - 1)
			point.y = rect.bottom - 1;
		else if (point.y < rect.top + rect.Height() / 2)
			point.y = rect.top + rect.Height() / 2;
		m_roundness.x = 2 * (rect.right - point.x);
		m_roundness.y = 2 * (rect.bottom - point.y);
		((CDABMDoc*)m_hContainer)->SetModifiedFlag();
		if (pView == NULL)
			Invalidate();
		else
			((CDrawMapView*)pView)->InvalObj(this);
		return;
	}

	case Shape_RotateRect:
		if (nHandle == 9){

		}
		break;
	case Shape_Circle:{
		CRect rect = m_position;
		rect.NormalizeRect();
		point.y = point.x - rect.left+rect.top;
		nHandle = 4;
	}
		break;
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		if (nHandle == 2) nHandle = 5;
		break;
	}
	CDrawObj::MoveHandleTo(nHandle, point, pView);
	switch (m_nShape)
	{
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		m_fAngle = atan2(m_position.bottom - m_position.top, m_position.right - m_position.left)*RADIAN;
		TraceMsg(_T("对象角度值：%.3f\r\n"), m_fAngle);
		break;
	case Shape_RotateRect:
		break;
	default:
		break;
	}
}

// rect must be in logical coordinates
BOOL CDrawRect::Intersects(const CRect& rect,BYTE nMode)
{
	ASSERT_VALID(this);
	BOOL bsuccess(FALSE);
	CRect rectT = rect;
	rectT.NormalizeRect();

	CRect fixed = m_position;
	fixed.NormalizeRect();
	if ((rectT & fixed).IsRectEmpty()==0)
		bsuccess=TRUE;

	CRgn rgn;
	switch (m_nShape)
	{
	case Shape_Rect:
		switch (nMode)
		{
		case 1:
			bsuccess = fixed.PtInRect(rectT.CenterPoint());
			break;
		case 2:
			bsuccess = rectT.PtInRect(fixed.CenterPoint());
			break;
		default:
			break;
		}
		return bsuccess;
		break;
	case Shape_RoundRect:
		switch (nMode)
		{
		case 1:
			rgn.CreateRoundRectRgn(fixed.left, fixed.top, fixed.right, fixed.bottom,
				m_roundness.x, m_roundness.y);
			bsuccess = rgn.PtInRegion(rectT.CenterPoint());
			break;
		case 2:
			bsuccess = rectT.PtInRect(fixed.CenterPoint()); 
			break;
		default:
			break;
		}
		break;

	case Shape_Ellipse:
	case Shape_Circle:
		switch (nMode)
		{
		case 1:
			rgn.CreateEllipticRgnIndirect(fixed);
			bsuccess = rgn.PtInRegion(rectT.CenterPoint());
			break;
		case 2:
			bsuccess = rectT.PtInRect(fixed.CenterPoint());
			break;
		default:
			break;
		}
		break;

	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		switch (nMode)
		{
		case 1:
		{
			int x = m_logpen.lopnWidth.x > 10 ? m_logpen.lopnWidth.x : 10;
			int y = m_logpen.lopnWidth.y > 10 ? m_logpen.lopnWidth.y : 10;
			POINT points[6];
			points[0].x = m_position.left;
			points[0].y = m_position.top;
			points[1].x = m_position.left;
			points[1].y = m_position.top;
			points[2].x = m_position.left;
			points[2].y = m_position.top;
			points[3].x = m_position.right;
			points[3].y = m_position.bottom;
			points[4].x = m_position.right;
			points[4].y = m_position.bottom;
			points[5].x = m_position.right;
			points[5].y = m_position.bottom;

			points[0].x -= sin(m_fAngle)*x;
			points[1].x -= cos(m_fAngle)*x;
			points[2].x += sin(m_fAngle)*x;
			points[3].x += sin(m_fAngle)*x;
			points[4].x += cos(m_fAngle)*x;
			points[5].x -= sin(m_fAngle)*x;

			points[0].y += cos(m_fAngle)*y;
			points[1].y -= sin(m_fAngle)*y;
			points[2].y -= cos(m_fAngle)*y;
			points[3].y -= cos(m_fAngle)*y;
			points[4].y += sin(m_fAngle)*y;
			points[5].y += cos(m_fAngle)*y;
			rgn.CreatePolygonRgn(points, 6, WINDING);
			bsuccess = rgn.PtInRegion(rectT.CenterPoint());
		}
		break;
		case 2:
			bsuccess = rectT.PtInRect(fixed.CenterPoint());
			break;
		default:

			if (bsuccess == 0)
			{
				if (fixed.Height() == 0)
				{
					fixed.bottom += 1;
					if ((rectT & fixed).IsRectEmpty()==0)
						bsuccess = TRUE;
				}
				else if (fixed.Width() == 0)
				{
					fixed.right += 1;
					if ((rectT & fixed).IsRectEmpty() == 0)
						bsuccess = TRUE;
				}
			}
			break;
		}

		break;
	}
	rgn.DeleteObject();
	return bsuccess;
}

CDrawObj* CDrawRect::Clone(void* pDoc)
{
	ASSERT_VALID(this);

	CDrawRect* pClone = new CDrawRect(m_position);
	pClone->Set(this);
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		((CDABMDoc*)pDoc)->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

void CDrawRect::Set(CDrawObj* p)
{
	CDrawObj::Set(p);
	if (p->m_nShape==Shape_RoundRect)
	{
		m_roundness =((CDrawRect*)p)->m_roundness;
	}
}

void CDrawRect::SetScale(int nScale)
{
	if (nScale^m_nScale)
	{
		m_roundness.x = (m_roundness.x *nScale*1.0) / m_nScale;
		m_roundness.y =( m_roundness.y *nScale*1.0) / m_nScale;
	}
	CDrawObj::SetScale(nScale);
}

UINT CDrawRect::OnGetProperties(PropsList& pList)
{
	static TCHAR BASED_CODE szFilter[] = _T("加工文件(*.dxf)|*.dxf|所有(*.*)|*.*||");
	CString str_Type[] = { _T("矩形"), _T("圆角矩形"), _T("旋转矩形"), _T("椭圆"), _T("标准圆"), _T("圆弧线"), _T("折线"), _T("直线"), _T("点") };
	int i = 1;
	if (pList.nCount>1&&pList.pProps)
	{
		float fscale = m_nBaseScale;
		pList.pProps[0] = new CMFCPropertyGridProperty(_T("外观"));
		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(_T("类型"), GetShapeName(), _T("对象几何类型"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("标识"), (long)GetObjType(), _T("对象作用类型：\r\n0-作业内容;\r\n1-从文件加载内容;\r\n2-视觉拍照点位置;\r\n3-视觉基准;\r\n"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("边框线宽"), m_logpen.lopnWidth.x / fscale, _T("指定对象边框粗细"), i++));
		if (m_nShape == Shape_RoundRect)
		{
			pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("倒角半径X"), m_roundness.x / fscale, _T("指定对象边框粗细"), i++));
			pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("倒角半径Y"), m_roundness.y / fscale, _T("指定对象边框粗细"), i++));
		}
		else
			i += 2;
		pProp = new CMFCPropertyGridProperty(_T("填充"), m_bBrush ? _T("有") : _T("无"), _T("选择无，无填充色"), i++);
		pProp->AddOption(_T("无"));
		pProp->AddOption(_T("有"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		CMFCPropertyGridColorProperty* pColorProp;
		if (GetObjType() != DRAWTYPE_TARGET)
		{
			pColorProp = new CMFCPropertyGridColorProperty(_T("边框颜色"), m_logpen.lopnColor, NULL, _T("指定对象边框填充颜色"), i++);
			pColorProp->EnableOtherButton(_T("其他..."));
			pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
			pList.pProps[0]->AddSubItem(pColorProp);
		}
		else
			i++;
		pColorProp = new CMFCPropertyGridColorProperty(_T("填充颜色"), m_logbrush.lbColor, NULL, _T("指定对象内部填充颜色"), i++);
		pColorProp->EnableOtherButton(_T("其他..."));
		pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
		pList.pProps[0]->AddSubItem(pColorProp);

		pList.pProps[1] = new CMFCPropertyGridProperty(_T("对象位置大小"), i++, TRUE);
		pProp = new CMyPropertyWithButton(_T("对象位置基准"), (long)m_nPosType, _T("对象坐标的标识位置：外接矩形的4顶点、4边中点、中心及重心"), i++);

		pList.pProps[1]->AddSubItem(pProp);

		CPoint pt(0, 0);
		GetPosPoint(pt);
		pProp = new CMFCPropertyGridProperty(_T("位置坐标X(mm)"), (double)pt.x / fscale, _T("表示对象位置坐标X"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("位置坐标Y(mm)"), (double)pt.y / fscale, _T("表示对象位置坐标Y"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("高度(mm)"), (double)-m_position.Height() / fscale, _T("对象的高度"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("宽度(mm)"), (double)m_position.Width() / fscale, _T("对象的宽度"), i++);
		pList.pProps[1]->AddSubItem(pProp);
		pProp = new CMFCPropertyGridProperty(_T("角度"), (float)m_fAngle, _T("对象的姿态角"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pList.pProps[2] = new CMFCPropertyGridProperty(_T("附加信息"));
		pProp = new CMFCPropertyGridProperty(_T("屏蔽"), GetFlag(FlagDisble) ? _T("是") : _T("否"), _T("对象是否可用"), i++);
		pProp->AddOption(_T("否"));
		pProp->AddOption(_T("是"));
		pList.pProps[2]->AddSubItem(pProp);
		switch (GetObjType())
		{
		case DRAWTYPE_TARGET:
			pProp = new CMFCPropertyGridProperty(_T("笔号"), (short)(m_extData.Pen_No + 1), _T("对象的使用的笔号"), i++);
			for (size_t j = 1; j < 65; j++)
			{
				CString str;
				str.Format(_T("%ld"), j);
				pProp->AddOption(str);
			}
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_HOLDER:
			pList.pProps[2] = new CMFCPropertyGridProperty(_T("加载内容"));
			pProp = new CMFCPropertyGridFileProperty(_T("文件路径"), TRUE, m_strFilePath, _T("dxf"), 0, szFilter, _T("作业内容：从.dxf文件加载的对象"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_REF:
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), (double)m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_BASE:
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		default:
			break;
		}

	}
	return pList.nCount;
}

UINT CDrawRect::OnGetPropsCount()
{
	UINT nDefault =3;
	switch (m_objType)
	{
	case DRAWTYPE_HOLDER:
	case DRAWTYPE_REF:
	case DRAWTYPE_BASE:
	case DRAWTYPE_TARGET:
	default:
		break;
	}
	return nDefault;
}

BOOL CDrawRect::SetRoundness(CPoint nSize)
{
	if (m_roundness == nSize)
		return FALSE;
	m_roundness = nSize;
	Invalidate();
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
	return TRUE;
}

BOOL CDrawRect::GetRoundness(CPoint& nSize)
{
	nSize = m_roundness;
	return TRUE;
}

BOOL CDrawRect::SetShapeAngle(float fangle)
{
	CRect rc(m_position);
	double dLength(0.0);
	double dcenter[2];
	switch (m_nShape)
	{
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		dLength = sqrt(m_position.Width()*m_position.Width() + m_position.Height()*m_position.Height());
		if (dLength<ZERO_FL)
			break;
		m_fAngle = fangle;
		fangle = fangle*ARADIAN;
		switch (m_nPosType)
		{
		case 1:
			rc.right = rc.left + dLength*cos(fangle);
			rc.bottom = rc.top + dLength*sin(fangle);
			break;
		case 5:
			rc.left = rc.right - dLength*cos(fangle);
			rc.top = rc.bottom - dLength*sin(fangle);
			break;
		case 6:
		case 7:
		case 8:
		case 2:
		case 3:
		case 4:
		case 0://
		case 9://
		default:
			dcenter[0] = (rc.left + rc.right) / 2.0;
			dcenter[1] = (rc.top + rc.bottom) / 2.0;
			rc.right = dcenter[0] + dLength*cos(fangle) / 2.0;
			rc.left = dcenter[0] - dLength*cos(fangle) / 2.0;
			rc.top = dcenter[1] - dLength*sin(fangle) / 2.0;
			rc.bottom = dcenter[1] + dLength*sin(fangle) / 2.0;
			break;
		}
		m_position = rc;
		Refresh();
		break;
	case Shape_RotateRect:
		break;
	default:break;
	}
	return TRUE;
}

BOOL CDrawRect::SetSize(CSize& size)
{
	CDrawObj::SetSize(size);
	switch (m_nShape)
	{
	case Shape_Line:
	case Shape_LineArrow:
	case Shape_LineArrow2:
		m_fAngle = atan2(m_position.bottom - m_position.top, m_position.right - m_position.left)*RADIAN;
		break;
	case Shape_RotateRect:
		break;
	default:
		break;
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////
// CDrawPoly

IMPLEMENT_SERIAL(CDrawPoly, CDrawObj, 0 | VERSIONABLE_SCHEMA)

CDrawPoly::CDrawPoly()
{
	Init();
}

CDrawPoly::CDrawPoly(const CRect& position)
	: CDrawObj(position)
{
	Init();
}

void CDrawPoly::Init()
{
	m_points = NULL;
	m_nPoints = 0;
	m_nAllocPoints = 0;
	m_bBrush = FALSE;
	m_bIsOpen = FALSE;
	m_nShape = Shape_LinePoly;
	TraceMsg(_T("CDrawPoly::Init\r\n"));
}

CDrawPoly::~CDrawPoly()
{
	if (m_points != NULL)
		delete[] m_points;
}

void CDrawPoly::Serialize( CArchive& ar )
{
	UINT i;
	CDrawObj::Serialize( ar );
	if( ar.IsStoring() )
	{
		ar << m_bIsOpen;
		ar << (WORD)m_nPoints;
		ar << (WORD) m_nAllocPoints;
		for (i = 0;i< m_nPoints; i++)
			ar << m_points[i];
	}
	else
	{
		WORD wTemp;
		switch (m_nVersion)
		{
		case 0:
			ar >> m_bIsOpen;
			ar >> wTemp; m_nPoints = wTemp;
			ar >> wTemp; m_nAllocPoints = wTemp;
			m_points = new CPoint[m_nAllocPoints];
			for (i = 0; i < m_nPoints; i++)
				ar >> m_points[i];
			break;
		case 1:
			break;
		}
	}
}

void CDrawPoly::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_logpen.lopnWidth.x)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);
	if (m_bIsOpen)
	{
		pDC->Polyline(m_points, m_nPoints);
	}
	else
		pDC->Polygon(m_points, m_nPoints);
	UINT nMode = pDC->SetBkMode(TRANSPARENT);

	CSize text_size1 = pDC->GetTextExtent(m_strLabel);
	text_size1.cy += 2;
	CRect rc(m_position.CenterPoint(), text_size1);
	pDC->DrawText(m_strLabel, rc, DT_LEFT);
	pDC->SetBkMode(nMode);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}

// position must be in logical coordinates
void CDrawPoly::MoveTo(const CRect& position, CView* pView)
{
	ASSERT_VALID(this);
	if (position == m_position)
		return;

// 	if (pView == NULL)
// 		Invalidate();
// 	else
// 		((CDrawMapView*)pView)->InvalObj(this);

	for (UINT i = 0; i < m_nPoints; i += 1)
	{
		m_points[i].x += position.left - m_position.left;
		m_points[i].y += position.top - m_position.top;
	}

	m_position = position;

	if (pView == NULL)
		Invalidate();
	else
		((CDrawMapView*)pView)->InvalObj(this);
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

int CDrawPoly::GetHandleCount()
{
	return m_nPoints;
}

CPoint CDrawPoly::GetHandle(UINT nHandle)
{
	ASSERT_VALID(this);

	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	return m_points[nHandle - 1];
}

HCURSOR CDrawPoly::GetHandleCursor(int )
{
	return AfxGetApp()->LoadStandardCursor(IDC_ARROW);
}

// point is in logical coordinates
void CDrawPoly::MoveHandleTo(UINT nHandle, CPoint point, CView* pView)
{
	ASSERT_VALID(this);
	ASSERT(nHandle >= 1 && nHandle <= m_nPoints);
	if (m_points[nHandle - 1] == point)
		return;

	m_points[nHandle - 1] = point;
	RecalcBounds(pView);

	if (pView == NULL)
		Invalidate();
	else
		((CDrawMapView*)pView)->InvalObj(this);
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
}

// rect must be in logical coordinates
BOOL CDrawPoly::Intersects(const CRect& rect,BYTE nMode)
{
	ASSERT_VALID(this);
	CRect rectT = rect;
	rectT.NormalizeRect();
	BOOL bSuccess(FALSE);
	CRgn rgn;
	if (m_nPoints < 3)
		return CDrawObj::Intersects(rect,2);
	switch (nMode)
	{
	case 1:
		rgn.CreatePolygonRgn(m_points, m_nPoints, ALTERNATE);
		bSuccess = rgn.PtInRegion(rectT.CenterPoint());
		break;
	case 2:
		bSuccess = rectT.PtInRect(m_position.CenterPoint());
		break;
	default:
		bSuccess = TRUE;
		break;
	}
	rgn.DeleteObject();
	return bSuccess;
}

CDrawObj* CDrawPoly::Clone(void* pDoc)
{
	ASSERT_VALID(this);

#pragma warning(suppress:6211)
	CDrawPoly* pClone = new CDrawPoly(m_position);
	pClone->Set(this);
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		((CDABMDoc*)pDoc)->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

void CDrawPoly::Set(CDrawObj* p)
{
	CDrawObj::Set(p);
	if (p->m_nShape == Shape_LinePoly)
	{
		if (m_points != NULL && m_nAllocPoints!=((CDrawPoly*)p)->m_nAllocPoints)
			delete[] m_points;
		m_points = new CPoint[m_nAllocPoints];
		m_nAllocPoints = ((CDrawPoly*)p)->m_nAllocPoints;
		m_nPoints = ((CDrawPoly*)p)->m_nPoints;
		memcpy_s(m_points, sizeof(CPoint) * m_nAllocPoints, ((CDrawPoly*)p)->m_points, sizeof(CPoint) * m_nPoints);
	}

}

// point is in logical coordinates
void CDrawPoly::AddPoint(const CPoint& point, CView* pView, UINT nGrow)
{
	ASSERT_VALID(this);
	if (m_nPoints == m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[m_nAllocPoints + nGrow];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) * (m_nAllocPoints + nGrow), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints += nGrow;
	}

	if (m_nPoints == 0 || m_points[m_nPoints - 1] != point)
	{
		m_points[m_nPoints++] = point;
		if (!RecalcBounds(pView))
		{
			if (pView == NULL)
				Invalidate();
			else
				((CDrawMapView*)pView)->InvalObj(this);
		}
		((CDABMDoc*)m_hContainer)->SetModifiedFlag();
	}
}

BOOL CDrawPoly::RecalcBounds(CView* pView)
{
	ASSERT_VALID(this);

	if (m_nPoints == 0)
		return FALSE;

	CRect bounds(m_points[0], CSize(0, 0));
	for (UINT i = 1; i < m_nPoints; ++i)
	{
		if (m_points[i].x < bounds.left)
			bounds.left = m_points[i].x;
		if (m_points[i].x > bounds.right)
			bounds.right = m_points[i].x;
		if (m_points[i].y > bounds.top)
			bounds.top = m_points[i].y;
		if (m_points[i].y < bounds.bottom)
			bounds.bottom = m_points[i].y;
	}

	if (bounds == m_position)
		return FALSE;

// 	if (pView == NULL)
// 		Invalidate();
// 	else
// 		((CDrawMapView*)pView)->InvalObj(this);

	m_position = bounds;

	if (pView == NULL)
		Invalidate();
	else
		((CDrawMapView*)pView)->InvalObj(this);

	return TRUE;
}

void CDrawPoly::SetScale(int nScale)
{
	if (nScale^m_nScale)
	{
		for (UINT i = 0; i < m_nPoints; i ++)
		{

			m_points[i].x = (m_points[i].x*nScale*1.0) / m_nScale;
			m_points[i].y = (m_points[i].y*nScale*1.0) / m_nScale;
		}
	}
	CDrawObj::SetScale(nScale);
}

UINT CDrawPoly::OnGetProperties(PropsList& pList)
{
	CString str_Type = _T("折线");
	static TCHAR BASED_CODE szFilter[] = _T("加工文件(*.dxf)|*.dxf|所有(*.*)|*.*||");
	int i = 1;
	pList.nCount = OnGetPropsCount();
	if (pList.nCount>1&&pList.pProps)
	{
		float fscale = m_nBaseScale;
		pList.pProps[0] = new CMFCPropertyGridProperty(_T("外观"));

		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(_T("类型"), str_Type, _T("对象几何类型"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("标识"), (long)GetObjType(), _T("对象作用类型：\r\n0-作业内容;\r\n1-从文件加载内容;\r\n2-视觉拍照点位置;\r\n3-视觉基准;"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("边框线宽"), m_logpen.lopnWidth.x / fscale, _T("指定对象边框粗细"), i++));
		pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("顶点数"), (long)m_nPoints, _T("对象顶点数"), i++));
		pProp = new CMFCPropertyGridProperty(_T("封闭"), m_bIsOpen ? _T("否") : _T("是"), _T("折线是否封闭，即首尾相连"), i++);
		pProp->AddOption(_T("是"));
		pProp->AddOption(_T("否"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("填充"), m_bBrush ? _T("有") : _T("无"), _T("选择无，无填充色"), i++);
		pProp->AddOption(_T("无"));
		pProp->AddOption(_T("有"));
		pProp->AllowEdit(FALSE);

		pList.pProps[0]->AddSubItem(pProp);

		CMFCPropertyGridColorProperty* pColorProp;
		if (GetObjType() != DRAWTYPE_TARGET)
		{
			pColorProp = new CMFCPropertyGridColorProperty(_T("边框颜色"), m_logpen.lopnColor, NULL, _T("指定对象边框填充颜色"), i++);
			pColorProp->EnableOtherButton(_T("其他..."));
			pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
			pList.pProps[0]->AddSubItem(pColorProp);
		}
		else
			i++;

		pColorProp = new CMFCPropertyGridColorProperty(_T("填充颜色"), m_logbrush.lbColor, NULL, _T("指定对象内部填充颜色"), i++);
		pColorProp->EnableOtherButton(_T("其他..."));
		pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
		pList.pProps[0]->AddSubItem(pColorProp);


		pList.pProps[1] = new CMFCPropertyGridProperty(_T("对象位置大小"), i++, TRUE);
		pProp = new CMyPropertyWithButton(_T("对象位置基准"), (long)m_nPosType, _T("对象坐标的标识位置：外接矩形的4顶点、4边中点、中心及重心"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		CPoint pt(0, 0);
		GetPosPoint(pt);
		pProp = new CMFCPropertyGridProperty(_T("位置坐标X(mm)"), (double)pt.x / fscale, _T("表示对象位置坐标X"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("位置坐标Y(mm)"), (double)pt.y / fscale, _T("表示对象位置坐标Y"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("高度(mm)"), (double)-m_position.Height() / fscale, _T("对象的高度"), i++);
		pProp->AllowEdit(FALSE);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("宽度(mm)"), (double)m_position.Width() / fscale, _T("对象的宽度"), i++);
		pProp->AllowEdit(FALSE);
		pList.pProps[1]->AddSubItem(pProp);
		pProp = new CMFCPropertyGridProperty(_T("角度"), (double)m_fAngle, _T("对象的姿态角"), i++);
		pProp->AllowEdit(FALSE);
		pList.pProps[1]->AddSubItem(pProp);

		pList.pProps[2] = new CMFCPropertyGridProperty(_T("附加信息"));
		pProp = new CMFCPropertyGridProperty(_T("屏蔽"), GetFlag(FlagDisble) ? _T("是") : _T("否"), _T("对象是否可用"), i++);
		pProp->AddOption(_T("否"));
		pProp->AddOption(_T("是"));
		pList.pProps[2]->AddSubItem(pProp);
		switch (GetObjType())
		{
		case DRAWTYPE_TARGET:
			pProp = new CMFCPropertyGridProperty(_T("笔号"), (short)(m_extData.Pen_No+1), _T("对象的使用的笔号"), i++);
			for (size_t j = 1; j < 65; j++)
			{
				CString str;
				str.Format(_T("%ld"), j);
				pProp->AddOption(str);
			}
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_HOLDER:
			pList.pProps[2] = new CMFCPropertyGridProperty(_T("加载内容"));
			pProp = new CMFCPropertyGridFileProperty(_T("文件路径"), TRUE, m_strFilePath, _T("dxf"), 0, szFilter, _T("作业内容：从.dxf文件加载的对象"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_REF:
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), (double)m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_BASE:
			break;
		default:
			break;
		}
		{

		}

	}
	return pList.nCount;
}

UINT CDrawPoly::OnGetPropsCount()
{
	UINT nDefault=3;
	switch (m_objType)
	{
	case DRAWTYPE_HOLDER:
	case DRAWTYPE_REF:
	case DRAWTYPE_BASE:
	case DRAWTYPE_TARGET:
	default:
		break;
	}
	return nDefault;
}

BOOL CDrawPoly::GetPoint(UINT nIndex, CPoint &pt)
{
	if (m_nPoints == 0||nIndex>=m_nPoints)
		return FALSE;
	pt=m_points[nIndex];
	return TRUE;
}

BOOL CDrawPoly::SetPointNum(UINT nIndex)
{
	if (nIndex < 2 || m_nPoints == nIndex)
		return FALSE;
	CPoint pt(0,0);
	if (nIndex > m_nAllocPoints)
	{
		CPoint* newPoints = new CPoint[nIndex+10];
		if (m_points != NULL)
		{
			memcpy_s(newPoints, sizeof(CPoint) * (nIndex+10), m_points, sizeof(CPoint) * m_nAllocPoints);
			delete[] m_points;
		}
		m_points = newPoints;
		m_nAllocPoints = nIndex+10;

	}
	for (UINT i = m_nPoints; i < nIndex; i++)
	{
		if (i < 2)
		{
			pt.x = i*10;
			pt.y = i*10;
		}
		else{

			pt.x = m_points[i - 1].x * 2 - m_points[i - 2].x;
			pt.y = m_points[i - 1].y * 2 - m_points[i - 2].y;
		}
		m_points[i] = pt;
	}
	m_nPoints = nIndex;
	if (!RecalcBounds())
	{
		Invalidate();
	}
	((CDABMDoc*)m_hContainer)->SetModifiedFlag();
	return TRUE;
}

BOOL CDrawPoly::GetCenterOfGravityPoint(CPoint& pt)
{
	if (m_nPoints<2)
		return FALSE;
	if (m_nPoints == 2)
		return CDrawObj::GetCenterOfGravityPoint(pt);
	double area = 0.0;//多边形面积
	double Gx = 0.0, Gy = 0.0;// 重心的x、y
	for (UINT i = 1; i <= m_nPoints; i++) {
		double dx = m_points[i%m_nPoints].x;
		double dy = m_points[i%m_nPoints].y;
		double dx1 = m_points[i-1].x;
		double dy1 = m_points[i-1].y;
		double temp = (dx *dy1  - dy *dx1 ) / 2.0;
		area += temp;
		Gx += temp * (dx + dx1) / 3.0;
		Gy += temp * (dy + dy1) / 3.0;
	}
	pt.x = Gx / area+0.5;
	pt.y = Gy / area+0.5;
	return TRUE;
}

BOOL CDrawPoly::SetPosPoint(CPoint& pt)
{
	CPoint oldpt(0);
	GetPosPoint(oldpt);
	for (UINT i = 0; i < m_nPoints; i += 1)
	{
		m_points[i] += pt- oldpt;
	}
	RecalcBounds();
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CDrawPoint

IMPLEMENT_SERIAL(CDrawPoint, CDrawObj, 0 | VERSIONABLE_SCHEMA)

CDrawPoint::CDrawPoint()
{
	Init();
}

CDrawPoint::CDrawPoint(const CRect& position)
	: CDrawObj(position)
{
	ASSERT_VALID(this);
	Init();
}

void CDrawPoint::Init()
{
	m_nShape = Shape_Point;
	TraceMsg(_T("CDrawPoint::Init\r\n"));
}

void CDrawPoint::Draw(CDC* pDC)
{
	ASSERT_VALID(this);

	CBrush brush;
	if (!brush.CreateBrushIndirect(&m_logbrush))
		return;
	CPen pen;
	if (!pen.CreatePenIndirect(&m_logpen))
		return;

	CBrush* pOldBrush;
	CPen* pOldPen;

	if (m_bBrush)
		pOldBrush = pDC->SelectObject(&brush);
	else
		pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	if (m_logpen.lopnWidth.x)
		pOldPen = pDC->SelectObject(&pen);
	else
		pOldPen = (CPen*)pDC->SelectStockObject(NULL_PEN);
	CRect rect = m_position;
	CSize sz;
	sz.cx= 10*(m_nDrawScale-1);
	sz.cy = -sz.cx;
	rect.InflateRect(sz);
	pDC->Rectangle(rect);
	pDC->MoveTo(rect.BottomRight().x, rect.TopLeft().y);
	pDC->LineTo(rect.TopLeft().x, rect.BottomRight().y);
	pDC->MoveTo(rect.TopLeft());
	pDC->LineTo(rect.BottomRight());

	UINT nMode = pDC->SetBkMode(TRANSPARENT);

	CSize text_size1 = pDC->GetTextExtent(m_strLabel);
	text_size1.cy += 2;
	
	CPoint pt=rect.CenterPoint();
	pt.Offset(0, rect.Height()/2);
	CRect rc(pt , rect.Size());
	COLORREF cl=m_logpen.lopnColor;
	
//	pDC->SetTextColor(RGB(255 - GetRValue(cl), 255 - GetGValue(cl), 255 - GetBValue(cl)));
	pDC->SetTextColor(0);
	pDC->DrawText(m_strLabel, rc, DT_LEFT);
	pDC->SetBkMode(nMode);

	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(pOldPen);
}


int CDrawPoint::GetHandleCount()
{
	return 1;
}

// returns center of handle in logical coordinates
CPoint CDrawPoint::GetHandle(UINT nHandle)
{
	ASSERT_VALID(this);
	return CDrawObj::GetHandle(9);
}

HCURSOR CDrawPoint::GetHandleCursor(int nHandle)
{
	ASSERT_VALID(this);
	return AfxGetApp()->LoadStandardCursor(IDC_HAND);
}

// point is in logical coordinates
void CDrawPoint::MoveHandleTo(UINT nHandle, CPoint point, CView* pView)
{
	ASSERT_VALID(this);
	CRect position(point.x - 50, point.y + 50, point.x + 50, point.y - 50);
	MoveTo(position, pView);
}

// rect must be in logical coordinates
BOOL CDrawPoint::Intersects(const CRect& rect,BYTE nMode)
{
	ASSERT_VALID(this);
	BOOL bSuccess(FALSE);
	CRect rectT = rect;
	rectT.NormalizeRect();

	CRect fixed = m_position;
	fixed.NormalizeRect();
	bSuccess = fixed.PtInRect(rectT.CenterPoint());
	if(!bSuccess)
		bSuccess=rectT.PtInRect(fixed.CenterPoint());
	return bSuccess;
}

CDrawObj * CDrawPoint::Clone(void * pDoc)
{
	ASSERT_VALID(this);

	CDrawPoint* pClone = new CDrawPoint(m_position);
	pClone->Set(this);
	ASSERT_VALID(pClone);

	if (pDoc != NULL)
		((CDABMDoc*)pDoc)->Add(pClone);

	ASSERT_VALID(pClone);
	return pClone;
}

UINT CDrawPoint::OnGetProperties(PropsList& pList)
{
	static TCHAR BASED_CODE szFilter[] = _T("加工文件(*.dxf)|*.dxf|所有(*.*)|*.*||");
	int i = 1;
	if (pList.nCount > 1 && pList.pProps)
	{
		float fscale = m_nBaseScale;
		pList.pProps[0] = new CMFCPropertyGridProperty(_T("外观"));
		CMFCPropertyGridProperty* pProp = new CMFCPropertyGridProperty(_T("类型"), _T("点"), _T("对象几何类型"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("标识"), (long)GetObjType(), _T("对象作用类型：\r\n0-作业内容;\r\n1-从文件加载内容;\r\n2-视觉拍照点位置;\r\n3-视觉基准;"));
		pProp->AllowEdit(FALSE);
		pList.pProps[0]->AddSubItem(pProp);

		pList.pProps[0]->AddSubItem(new CMFCPropertyGridProperty(_T("边框线宽"), m_logpen.lopnWidth.x / fscale, _T("指定对象边框粗细"), i++));
		i += 2;
		pProp = new CMFCPropertyGridProperty(_T("填充"), m_bBrush ? _T("有") : _T("无"), _T("选择无，无填充色"), i++);
		pProp->AddOption(_T("无"));
		pProp->AddOption(_T("有"));
		pProp->AllowEdit(FALSE);

		pList.pProps[0]->AddSubItem(pProp);

		CMFCPropertyGridColorProperty* pColorProp;
		if (GetObjType() != DRAWTYPE_TARGET)
		{
			pColorProp = new CMFCPropertyGridColorProperty(_T("边框颜色"), m_logpen.lopnColor, NULL, _T("指定对象边框填充颜色"), i++);
			pColorProp->EnableOtherButton(_T("其他..."));
			pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
			pList.pProps[0]->AddSubItem(pColorProp);
		}
		else
			i++;

		pColorProp = new CMFCPropertyGridColorProperty(_T("填充颜色"), m_logbrush.lbColor, NULL, _T("指定对象内部填充颜色"), i++);
		pColorProp->EnableOtherButton(_T("其他..."));
		pColorProp->EnableAutomaticButton(_T("默认"), ::GetSysColor(COLOR_3DFACE));
		pList.pProps[0]->AddSubItem(pColorProp);

		pList.pProps[1] = new CMFCPropertyGridProperty(_T("对象位置大小"), i++, TRUE);
		pProp = new CMyPropertyWithButton(_T("对象位置基准"), (long)m_nPosType, _T("对象坐标的标识位置：外接矩形的4顶点、4边中点、中心及重心"), i++);

		pList.pProps[1]->AddSubItem(pProp);

		CPoint pt(0, 0);
		GetPosPoint(pt);
		pProp = new CMFCPropertyGridProperty(_T("位置坐标X(mm)"), (double)pt.x / fscale, _T("表示对象位置坐标X"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		pProp = new CMFCPropertyGridProperty(_T("位置坐标Y(mm)"), (double)pt.y / fscale, _T("表示对象位置坐标Y"), i++);
		pList.pProps[1]->AddSubItem(pProp);

		i = 14;
		pList.pProps[2] = new CMFCPropertyGridProperty(_T("附加信息"));
		pProp = new CMFCPropertyGridProperty(_T("屏蔽"), GetFlag(FlagDisble) ? _T("是") : _T("否"), _T("对象是否可用"), i++);
		pProp->AddOption(_T("否"));
		pProp->AddOption(_T("是"));
		pList.pProps[2]->AddSubItem(pProp);
		switch (GetObjType() )
		{
		case DRAWTYPE_TARGET:
			pProp = new CMFCPropertyGridProperty(_T("笔号"), (short)(m_extData.Pen_No + 1), _T("对象的使用的笔号"), i++);
			for (size_t j = 1; j < 65; j++)
			{
				CString str;
				str.Format(_T("%ld"),j);
				pProp->AddOption(str);
			}			

			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_HOLDER:
			pList.pProps[2] = new CMFCPropertyGridProperty(_T("加载内容"));
			pProp = new CMFCPropertyGridFileProperty(_T("文件路径"), TRUE, m_strFilePath, _T("dxf"), 0, szFilter, _T("作业内容：从.dxf文件加载的对象"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_REF:
			pProp = new CMFCPropertyGridProperty(_T("视觉位置修正"), (long)m_extData.RefMark, _T("表示对象位置与哪个定位组关联"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			pProp = new CMFCPropertyGridProperty(_T("Z向偏移"), (double)m_extData.dZ, _T("表示对象位置高度与基准高度的相对偏移"), i++);
			pList.pProps[2]->AddSubItem(pProp);
			break;
		case DRAWTYPE_BASE:
			break;
		default:
			break;
		}
	}
	return pList.nCount;
}

UINT CDrawPoint::OnGetPropsCount()
{
	UINT nDefault = 3;
	switch (m_objType)
	{
	case DRAWTYPE_HOLDER:
	case DRAWTYPE_REF:
	case DRAWTYPE_BASE:
	case DRAWTYPE_TARGET:
	default:
		break;
	}
	return nDefault;
}

