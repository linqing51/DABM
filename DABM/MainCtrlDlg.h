#pragma once
#include "Label.h"
#include "TreeCtrlEX.h"
#include "gridctrl_src/GridCtrl.h"

// CMainCtrlDlg 对话框

class CMainCtrlDlg : public CFormView
{
	DECLARE_DYNCREATE(CMainCtrlDlg)
	static CBitmap  m_OnBitmap;
	static CBitmap  m_OffBitmap;
	static CBitmap  m_UnknowBitmap;
	static CBitmap  m_OnCBitmap;
	static CBitmap  m_OffCBitmap;
	static CBitmap  m_OnCEBitmap;
	static CBitmap  m_OffCEBitmap;
	HBITMAP m_hGreenBitmap;
	HBITMAP m_hGrayBitmap;
	std::mutex m_mutex;

public:
	CMainCtrlDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CMainCtrlDlg();
	
// 对话框数据
	enum { IDD = IDD_DIALOG_NEWMAIN, IDC_STATIC_STATE_P1 = 1300 };
	enum { NORMAL = 0, VISION_FAIL = 1, VISION_OK = 2, VISION_FAIL_LIMIT = 3, WELDING_OK = 4, WELDING_FAIL = 5 };//
	enum { FLASH_DISABLE = 0, FLASH_ENABLE = 1};
	enum { SET_STS = 0, ADD_STS = 1, ERASING_STS = 2 };
	enum {
		SET_DATA = 0, ADD_DATA , DELE_DATA, ADD_MULITDATA 
	};
	enum MENU_ID {
		MENU_BEGINID = 3300, MOVE_TO, MOVE_TO_FIX, MOVE_TO_VIEW, UPDATE_POS, UPDATE_POS_FROM_CCD, TASK_PROCESS_BOTH, TASK_PROCESS, TASK_VISION, TASK_VISION_BASE, TASK_VISION4P, TASK_VISION4P_BASE, TASK_ACTION, TASK_ENABLE, TASK_EDIT_ATRRIB, TASK_EDIT_ACT, TASK_DELE, TASK_DELE_FRONT, TASK_DELE_BACK, TASK_ADD_DEF, TASK_ADD_VISION, TASK_ADD_PROCESS, TASK_ADD_FLIPVISION, TASK_ADD_FLIPPROCESS, TASK_PASTE,TASK_DELE_ALL, TASK_ALL_VISION, TASK_ALL_VISION_BASE, TASK_COPY, TASK_CUT, TASK_ARRAY, TASK_SETTOP, TASK_SETBOT, TASK_SETFRONT, TASK_SETBACK, ACT_DELE_ALL, ACT_ADD_IO, ACT_ADD_DA, ACT_ADD_MOVE, ACT_ADD_DELAY, ACT_ADD_BALLING,ACT_ADD_PACKAGE, ACT_ADD_LIGHT, ACT_ADD_VISION, TASK_ACTION_TO, ACT_DELE, ACT_DELE_FRONT, ACT_DELE_BACK, ACT_ENABLE, ACT_COPY, ACT_CUT, ACT_PASTE, ACT_ARRAY, VIEW_STYLE, VIEW_COL_ADD, VIEW_COL_SUB, VIEW_TASK_V, VIEW_TASK_P, VIEW_TASK_ALL, MENU_ENDID
	};//
	ULONG						m_lQuantity;
	CStatic m_btnSwitch;
	CStatic m_btnSwitch2;
	CTreeCtrlEX			m_obj;
	CGridCtrl			m_listobj;
	HTREEITEM		m_selTreeItem;
	CLabel						m_lStatus;
	BOOL m_nCurWP;
	BOOL m_nViewStyle=0;//1全部3：视觉；5：加工；
	int            m_nCurrentTask;
	int            m_nCurrentAct;
	int            m_nCurrentActType;
	short            m_nCurrentFlip = 0;
	short            m_nCurrentClamp = 0;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	void UpdateTreeData();
	void UpdateTreeData(short nIndex,BYTE Modifycode=0);
	int GetCurrentTask(HTREEITEM hItem);
	int GetTaskIndex(int nItem);
	int GetCurrentAct(HTREEITEM hItem);
	void AddTask(BYTE nType);
	void AddTaskArray();
	void AddAct(BYTE nType);
	void SetTaskDetail();
	void SetActDetail();
	void PasteTask(COleDataObject& dataObject);
	void PasteAct(COleDataObject& dataObject);
	BOOL TaskCopy();
	BOOL TaskCut();
	BOOL TaskPaste();
	BOOL ActCopy();
	BOOL ActCut();
	BOOL ActPaste();

	void CreateVarList();
	void UpdateVarList();
	void UpdateVarListSize();
	void	OnUpdateSts(BYTE nWp, UINT nNum=0, BYTE loc=0/*, BYTE nSts = 0*/);

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnCancel();
	virtual void OnOK();
	virtual void OnCommandMy(UINT nID);
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnChangeWP(UINT idCtl);

	afx_msg void OnBnClickedButtonPushBall(UINT idCtl);
	afx_msg void OnBnClickedButtonNozzlePos(UINT idCtl);
	afx_msg void OnClickedButtonRedlight();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnNMClickTreeEz(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	void SetChildCheck(HTREEITEM hRoot, BOOL bCheck);
	afx_msg void OnTvnItemChangingTreeEz(NMHDR *pNMHDR, LRESULT *pResult);
	void SelchangeProduct(UINT idCtl,BOOL breset);
	afx_msg void OnBnClickedCheckAutoclean();
	afx_msg void OnBnClickedCheckDisableSafe();
	afx_msg void OnBnDoubleclickedStaticProduct();
	afx_msg void OnTvnGetInfoTipTree(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonYload();
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	afx_msg void OnNMDClickList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedCheckLcerrormod();
	afx_msg void OnStnClickedButtonFlip();
	afx_msg void OnStnClickedButtonClamp();
};
