// drawobj.h - interface for CDrawObj and derivatives
//
// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (c) Microsoft Corporation.  All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#pragma once
#include "UndoData.h"


typedef enum PropsType_Enum { PROP_NUMERIC, PROP_STRING } PropsType;
typedef enum ObjType_Enum { DRAWTYPE_TARGET, DRAWTYPE_HOLDER, DRAWTYPE_REF, DRAWTYPE_BASE } ObjType; // 标刻内容；参考点；位置基准

typedef union PropsValue_Struct    // A result in Vision Assistant can be of type double, BOOL or string.
{
	double dVal;
	int    nVal;
	LPTSTR  strVal;
} PropsValue;

typedef struct Props_Struct
{
	BYTE  resultIndex;           // Props order
	PropsType  type;           // Props type
	PropsValue resultVal;      // Props value
} PropsDetails;

typedef struct PropsList_Struct
{
	UINT  nCount;           // Props order
	CMFCPropertyGridProperty** pProps;      // Props value
} PropsList;

typedef struct ObjExtData_Struct
{
	BYTE	Pen_No;
	UINT	RefMark;//关联的定位点或序号
	double  dZ;//Z向偏移
} ObjExtData;

/////////////////////////////////////////////////////////////////////////////
// CDrawObj - base class for all 'drawable objects'

class CDrawObj :  public CUndoData
{
protected:
	DECLARE_SERIAL(CDrawObj);
	enum Shape { Shape_Rect, Shape_RoundRect, Shape_RotateRect, Shape_Ellipse, Shape_Circle, Shape_LineArc, Shape_LinePoly, Shape_Line, Shape_Point, Shape_LineArrow, Shape_LineArrow2, LAST };
	CDrawObj();
	UINT  m_nIdentify;
	static int m_nBaseScale;
	static int		m_nDrawScale;
	virtual void Init();
	ObjType	m_objType;
	int		m_nScale;
	DWORD	m_nVersion;
	UINT	m_nPosType;
	CString	m_strFilePath;
	CString	m_strName;
	LOGPEN m_logpen;
	BOOL m_bBrush;
	LOGBRUSH m_logbrush;
	Shape m_nShape;
	float m_fAngle;//角度
	CString m_strLabel;
	// Constructors
public:
	CDrawObj(const CRect& position);
	static COLORREF m_basecolor[4];//
	// Attributes
	ObjExtData m_extData;
	CRect	m_oldposition;
	CRect	m_position;
	// 	CDocument* m_pDocument;
	HANDLE	   m_hContainer;

	const UINT& GetIdentify(){ return m_nIdentify; }
	int&	GetBaseScale(){ return m_nBaseScale; }

	void	SetLabel(CString info);
	CString	GetLabel() { return m_strLabel; };
	void	SetDisabled(BOOL bOn);
	BOOL	GetDisabled();
	void	SetVisible(BOOL bOn);
	BOOL	GetVisible();
	void	SetObjType(ObjType bType);
	ObjType	GetObjType();
	Shape	GetShapeType(){ return m_nShape; }
	CString	GetShapeName();
	void	SetObjName(CString strname);
	CString	GetObjName(){ return m_strName; }
	void	SetAssociatedFile(CString path);
	CString	GetAssociatedFile();
	UINT	GetPosType();
	void	SetPosType(UINT nType);
	virtual BOOL GetCenterOfGravityPoint(CPoint& pt);
	virtual BOOL GetPosPoint(CPoint& pt);
	virtual BOOL SetPosPoint(CPoint& pt);
	virtual BOOL SetSize(CSize& size);
	virtual float GetShapeAngle(){ return m_fAngle; };
	virtual BOOL SetShapeAngle(float fangle){ m_fAngle = fangle; return TRUE; };

	virtual int GetHandleCount();
	virtual CPoint GetHandle(UINT nHandle);
	CRect GetHandleRect(UINT nHandleID, CView* pView);
	CRect GetHandleClientRect(UINT nHandleID, CView* pView);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void SetLineWidth(int nSize );
	virtual void SetLineColor(COLORREF color);
	void EnableFill(BOOL bEnable);
	virtual void SetFillColor(COLORREF color);
	int GetScale();
// Operations
	virtual void Refresh(CView* pView = NULL);
	virtual void SetScale(int nScale);
	static void SetDrawScale(int nScale);
	static int GetDrawScale() { return m_nDrawScale; };
	virtual void Set(CDrawObj* p);
	virtual void Draw(CDC* pDC);
	enum TrackerState { normal, selected, active };
	virtual void DrawTracker(CDC* pDC, TrackerState state);
	virtual void DrawCenterCross(CDC* pDC);
	virtual void DrawBox(CDC* pDC) {};
	virtual void MoveTo(const CRect& positon, CView* pView = NULL);
	virtual int HitTest(CPoint point, CView* pView, BOOL bSelected);
	virtual int ClientHitTest(CPoint point, CView* pView, BOOL bSelected);
	virtual BOOL Intersects(const CRect& rect, BYTE nMode = 0);
	virtual void MoveHandleTo(UINT nHandle, CPoint point, CView* pView = NULL);
	virtual void OnOpen(CView* pView);
	virtual void OnEditProperties();
	virtual UINT OnGetProperties(PropsList& pList);
	virtual UINT OnGetPropsCount();
	virtual CDrawObj* Clone(void* pDoc = NULL);
	virtual void Remove();
	virtual bool AddCheckPoint(ActionType in1, COrderData in2, CUndoData* in3 = NULL);
	virtual void GetArrowPoint(CPoint pStar, CPoint pEnd, double angle, int length, POINT &Arrowlf, POINT &ArrowRt,BYTE nMode=0);
	void Invalidate(int ntype = 1);
// Implementation
public:
#ifdef _DEBUG
	void AssertValid();
#endif
	virtual ~CDrawObj();
	virtual void Serialize(CArchive& ar);
};

// special 'list' class for this application (requires afxtempl.h)
typedef CTypedPtrList<CObList, CDrawObj*> CDrawObjList;

////////////////////////////////////////////////////////////////////////
// specialized draw objects
class CDrawPoint : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawPoint);
	CDrawPoint();
	virtual void Init();

public:
	CDrawPoint(const CRect& position);

	// Implementation
public:
	virtual void Draw(CDC* pDC);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(UINT nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(UINT nHandle, CPoint point, CView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect, BYTE nMode);
	virtual CDrawObj* Clone(void* pDoc);

	virtual UINT OnGetProperties(PropsList& pList);
	virtual UINT OnGetPropsCount();

protected:

	friend class CPointTool;
};

class CDrawRect : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawRect);
	CDrawRect();
	virtual void Init();

public:
	CDrawRect(const CRect& position);

// Implementation
public:
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(UINT nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(UINT nHandle, CPoint point, CView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect, BYTE nMode);
	virtual CDrawObj* Clone(void* pDoc);
	virtual void Set(CDrawObj* p);
	virtual BOOL SetSize(CSize& size);
	virtual BOOL SetShapeAngle(float fangle);

	virtual BOOL GetRoundness(CPoint& nSize);
	virtual BOOL SetRoundness(CPoint nSize);
	virtual void SetScale(int nScale);
	virtual UINT OnGetProperties(PropsList& pList);
	virtual UINT OnGetPropsCount();

protected:
	CPoint m_roundness; // for roundRect corners

	friend class CRectTool;
};

/////////////////////////////////////////////////////////////////////////////

// class CDrawPoly;

class CDrawPoly : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawPoly);
	CDrawPoly();
	virtual void Init();

public:
	CDrawPoly(const CRect& position);

// Operations
	void AddPoint(const CPoint& point, CView* pView = NULL,UINT nGrow=10);
	BOOL RecalcBounds(CView* pView = NULL);
	BOOL SetPointNum(UINT nIndex);
	BOOL GetPoint(UINT nIndex, CPoint &pt);
	virtual BOOL SetPosPoint(CPoint& pt);
	void SetOpen(BYTE bTrue){
		m_bIsOpen = bTrue; if (m_nPoints>2) Invalidate();
	}
	BOOL IsOpen(){ return m_bIsOpen; }
	// Implementation
public:
	virtual ~CDrawPoly();
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual void MoveTo(const CRect& position, CView* pView = NULL);
	virtual BOOL GetCenterOfGravityPoint(CPoint& pt);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(UINT nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(UINT nHandle, CPoint point, CView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect, BYTE nMode);
	virtual CDrawObj* Clone(void* pDoc);
	virtual void Set(CDrawObj* p);

	virtual void SetScale(int nScale);
	virtual UINT OnGetProperties(PropsList& pList);
	virtual UINT OnGetPropsCount();

protected:
	BYTE m_bIsOpen;
	UINT m_nPoints;
	UINT m_nAllocPoints;
	CPoint* m_points;
	CDrawPoly* m_pDrawObj;
	friend class CPolyTool;
};
/*
class CDrawRotateRect : public CDrawObj
{
protected:
	DECLARE_SERIAL(CDrawRotateRect);
	CDrawRotateRect();
	virtual void Init();

public:
	CDrawRotateRect(const CRect& position);

	// Implementation
public:
	virtual void Serialize(CArchive& ar);
	virtual void Draw(CDC* pDC);
	virtual int GetHandleCount();
	virtual CPoint GetHandle(UINT nHandle);
	virtual HCURSOR GetHandleCursor(int nHandle);
	virtual void MoveHandleTo(UINT nHandle, CPoint point, CView* pView = NULL);
	virtual BOOL Intersects(const CRect& rect);
	virtual CDrawObj* Clone(void* pDoc);
	virtual void Set(CDrawObj* p);

	virtual BOOL GetRoundness(CPoint& nSize);
	virtual BOOL SetRoundness(CPoint nSize);
	virtual void SetScale(int nScale);
	virtual UINT OnGetProperties(PropsList& pList);
	virtual UINT OnGetPropsCount();

protected:
	CPoint m_roundness; // for roundRect corners

	friend class CRectTool;
};
*/
