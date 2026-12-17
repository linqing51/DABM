#pragma once
#include "gridctrl_src/GridCtrl.h"


// CDataExChangeDlg 对话框

class CDataExChangeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDataExChangeDlg)
	UINT m_nSeg;
	CVisionFncParam*	m_pCurrentFnc;
	CGridCtrl			m_listData;
	std::vector<IVA_Results4Exchange>		v4ExchangeParams;//数据交换来源
	CStringArray		m_strVarNameList;
	void CreateVarList();
	void UpdateVarList(BOOL bSaveAndValidate = FALSE);
	void UpdateVarListSize();
public:
	CDataExChangeDlg(UINT nSeg);   // 标准构造函数
	virtual ~CDataExChangeDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_EXCHANGE };
	UINT				m_nCurrentVar;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonDelete();
};
