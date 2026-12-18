#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "afxcolorbutton.h"


// CDebugDlg 对话框

class CDebugDlg : public CFormView
{
	DECLARE_DYNCREATE(CDebugDlg)

public:
	CDebugDlg();   // 标准构造函数
	virtual ~CDebugDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_DEBUG };
	BOOL m_nRow;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedCheckDemo();
	afx_msg void OnBnClickedCheckSaveImg();
	afx_msg void OnBnClickedCheckSaveLog();
	afx_msg void OnBnClickedCheckDebuglive();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton10();
	afx_msg void OnBnClickedButton11();
	afx_msg void OnBnClickedButton12();

	afx_msg void OnBnClickedButton13();
	afx_msg void OnBnClickedButton14();
	afx_msg void OnBnClickedButton15();
	afx_msg void OnBnClickedButtonCcdsetting();
	afx_msg void OnCbnSelchangeComboPos();
	afx_msg void OnCbnSelchangeComboStyle();
	afx_msg void OnEnChangeMfceditbrowse1();
	afx_msg void OnBnClickedButtonHik();
	afx_msg void OnBnClickedCheckDemo2();
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnCbnSelchangeCombo2();
	afx_msg void OnCbnSelchangeCombo4();
	afx_msg void OnCbnSelchangeCombo3();
	CMFCColorButton m_btnIndictorColor[6];
	afx_msg void OnBnClickedMfccolorbutton(UINT idCtl);
	afx_msg void OnBnClickedCheckClean();
};
