#pragma once


// CArrayDlg 对话框

class CArrayDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CArrayDlg)
	BYTE m_nbIsVision = 1;

public:
	CArrayDlg(CWnd* pParent = NULL);   // 标准构造函数
	CArrayDlg(BYTE bV, BYTE n);   // 构造函数
	virtual ~CArrayDlg();
	static UINT m_nRow;
	static UINT m_nCol;
	static int m_nType;
	static int m_bAutoIncremIn;
	static int m_bAutoIncremOut;
	static int m_bAutoIncremPos;
	static CPoint m_Offset;
	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_ARRAY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCheck4();
};
