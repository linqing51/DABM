#pragma once
#include "Label.h"
#include "ListCtrlEx.h"
// #include "AdjustableViewEx.h"

#define CAdjustableViewEx CFormView
// CMotionDlg 对话框

class CMotionDlg : public CAdjustableViewEx
{
	DECLARE_DYNCREATE(CMotionDlg)
	FIX_LAYOUT_DATA

public:
	CMotionDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CMotionDlg();
	UINT						m_nCurrentAxis;
	BOOL						m_bInching;
	float						m_fPace;
// 对话框数据
	enum { IDD = IDD_DIALOG_MOTION_H };
	enum MENU_ID {
		MENU_BEGINID = 3300, MOVE_TO, UPDATE_POS, VIEW_OFFSET, MENU_ENDID
	};//
	CComboBox				m_cPaceChs;
	CListCtrlEx				m_cPositionChs;

	CStatic m_btnSwitch;
	CLabel						m_lStatus[6];
	int							m_nCurrentWP=0;
	int							m_nCurrentPosType=-1;
	BYTE						bMove;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedMove(UINT idCtl);
	afx_msg void OnBnDownMove(UINT idCtl);
	afx_msg void OnCbnSelchangePositionType();
	void PositionAct(BYTE nWp, UINT idCtl);
	afx_msg void OnBnClickedCheckInching();
	afx_msg void OnCbnKillfocusComboPace();
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnNMClickListData(NMHDR *pNMHDR, LRESULT *pResult);
	virtual void OnCommandMy(UINT nID);
	void FillComponentList();
	void FillComplexComponentList(PVOID param);

public:
	afx_msg void OnBnClickedButtonMovStop();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedButton1();
	afx_msg void OnNMRClickListPos(NMHDR *pNMHDR, LRESULT *pResult);
};
