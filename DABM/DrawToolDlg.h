#pragma once
//#include "ListCtrlEx.h"
#include "ColorListCtrl.h"



// CDrawToolDlg 窗体视图

class CDrawToolDlg : public CFormView
{
	DECLARE_DYNCREATE(CDrawToolDlg)
	HACCEL        m_hAccel;

protected:
	CDrawToolDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CDrawToolDlg();
	CColorListCtrl			m_listObj;

public:
	enum { IDD =  IDD_DIALOG_DRAWTOOL};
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
public:
	afx_msg void OnEditClear();
	afx_msg void OnEditUndo();
	afx_msg void OnEditRedo();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnNMClickListData(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListObj(NMHDR *pNMHDR, LRESULT *pResult);

	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedButtonVision();
	afx_msg void OnBnClickedButtonVisionBase();
	afx_msg void OnBnClickedDrawPt();
	afx_msg void OnBnClickedDrawSeg();
	afx_msg void OnBnClickedDrawPg();

	afx_msg void OnBnClickedButtonMoveForward();
	afx_msg void OnBnClickedButtonMoveBackward();
	afx_msg void OnBnClickedButtonMoveTop();
	afx_msg void OnBnClickedButtonMoveBottom();
	afx_msg void OnBnClickedButtonSelect();
	afx_msg void OnBnClickedButtonSelob();
	afx_msg void OnBnClickedButtonAllob();
	afx_msg void OnBnClickedButtonMoveorg();
	afx_msg void OnLvnKeydownListObj(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonApply();
	afx_msg void OnBnClickedButtonArrayDlg();
	afx_msg void OnBnClickedButtonMove();
	afx_msg void OnBnClickedButtonDele();
	afx_msg void OnBnClickedButtonAllob2();
	afx_msg void OnBnClickedButtonPosUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


