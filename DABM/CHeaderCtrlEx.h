#pragma once


// CHeaderCtrlEx

class CHeaderCtrlEx : public CHeaderCtrl
{
	DECLARE_DYNAMIC(CHeaderCtrlEx)
	LOGFONT			m_lf;
	CFont			m_font;

protected:
	DECLARE_MESSAGE_MAP()
	virtual void PreSubclassWindow();
	void ReconstructFont();

public:
	CHeaderCtrlEx();
	virtual ~CHeaderCtrlEx();
	void SetFontName(const CString& strFont, BYTE byCharSet = ANSI_CHARSET, BOOL bRepaint = TRUE);
	void SetFontSize(int nSize, BOOL bRepaint = TRUE);
	void UpdateSurface();

	afx_msg void OnPaint();
	CStringArray m_HChar;
	CString m_Format; //表示对齐类型的整型数组,0表示左对齐，1表示中间对齐，2表示右对齐

	int m_R;
	int m_G;
	int m_B;
	int m_Gradient;	// 画立体背景，渐变系数
	float m_Height;  //表头高度，这是倍数,
	COLORREF m_color;
	LRESULT OnLayout( WPARAM wParam, LPARAM lParam );
};


