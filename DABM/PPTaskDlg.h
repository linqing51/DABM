#pragma once

// CPPTaskDlg 对话框

class CPPTaskDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPPTaskDlg)

public:
	CPPTaskDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CPPTaskDlg();
	ProcessPackage m_data;
	UINT m_nID=0;
	// 对话框数据
	enum { IDD = IDD_DIALOG_PPTASK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
