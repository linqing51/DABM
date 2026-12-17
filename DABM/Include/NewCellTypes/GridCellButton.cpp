// GridCellButton.cpp : 实现文件
//

#include "stdafx.h"
#include "../GridCtrl_src/GridCell.h"
#include "../GridCtrl_src/GridCtrl.h"

#include "GridCellButton.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CGridCellButton, CGridCell)

CGridCellButton::CGridCellButton() : CGridCell()
{
	m_bPushing = FALSE;
	m_nType=0;
	m_bEnable = TRUE;
}


// CGridCellButton 消息处理程序


CSize CGridCellButton::GetCellExtent(CDC* pDC)
{
	// Using SM_CXHSCROLL as a guide to the size of the checkbox
	int nWidth = GetSystemMetrics(SM_CXHSCROLL) + 2 * GetMargin();
	CSize	cellSize = CGridCell::GetCellExtent(pDC);
	cellSize.cx += nWidth;
	cellSize.cy = max(cellSize.cy, nWidth);
	return  cellSize;
}

// i/o:  i=dims of cell rect; o=dims of text rect
BOOL CGridCellButton::GetTextRect(LPRECT pRect)
{
	BOOL bResult = CGridCell::GetTextRect(pRect);
	return bResult;
	if (bResult)
	{
		int nWidth = GetSystemMetrics(SM_CXHSCROLL) + 2 * GetMargin();
		pRect->left += nWidth;
		if (pRect->left > pRect->right)
			pRect->left = pRect->right;
	}
	return bResult;
}

// Override draw so that when the cell is selected, a drop arrow is shown in the RHS.
BOOL CGridCellButton::Draw(CDC* pDC, int nRow, int nCol, CRect rect, BOOL bEraseBkgnd /*=TRUE*/)
{
	m_nState |= GVIS_READONLY;
	m_nState &= ~GVIS_EDITABLE;
#ifndef _WIN32_WCE
	// Store the cell's dimensions for later
	m_Rect = rect;
	UINT nStatus;
	CRect BtnRect = GetImagePlacement();
	switch (m_nType)
	{
	default:
	case 0:
		nStatus = DFCS_BUTTONPUSH;
		break;
	case 1://check
		nStatus = (m_bPushing) ? DFCS_BUTTONCHECK | DFCS_CHECKED : DFCS_BUTTONCHECK;
		break;
	case 2://push
		nStatus = (m_bPushing) ? DFCS_BUTTONPUSH | DFCS_PUSHED : DFCS_BUTTONPUSH;
		break;
	}
	// Do the draw 
	pDC->DrawFrameControl(rect, DFC_BUTTON,nStatus);

	// }
#endif
	if (m_bPushing)
		rect.DeflateRect(2, 1, 2, 1);
	BOOL bResult = CGridCell::Draw(pDC, nRow, nCol, rect, bEraseBkgnd);
	return bResult;
}

void CGridCellButton::OnClick(CPoint PointCellRelative)
{
	TraceMsg(_T("OnClick\r\n"));
	if (!m_bEnable)
		return;
	if (m_nType)
	{
		// PointCellRelative is relative to the topleft of the cell. Convert to client coords
		PointCellRelative += m_Rect.TopLeft();

		// Bail if cell is read-only
		CCellID cell = GetGrid()->GetCellFromPt(PointCellRelative);
		if (!GetGrid()->IsCellEditable(cell))
			return;
	}
	m_bPushing = !m_bPushing;
	GetGrid()->InvalidateRect(m_Rect);
}

CRect CGridCellButton::GetImagePlacement()
{
	CRect place = {0};

	return place;

}

void CGridCellButton::OnClickDown(CPoint PointCellRelative)
{
	if (!m_nType&&m_bEnable)
	{
		m_bPushing = !m_bPushing;
		GetGrid()->InvalidateRect(m_Rect);
	}
	TraceMsg(_T("OnClickDown\r\n"));
}

void CGridCellButton::Reset()
{
	m_nState = 0;
}

CWnd* CGridCellButton::GetEditWnd() const
{
	return NULL;
}

BOOL CGridCellButton::Edit(int nRow, int nCol, CRect rect, CPoint point, UINT nID, UINT nChar)
{
	return TRUE;
}

void CGridCellButton::SetPushStatus(BOOL bPushed /*= TRUE*/)
{
	m_bPushing = !m_bPushing;
	GetGrid()->InvalidateRect(m_Rect);

}

/////////////////////////////////////////////////////////////////////////////
// CInPlaceButton

CInPlaceButton::CInPlaceButton(CWnd* pParent, /* parent */ CRect& rect, /* dimensions & location */ DWORD dwStyle, /* window/combobox style */ UINT nID, /* control ID */ int nRow, int nColumn, /* row and column */ COLORREF crFore, COLORREF crBack, /* Foreground, background colour */  CString sInitText /* initial selection */ )
{

	m_nRow = nRow;
	m_nCol = nColumn;

	// Create the combobox
	DWORD dwComboStyle = WS_BORDER | WS_CHILD | WS_VISIBLE | dwStyle;
	int nHeight = rect.Height();
	rect.bottom = rect.bottom + ::GetSystemMetrics(SM_CYHSCROLL);
	if (!Create(sInitText,dwComboStyle, rect, pParent, nID)) return;

	SetFont(pParent->GetFont());

	// Subclass the button control if style includes CBS_DROPDOWN
	m_btn.SubclassDlgItem(IDC_BTNCELL, this);
	SetFocus();
}

CInPlaceButton::~CInPlaceButton()
{

}

BEGIN_MESSAGE_MAP(CInPlaceButton, CMFCButton)
	//{{AFX_MSG_MAP(CInPlaceList)
	ON_CONTROL_REFLECT(BN_PUSHED, OnPush)
	ON_WM_GETDLGCODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CInPlaceButton::PostNcDestroy()
{
	CMFCButton::PostNcDestroy();
	delete this;
}

void CInPlaceButton::OnPush()
{

}

