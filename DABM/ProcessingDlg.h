#pragma once
#include "PictureEx.h"

// CProcessingDlg 对话框

class CProcessingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CProcessingDlg)

public:
	CProcessingDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CProcessingDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_PROCESSING };
	CLabel				m_lStatus;
	CPictureEx			m_picGif;
	static 	CList<CString, CString&> m_cListMsg;
	static void AddMsg(CString Info);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg void OnPaint();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	afx_msg void OnBnClickedButtonStop();
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT	OnProcessing(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};
