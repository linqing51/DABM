#pragma once
#include "gridctrl_src/GridCtrl.h"



// CVarManageDlg 窗体视图

class CVarManageDlg : public CFormView
{
	DECLARE_DYNCREATE(CVarManageDlg)
	CStringArray		m_strVarNameList;
	CGridCtrl			m_listData;
	VarManage			m_mVm;
	std::vector<IVA_Results4Exchange>		v4ExchangeParams;//数据交换来源
	UINT				m_nCurrentVar;
	void CreateVarList();
	void UpdateVarList(BOOL bSaveAndValidate = FALSE);
	BOOL CheckRight();
protected:
	CVarManageDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CVarManageDlg();

public:
	enum { IDD = IDD_DIALOG_VARMANAGE };
	virtual void OnInitialUpdate();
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
public:
	afx_msg void OnBnClickedButtonTest();
	afx_msg void OnCbnSelchangeComboType();
	afx_msg void OnCheckDisable();
	afx_msg void OnCheckNoError();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


