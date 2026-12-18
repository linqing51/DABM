#pragma once
#include "Label.h"
#include "afxwin.h"
#include "TreeCtrlEX.h"



// CProcessPackageDlg 窗体视图

class CProcessPackageDlg : public CFormView
{
	DECLARE_DYNCREATE(CProcessPackageDlg)
	int            m_ncopy = -1;

protected:
	int            m_nCurrentpp=-1;
	CProcessPackageDlg();           // 动态创建所使用的受保护的构造函数

public:
	virtual ~CProcessPackageDlg();
	enum MENU_ID {
		MENU_BEGINID = 3300, EDIT_ATRRIB, EDIT_ACT, ACTION_EXE, ACTION_EXETO, ACT_DELE,ACT_DELE_FRONT, ACT_DELE_BACK, ACT_DELE_ALL, ACT_ADD_IO, ACT_ADD_DA, ACT_ADD_MOVE, ACT_ADD_DELAY, ACT_ADD_BALLING, ACT_ADD_LIGHT, ACT_ADD_VISION, ACT_ENABLE, ACT_COPY, ACT_CUT, ACT_PASTE, ACT_ARRAY, MENU_ENDID
};//
	CTreeCtrlEX			m_obj;
	HTREEITEM		m_selTreeItem=nullptr;
	int            m_nCurrentAct=-1;
	CComboBox m_ppSelect;

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_PPACKAGE };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnNMClickTreeEz(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	virtual void OnCommandMy(UINT nID);
	afx_msg void OnTvnGetInfoTipTree(NMHDR *pNMHDR, LRESULT *pResult);
	void UpdateTreeData();
	int GetCurrentAct(HTREEITEM hItem);
	void AddAct(BYTE nType);
	void SetPPDetail();
	void SetActDetail();
	void PasteAct(COleDataObject& dataObject);
	BOOL ActCopy();
	BOOL ActCut();
	BOOL ActPaste();

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeComboProcess();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg void OnBnClickedButtonAdd();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonApply();
};


