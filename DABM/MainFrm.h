
// MainFrm.h : CMainFrame 类的接口
//

#pragma once
//#define CFrameWnd CFrameWndEx

#include "MiddleSplitter.h"
#include "LeftTabbedView.h"
#include "MidTabbedView.h"
#include "RightTabbedView.h"
#include "HomeProcessDlg.h"

class CMainFrame : public CFrameWndEx
{
	int m_nCloseTimerId;

protected: // 仅从序列化创建
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)
	CHomeProcessDlg*			m_pHomeProcessDlg;
	CWnd*						m_pHeadDlg;
	BOOL				m_bCreateSpl;
	int                           m_nHomingAx = 0;
	BYTE                        m_bIsExit = 0;

// 特性
public:
	static void __stdcall fnImageCallBack(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser);

// 操作
public:
	BOOL	UpdateHeadDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	void	AddedProcessMsg(BYTE nType,CString Info, BOOL bClear = FALSE);
	void	DeleteProcessMsg();
	void	OperationMode(UINT idCtl);
	BOOL	ShowHomeProcessDlg(BOOL bShow = TRUE);
	void	OnUpdateMainDlgSts(BYTE nWp, UINT nNum = 0);

// 重写
public:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 实现
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 控件条嵌入成员
	CSplitterWnd		m_wndSplitter;
	CMiddleSplitter 	m_SplitterWnd;
	CMiddleSplitter 	m_btmSplitterWnd;
	CMiddleSplitter 	m_rightSplitterWnd;
	ULONG				m_lQuantityStart;

public:
	CleftTabbedView*	m_pLeftView;
	CMidTabbedView*		m_pMidView;
	static CRightTabbedView*	m_pRightView;

// 生成的消息映射函数
protected:
	afx_msg LRESULT OnClosePopupWnd(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateMainFrm(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT	OnHomed(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT	OnPositionChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnIochange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT	OnShowErrorInfo(WPARAM wParam, LPARAM lParam);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual void ActivateFrame(int nCmdShow = -1);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnClose();

	BOOL SetHardWareRun();
	void EnableUpdate(short bEn);

	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


