#pragma once
#include "gridctrl_src/GridCtrl.h"


// CEventsManage 对话框

class CEventsManage : public CDialogEx
{
	DECLARE_DYNAMIC(CEventsManage)
	CStringArray m_strEventNameList;
	BYTE m_bModifyEvent;
	void CreateVarList();
	void UpdateVarList();
	void UpdateVarListSize();

public:
	CEventsManage(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CEventsManage();

// 对话框数据
	enum { IDD = IDD_DIALOG_ALLEVENTS};
	CGridCtrl			m_listVar;

	BOOL m_nCurWP=0;
	CStatic m_btnSwitch;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);

	virtual BOOL OnInitDialog();
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnStnClickedButtonWp();
	afx_msg void OnBnClickedButtonUpdate();
	afx_msg void OnBnClickedButtonClean();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
