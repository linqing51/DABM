#pragma once


// CStartUpDlg 对话框

class CStartUpDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CStartUpDlg)
public:
	CStartUpDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CStartUpDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_STARTUP };
	int					m_nCurrentLine;
	CImageList			m_ImgFlash;
	CImage                   m_Imgbk;
	CLabel				m_lStatus;
	static 	CList<CString, CString&> m_cListMsg;
	static void AddMsg(CString Info);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	virtual void PostNcDestroy();
	afx_msg void OnPaint();
};
