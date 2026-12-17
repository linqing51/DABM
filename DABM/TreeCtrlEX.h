#pragma once
#include "afxcmn.h"
class CTreeCtrlEX :
	public CTreeCtrl
{
	BOOL		m_bSelectPending;
	BOOL		m_bSelectionComplete;

	HTREEITEM	m_hClickedItem;
	HTREEITEM	m_hSelectItemParent=NULL;
	HTREEITEM	m_hFirstSelectedItem = NULL;
	int     m_nSelectLevel=-1;
public:
	CTreeCtrlEX();
	~CTreeCtrlEX();
	// Removes the specified item from the control.
	void DeleteItem(_In_ HTREEITEM hItem);

	// Removes all items from the control.
	void DeleteAllItems();
	HTREEITEM InsertItem(_In_z_ LPCTSTR lpszItem, _In_ HTREEITEM hParent = TVI_ROOT,
		_In_ HTREEITEM hInsertAfter = TVI_LAST, DWORD_PTR dwData=0);

	void SetItemFont(HTREEITEM hItem, LOGFONT& logfont);
	virtual void SetUnderline(HTREEITEM hItem, BOOL bSet, BOOL bRepaint = FALSE);
	virtual void SetStrikeOut(HTREEITEM hItem, BOOL bSet, BOOL bRepaint = FALSE);

	void SetItemDisable(HTREEITEM hItem, BOOL bSet);
	void SetItemBold(HTREEITEM hItem, BOOL bBold);
	void SetItemColor(HTREEITEM hItem, COLORREF color);
	BOOL GetItemFont(HTREEITEM hItem, LOGFONT * plogfont);
	BOOL GetItemBold(HTREEITEM hItem);
	COLORREF GetItemColor(HTREEITEM hItem);
	void SetSelectLevel(UINT nlevel) { m_nSelectLevel = nlevel; };
	void SetSelectedParent(HTREEITEM hItem) { m_hSelectItemParent = hItem; };
	void ClearSelection(BOOL bMultiOnly = FALSE);
	BOOL SelectItem(HTREEITEM hItem, BOOL bSelect = TRUE);
	UINT GetSelectedCount() const;
	std::vector<USHORT> GetItemLevels(HTREEITEM hItem);
	std::vector<USHORT> GetSelectLevels();
	std::vector<USHORT> GetIndexOfSelect(BYTE bBigOrder=FALSE);
	//	void EnableMultiSelect(BOOL bMulti = FALSE);
protected:
	BOOL SelectItems(HTREEITEM hFromItem, HTREEITEM hToItem);
	void SelectMultiple(HTREEITEM hClickedItem, UINT nFlags, CPoint point);
protected:
	struct Color_Font
	{
		BYTE bDisbaledByParent=0;
		COLORREF color=0;
		LOGFONT logfont={0};
	};
	//使用CMap来保存各个Item对应的字体、颜色信息
	CMap< void*, void*, Color_Font, Color_Font& > m_mapColorFont;
	//使用CMap来保存选中
	CMap< void*, void*,UINT, UINT > m_mapSelect;
public:
	DECLARE_MESSAGE_MAP()
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetfocus(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg BOOL OnKillfocus(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg BOOL OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult);

};

