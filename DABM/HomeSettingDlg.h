#pragma once


// CHomeSettingDlg 对话框

class CHomeSettingDlg : public CDialog
{
	DECLARE_DYNAMIC(CHomeSettingDlg)

public:
	CHomeSettingDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CHomeSettingDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_HOMINGSETTING };
	float			m_dAxisSpeed[15];//0--2:H速度；3-5：H加速度；6-11:运行速度&加速度；
	float			m_dZSafePos[5];//0-safe;1-limit;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg void OnKillFocusEditVel(UINT idCtl);
	afx_msg void OnKillFocusEditVel2(UINT idCtl);
	afx_msg void OnKillFocusEditPos(UINT idCtl);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonApply();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedCheckFlip();
	afx_msg void OnCbnKillfocusComboFliphome();
	afx_msg void OnCbnKillfocusComboFliphome2();
	afx_msg void OnBnClickedCheckEnablesafegate();
	afx_msg void OnBnClickedCheckEnablesafegate2();
	afx_msg void OnCbnKillfocusComboFliphome5();
	afx_msg void OnEnKillfocusEdit3();
};
