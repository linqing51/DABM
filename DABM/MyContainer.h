#pragma once
#include "ImageDisPlayer.h"



// CMyContainer 窗体视图

class CMyContainer : public CFormView
{
	DECLARE_DYNCREATE(CMyContainer)

protected:
	CMyContainer();           // 动态创建所使用的受保护的构造函数
	virtual ~CMyContainer();
	std::vector<CImageDisPlayer*> m_vWndList;
	std::vector<CRect> m_vWndpos;
	USHORT	m_nDefaultFontSize=15;

public:
	enum {IDD = IDD_MYCONTAINER, CONTAINER_BASE = 1100};
#ifdef AFX_DESIGN_TIME
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
	void	SetViewNum(size_t num);
	CImageDisPlayer* GetViewContainer(size_t num);

	void RecalcuView();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateDisplay(WPARAM wParam, LPARAM lParam);

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnDraw(CDC* /*pDC*/);
	afx_msg void OnDestroy();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


