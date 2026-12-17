#pragma once


// CMyListBox

class CMyListBox : public CListBox
{
	DECLARE_DYNAMIC(CMyListBox)

public:
	CMyListBox();
	virtual ~CMyListBox();
 	int AddString(LPCTSTR lpszItem);
	void ResetContent();

protected:
	int m_nMaxWidth;
	DECLARE_MESSAGE_MAP()
};


