#pragma once
#include "Include/Label.h"
#include "PrjFileMng.h"
#include "MyButton.h"

// CHeadDlg 窗体视图

class CHeadDlg : public CFormView
{
	DECLARE_DYNCREATE(CHeadDlg)
	CLabel						m_lStatus[4];

protected:
	CHeadDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CHeadDlg();
	CPrjFileMng* m_pPrjFileMngDlg;
public:
	enum { IDD = IDD_DIALOG_HEAD };
	CMyButton m_BtnAuto;
	CMyButton m_BtnStop;
	CMyButton m_BtnReset;
	CMyButton m_BtnHome;
	CMyButton m_BtnData;
	CMyButton m_BtnSetting;
	CMyButton m_BtnLogin;
	CMyButton m_Btn[3];


#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedMenubuttonUser();
public:
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedButtonViewSetting();
	afx_msg void OnBnClickedButtonHome();
	afx_msg void OnBnClickedButtonHomeSet();
	afx_msg void OnBnClickedButtonDataView();
	afx_msg void OnBnClickedButtonAuto();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedButtonReset();
	afx_msg void OnBnClickedButtonSavecfg();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	afx_msg void OnBnClickedButtonIoview();
	afx_msg void OnBnClickedCheckN2();
	afx_msg void OnStnClickedStatic3();
	afx_msg void OnStnDblclickStatic2();
	afx_msg void OnStnClickedStatic4();
};


