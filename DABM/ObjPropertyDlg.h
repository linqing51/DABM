#pragma once
#include "afxpropertygridctrl.h"
#include "DrawObj.h"


// CObjPropertyDlg 对话框

class CObjPropertyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CObjPropertyDlg)
	CDrawObj*	m_pObj;
	BYTE		m_bModified;
	BYTE		m_bEnbaleModify;
public:
	CObjPropertyDlg(CDrawObj* pObj, BOOL bEnable);   // 标准构造函数
	virtual ~CObjPropertyDlg();
	void SetVSDotNetLook(BOOL bSet)
	{
		m_crlPG.SetVSDotNetLook(bSet);
		m_crlPG.SetGroupNameFullWidth(bSet);
	}
	BOOL IsModified(){ return m_bModified; }
// 对话框数据
	enum { IDD = IDD_DIALOG_PROPERTY };
	CMFCPropertyGridCtrl m_crlPG;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	afx_msg LRESULT OnPropertyChanged(WPARAM, LPARAM);

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
};
