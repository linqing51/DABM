#pragma once
#include "ImageDisPlayer.h"

// CImageView 窗体视图

class CImageView : public CFormView 
{
	DECLARE_DYNCREATE(CImageView)

	BYTE	m_nArrangStyle;
	BYTE	m_nMainView;
	USHORT	m_nDefaultFontSize;
	std::vector<CImageDisPlayer*> m_vWndList;
	std::map<BYTE, Container_Cfg>		m_groupView;
	atomic_short m_bBusy;

	HANDLE m_hImgBuffMutex=NULL;
	HANDLE m_hMapFile = nullptr;
	void* m_pBaseMapFile = nullptr;
	BOOL CreatShareImageBuffer(UINT nSize=50000000);
public:
	CImageView();           // 动态创建所使用的受保护的构造函数
	virtual ~CImageView();
public:
	enum {IDD = IDD_DIALOG_CCD, CONTAINER_BASE = 1100	};
	enum { SINGLE = 0, EQUALITY, BIGLITE1 , BIGLITE2 , BIGLITE3 , };

public:
	void EnableUpdate(short bEn) { m_bBusy.store(bEn);};
	void	ModifyView(BYTE nViewID,BOOL bForceStart=TRUE);
	void	SetViewStyle(BYTE nStyle);
	void	SetViewZoomStyle(BYTE nViewID, ImgViewZoom& nStyle);
	void	SetFontSize(USHORT num){ m_nDefaultFontSize=num; };
	void	EnableViewTracker(BYTE nViewID, BYTE bOn = 0, Obj_Cfg* Cfg = NULL, BYTE nObjID=0);
	Obj_Cfg*	GetViewTracker(BYTE nViewID, BYTE nObjID=0);
	void	SetViewNum(BYTE num);
	void	SetShareImageMode(BYTE bOn, BYTE nViewID, BYTE nIMGID, CString filepath);
	BYTE	GetViewNum(){ return m_groupView.size(); };
	void	SetViewId(BYTE num, BYTE nViewID);
	void	RecalcuView();
	Container_Cfg* GetViewContainer(BYTE num);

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
	afx_msg LRESULT OnUpdateDlg(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateDisplay(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUpdateROI(WPARAM wParam, LPARAM lParam);

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnDraw(CDC* /*pDC*/);
	afx_msg void OnDestroy();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


