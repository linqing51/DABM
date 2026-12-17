#pragma once

// CTaskDlg 对话框

class CTaskDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CTaskDlg)
	USHORT m_nWp=0;
public:
	CTaskDlg(CWnd* pParent = NULL);   // 标准构造函数
	CTaskDlg(USHORT nWp,BYTE n);   // 构造函数
	virtual ~CTaskDlg();
	TaskNode m_data;
	VisionGrp m_vg;

	// 对话框数据
	enum { IDD = IDD_DIALOG_TASK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnEnChangeComboRow3();
	afx_msg void OnEnChangeComboRefSource();
	afx_msg void OnBnClickedCheck2();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
