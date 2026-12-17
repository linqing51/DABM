#pragma once


// CCalculateOffsetDlg 对话框

class CCalculateOffsetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCalculateOffsetDlg)

public:
	CCalculateOffsetDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CCalculateOffsetDlg();
	USHORT m_nWp = 0;
	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_OFFSET };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedOk();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
};
