#pragma once
#include "gridctrl_src/GridCtrl.h"
#include "VisionTaskHandle.h"


// CVisionTaskDlg 窗体视图

class CVisionTaskDlg : public CFormView
{
	DECLARE_DYNCREATE(CVisionTaskDlg)

protected:
	CVisionTaskDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CVisionTaskDlg();
	CGridCtrl			m_lstTask;
// 	CImageList			m_ImageList;

public:
	enum { IDD = IDD_DIALOG_TASK };
	int m_nCurrentLine;
	BOOL	m_bUseMask;

	void CreateTaskList();
	void UpdateTaskList(BOOL bSaveAndValidate = FALSE);



#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnGridTaskEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridTaskEditRowHeight(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnPopDelete();
	afx_msg void OnPopNew(UINT idCtl);
	afx_msg void OnPopCopy();
	afx_msg void OnPopPaste();
	afx_msg void OnPopViewDataExchange();

public:
	virtual void OnInitialUpdate();
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnBnClickedButtonApply();
	afx_msg void OnViewSetting();
	afx_msg void OnUpdateTaskAdd(CCmdUI *pCmdUI);
	afx_msg void OnUpdateTaskDelete(CCmdUI *pCmdUI);
	afx_msg void OnUpdateTaskSetting(CCmdUI *pCmdUI);
	afx_msg void OnUpdateTaskDataSetting(CCmdUI *pCmdUI);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


