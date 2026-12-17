#include "stdafx.h"
#include "TreeCtrlEX.h"
#include "TraceMsg.h"

CTreeCtrlEX::CTreeCtrlEX() : m_bSelectPending(FALSE), m_hClickedItem(NULL)
{
}


CTreeCtrlEX::~CTreeCtrlEX()
{
}

void CTreeCtrlEX::DeleteItem(_In_ HTREEITEM hItem)
{
	if (hItem == m_hSelectItemParent)
		m_hSelectItemParent = NULL;
	if (hItem == m_hFirstSelectedItem)
		m_hFirstSelectedItem = NULL;
	if (hItem == m_hClickedItem)
		m_hClickedItem = NULL;
	m_mapSelect.RemoveKey(hItem);
	m_mapColorFont.RemoveKey(hItem);
	__super::DeleteItem(hItem);
}

void CTreeCtrlEX::DeleteAllItems()
{
	m_mapSelect.RemoveAll();
	m_mapColorFont.RemoveAll();
	m_hSelectItemParent = NULL;
	m_hFirstSelectedItem = NULL;
	m_hClickedItem = NULL;
	__super::DeleteAllItems();
}

HTREEITEM CTreeCtrlEX::InsertItem(_In_z_ LPCTSTR lpszItem, _In_ HTREEITEM hParent /*= TVI_ROOT*/, _In_ HTREEITEM hInsertAfter /*= TVI_LAST*/, DWORD_PTR dwData/*=0*/)
{
	HTREEITEM hItem=__super::InsertItem(lpszItem, hParent,hInsertAfter);
	if (hItem&&dwData)
		SetItemData(hItem, dwData);
	return hItem;
}

BEGIN_MESSAGE_MAP(CTreeCtrlEX, CTreeCtrl)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_NOTIFY_REFLECT_EX(NM_SETFOCUS, OnSetfocus)
	ON_NOTIFY_REFLECT_EX(NM_KILLFOCUS, OnKillfocus)
	ON_NOTIFY_REFLECT_EX(TVN_SELCHANGED, OnSelchanged)

END_MESSAGE_MAP()

//添加设置字体、颜色、粗体的函数
void CTreeCtrlEX::SetItemFont(HTREEITEM hItem, LOGFONT& logfont)
{
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		cf.color = (COLORREF)-1;
	cf.logfont = logfont;
	m_mapColorFont[hItem] = cf;
}

void CTreeCtrlEX::SetUnderline(HTREEITEM hItem,BOOL bSet, BOOL bRepaint)
{
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		cf.logfont.lfFaceName[0] = '\0';
	cf.logfont.lfUnderline = bSet;
	m_mapColorFont[hItem] = cf;
	if (bRepaint)
	{
		Invalidate(FALSE);
	}
}


void CTreeCtrlEX::SetStrikeOut(HTREEITEM hItem, BOOL bSet, BOOL bRepaint /*= TRUE*/)
{
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		cf.logfont.lfFaceName[0] = '\0';
	cf.logfont.lfStrikeOut = bSet;
	m_mapColorFont[hItem] = cf;
//	SetItemState(hItem, bSet ? TVIS_EX_DISABLED : 0, TVIS_EX_DISABLED);
	HTREEITEM hcild = GetChildItem(hItem);  //获取子项句柄
	while (NULL != hcild)
	{
//		if (m_mapColorFont.Lookup(hcild, cf))
			m_mapColorFont[hcild].bDisbaledByParent= bSet;
		hcild = GetNextSiblingItem(hcild);    //获取兄弟的句柄
	}

	if (bRepaint)
	{
		Invalidate(FALSE);
	}
}

void CTreeCtrlEX::SetItemDisable(HTREEITEM hItem, BOOL bSet)
{

}

void CTreeCtrlEX::SetItemBold(HTREEITEM hItem, BOOL bBold)
{
	SetItemState(hItem, bBold ? TVIS_BOLD : 0, TVIS_BOLD);
}

void CTreeCtrlEX::SetItemColor(HTREEITEM hItem, COLORREF color)
{
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		cf.logfont.lfFaceName[0] = '\0';
	cf.color = color;
	m_mapColorFont[hItem] = cf;
}

BOOL CTreeCtrlEX::GetItemFont(HTREEITEM hItem, LOGFONT * plogfont)
{
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		return FALSE;
	if (cf.logfont.lfFaceName[0] == '\0')
		return FALSE;
	*plogfont = cf.logfont;
	return TRUE;

}

BOOL CTreeCtrlEX::GetItemBold(HTREEITEM hItem)
{
	return GetItemState(hItem, TVIS_BOLD) & TVIS_BOLD;
}

COLORREF CTreeCtrlEX::GetItemColor(HTREEITEM hItem)
{
	// Returns (COLORREF)-1 if color was not set
	Color_Font cf;
	if (!m_mapColorFont.Lookup(hItem, cf))
		return (COLORREF)-1;
	return cf.color;

}
//添加WM_PAINT 信息监控，重载OnPaint()函数来实现绘制

afx_msg void CTreeCtrlEX::OnPaint()
{
	//获取当前绘制对象的DC
	CPaintDC dc(this);

	// 使用将要绘制的对象的DC创建一个memory DC
	//memory device context的概念：是在内存中创建一个结构来反映一个显示（屏幕区域、窗口、
	//打印机等）的表面。可以用来先在内存中准备好要显示的图像，从而实现双缓存，提高刷新
	//速度减少刷新时产生的闪烁。
	CDC memDC;
	//从当前DC创建内存对象
	memDC.CreateCompatibleDC(&dc);

	//定义CRect对象，用来确定区域
	CRect rcClip, rcClient;
	//获取当前对象的边界区域
	dc.GetClipBox(&rcClip);
	//获取当前对象的用户区域
	GetClientRect(&rcClient);

	// Select a compatible bitmap into the memory DC
	//创建一个bmp文件，作为memDC的内容
	//该文件的大小与用于区域相同
	CBitmap bitmap;
	bitmap.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	memDC.SelectObject(&bitmap);

	// Set clip region to be same as that in paint DC
	//通过对象的边界区域创建CRgn对象
	CRgn rgn;
	rgn.CreateRectRgnIndirect(&rcClip);
	memDC.SelectClipRgn(&rgn);
	rgn.DeleteObject();


	// First let the control do its default drawing.
	//首先让控件自己进行默认的绘制，绘制到内存中
	CWnd::DefWindowProc(WM_PAINT, (WPARAM)memDC.m_hDC, 0);

	//获取树状控件的第一个节点
	HTREEITEM hItem = GetFirstVisibleItem();

	//遍历这棵树
	int n = GetVisibleCount() + 1;
	while (hItem && n--)
	{
		CRect rect;

		// Do not meddle with selected items or drop highlighted items
		//不对选中的节点和实行拖放功能的节点进行操作
		UINT selflag = TVIS_DROPHILITED | TVIS_SELECTED;

		//定义字体、颜色
		Color_Font cf;


		//设置字体
		if (!(GetItemState(hItem, selflag) & selflag)
			&& m_mapColorFont.Lookup(hItem, cf))
		{
			CFont *pFontDC;
			CFont fontDC;
			LOGFONT logfont;

			if (cf.logfont.lfFaceName[0] != '\0')
			{
				//用户定义了字体
				logfont = cf.logfont;
			}
			else
			{
				// 用户没有定义，使用系统字体
				CFont *pFont = GetFont();
				pFont->GetLogFont(&logfont);
				logfont.lfUnderline = cf.logfont.lfUnderline;
				logfont.lfStrikeOut = cf.logfont.lfStrikeOut;
			}

			//用户是否设定节点为加粗
			if (GetItemBold(hItem))
				logfont.lfWeight = 700;
			//创建字体
			fontDC.CreateFontIndirect(&logfont);
			pFontDC = memDC.SelectObject(&fontDC);

			//设置字体颜色
			if (logfont.lfStrikeOut||cf.bDisbaledByParent)
				memDC.SetTextColor(0x808080);
			else	if (cf.color != (COLORREF)-1)
				memDC.SetTextColor(cf.color);
			//获取节点文字
			CString sItem = GetItemText(hItem);

			//获取节点区域
			GetItemRect(hItem, &rect, TRUE);
			//设置背景色为系统色
			memDC.SetBkColor(GetSysColor(COLOR_WINDOW));
			//向内存中的图片写入内容,为该节点的内容
			memDC.TextOut(rect.left + 2, rect.top + 1, sItem);

			memDC.SelectObject(pFontDC);
		}
		hItem = GetNextVisibleItem(hItem);
	}


	dc.BitBlt(rcClip.left, rcClip.top, rcClip.Width(), rcClip.Height(), &memDC,
		rcClip.left, rcClip.top, SRCCOPY);

}

void CTreeCtrlEX::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	SetCapture();
	UINT nHitFlags = 0;
	HTREEITEM hClickedItem = HitTest(point, &nHitFlags);

	// Must invoke label editing explicitly. The base class OnLButtonDown would normally
	// do this, but we can't call it here because of the multiple selection...
	if (!(nFlags&(MK_CONTROL | MK_SHIFT)) && (GetStyle() & TVS_EDITLABELS) && (nHitFlags & TVHT_ONITEMLABEL))
		if (hClickedItem == GetSelectedItem())
		{
			// Clear multple selection before label editing
			ClearSelection();
//			SelectItem(hClickedItem);
			m_mapSelect.RemoveAll();
			if (m_hSelectItemParent==GetParentItem(hClickedItem))
			{
				m_mapSelect[hClickedItem] = 1;
			}
			return;
		}


	m_hClickedItem = hClickedItem;
	if (nHitFlags & TVHT_ONITEM)
	{
		SetFocus();

		// Is the clicked item already selected ?
		BOOL bIsClickedItemSelected = GetItemState(hClickedItem, TVIS_SELECTED) & TVIS_SELECTED;

		if (bIsClickedItemSelected)
		{
			// Maybe user wants to drag/drop multiple items!
			// So, wait until OnLButtonUp() to do the selection stuff. 
			m_bSelectPending = TRUE;
		}
		else
		{
			SelectMultiple(hClickedItem, nFlags, point);
			m_bSelectPending = FALSE;
		}
		if (nFlags&(MK_CONTROL | MK_SHIFT))
			return;
	}
	CTreeCtrl::OnLButtonDown(nFlags, point);
}

void CTreeCtrlEX::SelectMultiple(HTREEITEM hClickedItem, UINT nFlags, CPoint point)
{
	if (!hClickedItem)
		return;
	// Start preparing an NM_TREEVIEW struct to send a notification after selection is done
	NM_TREEVIEW tv;
	memset(&tv.itemOld, 0, sizeof(tv.itemOld));

	CWnd* pWnd = GetParent();
	m_bSelectionComplete = FALSE;
	// Is the clicked item already selected ?
	BOOL bIsClickedItemSelected = GetItemState(hClickedItem, TVIS_SELECTED) & TVIS_SELECTED;
	HTREEITEM hp = GetParentItem(hClickedItem);
	// We want the newly selected item to toggle its selected state,
	// so unselect now if it was already selected before
	if (nFlags & MK_SHIFT)
	{
		// Select from first selected item to the clicked item
		if (!m_hFirstSelectedItem)
		{
			m_hFirstSelectedItem = hClickedItem;
			m_hSelectItemParent = GetParentItem(m_hFirstSelectedItem);
		}

		SelectItems(m_hFirstSelectedItem, hClickedItem);
		return;
	}
	else if (nFlags & MK_CONTROL)
	{
		// Must synthesize a TVN_SELCHANGING notification
		if (pWnd)
		{
			tv.hdr.hwndFrom = GetSafeHwnd();
			tv.hdr.idFrom = GetWindowLong(GetSafeHwnd(), GWL_ID);
			tv.hdr.code = TVN_SELCHANGING;

			tv.itemNew.hItem = hClickedItem;
			tv.itemNew.state = GetItemState(hClickedItem, 0xffffffff);
			tv.itemNew.lParam = GetItemData(hClickedItem);

			tv.itemOld.hItem = NULL;
			tv.itemOld.mask = 0;

			tv.action = TVC_BYMOUSE;

			tv.ptDrag.x = point.x;
			tv.ptDrag.y = point.y;

			pWnd->SendMessage(WM_NOTIFY, tv.hdr.idFrom, (LPARAM)&tv);
		}
		if (bIsClickedItemSelected)
		{
			m_mapSelect.RemoveKey(hClickedItem);
			SetItemState(hClickedItem, 0, TVIS_SELECTED);
		}
		else
		{
			if (m_hSelectItemParent == hp)
			{
				m_mapSelect[hClickedItem] = 1;
			}
			//			SelectItem(hClickedItem);
// 			SetItemState(hClickedItem, TVIS_SELECTED, TVIS_SELECTED);
		}
	}
	else
	{
		// Clear selection of all "multiple selected" items first
		ClearSelection();
		m_mapSelect.RemoveAll();
		m_mapSelect[hClickedItem] = 1;
		m_hSelectItemParent = GetParentItem(hClickedItem);
		// Then select the clicked item
 //		SelectItem(hClickedItem);
// 		SetItemState(hClickedItem, TVIS_SELECTED, TVIS_SELECTED);
	}
	for (auto p= m_mapSelect.PGetFirstAssoc();p!=NULL;p= m_mapSelect.PGetNextAssoc(p))
	{
		HTREEITEM hItem = (HTREEITEM)p->key;
		SetItemState(hItem, TVIS_SELECTED, TVIS_SELECTED);
	}
	m_hFirstSelectedItem = hClickedItem;
	m_bSelectionComplete = TRUE;

	if (pWnd)
	{
		tv.hdr.hwndFrom = GetSafeHwnd();
		tv.hdr.idFrom = GetWindowLong(GetSafeHwnd(), GWL_ID);
		tv.hdr.code = TVN_SELCHANGED;

		tv.itemNew.hItem = m_hClickedItem;
		tv.itemNew.state = GetItemState(m_hClickedItem, 0xffffffff);
		tv.itemNew.lParam = GetItemData(m_hClickedItem);
		tv.itemNew.mask = TVIF_HANDLE | TVIF_STATE | TVIF_PARAM;

		tv.action = TVC_UNKNOWN;

		pWnd->SendMessage(WM_NOTIFY, tv.hdr.idFrom, (LPARAM)&tv);
	}

}

///
// Clear selected state on all visible items
void CTreeCtrlEX::ClearSelection(BOOL bMultiOnly/*=FALSE*/)
{
	for (HTREEITEM hItem = GetRootItem(); hItem != NULL; hItem = GetNextVisibleItem(hItem))
		if (GetItemState(hItem, TVIS_SELECTED) & TVIS_SELECTED)
			SetItemState(hItem, 0, TVIS_SELECTED);
}



void CTreeCtrlEX::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	ReleaseCapture();
	if (m_bSelectPending)
	{
		// A select has been waiting to be performed here
		SelectMultiple(m_hClickedItem, nFlags, point);
		m_bSelectPending = FALSE;
	}
	m_hClickedItem = NULL;

#ifdef DEBUG
	CString str;
	str.Format(_T("Up选择的数量：%d\n"),m_mapSelect.GetCount());
	TraceMsg(str);
#endif // DEBUG
	CTreeCtrl::OnLButtonUp(nFlags, point);
}

///
// Get number of selected items
UINT CTreeCtrlEX::GetSelectedCount() const
{
	UINT uCount = 0;
// 	if (!m_hSelectItemParent)
// 		return uCount;
	for (HTREEITEM hItem = GetChildItem(m_hSelectItemParent ? m_hSelectItemParent : TVI_ROOT); hItem != NULL; hItem = GetNextSiblingItem(hItem))
		if (GetItemState(hItem, TVIS_SELECTED) & TVIS_SELECTED)
			uCount++;

	return uCount;
}

std::vector<USHORT>  CTreeCtrlEX::GetItemLevels(HTREEITEM hItem)
{
	std::vector<USHORT> vIndex;
	USHORT nIndex ;

	for (HTREEITEM hp, hChild; hItem;hItem = hp)
	{
		nIndex = 0;
		hp = GetParentItem(hItem);
		for (hChild = GetChildItem(hp ? hp : TVI_ROOT); hChild != NULL; hChild = GetNextSiblingItem(hChild))
		{
			if (hChild == hItem)
			{
				vIndex.insert(vIndex.begin(), nIndex);
				break;
			}
			nIndex++;
		}
	}
	return vIndex;
}

std::vector<USHORT> CTreeCtrlEX::GetIndexOfSelect(BYTE bBigOrder)
{
	std::vector<USHORT> vIndex;

	int nIndex = 0;
	if(!m_mapSelect.GetCount())
		return vIndex;
	HTREEITEM hItem;
	std::vector<USHORT> vLevels;
	for (auto p = m_mapSelect.PGetFirstAssoc(); p != NULL; p = m_mapSelect.PGetNextAssoc(p))
	{
		hItem = (HTREEITEM)p->key;
		vLevels = GetItemLevels(hItem);
		if (!vLevels.size())
			break;
		vIndex.push_back(vLevels.back());
	}
	if(bBigOrder)
		std::sort(vIndex.begin(), vIndex.end(),std::greater<USHORT>());
	else
		std::sort(vIndex.begin(), vIndex.end(),std::less_equal<USHORT>());
	return vIndex;
}

std::vector<USHORT>  CTreeCtrlEX::GetSelectLevels()
{
	std::vector<USHORT> vLevels;
	if (!m_mapSelect.GetCount())
		return vLevels;
	HTREEITEM hItem = (HTREEITEM)m_mapSelect.PGetFirstAssoc()->key;
	vLevels =GetItemLevels(hItem);
	return vLevels;
}

///
// Select visible items between specified 'from' and 'to' item (including these!)
// If the 'to' item is above the 'from' item, it traverses the tree in reverse 
// direction. Selection on other items is cleared!

BOOL CTreeCtrlEX::SelectItems(HTREEITEM hFromItem, HTREEITEM hToItem)
{
	if (!(hFromItem&&hToItem))
		return FALSE;	// Items not visible in tree
	HTREEITEM hItem = GetParentItem(hFromItem);
	if (m_hSelectItemParent != hItem)
		return FALSE;	// Items not visible in tree
	hItem = GetParentItem(hToItem);
	if (m_hSelectItemParent != hItem)
		return FALSE;	// Items not visible in tree
	hItem = GetChildItem(m_hSelectItemParent?m_hSelectItemParent: TVI_ROOT);
	while (hItem && hItem != hFromItem && hItem != hToItem)
		hItem = GetNextSiblingItem(hItem);


	BOOL bReverse = hItem == hToItem;

	// "Really" select the 'to' item (which will deselect 
	// the previously selected item)

//	SelectItem(hToItem);

	// Go through all visible items again and select/unselect

	hItem = GetChildItem(m_hSelectItemParent ? m_hSelectItemParent : TVI_ROOT);
	BOOL bSelect = FALSE;

	while (hItem)
	{
		if (hItem == (bReverse ? hToItem : hFromItem))
			bSelect = TRUE;

		if (bSelect)
		{
			if (!(GetItemState(hItem, TVIS_SELECTED) & TVIS_SELECTED))
			{
				SetItemState(hItem, TVIS_SELECTED, TVIS_SELECTED);
				m_mapSelect[hItem] = 1;
			}
		}
		else
		{
			if (GetItemState(hItem, TVIS_SELECTED) & TVIS_SELECTED)
			{
				m_mapSelect.RemoveKey(hItem);
				SetItemState(hItem, 0, TVIS_SELECTED);
			}
		}

		if (hItem == (bReverse ? hFromItem : hToItem))
			bSelect = FALSE;

		hItem = GetNextSiblingItem(hItem);
	}

	return TRUE;
}

void CTreeCtrlEX::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	UINT nHitFlags = 0;
	HTREEITEM hClickedItem = HitTest(point, &nHitFlags);
	m_hClickedItem = hClickedItem;
	if (nHitFlags & TVHT_ONITEM)
	{
		SetFocus();

		// Is the clicked item already selected ?
		BOOL bIsClickedItemSelected = GetItemState(hClickedItem, TVIS_SELECTED) & TVIS_SELECTED;

		if (bIsClickedItemSelected)
		{
// 			for (auto p = m_mapSelect.PGetFirstAssoc(); p != NULL; p = m_mapSelect.PGetNextAssoc(p))
// 			{
// 				HTREEITEM hItem = (HTREEITEM)p->key;
// 				SetItemState(hItem, TVIS_SELECTED, TVIS_SELECTED);
// 			}
			m_bSelectPending = TRUE;
		}
		else
		{
			SelectMultiple(hClickedItem, nFlags, point);
			m_bSelectPending = FALSE;
		}
	}
	else
		CTreeCtrl::OnRButtonDown(nFlags, point);
}


void CTreeCtrlEX::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
 	CTreeCtrl::OnRButtonUp(nFlags, point);
	return;
// 	SetFocus();
	if (m_bSelectPending)
	{
		for (auto p = m_mapSelect.PGetFirstAssoc(); p != NULL; p = m_mapSelect.PGetNextAssoc(p))
		{
			HTREEITEM hItem = (HTREEITEM)p->key;
			SetItemState(hItem, TVIS_SELECTED, TVIS_SELECTED);
		}
	}
	m_hClickedItem = NULL;

}
///
// Intercept TVN_SELCHANGED and pass it only to the parent window of the
// selection process is finished

BOOL CTreeCtrlEX::OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult)
{
	// Return TRUE if selection is not complete. This will prevent the 
	// notification from being sent to parent.
	return !m_bSelectionComplete;
}

///
// Ensure the multiple selected items are drawn correctly when loosing/getting
// the focus

BOOL CTreeCtrlEX::OnSetfocus(NMHDR* pNMHDR, LRESULT* pResult)
{
	Invalidate();
	*pResult = 0;
	return FALSE;
}

BOOL CTreeCtrlEX::OnKillfocus(NMHDR* pNMHDR, LRESULT* pResult)
{
//	Invalidate();
//	*pResult = 0;
	return FALSE;
}


///
// Select/unselect item without unselecting other items
BOOL CTreeCtrlEX::SelectItem(HTREEITEM hItem, BOOL bSelect/*=TRUE*/)
{
	HTREEITEM hp = GetParentItem(hItem);
	auto pa=m_mapSelect.PLookup(hItem);
	if (pa)
	{
		if (!bSelect)
		{
			m_mapSelect.RemoveKey(hItem);
			SetItemState(hItem, 0, TVIS_SELECTED);
		}
		return TRUE;
	}
	else if (bSelect)
	{
		m_hFirstSelectedItem = hItem;
		if (m_hSelectItemParent == hp)
		{
			m_mapSelect[hItem] = 1;
			SetItemState(hItem, TVIS_SELECTED, TVIS_SELECTED);
		}
	}
	return TRUE;
}

