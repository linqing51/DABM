#pragma once
#include "gridctrl_src/GridCtrl.h"



// CFlowJumpDlg 窗体视图

class CFlowJumpDlg : public CFormView
{
	DECLARE_DYNCREATE(CFlowJumpDlg)
	UINT				m_nCurrentVar;
	CGridCtrl			m_listData;
	CStringArray		m_strVarNameList;
	void CreateVarList();
	void UpdateVarList(BOOL bSaveAndValidate = FALSE);

protected:
	CFlowJumpDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CFlowJumpDlg();

public:
	enum { IDD = IDD_DIALOG_FLOW };
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedOk();
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg void OnCheckDisable();
public:
	virtual void OnInitialUpdate();
	afx_msg void OnCbnKillfocusComboStep();
	afx_msg void OnCbnSelchangeComboType();
};


