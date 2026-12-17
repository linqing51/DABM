#pragma once
#include "Label.h"


// CMyMessageBox 对话框

class CMyMessageBox : public CDialogEx
{
	DECLARE_DYNAMIC(CMyMessageBox)
	CString m_strTips;
	CString m_strTitle;
	BYTE    m_nMode = 0;
	BYTE    m_nAutoClose = 0;
	int m_nReturn;
	CLabel  m_lStatus;
public:
	CMyMessageBox(_In_opt_ LPCWSTR lpText,
		_In_opt_ LPCWSTR lpCaption,
		_In_ UINT uType,BOOL bAutoClsoe=0,CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CMyMessageBox();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_MESSAGEBOX };
#endif


	INT_PTR DoModal() override;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedAbort();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
