// ImageView.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "CameraView.h"
#include "MainFrm.h"
// CCameraView

IMPLEMENT_DYNCREATE(CCameraView, CFormView )

CCameraView::CCameraView()
: CFormView(CCameraView::IDD)
{
	m_nArrangStyle = 0;
	m_nMainCCD = 0;
	m_nDefaultFontSize = 20;
}

CCameraView::~CCameraView()
{
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);
}

void CCameraView::DoDataExchange(CDataExchange* pDX)
{
	CFormView ::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCameraView, CFormView )
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_USER_SHOWIMAGE, &CCameraView::OnUpdateDisplay)
END_MESSAGE_MAP()


// CCameraView 诊断

#ifdef _DEBUG
void CCameraView::AssertValid() const
{
	CFormView ::AssertValid();
}

#ifndef _WIN32_WCE
void CCameraView::Dump(CDumpContext& dc) const
{
	CFormView ::Dump(dc);
}
#endif
#endif //_DEBUG


// CCameraView 消息处理程序

void CCameraView::OnInitialUpdate()
{
	CFormView ::OnInitialUpdate();
	// TODO: 在此添加专用代码和/或调用基类
	CRect ClientRc;
	GetClientRect(ClientRc);
	m_groupCCD[0].bShow = TRUE;
	m_groupCCD[0].rc = ClientRc;
	m_groupCCD[0].nCameraID = 0xff;
	m_groupCCD[0].pWnd = NULL;
}

void CCameraView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CMainFrame* pFrame=(CMainFrame*)AfxGetMainWnd();
	switch (nIDEvent)
	{
	case 1:
		break;
	case 2:
		break;
	}
	CFormView::OnTimer(nIDEvent);
}


void CCameraView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	RecalcuView();
	// TODO: 在此处添加消息处理程序代码
}

LRESULT CCameraView::OnUpdateDisplay(WPARAM wParam, LPARAM lParam)
{
	CMyCamera* pCam = (CMyCamera*)wParam;
	Container_Cfg* pContain(NULL);
	for (auto& c : m_groupCCD)
	{
		if (c.second.nCameraID^pCam->GetConectID())
			continue;
		pContain = &(c.second);
		break;
	}
	switch (lParam&0xffff)
	{
	case 0:
		if (pContain&&pContain->pWnd&&pContain->bShow)
		{
			UINT nCount = pCam->GetFrameCounter();
			std::shared_ptr<CLightDrawObj> p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
			if (p &&p->GetVisible())
			{
				Obj_Cfg* pCfg = p->GetDrawObj(0);
				if (pCfg && (0 == pCfg->GetFlag(CFlags::FlagDisVisible)))
				{
					CString info;
					info.Format(_T("采集/显示间隔:%d/%.0f ms\r\n%s:刷新%.1f ms 总帧 %ld"), pCam->GetAcquisitionInterval(), pCam->GetDisplayLimitFPS(),pCam->Camera_GetName(), pCam->m_fDisplayFps, nCount);
					_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
				}
			}
			BYTE * pData = NULL;
			int nWidth, nHeight, nBitCount;
			if (pCam->GetImageBuffer(pData, nWidth, nHeight, nBitCount))
			{
			pContain->pWnd->SetImg(pData, nWidth, nHeight, nBitCount);
			SAFE_DELETEARRAY(pData);
		}
		}
		break;
	case 1:
		break;
	case 2:
		break;
	case 3:
		if (pContain&&pContain->pWnd&&pContain->bShow)
		{
			std::shared_ptr<CLightDrawObj> p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
			if (p&&p->GetVisible())
			{
				Obj_Cfg* pCfg = p->GetDrawObj(0);
				if (pCfg && (0 == pCfg->GetFlag(CFlags::FlagDisVisible)))
				{
					CString info;
					info.Format(_T("%s图像静止"), pCam->Camera_GetName());
					_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
				}
				pContain->pWnd->PostMessage(WM_USER_INVALIDATE);
			}
		}
		break;
	}
	return 0;
}

Container_Cfg* CCameraView::GetCCDContainer(BYTE num)
{
	std::map<BYTE, Container_Cfg>::iterator i = m_groupCCD.find(num);
	if (i != m_groupCCD.end())
		return &(i->second);
	return NULL;
}

void CCameraView::ModifyCamView(BYTE nCameraID, BOOL bForceStart)
{
	if (nCameraID^m_nMainCCD)
		m_nMainCCD = nCameraID;
	CRect ClientRc;
	CSize wnd_size;
	switch (m_nArrangStyle)
	{
	case SINGLE:
		for (auto &c : m_groupCCD)
		{
			if (nCameraID != c.second.nCameraID)
			{
				c.second.bShow = FALSE;
				if (c.second.pWnd)
					c.second.pWnd->ShowWindow(SW_HIDE);
			}
			else{
				if (c.second.pWnd)
	    	{
					c.second.pWnd->MoveWindow(c.second.rc);
					c.second.pWnd->ShowWindow(SW_SHOW);
				}
				c.second.bShow = TRUE;
			}
		}
		break;
	case EQUALITY:
	case BIGLITE1:
	case BIGLITE2:
	case BIGLITE3:
		for (auto &c : m_groupCCD)
		{
			if (c.second.pWnd)
				c.second.pWnd->MoveWindow(c.second.rc);

			if ((nCameraID == c.second.nCameraID)&&c.first != 0)
			{
				m_groupCCD[0].nCameraID ^= c.second.nCameraID;
				c.second.nCameraID ^= m_groupCCD[0].nCameraID;
				m_groupCCD[0].nCameraID ^= c.second.nCameraID;
				break;
			}
		}
		break;
	}
}

void CCameraView::RecalcuView()
{
	CRect ClientRc;
	GetClientRect(ClientRc);
	BYTE nViewNum = m_groupCCD.size();
	switch (m_nArrangStyle)
	{
	case SINGLE:
		for (auto& i:m_groupCCD)
			i.second.rc = ClientRc;
		break;
	case EQUALITY:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupCCD)
				i.second.rc = ClientRc;
			break;
		case 2:
		case 3:
			for (auto& i : m_groupCCD)
			{
				i.second.rc.left = ClientRc.left + i.first*(ClientRc.Width() / nViewNum);
				i.second.rc.right = i.second.rc.left + ClientRc.Width() / nViewNum;
				i.second.rc.bottom = ClientRc.bottom;
				i.second.rc.top = ClientRc.top;
			}
			break;
		case 4:
			for (auto& i : m_groupCCD)
			{
				i.second.rc.left = ClientRc.left + (i.first & 0x01)*(ClientRc.Width() / 2);
				i.second.rc.right = i.second.rc.left + ClientRc.Width() / 2;
				i.second.rc.top = ClientRc.top + (i.first >> 1)*(ClientRc.Height() / 2);
				i.second.rc.bottom = i.second.rc.top + ClientRc.Height() / 2;
			}
			break;
		}
		break;
	case BIGLITE1:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupCCD)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupCCD[3].rc.right = ClientRc.right;
			m_groupCCD[3].rc.left = ClientRc.right - ClientRc.Width() / 6;
			m_groupCCD[3].rc.top = ClientRc.top + ClientRc.Width() / 4;
			m_groupCCD[3].rc.bottom = m_groupCCD[2].rc.top + ClientRc.Width() / 8;
		case 3:
			m_groupCCD[2].rc.right = ClientRc.right;
			m_groupCCD[2].rc.left = ClientRc.right - ClientRc.Width() / 6;
			m_groupCCD[2].rc.top = ClientRc.top + ClientRc.Width() / 8;
			m_groupCCD[2].rc.bottom = m_groupCCD[2].rc.top + ClientRc.Width() / 8;
		case 2:
			m_groupCCD[0].rc.TopLeft() = ClientRc.TopLeft();
			m_groupCCD[0].rc.right = ClientRc.right - ClientRc.Width() / 6;
			m_groupCCD[0].rc.bottom = ClientRc.bottom;

			m_groupCCD[1].rc.right = ClientRc.right;
			m_groupCCD[1].rc.left = m_groupCCD[0].rc.right;
			m_groupCCD[1].rc.top = ClientRc.top;
			m_groupCCD[1].rc.bottom = ClientRc.top + ClientRc.Width() / 8;
			break;
		}
		break;
	case BIGLITE2:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupCCD)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupCCD[3].rc.top = ClientRc.bottom - ClientRc.Height() / 8;
			m_groupCCD[3].rc.bottom = ClientRc.bottom;
			m_groupCCD[3].rc.left = ClientRc.left + ClientRc.Height() / 3;
			m_groupCCD[3].rc.right = m_groupCCD[3].rc.left + ClientRc.Height() / 6;
		case 3:
			m_groupCCD[2].rc.top = ClientRc.bottom - ClientRc.Height() / 8;
			m_groupCCD[2].rc.bottom = ClientRc.bottom;
			m_groupCCD[2].rc.left = ClientRc.left + ClientRc.Height() / 6;
			m_groupCCD[2].rc.right = m_groupCCD[2].rc.left + ClientRc.Height() / 6;
		case 2:
			m_groupCCD[0].rc.TopLeft() = ClientRc.TopLeft();
			m_groupCCD[0].rc.right = ClientRc.right;
			m_groupCCD[0].rc.bottom = ClientRc.bottom - ClientRc.Height() / 8;

			m_groupCCD[1].rc.top = m_groupCCD[0].rc.bottom;
			m_groupCCD[1].rc.bottom = ClientRc.bottom;
			m_groupCCD[1].rc.left = ClientRc.left;
			m_groupCCD[1].rc.right = ClientRc.left + ClientRc.Height() / 6;
			break;
		}
		break;
	case BIGLITE3:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupCCD)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupCCD[3].rc.top = ClientRc.top;
			m_groupCCD[3].rc.bottom = ClientRc.top - ClientRc.Height() / 8;
			m_groupCCD[3].rc.left = ClientRc.left + ClientRc.Height() / 3;
			m_groupCCD[3].rc.right = m_groupCCD[3].rc.left + ClientRc.Height() / 6;
		case 3:
			m_groupCCD[2].rc.top = ClientRc.top;
			m_groupCCD[2].rc.bottom = ClientRc.top - ClientRc.Height() / 8;
			m_groupCCD[2].rc.left = ClientRc.left + ClientRc.Height() / 6;
			m_groupCCD[2].rc.right = m_groupCCD[2].rc.left + ClientRc.Height() / 6;
		case 2:
			m_groupCCD[0].rc.BottomRight() = ClientRc.BottomRight();
			m_groupCCD[0].rc.left = ClientRc.left;
			m_groupCCD[0].rc.top = ClientRc.top + ClientRc.Height() / 8;

			m_groupCCD[1].rc.top = ClientRc.top;
			m_groupCCD[1].rc.bottom = m_groupCCD[0].rc.top;
			m_groupCCD[1].rc.left = ClientRc.left;
			m_groupCCD[1].rc.right = ClientRc.left + ClientRc.Height() / 6;
			break;
		}
		break;
	default:
		return;
		break;
	}
	ModifyCamView(m_nMainCCD);
}

void CCameraView::SetViewStyle(BYTE nStyle)
{
	m_nArrangStyle = nStyle;
}

void CCameraView::SetViewNum(BYTE num)
{
	CRect ClientRc;
	GetClientRect(ClientRc);
	if (num)
	{
		for (BYTE i = 0; i < num; i++)
		{
			if (m_groupCCD.find(i) == m_groupCCD.end())
			{
				m_groupCCD[i].pWnd = NULL;
				m_groupCCD[i].nCameraID = 0xff;
				m_groupCCD[i].bShow = TRUE;
				m_groupCCD[i].rc = ClientRc;
		}
		}
		if (num^m_groupCCD.size())
		{
			std::map<BYTE, Container_Cfg>::iterator iter = m_groupCCD.find(num - 1);
			if (iter!=m_groupCCD.end())
				m_groupCCD.erase(++iter, m_groupCCD.end());
		}
		for (BYTE i = m_vWndList.size(); i < num; i++)
		{
			CImageDisPlayer* pLabel = new CImageDisPlayer;
			DWORD dwStyle = (WS_CHILD | WS_BORDER | SS_CENTER | SS_NOTIFY | SS_CENTERIMAGE)&(~WS_VISIBLE);
			if (pLabel->Create(_T(""), dwStyle, CRect(10, 10, 100, 80), this, 1100+i))
			{
				pLabel->SetFontName(_T("微软雅黑"));
				pLabel->SetFontSize(m_nDefaultFontSize);
				m_vWndList.push_back(pLabel);
			}
			else{
				SAFE_DELETEDLG(pLabel);
				AfxMessageBox(_T("新建图像显示窗口失败"));
				break;
			}
		}
		for (BYTE i = 0; i <m_vWndList.size(); )
		{
			if (i < num)
			{
				m_groupCCD[i].pWnd = m_vWndList.at(i);
				i++;
			}
			else{
				SAFE_DELETEDLG(m_vWndList.back());
				m_vWndList.pop_back();
			}
		}
	}
	else{
		m_groupCCD.clear();
		for (auto&p:m_vWndList)
			SAFE_DELETEDLG(p);
		m_vWndList.clear();
	}
}

void CCameraView::SetCamViewId(BYTE num, BYTE nCamid)
{
	if (num >= m_groupCCD.size())
		SetViewNum(num+1);
	m_groupCCD[num].nCameraID = nCamid;
}


void CCameraView::OnDraw(CDC* pDC)
{
	// TODO: 在此添加专用代码和/或调用基类
	CRect rc;
	GetClientRect(rc);
	pDC->FillSolidRect(rc, RGB(16, 16, 16));
}

void CCameraView::OnDestroy()
{
	CFormView::OnDestroy();
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);

	// TODO:  在此处添加消息处理程序代码
}

BOOL CCameraView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO:  在此添加专用代码和/或调用基类
	for (auto &g : m_groupCCD)
	{
		CImageDisPlayer* p = g.second.pWnd;
		if (p)
		{
			if (p->GetDlgCtrlID()^wParam)
				continue;
			NMIMAGEDISPLAYER nm = *(NMIMAGEDISPLAYER*)lParam;
			if (nm.iItem != -1)
			{
				std::shared_ptr<CLightDrawObj> pobj = p->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, nm.iItem);
				pobj->GetDrawObj(nm.iSubItem);
			}
			else
			{
				if(m_nArrangStyle>EQUALITY)
				{
					if (g.first!=0)
						ModifyCamView(g.first);
				}
				break;
			}
		}	
	}
	return CFormView::OnNotify(wParam, lParam, pResult);
}

void CCameraView::UpdateOverlay(CLightDrawObj& src, BYTE nWndID, UINT nLayer, UINT nDstGp, UINT nSrcIndex)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nDstGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		if (nSrcIndex)
		{
			Obj_Cfg* pCfg = src.GetDrawObj(nSrcIndex-1);
			if (pCfg == NULL)
				p->RemoveDrawObj(nSrcIndex);
			else
				p->SetDrawObj(nSrcIndex - 1,pCfg);
		} 
		else
		{
			*p = src;
		}
	}
}

void CCameraView::ClearOverlay(BYTE nWndID, UINT nLayer, UINT nGp, UINT nIndex /*= 0*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			return;
		p->RemoveDrawObj(nIndex);
	}
}

template<class T>
void CCameraView::DrawBigCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp,UINT nIndex, COLORREF* crText /*= NULL*/, UINT nHalfSize /*= 0*/)
{
	if (nWndID<m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 8;
			cf.obj.rect.left = pt.x-nHalfSize;
			cf.obj.rect.top = pt.y - nHalfSize;
			cf.obj.rect.right = pt.x + nHalfSize;
			cf.obj.rect.bottom = pt.y + nHalfSize;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 8;
			pCfg->obj.rect.left = pt.x - nHalfSize;
			pCfg->obj.rect.top = pt.y - nHalfSize;
			pCfg->obj.rect.right = pt.x - nHalfSize;
			pCfg->obj.rect.bottom = pt.y + nHalfSize;
		}
	}
}

template<class T>
void CCameraView::DrawCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 0;
			cf.obj.point.x = pt.x;
			cf.obj.point.y= pt.y;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 0;
			pCfg->obj.point.x = pt.x;
			pCfg->obj.point.y = pt.y;
		}
	}
}

template<class T>
void CCameraView::DrawLine(CLineT<T>& line, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 1;
			cf.obj.line = line;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 1;
			pCfg->obj.line = line;
		}
	}
}

void CCameraView::DrawArc(ArcInfo& arc, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 4;
			cf.obj.arc = arc;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 4;
			pCfg->obj.arc = arc;
		}
	}
}

template<class T>
void CCameraView::DrawRect(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp , UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 8;
			cf.obj.rotatedRect = *pRoRect;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 8;
			pCfg->obj.rotatedRect = *pRoRect;
		}
	}
}

void CCameraView::DrawAnnl(sAnnulus& ann, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 5;
			cf.obj.annulus = ann;
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 5;
			pCfg->obj.annulus = ann;
		}
	}
}

template<class T>
void CCameraView::DrawOval(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 3;
			cf.obj.ovalBoundingBox = (CRotatedRectT<T>(*pRoRect)).BoundingRect();
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 3;
			pCfg->obj.ovalBoundingBox = (CRotatedRectT<T>(*pRoRect)).BoundingRect();
		}
	}
}

template<class T>
void CCameraView::DrawCloseContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 6;
			cf.vContour.resize(numPt);
			for (auto& cpt: cf.vContour)
			{
				cpt.x = pt[i].x;
				cpt.y = pt[i].y;
			}
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 6;
			pCfg->vContour.resize(numPt);
			for (auto& cpt : pCfg->vContour)
			{
				cpt.x = pt[i].x;
				cpt.y = pt[i].y;
			}
		}
	}
}

template<class T>
void CCameraView::DrawOpenContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = 7;
			cf.vContour.resize(numPt);
			for (auto& cpt : cf.vContour)
			{
				cpt.x = pt[i].x;
				cpt.y = pt[i].y;
			}
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = 7;
			pCfg->vContour.resize(numPt);
			for (auto& cpt : pCfg->vContour)
			{
				cpt.x = pt[i].x;
				cpt.y = pt[i].y;
			}
		}
	}
}

template<class T>
void CCameraView::DrawTextInfo(CString info, CPointT<T> pt, BYTE Font_szie, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
{
	if (nWndID < m_vWndList.size())
	{
		std::shared_ptr<CLightDrawObj>& p = m_vWndList.at(nWndID)->GetDrawObj((CImageDisPlayer::LAYER_TYPE)nLayer, nGp);
		if (p == NULL)
			p = std::make_shared<CLightDrawObj>();
		Obj_Cfg* pCfg = p->GetDrawObj(nIndex);
		if (pCfg == NULL)
		{
			Obj_Cfg cf;
			cf.color = *crText;
			cf.nType = -1;
			cf.nFontWidth = Font_szie;
			cf.obj.point = pt;
			_tcsncpy_s(cf.name, _countof(cf.name), info, _TRUNCATE);
			p->SetDrawObj(nIndex, &cf);
		}
		else
		{
			pCfg->color = *crText;
			pCfg->nType = -1;
			pCfg->nFontWidth = Font_szie;
			pCfg->obj.point = pt;
			_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
		}
	}
}
