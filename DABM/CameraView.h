#pragma once
#include "ImageDisPlayer.h"

// CCameraView 窗体视图

class CCameraView : public CFormView
{
	DECLARE_DYNCREATE(CCameraView)
	BYTE	m_nArrangStyle;
	BYTE	m_nMainCCD;
	USHORT	m_nDefaultFontSize;
	std::vector<CImageDisPlayer*> m_vWndList;
	std::map<BYTE, Container_Cfg>		m_groupCCD;

public:
	CCameraView();           // 动态创建所使用的受保护的构造函数
	virtual ~CCameraView();
public:
	enum { IDD = IDD_DIALOG_CCD };
	enum { SINGLE = 0, EQUALITY, BIGLITE1 , BIGLITE2 , BIGLITE3 , };

public:
	void	ModifyCamView(BYTE nCameraID,BOOL bForceStart=TRUE);
	void	SetViewStyle(BYTE nStyle);
	void	SetFontSize(USHORT num){ m_nDefaultFontSize=num; };
	void	SetViewNum(BYTE num);
	BYTE	GetViewNum(){ return m_groupCCD.size(); };
	void	SetCamViewId(BYTE num, BYTE nCamid);
	void	RecalcuView();
	Container_Cfg* GetCCDContainer(BYTE num);

	void		UpdateOverlay(CLightDrawObj& src, BYTE nWndID, UINT nLayer, UINT nDstGp = 0, UINT nSrcIndex = 0);//0 for all
	void		ClearOverlay(BYTE nWndID, UINT nLayer, UINT nGp, UINT nIndex = 0);//0 for all

	template<class T>
	void		DrawBigCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL, UINT nHalfSize = 10);
	template<class T>
	void		DrawCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawLine(CLineT<T>& line,BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	void		DrawArc(ArcInfo& arc, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawRect(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	void		DrawAnnl(sAnnulus& ann, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawOval(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawCloseContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawOpenContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0, COLORREF*  crText = NULL);
	template<class T>
	void		DrawTextInfo(CString info, CPointT<T> pt,BYTE Font_szie, BYTE nWndID, UINT nLayer, UINT nGp = 0, UINT nIndex = 0,  COLORREF*  crText = NULL);

#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg LRESULT OnUpdateDisplay(WPARAM wParam, LPARAM lParam);

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnDraw(CDC* /*pDC*/);
	afx_msg void OnDestroy();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


