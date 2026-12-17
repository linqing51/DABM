#pragma once
#include "ImageDisPlayer.h"

// CReferImgMng 对话框

class CReferImgMng : public CDialogEx
{
	DECLARE_DYNAMIC(CReferImgMng)
	BOOL bDataChange;
public:
	CReferImgMng(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CReferImgMng();

// 对话框数据
	enum { IDD = IDD_DIALOG_REFER };
	CListBox		m_listRefer;
	CImageDisPlayer m_PicBox;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();

	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg void OnEditCoord(UINT idCtrl);
	afx_msg void OnLbnSelchangeListRefere();
	afx_msg void OnComboCoordIndex();
	afx_msg void OnNewRefere();
	afx_msg void OnDeleRefere();
	afx_msg void OnUpdateRefere();
	afx_msg void OnBnClickedButtonSelectRefer();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButtonGet();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
