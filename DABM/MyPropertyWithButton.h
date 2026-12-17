#pragma once


// CMyPropertyWithButton

class CMyPropertyWithButton : public CMFCPropertyGridProperty
{
	friend class CMFCPropertyGridCtrl;
	DECLARE_DYNAMIC(CMyPropertyWithButton)
	HICON m_hIconBtn;
public:
	CMyPropertyWithButton(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr = NULL,DWORD_PTR dwData = 0);
	virtual ~CMyPropertyWithButton();
	virtual void AdjustButtonRect();
	virtual void OnDrawButton(CDC* pDC, CRect rect);

	virtual BOOL HasButton() const;
	virtual BOOL OnEdit(LPPOINT lptClick);
	virtual BOOL OnUpdateValue();

protected:
};


