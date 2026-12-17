
// DrawMapView.h : CDrawMapView 类的接口
//

#pragma once

#include "DrawObj.h"

#define HINT_UPDATE_WINDOW      0
#define HINT_UPDATE_DRAWOBJ     1
#define HINT_UPDATE_SELECTION   2
#define HINT_DELETE_SELECTION   3

class CDABMDoc;

class CDrawMapView : public CScrollView
{
	HACCEL        m_hAccel;
	CFont			m_font[2];
	CDC				m_DrawMemDC;
	CBitmap			m_bitmap;      // Offscreen bitmap
	CBitmap*		m_pOldBitmap;  // bitmap originally found in CMemDC
	BOOL			m_bMemDC;      // TRUE if CDC really is a Memory DC.
	CPoint			m_centerPt;
	CPoint			m_RdPt;//右键按下
	CPoint			m_RdPt2;//右键按下
	BOOL			m_bIsDrawing;
	BOOL			m_bIsRDrag;
	BOOL			m_bIsEnableEdit;
protected: // 仅从序列化创建
	CDrawMapView();
	DECLARE_DYNCREATE(CDrawMapView)

// 特性
public:
	static CLIPFORMAT m_cfDrawObjectFile;

	static CLIPFORMAT m_cfDraw; // custom clipboard format
	CDrawObjList m_selection;
	COLORREF m_gridColor;
	BOOL m_bActive; // is the view active?
	BOOL m_bRmouseActive;
	float m_fScale;
	UINT m_currentType;
protected:
	// added for drop-target functionality
	COleDropTarget m_dropTarget;        // for drop target functionality
	CPoint m_dragPoint;                 // current position
	CRect m_TableRc;                   // size of dragged object
	CSize m_dragSize;                   // size of dragged object
	CSize m_dragOffset;                 // offset between pt and drag object corner
	DROPEFFECT m_prevDropEffect;
	BOOL m_bDragDataAcceptable;
	PointDouble		m_dCurrentPt;

	// end of drop-target additions

public:
	CDABMDoc* GetDocument() const;
	CRect GetInitialPosition();
	BOOL ReconstructFont();

// 操作
public:
	BOOL CreateDrawDC(CDC* pDC);
	void GetDrawCenter();
	void UserDraw();
	void DrawGrid();
	void DrawTable(CDC* pDC);
	void SetTable(CRect& rect) { if(rect.Width()!=0&&rect.Height()!=0)m_TableRc = rect; };
	void DrawRulers(CDC* pDC);
	void DrawMsg(CDC* pDC, CString info);
	void ActClientToDoc(CPoint& point);
	void ActClientToDoc(CRect& rect);
	void DocToActClient(CRect& rect);
	void DocToActClient(CPoint& point);

	void PrepareMemDC();
	void MemClientToDoc(CPoint& point);
	void MemClientToDoc(CRect& rect);
	void DocToMemClient(CRect& rect);
	void DocToMemClient(CPoint& point);
	void AdjustScalView();

	CDrawObj* ObjectAtClient(const CPoint& point, CSize size);
	void UpdateObjColor();
	void UpdateObjProps();
	BOOL GetObjectInfo(COleDataObject* pDataObject,
		CSize* pSize, CSize* pOffset);
	void CloneSelection();
	void Deselect(CDrawObj* pObj);
	void SelectIndex(UINT nindex, BOOL bAdd = FALSE);
	void Select(CDrawObj* pObj, BOOL bAdd = FALSE);
	void SelectWithinRect(CRect rect, BOOL bAdd = FALSE);
	BOOL UpdateActiveItem(BYTE bSelect);
	void InvalObj(CDrawObj* pObj);
	void Remove(CDrawObj* pObj);
	void PasteNative(COleDataObject& dataObject);
	void ViewObjCenter(BOOL bAll = FALSE);
	void MoveObjToOrg();
	void MoveBufObjToPos(CPoint pt);
	// 重写
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL IsSelected(const CObject* pDocItem) const;// 容器支持
	virtual void OnActivateView(BOOL bActivate, CView* pActiveView, CView* pDeactiveView);
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual void OnInitialUpdate(); // 构造后第一次调用
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual void OnDraw(CDC* /*pDC*/);
	virtual BOOL OnScrollBy(CSize sizeScroll, BOOL bDoScroll = TRUE);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);

	// added for drop-target functionality
	virtual BOOL OnDrop(COleDataObject* pDataObject,
		DROPEFFECT dropEffect, CPoint point);
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject,
		DWORD grfKeyState, CPoint point);
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject,
		DWORD grfKeyState, CPoint point);
	virtual void OnDragLeave();
	// end of drop-target additions

// 实现
public:
	virtual ~CDrawMapView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	afx_msg void OnCancelEditCntr();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg int	 OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnEditSelectAll();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnEditProperties();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnUpdateAnySelect(CCmdUI* pCmdUI);//clear
	afx_msg void OnUpdateDrawPolygon(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawEllipse(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawLine(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawRect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawRoundRect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDrawSelect(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditProperties(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditSelectAll(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopMoveto(CCmdUI *pCmdUI);
	afx_msg void OnUpdateUndo(CCmdUI* pCmdUI);
	afx_msg void OnUpdateRedo(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();
	afx_msg void OnPopMoveto();
	afx_msg void OnEditClear();
	afx_msg void OnButtonSelect();
	afx_msg void OnButtonDrawLine();
	afx_msg void OnButtonDrawRect();
	afx_msg void OnButtonDrawEllipse();
	afx_msg void OnButtonDrawPolygon();

	afx_msg void OnButtonMoveBackward();
	afx_msg void OnButtonMoveForward();
	afx_msg void OnButtonMoveToBack();
	afx_msg void OnButtonMoveToFront();
	afx_msg void OnButtonOrg();
public:
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnClose();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};

#ifndef _DEBUG  // DrawMapView.cpp 中的调试版本
inline CDABMDoc* CDrawMapView::GetDocument() const
{ return reinterpret_cast<CDABMDoc*> (m_pDocument); }
#endif

