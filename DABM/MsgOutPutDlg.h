#pragma once
#include "MyListBox.h"

// CMsgOutPutDlg 对话框

class CMsgOutPutDlg : public CFormView
{
	DECLARE_DYNCREATE(CMsgOutPutDlg)
	static CCriticalSection		m_Critical;

public:
	CMsgOutPutDlg();   // 标准构造函数
	virtual ~CMsgOutPutDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_MSG };
	CMyListBox m_wndOutputMsg;
	CList<CString, CString&> m_cListMsg;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:

public:
	void	AddedStatusMsg(CString Info, BOOL bClear = FALSE);
	void	AddedStatusMsgNoneT(CString Info, BOOL bClear = FALSE);
	void UpdateStatusMsg(BOOL bClear);
	void	DeleteProcessMsg();
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnEditCopy();
	afx_msg void OnEditClear();

	afx_msg void OnSize(UINT nType, int cx, int cy);
};
