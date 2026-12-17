// ImageDisPlayer.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ImageDisPlayer.h"
#include "Common.h"
#include "RotatedRect.cpp"

// #include "apihook/gdi/Gdi.hpp"

// using namespace apihook;


// CImageDisPlayer

IMPLEMENT_DYNAMIC(CImageDisPlayer, CStatic)

CImageDisPlayer::CImageDisPlayer():m_RoiTool()
{
	m_nOrder++;
	m_imgShow.Create(2448, 2048, 24, 0);
	m_offset.SetSize(0, 0);
	m_fZoom=(1.0f);
	m_bDisplayCenter=FALSE;
	m_bDisplayCorner = FALSE;
	m_bDisplayTracker = FALSE;
	m_nPenWidth = 1;
	m_bLive = FALSE;
	m_bAutoZoom = TRUE;
	m_bLmouseActive = FALSE;
	m_bRmouseActive = FALSE;
	m_fZoomlimit[0] = 0.1;
	m_fZoomlimit[1] = 5;
	_mutex = std::make_shared<std::mutex>();
	m_bLmouseMoveMode = FALSE;
	m_bRmouseMoveMode = FALSE;
	m_bRpopmenu = TRUE;
	m_ImageSize.SetSize(0,0);

}

CImageDisPlayer::~CImageDisPlayer()
{
	m_nOrder--;
	m_font.DeleteObject();

	if (!m_imgShow.IsNull())
		m_imgShow.Destroy();
}

UINT CImageDisPlayer::m_nOrder = 0;


BEGIN_MESSAGE_MAP(CImageDisPlayer, CStatic)
	ON_WM_PAINT()

	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_SETCURSOR()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_CONTEXTMENU()
	ON_COMMAND_RANGE(MENU_BEGINID, MENU_ENDID, OnCommandMy)
//	ON_UPDATE_COMMAND_UI_RANGE(MENU_BEGINID, MENU_ENDID, OnUpdateCommand)
	ON_MESSAGE(WM_USER_INVALIDATE, OnInvalidate)
END_MESSAGE_MAP()



// CImageDisPlayer 消息处理程序

void CImageDisPlayer::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO:  在此处添加消息处理程序代码
	DrawImage(&dc);
	// 不为绘图消息调用 CWnd::OnPaint()
	CStatic::OnPaint();
}

void CImageDisPlayer::DrawImage(CDC* pDC)
{
	if (pDC == NULL)
		return;
	CPoint Center(320, 240);
	CRect rc;
	CDC MemBoxDC;
	CBitmap MemBitmap;
	int nWidth, nHeight;
	float fzoom=1.0;
	GetClientRect(rc);
	MemBoxDC.CreateCompatibleDC(pDC);
	nWidth = rc.Width();
	nHeight = rc.Height();
	MemBitmap.CreateCompatibleBitmap(pDC, nWidth, nHeight);
	CBitmap *pOldBitMap = MemBoxDC.SelectObject(&MemBitmap);
	MemBoxDC.FillSolidRect(0, 0, nWidth, nHeight, RGB(16, 16, 16));

	CDC      memDCView;
	CBitmap  bkBitmap;
	CBitmap* pOldBkBitmap;
	BITMAP   bm;
	CBitmap  cbm;
	HBITMAP  hBitmap;
	std::unique_lock<std::mutex> _lock(*_mutex );
	hBitmap = m_imgShow;

	int nClientX(nWidth), nClientY(nHeight);
	if (hBitmap != NULL)
	{
		cbm.Attach(hBitmap);
		cbm.GetBitmap(&bm);
		nClientX = bm.bmWidth;
		nClientY = bm.bmHeight;
		Center.x = nClientX/2;
		Center.y = nClientY/2;
		m_ImageSize.cx = nClientX;
		m_ImageSize.cy = nClientY;
	}
	memDCView.CreateCompatibleDC(pDC);
	bkBitmap.CreateCompatibleBitmap(pDC, nClientX, nClientY);
	pOldBkBitmap = (CBitmap*)memDCView.SelectObject(&bkBitmap);
	memDCView.FillSolidRect(0, 0, nClientX, nClientY, RGB(216, 216, 216));

	if (hBitmap != NULL)
	{
		CDC      memDCBitmap;
		CBitmap* pOldBitmap2;

		memDCBitmap.CreateCompatibleDC(&memDCView);
		pOldBitmap2 = (CBitmap*)memDCBitmap.SelectObject(&cbm);
		memDCView.BitBlt(0, 0, bm.bmWidth, bm.bmHeight,
			&memDCBitmap, 0, 0, SRCCOPY);

		memDCBitmap.SelectObject(pOldBitmap2);
		cbm.Detach();
	}
	_lock.unlock();
	MemBoxDC.SetBkMode(TRANSPARENT);
	if (m_bAutoZoom==1)
	{
		float frate[2];
		frate[0] = (float)nWidth / (float)nClientX;
		frate[1] = (float)nHeight / (float)nClientY;
		if (frate[0]<frate[1])
		{
			m_fZoom = frate[0];
			m_offset.cx = 0;
			m_offset.cy = (nClientY -  nHeight/m_fZoom) *0.5;
		}
		else
		{
			m_fZoom = frate[1];
			m_offset.cx = (nClientX - nWidth / m_fZoom) *0.5;
			m_offset.cy = 0;
		}
		m_fZoomlimit[0]=m_fZoom;
	}
	fzoom = 1.0 / m_fZoom;
	m_nPenWidth = fzoom+0.5;
	CFont *pOldFont = memDCView.SelectObject(&m_font);
	//	DrawCross(Center, &memDCView);
	rc = m_RoiTool.GetAreaRect();
	if (rc.Height() != nClientY || rc.Width() != nClientX)
	{
		rc.right = nClientX;
		rc.bottom = nClientY;
		m_RoiTool.SetAreaRect(rc);
		m_RoiTool.SetTracePenSize(m_nPenWidth);
	}
	DrawImageLayer(&memDCView);
	MemBoxDC.SetStretchBltMode(COLORONCOLOR);
	MemBoxDC.StretchBlt(0, 0, nWidth, nHeight, &memDCView, m_offset.cx, m_offset.cy, nWidth *fzoom, nHeight*fzoom, SRCCOPY);
	memDCView.SelectObject(pOldBkBitmap);
	memDCView.SelectObject(pOldFont);

	pOldFont = MemBoxDC.SelectObject(&m_font);
	DrawWndLayer(&MemBoxDC);
	pDC->BitBlt(0, 0, nWidth, nHeight, &MemBoxDC, 0, 0, SRCCOPY);
	MemBoxDC.SelectObject(pOldBitMap);
	MemBoxDC.SelectObject(pOldFont);

	MemBitmap.DeleteObject();
	bkBitmap.DeleteObject();
	MemBoxDC.DeleteDC();
	memDCView.DeleteDC();
}

void CImageDisPlayer::DrawCross(CPoint CnterPoint, CDC* pDC, FLOAT fZoom /*= 1*/)
{
	/*
	if (pDC == NULL)
		return;
	CPen NewPen(PS_SOLID, m_nPenWidth|0x01, RGB(255, 0, 0));
	CPen* oldPen = pDC->SelectObject(&NewPen);

	pDC->MoveTo(INT(CnterPoint.x*fZoom - 10), INT(CnterPoint.y*fZoom)-10);
	pDC->LineTo(INT(CnterPoint.x*fZoom + 10), INT(CnterPoint.y*fZoom)+10);

	pDC->MoveTo(INT(CnterPoint.x*fZoom)+10, INT(CnterPoint.y*fZoom - 10));
	pDC->LineTo(INT(CnterPoint.x*fZoom)-10, INT(CnterPoint.y*fZoom + 10));

	pDC->SelectObject(oldPen);
	NewPen.DeleteObject();
	return;*/
	if (pDC == NULL)
		return;

	// 计算缩放后的中心坐标
	int nCenterX = INT(CnterPoint.x * fZoom);
	int nCenterY = INT(CnterPoint.y * fZoom);

	// 定义尺寸参数
	int nCircleRadius = 100;      // 外圆半径
	int nCrossHalfLen = 100;      // 十字星半长度（从中心到端点）
	int nCrossWidth = 3;         // 十字星的线条宽度（实际用画笔宽度控制）

	// 创建红色画笔（加粗，使十字星更明显）
	CPen NewPen(PS_SOLID, m_nPenWidth * 2, RGB(255, 0, 0));
	CPen* oldPen = pDC->SelectObject(&NewPen);

	// 使用空画刷，使圆透明（只显示边框）
	CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);

	// ========== 1. 绘制外圆 ==========
	pDC->Ellipse(nCenterX - nCircleRadius, nCenterY - nCircleRadius,
		nCenterX + nCircleRadius, nCenterY + nCircleRadius);

	// ========== 2. 绘制 + 形十字星 ==========
	// 画竖线（上下）
	pDC->MoveTo(nCenterX, nCenterY - nCrossHalfLen);
	pDC->LineTo(nCenterX, nCenterY + nCrossHalfLen);

	// 画横线（左右）
	pDC->MoveTo(nCenterX - nCrossHalfLen, nCenterY);
	pDC->LineTo(nCenterX + nCrossHalfLen, nCenterY);

	// 恢复 GDI 对象
	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(oldPen);
	NewPen.DeleteObject();
}

void CImageDisPlayer::ClearOverlayInfo(UINT nLayer /*= IMG_LAYER*/, UINT nGp /*= 0*/)
{
	RemoveDrawObj((LAYER_TYPE)nLayer,nGp);
}

void CImageDisPlayer::HideOverlayInfo(UINT nLayer /*= IMG_LAYER*/, UINT nGp /*= 0*/)
{
	if (nGp)
	{
		std::shared_ptr<CLightDrawObj> p = m_mapDrawList[nLayer][nGp - 1];
		if(p)
			p->SetVisible(FALSE);
	}
	else
	{
		for (auto& i : m_mapDrawList[nLayer])
		{
			if(i.second)
				i.second->SetVisible(FALSE);
		}
	}
}

void CImageDisPlayer::DrawLayerOval(stRotatedRect<float> rotatedRect, CString info /*= _T("")*/, COLORREF clr /*= 0x00ff00*/, UINT nLayer /*= 0*/, UINT nGp /*= 0*/, BYTE bErase /*= 0*/)
{
	std::shared_ptr<CLightDrawObj> pLdo = m_mapDrawList[nLayer][nGp];
	if (!pLdo)
		return;
	pLdo->SetVisible(FALSE);
	Obj_Cfg cfg;
	cfg.SetFlag(cfg.FlagUpdate);
	// 	ZeroMemory(&cfg, sizeof(cfg));
	cfg.color = clr;
	cfg.nType = 3;
	cfg.nPenWidth = 2;
	cfg.nFontWidth = 20;
	cfg.obj.rotatedRect = rotatedRect;
	_tcsncpy_s(cfg.name, _countof(cfg.name), info, _TRUNCATE);
	if (bErase)
		pLdo->RemoveDrawObj(0);
	pLdo->SetDrawObj(pLdo->GetSize(), &cfg);
	pLdo->SetVisible(TRUE);
}

void CImageDisPlayer::DrawLayerUserObj(Obj_Cfg* pcfg, UINT nLayer /*= 0*/, UINT nGp /*= 0*/, BYTE bErase /*= 0*/)
{
	std::shared_ptr<CLightDrawObj> pLdo = m_mapDrawList[nLayer][nGp];
	if (!pLdo)
		return;
	pLdo->SetVisible(FALSE);
	if (bErase)
		pLdo->RemoveDrawObj(0);
	pcfg->SetFlag(CFlags::FlagUpdate);
	pLdo->SetDrawObj(pLdo->GetSize(), pcfg);
	pLdo->SetVisible(TRUE);
}

void CImageDisPlayer::DrawImageLayer(CDC* pDC)
{
	if (pDC == NULL)
		return;
	for (auto& i : m_mapDrawList[IMG_LAYER])
	{
		if (i.second)
			i.second->Draw(pDC);
	}
	m_RoiTool.Draw(pDC);
	return;
}

void CImageDisPlayer::DrawWndLayer(CDC* pDC)
{
	if (pDC == NULL)
		return;
	for (auto& i : m_mapDrawList[WINDOW_LAYER])
	{
		if (i.second)
			i.second->Draw(pDC);
	}
	return;
}

LRESULT CImageDisPlayer::OnShowTracker(WPARAM wParam, LPARAM lParam)
{
	Invalidate(FALSE);
	return 0;
}

LRESULT CImageDisPlayer::OnInvalidate(WPARAM wParam, LPARAM lParam)
{
	m_bLive = lParam;
	Invalidate(FALSE);
	return 0;
}

void CImageDisPlayer::EnableViewTracker(BYTE bOn, Obj_Cfg * Cfg,USHORT nIndex)
{
	Obj_Cfg * pCfg= nullptr;
	if (bOn)
	{
		if (Cfg)
			m_RoiTool.SetDrawObj(nIndex, Cfg);
		pCfg = m_RoiTool.GetDrawObj(nIndex);
	}
	if (pCfg&&!bOn)
		pCfg->SetFlag(CFlags::FlagDisVisible, !bOn);
}

void CImageDisPlayer::EnableEditTracker(BYTE bOn, Obj_Cfg * Cfg, USHORT nIndex)
{
	Obj_Cfg * pCfg = nullptr;
	if (bOn)
	{
		if (Cfg)
			m_RoiTool.SetDrawObj(nIndex, Cfg);
		pCfg = m_RoiTool.GetDrawObj(nIndex);
	}
	if (pCfg)
		pCfg->SetFlag(CFlags::FlagDisble, !bOn);
}

void CImageDisPlayer::EnableLMMove(BYTE bOn)
{
	m_bLmouseMoveMode = bOn;
}

void CImageDisPlayer::EnableRMMove(BYTE bOn)
{
	m_bRmouseMoveMode = bOn;
}

Obj_Cfg* CImageDisPlayer::GetViewTracker(USHORT nIndex)
{
	return m_RoiTool.GetDrawObj(nIndex);
}

std::map<UINT, Obj_Cfg> CImageDisPlayer::GetViewTracker()
{
	return m_RoiTool.Get();
}


void CImageDisPlayer::OnSize(UINT nType, int cx, int cy)
{
	CStatic::OnSize(nType, cx, cy);
	CRect rect;
	GetClientRect(&rect);
//	m_RoiTool.SetAreaRect(rect);
//	PostMessage(WM_USER_INVALIDATE);

	// TODO:  在此处添加消息处理程序代码
}


void CImageDisPlayer::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	SetCapture();
	m_bLmouseActive = TRUE;
	CPoint pt;
	if (!m_RoiTool.GetFlag(CFlags::FlagDisVisible| CFlags::FlagDisble))
	{
		float fzoom=1/m_fZoom;
		pt.x = point.x *fzoom  + m_offset.cx;
		pt.y = point.y *fzoom + m_offset.cy;
		m_RoiTool.StartToChange(pt,fzoom+0.5);
	}
	CStatic::OnLButtonDown(nFlags, point);
}

void CImageDisPlayer::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	ReleaseCapture();
	CPoint pt;
	m_bLmouseActive = FALSE;
	float fzoom = 1 / m_fZoom;
	pt.x = point.x* fzoom + m_offset.cx;
	pt.y = point.y *fzoom + m_offset.cy;
	if (m_bLmouseMoveMode==2)
	{
		CustomNotify(VD_LMMOVE, pt);
	}
	else
	{
		if (!m_RoiTool.GetFlag(CFlags::FlagDisVisible | CFlags::FlagDisble))
		{
			m_RoiTool.EndChangePoint(pt);
		}
	}
	SetFocus();
	CStatic::OnLButtonUp(nFlags, point);
}

void CImageDisPlayer::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CPoint pt;
	if (m_bRmouseActive)
	{
		pt.x = (m_ptLast.x - point.x) / m_fZoom;
		pt.y = (m_ptLast.y - point.y) / m_fZoom;
		if (!(pt.x == 0 && pt.y == 0))
		{
			SetOffset(m_offset + pt);
			m_ptLast = point;
			m_bRpopmenu = FALSE;
		}
		CustomNotify(VD_OFFSETCHANGE, point);
	}
	else if (m_bLmouseActive)
	{
		CString str;
		CString str2(_T(""));
		Obj_Cfg* pcfg;
		float fzoom = 1 / m_fZoom;
		pt.x = point.x* fzoom + m_offset.cx;
		pt.y = point.y *fzoom + m_offset.cy;
		if (!m_RoiTool.GetFlag(CFlags::FlagDisVisible | CFlags::FlagDisble))
		{
			m_RoiTool.MoveToPoint(pt);
			str2 = m_RoiTool.GetCurInfo();
		}
		std::shared_ptr<CLightDrawObj> pLdo = m_mapDrawList[WINDOW_LAYER][BASIC_INFO_LAYER];
		if (pLdo)
		{
			pcfg = pLdo->GetDrawObj(1);
			if (pcfg == NULL)
			{
				pLdo->SetDrawObj(1, NULL);
				pcfg = pLdo->GetDrawObj(1);
			}
			pcfg->SetFlag(CFlags::FlagDisVisible);
			if ((pt.x >= 0 && pt.y >= 0) && (pt.x <= m_imgShow.GetWidth() && pt.y <= m_imgShow.GetHeight()))
			{
				CRect rc;
				GetClientRect(rc);
				COLORREF color = m_imgShow.GetPixel(pt.x, pt.y); //CLR_INVALID
				str.Format(_T("显示倍率：X%.2f 像素X: %d Y: %d 色值：0x%06X   %s"), m_fZoom, pt.x, pt.y, color, str2);

				pcfg->DelFlag(CFlags::FlagDisVisible);
				pcfg->SetFlag(CFlags::FlagUpdate);
				pcfg->obj.point.y = rc.bottom - pcfg->nFontWidth*0.5;
				_tcsncpy_s(pcfg->name, _countof(pcfg->name), str, _TRUNCATE);
				//			pLdo->SetDrawObj(1, pcfg);
			}
		}
	}
	CStatic::OnMouseMove(nFlags, point);
}

void CImageDisPlayer::OnRButtonDown(UINT nFlags, CPoint point)
{
	SetCapture();
	if (!m_bAutoZoom)
	{
		m_ptLast = point;
		m_bRmouseActive = TRUE;
	}
	if (m_bRmouseMoveMode == 2)
	{
		float fzoom = 1 / m_fZoom;
		m_ptRight.x = point.x * fzoom + m_offset.cx;
		m_ptRight.y = point.y * fzoom + m_offset.cy;
	}
	CStatic::OnRButtonDown(nFlags, point);
}

void CImageDisPlayer::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	ReleaseCapture();
	m_bRmouseActive = FALSE;
	SetFocus();

	CStatic::OnRButtonUp(nFlags, point);
}

BOOL CImageDisPlayer::OnMouseWheel(UINT nFlags, short zDelta, CPoint screenpoint)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CSize noffset;
	float fscal;
	float fzoom;

	if (!m_bAutoZoom)
	{
		if (zDelta > 0)
		{
			fscal = 1.25;
		}
		else
		{
			fscal = 0.75;
		}
		fzoom = m_fZoom*fscal;
		if (fzoom > m_fZoomlimit[1])
		{
			fzoom = m_fZoomlimit[1];
			fscal = fzoom / m_fZoom;
		}
		if (fzoom < m_fZoomlimit[0])
		{
			fzoom = m_fZoomlimit[0];
			fscal = fzoom / m_fZoom;
		}
		CPoint pt(screenpoint);
		ScreenToClient(&pt);
		noffset.cx = m_offset.cx + pt.x*(fscal - 1) / fzoom;
		noffset.cy = m_offset.cy + pt.y*(fscal - 1) / fzoom;
		SetZoom(fzoom, noffset);
		CustomNotify(VD_ZOOMCHANGE, pt);
	}
	return CStatic::OnMouseWheel(nFlags, zDelta, screenpoint);
}

void CImageDisPlayer::ReconstructFont()
{
	m_font.DeleteObject();
	BOOL bCreated = m_font.CreateFontIndirect(&m_lf);
	ASSERT(bCreated);
}

void CImageDisPlayer::SetFontSize(int nSize)
{
	CFont cf;
	LOGFONT lf;

	cf.CreatePointFont(nSize * 10, m_lf.lfFaceName);
	cf.GetLogFont(&lf);

	m_lf.lfHeight = lf.lfHeight;
	m_lf.lfWidth = lf.lfWidth;
	ReconstructFont();
}

void CImageDisPlayer::SetFontName(const CString& strFont, BYTE byCharSet /*= DEFAULT_CHARSET*/)
{
	m_lf.lfCharSet = byCharSet;

	_tcsncpy_s(m_lf.lfFaceName, _countof(m_lf.lfFaceName), strFont, _TRUNCATE);
	ReconstructFont();
}

void CImageDisPlayer::SetFontAngle(UINT nAngle, BOOL bRotation)
{
	m_lf.lfEscapement = m_lf.lfOrientation = (nAngle * 10);
	ReconstructFont();
}


void CImageDisPlayer::PreSubclassWindow()
{
	// TODO:  在此添加专用代码和/或调用基类
	CStatic::PreSubclassWindow();
	CFont* cf = GetFont();
	if (cf != NULL)
	{
		cf->GetObject(sizeof(m_lf), &m_lf);
	}
	else
	{
		GetObject(GetStockObject(SYSTEM_FONT), sizeof(m_lf), &m_lf);
	}

	ReconstructFont();
}

BOOL CImageDisPlayer::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值

	return CStatic::OnSetCursor(pWnd, nHitTest, message);
}

void CImageDisPlayer::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
// 	if (!m_RoiTool.GetFlag(CFlags::FlagDisble))
// 	{
// 		m_RoiTool.SetFlag(CFlags::FlagDisble);
// 	}
	CRotatedRectT<int>rorc;
	NMIMAGEDISPLAYER nm;

	nm.hdr.hwndFrom = GetSafeHwnd();
	nm.hdr.idFrom = GetDlgCtrlID();
	nm.hdr.code = NM_DBLCLK;
	nm.ptAction = point;
	nm.iItem = -1;
	nm.iSubItem = 0;
	for (auto &i : m_mapDrawList[WINDOW_LAYER])
	{
		if (!i.second)
			continue;
		int n = i.second->HitTest(point);
		if (n != -1)
		{
			nm.iItem = i.first;
			nm.iSubItem = n;
			goto sendmsg;
		}
	}
sendmsg:
	float fzoom = 1 / m_fZoom;
	nm.ptAction.x = point.x* fzoom + m_offset.cx;
	nm.ptAction.y = point.y *fzoom + m_offset.cy;

	GetParent()->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
	PostMessage(WM_USER_INVALIDATE);
	CStatic::OnLButtonDblClk(nFlags, point);
}

BOOL CImageDisPlayer::SetImg(CString filepath)
{
	HRESULT nRet;
	std::unique_lock<std::mutex> _lock(*_mutex );
	if (!m_imgShow.IsNull())
		m_imgShow.Destroy();

	nRet=m_imgShow.Load(filepath);
	_lock.unlock();
	PostMessage(WM_USER_INVALIDATE);
	return nRet == S_OK;
}

BOOL CImageDisPlayer::SetImg(CImage& img)
{
	BOOL bSuccess(FALSE);
	std::unique_lock<std::mutex> _lock( *_mutex,try_to_lock );
	if (!_lock.owns_lock())
		return bSuccess;
	bSuccess=CCommon::ImageCopy(m_imgShow, img);
	_lock.unlock();
	PostMessage(WM_USER_INVALIDATE);
	return bSuccess;
}

BOOL CImageDisPlayer::SetImg(unsigned char * pData, int nWidth, int nHeight, int nBitCount, int nAligned )
{
	std::unique_lock<std::mutex> _lock( *_mutex,try_to_lock );
	if (!_lock.owns_lock())
		return FALSE;
	if (pData&&!m_imgShow.IsNull()&&m_imgShow.GetBPP()==nBitCount&&(abs(m_imgShow.GetHeight())==nHeight)&&m_imgShow.GetWidth()==nWidth)
		goto copydata;
	//销毁原有图像  
	if (!m_imgShow.IsNull())
		m_imgShow.Destroy();
	if (pData == NULL)
		return FALSE;
	//源图像参数  
	BYTE *srcPtr(NULL);
	//创建新图像  
	int srcHeight = nHeight;

	if(!m_imgShow.Create(nWidth, -srcHeight, nBitCount, nBitCount == 32))
		return FALSE;
	//加载调色板/*  */
	if (m_imgShow.IsIndexed())//需要调色板
	{
		static std::vector<RGBQUAD> vpalette;
		if (vpalette.size() == 0)
		{
			vpalette.resize(256);
			for (int i = 0; i < 256; i++)
			{
				vpalette[i].rgbBlue = vpalette[i].rgbGreen = vpalette[i].rgbRed = (BYTE)i;
				vpalette[i].rgbReserved = 0;
			}
		}

		m_imgShow.SetColorTable(0, 256, &vpalette.at(0));//复制调色板程序  
	}
copydata:
	//目标图像参数  
	BYTE *destPtr = (BYTE*)m_imgShow.GetBits();
	int destPitch = m_imgShow.GetPitch();
//	int DataSizePerLine = (nWidth* nBitCount + 31) / 32 * 4;
	int DataSizePerLine;
	DataSizePerLine = (nWidth* nBitCount + 7) / 8;
	if(nAligned>>1)
		DataSizePerLine = (DataSizePerLine % nAligned) == 0 ? (DataSizePerLine) : (DataSizePerLine+(nAligned-(DataSizePerLine % nAligned)));
	int nCopySize = min(DataSizePerLine, abs(destPitch));
	//复制图像数据
	for (int i = 0; i < nHeight; ++i)
		memcpy(destPtr + destPitch*i, pData + DataSizePerLine*(i),nCopySize );
	_lock.unlock();
	PostMessage(WM_USER_INVALIDATE);
	return TRUE;
}

void CImageDisPlayer::RemoveDrawObj(LAYER_TYPE bType, UINT nId)
{
	if (nId)
		m_mapDrawList[bType].erase(nId - 1);
	else
		m_mapDrawList[bType].clear();
}

void CImageDisPlayer::SetDrawObj(LAYER_TYPE bType, int nIndex, std::shared_ptr<CLightDrawObj> pCfg)
{
	m_mapDrawList[bType][nIndex] = pCfg;
}

std::shared_ptr<CLightDrawObj>& CImageDisPlayer::GetDrawObj(LAYER_TYPE bType, int nIndex)
{
	map<UINT, shared_ptr<CLightDrawObj>> mp;
	int nSize = m_mapDrawList.size();
	if (bType>nSize)
	{
		mp[nIndex] = nullptr;
		m_mapDrawList[bType] = mp;
	}
	return m_mapDrawList[bType][nIndex];
}

void CImageDisPlayer::SetAutoAdjust(BOOL bAdjust,float maxlimt  , BOOL bReflash)
{
	m_bAutoZoom = bAdjust;
	if( maxlimt>ZERO_FL)
		m_fZoomlimit[1] = maxlimt;
	if (bReflash&&GetSafeHwnd())
		PostMessage(WM_USER_INVALIDATE);
}

void CImageDisPlayer::CustomNotify(UINT nFlags, CPoint screenpoint)
{
	NMIMAGEDISPLAYER nm;

	nm.hdr.hwndFrom = GetSafeHwnd();
	nm.hdr.idFrom = GetDlgCtrlID();
	nm.hdr.code = nFlags;
	nm.ptAction = screenpoint;
	nm.iItem = -1;
	nm.iSubItem = 0;
	GetParent()->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
}

CSize CImageDisPlayer::GetImgSize()
{
	return m_ImageSize;
}

void CImageDisPlayer::SetZoom(float fz, CSize nSize, BOOL bReflash)
{
	if (fz > m_fZoomlimit[1] || fz < m_fZoomlimit[0])
		return;
	m_fZoom = fz;
	m_offset = nSize;
	if (bReflash&&GetSafeHwnd())
		PostMessage(WM_USER_INVALIDATE);
}

void CImageDisPlayer::SetOffset(CSize nSize)
{
	m_offset = nSize;
	PostMessage(WM_USER_INVALIDATE);
}

BOOL CImageDisPlayer::SaveImg(CString filepath, BYTE nMode/*=0*/)
{
	HRESULT nSuccess(0);
	std::unique_lock<std::mutex> _lock( *_mutex );
	if (!m_imgShow.IsNull())
		nSuccess = m_imgShow.Save(filepath);
	return nSuccess < 0 ? FALSE : TRUE;
}

void CImageDisPlayer::OnContextMenu(CWnd* pWnd, CPoint point)
{
	// TODO: 在此处添加消息处理程序代码
	if (!m_bRpopmenu) 
	{
		m_bRpopmenu = TRUE;
		return;
	}
	if (point.x == -1 || point.y == -1) return;
	CPoint pt = point;
	UINT nId = pWnd->GetDlgCtrlID();
	// 	m_wndOutputMsg.ScreenToClient(&pt);
	CMenu menu;
	menu.CreatePopupMenu();
	CString str;
	str = _T("手动缩放");
	menu.AppendMenuW(MF_STRING, AUTO_ZOOM, str);
	str = _T("自动缩放");
	menu.AppendMenuW(MF_STRING, AUTO_ZOOM2, str);
	str = _T("保持缩放状态");
	menu.AppendMenuW(MF_STRING, AUTO_ZOOM3, str);
	menu.CheckMenuItem(AUTO_ZOOM+ m_bAutoZoom, MF_CHECKED);
	menu.AppendMenuW(MF_SEPARATOR);

	if (m_bLmouseMoveMode)
	{
		if (m_bLmouseMoveMode & 0x01)
			menu.AppendMenuW(MF_STRING, LM_MOVE, _T("进入左键移动模式"));
		else
			menu.AppendMenuW(MF_STRING, LM_MOVE, _T("退出左键移动模式"));
		menu.AppendMenuW(MF_SEPARATOR);
	}
	if (m_bRmouseMoveMode==2)
	{
		menu.AppendMenuW(MF_STRING, RM_MOVE, _T("加工头移动至"));
		menu.AppendMenuW(MF_SEPARATOR);
	}
	menu.AppendMenuW(MF_STRING, ROI_SHOW, _T("显示ROI"));
	if (!m_RoiTool.GetFlag(CFlags::FlagDisVisible))
		menu.CheckMenuItem(ROI_SHOW, MF_CHECKED);
	//	menu.AppendMenuW(MF_STRING, ROI_ADD, _T("添加ROI"));
	menu.AppendMenuW(MF_STRING, ROI_EDIT, _T("编辑ROI"));
	if(!m_RoiTool.GetFlag(CFlags::FlagDisVisible | CFlags::FlagDisble))
		menu.CheckMenuItem(ROI_EDIT, MF_CHECKED);
//	menu.AppendMenuW(MF_STRING, ROI_DELE, _T("删除ROI"));
	menu.AppendMenuW(MF_STRING, PENWIDTH_UP, _T("线宽+"));
	menu.AppendMenuW(MF_STRING, PENWIDTH_DOWN, _T("线宽-"));

	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, point.x, point.y, this);
// 	menu.Detach();
	menu.DestroyMenu();
}


BOOL CImageDisPlayer::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类
#if 0
	UINT   nMenuItemID = LOWORD(wParam);  
	switch (nMenuItemID)
	{
	case ROI_SHOW:
		m_RoiTool.ToggleFlag(CFlags::FlagDisVisible);
		break;
	case ROI_EDIT:
		m_RoiTool.ToggleFlag(CFlags::FlagDisble);
		break;
	}
#endif
	return __super::OnCommand(wParam, lParam);
}

void CImageDisPlayer::OnCommandMy(UINT nID)
{
	Obj_Cfg* pcfg = NULL;
	int nPenWidth=0;
	switch (nID)
	{
	case AUTO_ZOOM:
	case AUTO_ZOOM2:
	case AUTO_ZOOM3:
		SetAutoAdjust(nID-AUTO_ZOOM);
		CustomNotify(VD_ZOOMTYPECHANGE, CPoint(0, 0));
		break;
	case LM_MOVE:
		if (m_bLmouseMoveMode == 1)
			m_bLmouseMoveMode = 2;
		else if (m_bLmouseMoveMode == 2)
			m_bLmouseMoveMode = 1;
		break;
	case RM_MOVE:
		if (m_bRmouseMoveMode==2)
			CustomNotify(VD_RMMOVE, m_ptRight);
		break;
	case ROI_SHOW:
		pcfg = m_RoiTool.GetDrawObj(0);
		m_RoiTool.ToggleFlag(CFlags::FlagDisVisible);
		if (m_RoiTool.GetFlag(CFlags::FlagDisVisible))
		{
			m_RoiTool.SetFlag(CFlags::FlagDisble);
		}
		if (pcfg)
		{
			if (m_RoiTool.GetFlag(CFlags::FlagDisVisible))
				pcfg->SetFlag(CFlags::FlagDisVisible);
			else
				pcfg->DelFlag(CFlags::FlagDisVisible);
			GetParent()->PostMessage(WM_USER_ROI, 0, GetDlgCtrlID());
		}
		break;
	case ROI_EDIT:
		m_RoiTool.ToggleFlag(CFlags::FlagDisble);
		if (m_RoiTool.GetFlag(CFlags::FlagDisble))
			GetParent()->PostMessage(WM_USER_ROI,0 ,GetDlgCtrlID());
		else
			m_RoiTool.DelFlag(CFlags::FlagDisVisible);
		break;
	case PENWIDTH_DOWN:
		nPenWidth = -2;
	case PENWIDTH_UP:
		pcfg = m_RoiTool.GetDrawObj(0);
		if (pcfg)
		{
			nPenWidth += pcfg->nPenWidth+1;
			if (nPenWidth<0)
				break;
			pcfg->nPenWidth = nPenWidth;
			GetParent()->PostMessage(WM_USER_ROI, 0, GetDlgCtrlID());
		}
		break;
	default:
		break;

	}
}

void CImageDisPlayer::OnUpdateCommand(CCmdUI * pCmdUI)
{
	switch (pCmdUI->m_nID)
	{
		case ROI_SHOW: 
			pCmdUI->SetCheck(!m_RoiTool.GetFlag(CFlags::FlagDisVisible ));
			break;
		case ROI_EDIT:
			pCmdUI->SetCheck(!m_RoiTool.GetFlag(CFlags::FlagDisVisible | CFlags::FlagDisble));
			break;
		default:
		break;
	}
	
}
