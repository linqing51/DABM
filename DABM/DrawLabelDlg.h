#pragma once
#include "gridctrl_src/GridCtrl.h"



// CDrawLabelDlg 窗体视图

class CDrawLabelDlg : public CFormView
{
	DECLARE_DYNCREATE(CDrawLabelDlg)
	int				m_nCurrent;
	CGridCtrl			m_listData;

protected:
	CDrawLabelDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CDrawLabelDlg();
	void CreateList();
	void UpdateList(BOOL bSaveAndValidate = FALSE);

public:
	enum { IDD = IDD_DIALOG_DRAWLAYER };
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
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
public:
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonSetdetail();
	afx_msg void OnBnClickedButtonClear();
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnBnClickedButtonDelet();
	afx_msg void OnBnClickedButtonPreview();
	afx_msg void OnBnClickedCheckDisable();
};


