#pragma once
#include "LightDrawObj.h"
#include "TrackerEx.h"

//#include "CommonCamera.h"
// CImageDisPlayer
using namespace std;

typedef struct tagNMIMAGEDISPLAYER
{
	NMHDR   hdr;            // NMHDR.  
	int     iItem;          // 
	int     iSubItem;       // 
	UINT    uChanged;
	POINT   ptAction;
	LPARAM  lParam;
} NMIMAGEDISPLAYER, *LPNMIMAGEDISPLAYER;

#define VD_ROICHANGE        (CDN_FIRST-0x10)    // 
#define VD_ZOOMTYPECHANGE        (CDN_FIRST-0x11)    // 
#define VD_OFFSETCHANGE        (CDN_FIRST-0x12)    // 
#define VD_ZOOMCHANGE        (CDN_FIRST-0x13)    // 
#define VD_LMMOVE        (CDN_FIRST-0x14)    // 
#define VD_RMMOVE        (CDN_FIRST-0x15)    // 

class CImageDisPlayer : public CStatic, public IDisPlayer
{
	static UINT		m_nOrder;
	float			m_fZoom;
	float			m_fZoomlimit[2];
	UINT			    m_nPenWidth;
	BOOL			m_bLive;
	BOOL			m_bAutoZoom;
	BOOL			m_bLmouseActive;
	BOOL			m_bRmouseActive;
	BOOL			m_bLmouseMoveMode;
	BOOL			m_bRmouseMoveMode;
	BOOL			m_bRpopmenu;
	CPoint			m_ptLast;
	CPoint			m_ptRight;
	CSize			m_offset;
	CSize			m_ImageSize;
	CFont			m_font;
	LOGFONT			m_lf;
	CTrackerEx                   m_RoiTool;
	CImage			m_imgShow;
	std::shared_ptr<std::mutex> _mutex;
	map<UINT, map<UINT, shared_ptr<CLightDrawObj>>> m_mapDrawList;
	DECLARE_DYNAMIC(CImageDisPlayer)

public:
	CImageDisPlayer();
	virtual ~CImageDisPlayer();
	enum LAYER_TYPE { IMG_LAYER = 0, WINDOW_LAYER = 1 };//
	enum MENU_ID {
		MENU_BEGINID = 3300, AUTO_ZOOM, AUTO_ZOOM2, AUTO_ZOOM3, LM_MOVE, RM_MOVE, ROI_SHOW, ROI_EDIT, ROI_DELE ,ROI_ADD, PENWIDTH_UP, PENWIDTH_DOWN, MENU_ENDID
	};//
	BOOL			m_bDisplayCenter;
	BOOL			m_bDisplayCorner;
	BOOL			m_bDisplayTracker;

	void	EnableViewTracker(BYTE bOn = 0, Obj_Cfg* Cfg = NULL,USHORT nIndex=0);
	void	EnableEditTracker(BYTE bOn = 0, Obj_Cfg* Cfg = NULL, USHORT nIndex = 0);
	void	EnableLMMove(BYTE bOn = 0);
	void	EnableRMMove(BYTE bOn = 0);
	Obj_Cfg*	GetViewTracker(USHORT nIndex);
	std::map<UINT, Obj_Cfg> GetViewTracker();

	void SetFontName(const CString& strFont, BYTE byCharSet = DEFAULT_CHARSET);//设置绘制文本的字体
	void SetFontSize(int nSize);
	void SetFontAngle(UINT nAngle, BOOL bRotation);
	void SetDrawObj(LAYER_TYPE, int, std::shared_ptr<CLightDrawObj>);
	std::shared_ptr<CLightDrawObj>& GetDrawObj(LAYER_TYPE, int);
	void RemoveDrawObj(LAYER_TYPE bType, UINT nId=0);//0-all;

	BOOL SaveImg(CString filepath,BYTE nMode=0);
  
	BOOL SetImg(CString filepath);
	BOOL SetImg(CImage&  img);
	virtual BOOL SetImg(unsigned char * pData, int nWidth, int nHeight, int nBitCount, int nAligned = 4) override;
	void SetZoom(float fz, CSize nSize,BOOL bReflash=TRUE);
	void GetZoomAndOffset(float& fz, CSize& nSize){ fz = m_fZoom; nSize = m_offset; };
	void SetOffset(CSize nSize);
	void SetAutoAdjust(BOOL bAdjust = TRUE, float maxlimt=5,BOOL bReflash = TRUE);
	BOOL IsAutoAdjust(){ return m_bAutoZoom; };
	void CustomNotify(UINT nFlags, CPoint point);
	CSize GetImgSize();

	void DrawImage(CDC* pDC);
	void DrawCross(CPoint CnterPoint, CDC* pDC, FLOAT fZoom = 1);
	virtual void ClearOverlayInfo(UINT nLayer = IMG_LAYER, UINT nNumGp = 0);
	virtual void HideOverlayInfo(UINT nLayer = IMG_LAYER, UINT nNumGp = 0);
	virtual void DrawLayerOval(stRotatedRect<float> rotatedRect, CString info = _T(""), COLORREF clr = 0x00ff00, UINT nLayer = 0, UINT nGp = 0, BYTE bErase = 0);
	virtual void DrawLayerUserObj(Obj_Cfg* pcfg,UINT nLayer = 0, UINT nGp = 0, BYTE bErase = 0);
	void DrawWndLayer(CDC* pDC);
	void DrawImageLayer(CDC* pDC);
protected:
	void ReconstructFont();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg LRESULT OnShowTracker(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnInvalidate(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint screenpoint);
	virtual void PreSubclassWindow();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual void OnCommandMy(UINT nID);
	afx_msg void OnUpdateCommand(CCmdUI* pCmdUI);
};

typedef struct CONTAINER_CFG
{
	BYTE nCameraID;//连接序号
	BYTE bShow;//窗口显隐
//	BYTE	bShareViewMode;
	CRect rc;
	CImageDisPlayer* pWnd;
	TCHAR FilePath[512];
}Container_Cfg;


