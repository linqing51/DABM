#pragma once
#include "Include/Label.h"

// CErrorInfoDlg 对话框

class CErrorInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CErrorInfoDlg)
	static std::mutex 		m_Critical;
	CLabel						m_lTitle;
	CLabel						m_lErrorList;
	CEdit						m_lErrorListBox;

public:
	CErrorInfoDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CErrorInfoDlg();
	static UINT AddedErrorMsg(CString Info);
	void ShowErrorInfo();

// 对话框数据
	enum { IDD = IDD_DIALOG_ERRORINFO };
	static CStringList m_cListErr;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnErrorInfo(WPARAM wparam, LPARAM lparam);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
