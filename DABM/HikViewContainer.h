#pragma once



// CHikViewContainer 窗体视图

class CHikViewContainer : public CFormView
{
	DECLARE_DYNCREATE(CHikViewContainer)
	HWND m_hViDlg = NULL;

protected:
	CHikViewContainer();           // 动态创建所使用的受保护的构造函数
	virtual ~CHikViewContainer();
	void CheckHikView();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_HIKVIEWCONTAINER };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
	BOOL AttachViewHik();
	void DetachViewHik();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};


