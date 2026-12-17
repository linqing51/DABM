#pragma once


// CDrawSetDlg 对话框

class CDrawSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDrawSetDlg)
	CMFCColorButton m_ColorPicker;

public:
	CDrawSetDlg(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CDrawSetDlg();

// 对话框数据
	enum { IDD = IDD_DIALOG_DRAWSET };
	CDrawMarker m_dm;
	BYTE        m_bShowType;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	afx_msg void OnColorPicker();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCheckDisabel();
	afx_msg void OnBnClickedButtonShape();
	afx_msg void OnCbnSelchangeComboType();
};
