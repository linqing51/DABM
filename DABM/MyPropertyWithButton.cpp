// MyPropertyWithButton.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MyPropertyWithButton.h"

// CMyPropertyWithButton

IMPLEMENT_DYNAMIC(CMyPropertyWithButton, CMFCPropertyGridProperty)

CMyPropertyWithButton::CMyPropertyWithButton(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr, DWORD_PTR dwData) :
CMFCPropertyGridProperty(strName, varValue, lpszDescr,dwData)
{
	m_hIconBtn = NULL;
}

CMyPropertyWithButton::~CMyPropertyWithButton()
{
}

BOOL CMyPropertyWithButton::HasButton() const
{
	return TRUE;
}

void CMyPropertyWithButton::AdjustButtonRect()
{
	ASSERT_VALID(this);
	m_rectButton = m_Rect;
	m_rectButton.left = m_rectButton.right - m_rectButton.Height()-10;
}

void CMyPropertyWithButton::OnDrawButton(CDC* pDC, CRect rect)
{
	ASSERT_VALID(this);
	ASSERT_VALID(pDC);
	ASSERT_VALID(m_pWndList);
// 	CBrush m_brush(RGB(181, 180, 180));
// 	pDC->FillRect(rect, &m_brush);
	CString str = _T(">>");
	pDC->DrawText(str, rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

}

BOOL CMyPropertyWithButton::OnEdit(LPPOINT lptClick)
{
	ASSERT_VALID(this);
	ASSERT_VALID(m_pWndList);

	m_pWndInPlace = NULL;

	CRect rectEdit;
	CRect rectSpin;

	AdjustInPlaceEditRect(rectEdit, rectSpin);

	CMFCMaskedEdit* pWndEdit = new CMFCMaskedEdit;
	DWORD dwStyle = WS_VISIBLE | WS_CHILD;

	if (!m_bEnabled)
	{
		dwStyle |= ES_READONLY;
	}

	pWndEdit->SetValidChars(_T("0123456789"));

	pWndEdit->Create(dwStyle, rectEdit, m_pWndList, AFX_PROPLIST_ID_INPLACE);
	m_pWndInPlace = pWndEdit;

	m_pWndInPlace->SetWindowText(FormatProperty());

	m_pWndInPlace->SetFont(IsModified() && m_pWndList->IsMarkModifiedProperties() ? &m_pWndList->GetBoldFont() : m_pWndList->GetFont());
	m_pWndInPlace->SetFocus();

	m_bInPlaceEdit = TRUE;
	return TRUE;
}

BOOL CMyPropertyWithButton::OnUpdateValue()
{
	ASSERT_VALID(this);
	if (CMFCPropertyGridProperty::OnUpdateValue())
	{
		return TRUE;
	}
	return FALSE;
}




// CMyPropertyWithButton 消息处理程序


