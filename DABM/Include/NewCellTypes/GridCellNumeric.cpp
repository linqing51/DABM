// GridCellNumeric.cpp: implementation of the CGridCellNumeric class.
//
// Written by Andrew Truckle [ajtruckle@wsatkins.co.uk]
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "GridCellNumeric.h"
#include "../GridCtrl_src/inplaceedit.h"
#include "../GridCtrl_src/GridCtrl.h"

IMPLEMENT_DYNCREATE(CGridCellNumeric, CGridCell)

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

// Create a control to do the editing
BOOL CGridCellNumeric::Edit(int nRow, int nCol, CRect rect, CPoint /* point */, UINT nID, UINT nChar)
{
    m_bEditing = TRUE;
    CString sz = GetText();
    for (auto&s : mapFixString)
    {
	    if (s.second == sz)
	    {
		    sz.Format(_T("%d"), s.first);
		    break;
	    }
    }
    // CInPlaceEdit auto-deletes itself
    m_pEditWnd = new CInPlaceEdit(GetGrid(), rect, /*GetStyle() |*/ ES_NUMBER, nID, nRow, nCol,
		sz, nChar);

    return TRUE;
}

// Cancel the editing.
void CGridCellNumeric::EndEdit()
{
	if (m_pEditWnd)
	{
		CString sz;
		m_pEditWnd->GetWindowText(sz);
		int n = _tstoi(sz);
		std::map<int, CString>::iterator it= mapFixString.find(n);
		if(it!=mapFixString.end()){
			SetText(it->second);
		}else
			((CInPlaceEdit*)m_pEditWnd)->EndEdit();
	}
}

void CGridCellNumeric::SetFixNumberString(int num, CString FixString)
{
	mapFixString[num] = FixString;
}

