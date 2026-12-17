#pragma once


// CSettingCCD 对话框

class CSettingCCD : public CDialogEx
{
	DECLARE_DYNAMIC(CSettingCCD)
//	Camera_Cfg m_cfg;
public:
	CSettingCCD(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CSettingCCD();

// 对话框数据
	enum { IDD = IDD_DIALOG_CCDSET };
	CSliderCtrl m_SldExpose;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeComboCcd();
	afx_msg void OnBnClickedReverse(UINT idCtl);
	afx_msg void OnBnClickedCheckAutoexp();
	afx_msg void OnEnKillfocusEditExpose();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnEnKillfocusEditFPS();
	afx_msg void OnBnClickedOk();
};
