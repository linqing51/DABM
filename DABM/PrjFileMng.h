#pragma once


// CPrjFileMng 对话框

class CPrjFileMng : public CDialogEx
{
	DECLARE_DYNAMIC(CPrjFileMng)

public:
	CPrjFileMng(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CPrjFileMng();

// 对话框数据
	enum { IDD = IDD_DIALOG_PRJ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	CListBox		m_listPrj;

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonSave();
	afx_msg void OnBnClickedButtonSaveAs();
	afx_msg void OnBnClickedButtonNew();
	afx_msg void OnBnClickedButtonLoad();
	afx_msg void OnBnClickedButtonRename();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
