#pragma once
#include "CHeaderCtrlEx.h"
// CColorListCtrl


struct stColor
{
	int nRow;
	int nCol;
	COLORREF rgb;
};

class CItemEdit : public CEdit
{
	// Construction
public:
	CItemEdit();
	// Attributes
public:
	// Operations
public:
	// Implementation
public:
	int m_iXPos;
	virtual ~CItemEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CItemEdit)
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

class CItemColorEdit : public CMFCColorButton
{
	// Construction
public:
	CItemColorEdit();
	// Attributes
public:
	// Operations
public:
	// Implementation
public:
	int m_iXPos;
	virtual ~CItemColorEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CItemEdit)
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

class CColorListCtrl : public CListCtrl
{
	DECLARE_DYNAMIC(CColorListCtrl)
	LOGFONT			m_lf;
	CFont			m_font;

protected:
	DECLARE_MESSAGE_MAP()
	virtual void PreSubclassWindow();
	void ReconstructFont();
	typedef struct EditorInfo
	{
		CWnd* m_pWnd;
		int		EditorType;
		BOOL m_bReadOnly;
	}EditorInfo;
	typedef struct CellInfo
	{
		stColor*	colorData;
		EditorInfo	iEditor;
	}CellInfo;

public:
	CHeaderCtrlEx m_Header;
	CColorListCtrl();
	virtual ~CColorListCtrl();

	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	int GetColumnCount();
	void SetColumnReadOnly(int nColumn, BOOL bReadOnly = TRUE);
	void SetCellReadOnly(int nRow, int nColumn, BOOL bReadOnly = TRUE);
	void SetRowReadOnly(int nRow, BOOL bReadOnly = TRUE);
	BOOL IsColumnReadOnly(int nColumn);
	BOOL IsRowReadOnly(int nRow);
	BOOL IsCellReadOnly(int nRow, int nColumn);

	// 行高
	int m_nRowHeight;
	int InsertColumn(int nCol, LPCTSTR lpszColumnHeading,
		int nFormat = LVCFMT_LEFT, int nWidth = -1, int nSubItem = -1);

	// Gradient - 渐变系数，立体背景用,不用渐变设为0
	void SetHeaderBackColor(int R, int G, int B, int Gradient);
	void SetHeaderBackColor(COLORREF color, int Gradient);

	// 设置表头高度
	void SetHeaderHeight(float Height);
	CPtrList m_ptrListCol;  //保存列颜色
	CPtrList m_ptrListItem; //保存Item颜色表
	CPtrList m_colTextColor; //保存列字体颜色
	CPtrList m_ItemTextColor; //保存单元格字体颜色
	stColor* FindColBackColor(int col); //查找列颜色
	stColor* FindItemBackColor(int col,int row);
	stColor* FindColTextColor(int col); //查找列字体颜色
	stColor* FindItemTextColor(int col,int row);
	void SetColBackColor(int col,COLORREF color);  //设置列颜色
	void SetItemBackColor(int col,int row,COLORREF color); //设置Item颜色
	void SetColTextColor(int col,COLORREF color);   //设置列文本颜色
	void SetItemTextColor(int col, int row, COLORREF color);
	void DisSetItemTextColor(int col, int row);
	void SetRowHeigt(int nHeight); //设置行高
	void SetFontSize(int nSize, BOOL bRepaint = TRUE);
	void SetHeaderTextColor(COLORREF color);
	COLORREF m_color;
	BOOL SetTextColor(COLORREF cr);
	void SetFontName(const CString& strFont, BYTE byCharSet = ANSI_CHARSET, BOOL bRepaint = TRUE);
	void UpdateSurface();
	afx_msg void OnLvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult);
};


