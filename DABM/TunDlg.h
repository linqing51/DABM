#pragma once
#include "Label.h"
#include "ChartCtrl.h"
#include "ChartLineSerie.h"
#include "MyLabelProvider.h"
#include "afxwin.h"

#define  ARRYLENGTH   1800
// CTuningDlg 窗体视图

class CTuningDlg : public CFormView/*, public CChartMouseListener*/
{
	DECLARE_DYNCREATE(CTuningDlg)
	CChartLineSerie* m_pMySeries;
	CChartCrossHairCursor*				m_pCrossHair;
	CMyLabelProvider					m_myLabelProvider[10];
// 	atomic_short               _UpDateTable=0;

protected:
	CTuningDlg();           // 动态创建所使用的受保护的构造函数
	virtual ~CTuningDlg();
	CChartCtrl		m_ChartCtrl;
	CComboBox m_cbTime;
	USHORT			m_count;
	short			m_Maxcount=MAX_DATABUFFER;
	void			LeftMoveArray(double* ptr, size_t length, double data);
	void            UpDateTable_ab();
	void            UpDateTable(BYTE nSts = 0);
public:
	enum { IDD = IDD_DIALOG_TUN };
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
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual void OnInitialUpdate();
	afx_msg void OnBnClickedButtonStart();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnCbnSelchangeComboTime();
};


