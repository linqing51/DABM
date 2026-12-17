
// ReBallingDlg.h : 头文件
//

#pragma once
#include "Label.h"


// CMainDlg 对话框
class CMainDlg : public CFormView
{
	DECLARE_DYNCREATE(CMainDlg)
	// 构造
public:
	CMainDlg(CWnd* pParent = NULL);	// 标准构造函数
	virtual ~CMainDlg();
	enum { IDD = IDD_REBALLING_DIALOG };

	void DlgItemDbClick(UINT idCtl,BYTE nType=0);
	CComboBox				m_cPositionChs;
	CLabel						m_lStatus;
	HBITMAP m_hGreenBitmap;
	HBITMAP m_hGrayBitmap;
	BYTE                        m_bDisMode = 0;
	CMFCButton          m_btnCheck;


protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnTimer(UINT_PTR nIDEvent);


// 实现
protected:
	// 生成的消息映射函数
	virtual void OnInitialUpdate();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheckEnable();
	afx_msg void OnBnClickedButtonHome();
	afx_msg void OnBnClickedCheckRed();
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnBnClickedButtonReset();
	afx_msg void OnBnClickedButtonPushball();
	afx_msg void OnBnClickedButtonLaser();
	afx_msg void OnBnClickedButtonClean();
	afx_msg void OnBnClickedButtonTest();
	afx_msg void OnBnClickedButtonApply();
	afx_msg void OnBnClickedButtonApply2();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedCheck00();
	afx_msg void OnBnClickedButtonTun();
	afx_msg void OnBnClickedButtonRedlight();
	afx_msg void OnBnClickedButtonBallreset();
};
