#pragma once
class CMyButton : public CMFCButton
{
	DECLARE_DYNCREATE(CMyButton)
	void ReconstructFont();
	void UpdateFont();

	CFont			m_font;
	LOGFONT			m_lf;
	// Construction
public:
	CMyButton();
	virtual ~CMyButton();

	// Attributes
public:
	virtual void SetFontBold(BOOL bBold, BOOL bRepaint = TRUE);
	virtual void SetFontName(const CString& strFont, BYTE byCharSet = ANSI_CHARSET, BOOL bRepaint = TRUE);
	virtual void SetFontUnderline(BOOL bSet, BOOL bRepaint = TRUE);
	virtual void SetFontItalic(BOOL bSet, BOOL bRepaint = TRUE);
	virtual void SetFontSize(int nSize, BOOL bRepaint = TRUE);
	virtual void SetFont(LOGFONT lf, BOOL bRepaint = TRUE);
protected:
	void PreSubclassWindow() override;

};
