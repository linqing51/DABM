#pragma once


// CNameEditDlg 对话框

class CNameEditDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CNameEditDlg)

public:
	CNameEditDlg(CString old=_T(""));   // 标准构造函数
	virtual ~CNameEditDlg();
	CString m_strName;
// 对话框数据
	enum { IDD = IDD_DIALOG_NAME };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
