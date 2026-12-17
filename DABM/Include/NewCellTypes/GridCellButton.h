#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "../GridCtrl_src/GridCell.h"

// CGridCellButton

class CGridCellButton : public CGridCell
{
	friend class CGridCtrl;
	DECLARE_DYNCREATE(CGridCellButton)

public:
	CGridCellButton();
	void SetPushStatus(BOOL bPushed = TRUE);
	BOOL GetPushStatus()const { return m_bPushing; }

public:
	virtual CSize GetCellExtent(CDC* pDC);
	virtual void OnClick(CPoint PointCellRelative);
	virtual void OnClickDown(CPoint PointCellRelative);
	virtual BOOL GetTextRect(LPRECT pRect);
protected:
	CRect GetImagePlacement();

	virtual BOOL Draw(CDC* pDC, int nRow, int nCol, CRect rect, BOOL bEraseBkgnd = TRUE);

	virtual void Reset();

	virtual BOOL  Edit(int nRow, int nCol, CRect rect, CPoint point, UINT nID, UINT nChar);
	virtual CWnd* GetEditWnd() const;


protected:
	BOOL  m_bEnable;
	BOOL  m_bPushing;
	CRect m_Rect;
	int      m_nType;


};
#define IDC_BTNCELL 1002

/////////////////////////////////////////////////////////////////////////////
// CInPlaceButton window

class CInPlaceButton : public CMFCButton
{
	friend class CGridCellButton;

	// Construction
public:
	CInPlaceButton(CWnd* pParent,         // parent
		CRect& rect,           // dimensions & location
		DWORD dwStyle,         // window/combobox style
		UINT nID,              // control ID
		int nRow, int nColumn, // row and column
		COLORREF crFore, COLORREF crBack,  // Foreground, background colour
		CString sInitText);     // initial Text

	// Attributes
public:
	CMFCButton m_btn;  // subclassed button control

	// Operations
public:

protected:
	virtual void PostNcDestroy();
	// Implementation
public:
	virtual ~CInPlaceButton();

	// Generated message map functions
protected:

	DECLARE_MESSAGE_MAP()
	afx_msg void OnPush();

private:
	int		 m_nRow;
	int		 m_nCol;
};

