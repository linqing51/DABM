// CColorListCtrl.cpp : 实现文件
//

#include "stdafx.h"
#include "ColorListCtrl.h"

// CColorListCtrl

IMPLEMENT_DYNAMIC(CColorListCtrl, CListCtrl)

CColorListCtrl::CColorListCtrl()
: m_nRowHeight(0)
{
	m_color = RGB(0,0,0);
}

CColorListCtrl::~CColorListCtrl()
{
	m_font.DeleteObject();
	for (;m_ptrListCol.GetCount();)
	{
		SAFE_DELETE(m_ptrListCol.GetTail());
		m_ptrListCol.RemoveTail();
	}
	for (; m_ptrListItem.GetCount();)
	{
		SAFE_DELETE(m_ptrListItem.GetTail());
		m_ptrListItem.RemoveTail();
	}
	for (; m_colTextColor.GetCount();)
	{
		SAFE_DELETE(m_colTextColor.GetTail());
		m_colTextColor.RemoveTail();
	}
	for (; m_ItemTextColor.GetCount();)
	{
		SAFE_DELETE(m_ItemTextColor.GetTail());
		m_ItemTextColor.RemoveTail();
	}

}


BEGIN_MESSAGE_MAP(CColorListCtrl, CListCtrl)
	ON_WM_MEASUREITEM()
	ON_WM_MEASUREITEM_REFLECT()
//	ON_NOTIFY_REFLECT(LVN_BEGINLABELEDIT, &CColorListCtrl::OnLvnBeginlabeledit)
//	ON_NOTIFY_REFLECT(LVN_ENDLABELEDIT, &CColorListCtrl::OnLvnEndlabeledit)
END_MESSAGE_MAP()



// CColorListCtrl 消息处理程序



void CColorListCtrl::PreSubclassWindow()
{
	// TODO: 在此添加专用代码和/或调用基类
	ModifyStyle(0,LVS_OWNERDRAWFIXED);
	CListCtrl::PreSubclassWindow();
	CHeaderCtrl *pHeader = GetHeaderCtrl();
	m_Header.SubclassWindow(pHeader->GetSafeHwnd());
	CFont* cf = GetFont();
	if (cf != NULL)
	{
		cf->GetObject(sizeof(m_lf), &m_lf);
	}
	else
	{
		GetObject(GetStockObject(SYSTEM_FONT), sizeof(m_lf), &m_lf);
	}
	ReconstructFont();
}

void CColorListCtrl::ReconstructFont()
{
	m_font.DeleteObject();
	BOOL bCreated = m_font.CreateFontIndirect(&m_lf);
}

void CColorListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{

	// TODO:  添加您的代码以绘制指定项
	TCHAR lpBuffer[256];

	LV_ITEM lvi;

	lvi.mask = LVIF_TEXT | LVIF_PARAM ;
	lvi.iItem = lpDrawItemStruct->itemID ; 
	lvi.iSubItem = 0;
	lvi.pszText = lpBuffer ;
	lvi.cchTextMax = sizeof(lpBuffer);
	VERIFY(GetItem(&lvi));

	LV_COLUMN lvc, lvcprev ;
	::ZeroMemory(&lvc, sizeof(lvc));
	::ZeroMemory(&lvcprev, sizeof(lvcprev));
	lvc.mask = LVCF_WIDTH | LVCF_FMT;
	lvcprev.mask = LVCF_WIDTH | LVCF_FMT;

	CDC* pDC;
	pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rtClient;
	GetClientRect(&rtClient);
	for ( int nCol=0; GetColumn(nCol, &lvc); nCol++)
	{
		if ( nCol > 0 ) 
		{
			// Get Previous Column Width in order to move the next display item
			GetColumn(nCol-1, &lvcprev) ;
			lpDrawItemStruct->rcItem.left += lvcprev.cx ;
			lpDrawItemStruct->rcItem.right += lpDrawItemStruct->rcItem.left; 
		}

		CRect rcItem;   
		if (!GetSubItemRect(lpDrawItemStruct->itemID,nCol,LVIR_LABEL,rcItem))   
			continue;   

		::ZeroMemory(&lvi, sizeof(lvi));
		lvi.iItem = lpDrawItemStruct->itemID;
		lvi.mask = LVIF_TEXT | LVIF_PARAM;
		lvi.iSubItem = nCol;
		lvi.pszText = lpBuffer;
		lvi.cchTextMax = sizeof(lpBuffer);
		VERIFY(GetItem(&lvi));
		CRect rcTemp;
		rcTemp = rcItem;

		if (nCol==0)
		{
			rcTemp.left -=2;
		}

		if ( lpDrawItemStruct->itemState & ODS_SELECTED )
		{
			pDC->FillSolidRect(&rcTemp, GetSysColor(COLOR_HIGHLIGHT)) ;
			pDC->SetTextColor(GetSysColor(COLOR_HIGHLIGHTTEXT)) ;
		}
		else
		{
			COLORREF color = GetBkColor();
			pDC->FillSolidRect(rcTemp,color);

			stColor *bgColor=FindColBackColor(nCol);
			if (bgColor!=NULL)
			{
				pDC->FillSolidRect(rcTemp,bgColor->rgb);
			}

			bgColor=FindItemBackColor(nCol,lpDrawItemStruct->itemID);
			if (bgColor!=NULL)
			{
				pDC->FillSolidRect(rcTemp,bgColor->rgb);
			}
			
			//pDC->SetTextColor(m_color);
		}

		pDC->SelectObject(GetStockObject(DEFAULT_GUI_FONT));

		UINT   uFormat    = DT_CENTER ;
		if (m_Header.m_Format[nCol]=='0')
		{
			uFormat = DT_LEFT;
		}
		else if (m_Header.m_Format[nCol]=='1')
		{
			uFormat = DT_CENTER;
		}
		else if (m_Header.m_Format[nCol]=='2')
		{
			uFormat = DT_RIGHT;
		}
	//	TEXTMETRIC metric;
	//	pDC->GetTextMetrics(&metric);
	//	int ofst;
	//	ofst = rcItem.Height() - metric.tmHeight;
	//	rcItem.DeflateRect(0,ofst/2,0,ofst/2);
		pDC->SetTextColor(m_color);

		stColor *textColor=FindColTextColor(nCol);
		if (textColor!=NULL)
		{
			pDC->SetTextColor(textColor->rgb);
		}

		textColor=FindItemTextColor(nCol,lpDrawItemStruct->itemID);
		if (textColor!=NULL)
		{
			pDC->SetTextColor(textColor->rgb);
		}
		CFont * nOldFont; 
		nOldFont = pDC->SelectObject(&m_font);
		DrawText(lpDrawItemStruct->hDC, lpBuffer, wcslen(lpBuffer), 
			&rcItem, uFormat) ;

		pDC->SelectStockObject(SYSTEM_FONT) ;
	}

}

void CColorListCtrl::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	CListCtrl::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
}
void CColorListCtrl::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	if (m_nRowHeight>0)
	{
		lpMeasureItemStruct->itemHeight = m_nRowHeight;
	}
}
int CColorListCtrl::GetColumnCount()
{
	return m_Header.GetItemCount();
}
void CColorListCtrl::SetColumnReadOnly(int nColumn, BOOL bReadOnly)
{
}
void CColorListCtrl::SetCellReadOnly(int nRow, int nColumn, BOOL bReadOnly)
{
}
void CColorListCtrl::SetRowReadOnly(int nRow, BOOL bReadOnly)
{
}

BOOL CColorListCtrl::IsColumnReadOnly(int nColumn)
{
	return FALSE;
}

BOOL CColorListCtrl::IsRowReadOnly(int nRow)
{
	return 0;
}
BOOL CColorListCtrl::IsCellReadOnly(int nRow, int nColumn)
{
	return 0;
}
int CColorListCtrl::InsertColumn(int nCol, LPCTSTR lpszColumnHeading, int nFormat /* = LVCFMT_LEFT */, int nWidth /* = -1 */, int nSubItem /* = -1 */)
{
	m_Header.m_HChar.Add(lpszColumnHeading);
	if (nFormat==LVCFMT_LEFT)
	{
		m_Header.m_Format = m_Header.m_Format + L"0";
	}
	else if (nFormat==LVCFMT_CENTER)
	{
		m_Header.m_Format = m_Header.m_Format + L"1";
	}
	else if (nFormat==LVCFMT_RIGHT)
	{
		m_Header.m_Format = m_Header.m_Format + L"2";
	}
	else
	{
		m_Header.m_Format = m_Header.m_Format + L"1";
	}
	return CListCtrl::InsertColumn(nCol,lpszColumnHeading,nFormat,nWidth,nSubItem);
}
// Gradient - 渐变系数，立体背景用,不用渐变设为0
void CColorListCtrl::SetHeaderBackColor(int R, int G, int B, int Gradient) //设置表头背景色
{
	m_Header.m_R = R;
	m_Header.m_G = G;
	m_Header.m_B = B;
	m_Header.m_Gradient = Gradient;
}

void CColorListCtrl::SetHeaderBackColor(COLORREF color, int Gradient)
{
	m_Header.m_R = GetRValue(color);
	m_Header.m_G = GetGValue(color);
	m_Header.m_B = GetBValue(color);
	m_Header.m_Gradient = Gradient;
}

// 设置表头高度
void CColorListCtrl::SetHeaderHeight(float Height) //设置表头高度
{
	m_Header.m_Height = Height;
}

stColor* CColorListCtrl::FindColBackColor(int col) //查找列颜色
{
	for (POSITION pos = m_ptrListCol.GetHeadPosition();pos!=NULL;)
	{
		stColor *pColor = (stColor*)m_ptrListCol.GetNext(pos);
		if (pColor->nCol==col)
		{
			return pColor;
		}
	}

	return NULL;
}

void CColorListCtrl::SetColBackColor(int col,COLORREF color) //设置列颜色
{
	stColor *pColor  = FindColBackColor(col);

	if(pColor==NULL)
	{
		pColor=new stColor;
		pColor->nCol = col;
		pColor->rgb = color;
		m_ptrListCol.AddTail(pColor);
	}
	else
	{
		pColor->rgb = color;
	}
}

stColor* CColorListCtrl::FindItemBackColor(int col,int row) //查找颜色
{
	for (POSITION pos = m_ptrListItem.GetHeadPosition();pos!=NULL;)
	{
		stColor *pColor = (stColor*)m_ptrListItem.GetNext(pos);
		if (pColor->nCol==col&&pColor->nRow==row)
		{
			return pColor;
		}
	}
	return NULL;
}

void CColorListCtrl::SetItemBackColor(int col,int row,COLORREF color) //设置单元格背景色
{
	stColor *pColor=FindItemBackColor(col, row);
	
	if(pColor==NULL)
	{
		pColor= new stColor;
		pColor->nCol = col;
		pColor->nRow = row;
		pColor->rgb = color;
		m_ptrListItem.AddTail(pColor);
	}
	else
	{
		pColor->rgb = color;
	}
}
void CColorListCtrl::SetRowHeigt(int nHeight) //高置行高
{
	m_nRowHeight = nHeight;

	CRect rcWin;
	GetWindowRect(&rcWin);
	WINDOWPOS wp;
	wp.hwnd = m_hWnd;
	wp.cx = rcWin.Width();
	wp.cy = rcWin.Height();
	wp.flags = SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOOWNERZORDER | SWP_NOZORDER;
	SendMessage(WM_WINDOWPOSCHANGED, 0, (LPARAM)&wp);
}

void CColorListCtrl::SetFontSize(int nSize, BOOL bRepaint)
{
	CFont cf;
	LOGFONT lf;

	cf.CreatePointFont(nSize * 10, m_lf.lfFaceName);
	cf.GetLogFont(&lf);

	m_lf.lfHeight = lf.lfHeight;
	m_lf.lfWidth = lf.lfWidth;

	ReconstructFont();
	if (bRepaint)
		UpdateSurface();
}

void CColorListCtrl::SetHeaderTextColor(COLORREF color) //设置头部字体颜色
{
	m_Header.m_color = color;
}
BOOL CColorListCtrl::SetTextColor(COLORREF cr)  //设置字体颜色
{
	m_color = cr;
	return TRUE;
}

void CColorListCtrl::SetFontName(const CString & strFont, BYTE byCharSet, BOOL bRepaint)
{
	m_lf.lfCharSet = byCharSet;

	_tcsncpy_s(m_lf.lfFaceName, _countof(m_lf.lfFaceName), strFont, _TRUNCATE);
	ReconstructFont();
	if (bRepaint)
		UpdateSurface();
}

void CColorListCtrl::UpdateSurface()
{
	CRect(rc);
	GetWindowRect(rc);
	RedrawWindow();

	GetParent()->ScreenToClient(rc);
	GetParent()->InvalidateRect(rc, FALSE);
	GetParent()->UpdateWindow();
}

stColor* CColorListCtrl::FindColTextColor(int col)
{
	for (POSITION pos = m_colTextColor.GetHeadPosition();pos!=NULL;)
	{
		stColor *pColor = (stColor*)m_colTextColor.GetNext(pos);
		if (pColor->nCol==col)
		{
			return pColor;
		}
	}
	return NULL;
}

void CColorListCtrl::SetColTextColor(int col,COLORREF color)
{
	stColor *pColor = FindColTextColor(col);

	if(pColor==NULL)
	{
		pColor=new stColor;
		pColor->nCol = col;
		pColor->rgb = color;
		m_colTextColor.AddTail(pColor);
	}
	else
	{
		pColor->rgb = color;
	}
}

void CColorListCtrl::DisSetItemTextColor(int col, int row)
{
	for (POSITION pos = m_ItemTextColor.GetHeadPosition(); pos != NULL;)
	{
		POSITION posLast = pos;
		stColor *pColor = (stColor*)m_ItemTextColor.GetNext(pos);
		if (!pColor)
			continue;
		if ((pColor->nCol == col&&pColor->nRow == row))
		{
			SAFE_DELETE(pColor);
			m_ItemTextColor.RemoveAt(posLast);
			return ;
		}
		if ((col == -1 && pColor->nRow == row) || (row == -1 && pColor->nCol == col) || (row == -1 && col == -1))
		{
			SAFE_DELETE(pColor);
			m_ItemTextColor.RemoveAt(posLast);
			pos = m_ItemTextColor.GetHeadPosition();
		}
	}
}


stColor* CColorListCtrl::FindItemTextColor(int col,int row)
{
	for (POSITION pos = m_ItemTextColor.GetHeadPosition();pos!=NULL;)
	{
		stColor *pColor = (stColor*)m_ItemTextColor.GetNext(pos);
		if (!pColor)
			continue;
		if (pColor->nCol == col&&pColor->nRow == row)
		{
			return pColor;
		}
	}
	return NULL;
}

void CColorListCtrl::SetItemTextColor(int col,int row,COLORREF color)
{
	stColor *pColor = FindItemTextColor(col, row);

	if(pColor==NULL)
	{
		pColor=new stColor;
		pColor->nCol = col;
		pColor->nRow = row;
		pColor->rgb = color;
		m_ItemTextColor.AddTail(pColor);
	}
	else
	{
		pColor->rgb = color;
	}
}

/////////////////////////////////////////////////////////////////////////////
// CItemEdit

CItemEdit::CItemEdit()
{
}

CItemEdit::~CItemEdit()
{
}

BEGIN_MESSAGE_MAP(CItemEdit, CEdit)
	//{{AFX_MSG_MAP(CItemEdit)
	ON_WM_WINDOWPOSCHANGING()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CItemEdit message handlers

void CItemEdit::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos)
{
	lpwndpos->x = m_iXPos;
	CEdit::OnWindowPosChanging(lpwndpos);
}

/////////////////////////////////////////////////////////////////////////////
// CItemColorEdit

CItemColorEdit::CItemColorEdit()
{
}

CItemColorEdit::~CItemColorEdit()
{
}

BEGIN_MESSAGE_MAP(CItemColorEdit, CMFCColorButton)
	//{{AFX_MSG_MAP(CItemEdit)
	ON_WM_WINDOWPOSCHANGING()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CItemEdit message handlers

void CItemColorEdit::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos)
{
	lpwndpos->x = m_iXPos;
	CMFCColorButton::OnWindowPosChanging(lpwndpos);
}

void CColorListCtrl::OnLvnBeginlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}


void CColorListCtrl::OnLvnEndlabeledit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NMLVDISPINFO *pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}
