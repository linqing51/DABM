#include "stdafx.h"
#include "MyButton.h"


IMPLEMENT_DYNCREATE(CMyButton, CMFCButton)

CMyButton::CMyButton()/*:CMFCButton()*/
{
}

CMyButton::~CMyButton()
{
	m_font.DeleteObject();
}

void CMyButton::PreSubclassWindow()
{
	CMFCButton::PreSubclassWindow();
	CFont* cf = GetFont();
	if (cf != NULL)
	{
		cf->GetObject(sizeof(m_lf), &m_lf);
	}
	else
	{
		GetObject(GetStockObject(SYSTEM_FONT), sizeof(m_lf), &m_lf);
	}
}

void CMyButton::ReconstructFont()
{
/*
	EnableMenuFont(FALSE, FALSE);
*/
	m_font.DeleteObject();
	BOOL bCreated = m_font.CreateFontIndirect(&m_lf);

	ASSERT(bCreated);
	UpdateFont();
}

void CMyButton::UpdateFont()
{
	CMFCButton::SetFont(&m_font);
}

void CMyButton::SetFontBold(BOOL bBold, BOOL bRepaint /*= TRUE*/)
{
	m_lf.lfWeight = bBold ? FW_BOLD : FW_NORMAL;
	if (bRepaint)
		ReconstructFont();
}

void CMyButton::SetFontName(const CString& strFont, BYTE byCharSet /*= ANSI_CHARSET*/, BOOL bRepaint /*= TRUE*/)
{
	m_lf.lfCharSet = byCharSet;

	_tcsncpy_s(m_lf.lfFaceName, _countof(m_lf.lfFaceName), strFont, _TRUNCATE);
	if (bRepaint)
		ReconstructFont();
}

void CMyButton::SetFontUnderline(BOOL bSet, BOOL bRepaint /*= TRUE*/)
{
	m_lf.lfUnderline = bSet;
	if (bRepaint)
		ReconstructFont();
}

void CMyButton::SetFontItalic(BOOL bSet, BOOL bRepaint /*= TRUE*/)
{
	m_lf.lfItalic = bSet;
	if (bRepaint)
		ReconstructFont();
}

void CMyButton::SetFontSize(int nSize, BOOL bRepaint /*= TRUE*/)
{
	CFont cf;
	LOGFONT lf;

	cf.CreatePointFont(nSize * 10, m_lf.lfFaceName);
	cf.GetLogFont(&lf);

	m_lf.lfHeight = lf.lfHeight;
	m_lf.lfWidth = lf.lfWidth;

	if (bRepaint)
		ReconstructFont();
}

void CMyButton::SetFont(LOGFONT lf, BOOL bRepaint /*= TRUE*/)
{
	CopyMemory(&m_lf, &lf, sizeof(m_lf));
	if (bRepaint)
		ReconstructFont();
}
