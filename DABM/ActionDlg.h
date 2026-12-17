#pragma once
#include "gridctrl_src/GridCtrl.h"


// CActionDlg 对话框

class CActionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CActionDlg)

public:
	CActionDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CActionDlg();
	UINT m_nCur = 0;
	CProcessAction_NODE m_data;
	CGridCtrl			m_listData;//
	void CreateList();
	void UpdateList(BOOL bSaveAndValidate = FALSE);
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonDelete();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_ACTION };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeComboRow();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
