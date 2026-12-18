// ImageView.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ImageView.h"
// CImageView

IMPLEMENT_DYNCREATE(CImageView, CFormView )

BOOL CImageView::CreatShareImageBuffer(UINT nSize)
{
	DWORD lRet;
	m_hImgBuffMutex= CreateMutexW(NULL, FALSE, _T("Global\\IMAGE_BUFFER_READY"));
	m_hMapFile = CreateFileMappingW(  //创建一个有名的共享内存
		(HANDLE)INVALID_HANDLE_VALUE, //INVALID_HANDLE_VALUE表示创建一个进程间共享的对象
		NULL,
		PAGE_READWRITE,  //读写共享
		0,
		nSize,       //共享区间大小
		_T("Global\\CAM_IMAGE_BUFFER"));
	if (!m_hMapFile)
	{
		lRet=GetLastError();
		return 0;
	}
	if (m_pBaseMapFile)
		UnmapViewOfFile(m_pBaseMapFile); //取消本进程地址空间的映射:
	m_pBaseMapFile = MapViewOfFile(  //映射到本进程的地址空间
		m_hMapFile,
		FILE_MAP_READ | FILE_MAP_WRITE,
		0,
		0,
		0);
	if (m_pBaseMapFile)
	{
		return 1;
	}
	return 0;
}

CImageView::CImageView()
: CFormView(CImageView::IDD)
{
	m_nArrangStyle = EQUALITY;
	m_nMainView = 0;
	m_nDefaultFontSize = 20;
	m_bBusy.store(0);
}

CImageView::~CImageView()
{
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);
	if (m_pBaseMapFile)
		UnmapViewOfFile(m_pBaseMapFile); //取消本进程地址空间的映射:
	if (m_hMapFile)
		CloseHandle(m_hMapFile);
	if (m_hImgBuffMutex)
		CloseHandle(m_hImgBuffMutex);
}

void CImageView::DoDataExchange(CDataExchange* pDX)
{
	CFormView ::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CImageView, CFormView )
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_USER_SHOWIMAGE, &CImageView::OnUpdateDisplay)
	ON_MESSAGE(WM_USER_ROI, &CImageView::OnUpdateROI)
	ON_MESSAGE(WM_USER_UPDATEUI, &CImageView::OnUpdateDlg)

END_MESSAGE_MAP()


// CImageView 诊断

#ifdef _DEBUG
void CImageView::AssertValid() const
{
	CFormView ::AssertValid();
}

#ifndef _WIN32_WCE
void CImageView::Dump(CDumpContext& dc) const
{
	CFormView ::Dump(dc);
}
#endif
#endif //_DEBUG


// CImageView 消息处理程序

void CImageView::OnInitialUpdate()
{
	CFormView ::OnInitialUpdate();
	// TODO: 在此添加专用代码和/或调用基类
// 	CRect ClientRc;
// 	GetClientRect(ClientRc);
// 	m_groupView[0].bShow = TRUE;
// 	m_groupView[0].rc = ClientRc;
// 	m_groupView[0].nCameraID = 0x00;
// 	m_groupView[0].pWnd = NULL;
// 	ZeroMemory(m_groupView[0].FilePath, sizeof(m_groupView[0].FilePath));
}

LRESULT CImageView::OnUpdateDlg(WPARAM wParam, LPARAM lParam)
{
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	pTabWnd->GetParent()->PostMessage(WM_USER_UPDATEUI, 0, 0);
	return 1;
}

void CImageView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int bAbort(1);
	switch (nIDEvent)
	{
	case 1:
		for (auto& c : m_groupView)
		{
			if (!c.second.pWnd)
				continue;
			if (c.second.nCameraID == 0xff)
				continue;
			if (1!=(c.second.nCameraID>>4))
				continue;
			bAbort=0;
			if (0x01 != c.second.bShow)
				continue;
            PostMessage(WM_USER_SHOWIMAGE,0 , LPARAM(c.second.nCameraID)<<16);
		}
		if (bAbort)
			KillTimer(nIDEvent);
		break;
	case 2:
		break;
	}
	CFormView::OnTimer(nIDEvent);
}


void CImageView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	RecalcuView();
	// TODO: 在此处添加消息处理程序代码
}

LRESULT CImageView::OnUpdateDisplay(WPARAM wParam, LPARAM lParam)
{
	UINT nID = lParam>>16;
	Container_Cfg* pContain(NULL);
	for (auto& c : m_groupView)
	{
		if (c.second.nCameraID^nID)
			continue;
		pContain = &c.second;
		break;
	}
	if (!pContain)
		return 0;
	CString info;
	if (1==(nID>>4))
	{
		if (m_pBaseMapFile&&pContain->pWnd&&pContain->bShow)
		{
			UINT iad = 0;
			static uintmap<short> blastPaint;
			short bPaint = 0;
            pContain->bShow=0x11;
			if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hImgBuffMutex, 0))
			{
				MY_SHARE_DATA_CONTENT* pBuffer = (MY_SHARE_DATA_CONTENT*)m_pBaseMapFile;
				if (pBuffer->nUseFlag&&( 0==m_bBusy.load()))
				{
					iad = pBuffer->stFrameInfo.nFrameNum;
					bPaint=pContain->pWnd->SetImg((BYTE*)&(pBuffer->pChunkData), pBuffer->stFrameInfo.nWidth, pBuffer->stFrameInfo.nHeight, pBuffer->stFrameInfo.enPixelType);
// 					info.Format(_T("取得锁%x:%d,刷新%d"), m_hImgBuffMutex,pBuffer->nUseFlag, bPaint);
// 					theApp.AddedProcessMsg(info);
					pBuffer->nUseFlag = 0;
				}
				ReleaseMutex(m_hImgBuffMutex);
				std::shared_ptr<CLightDrawObj> p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
				if (iad && (p != NULL) && p->GetVisible())
				{
					Obj_Cfg* pCfg = p->GetDrawObj(0);
					if (pCfg && (0 == pCfg->GetFlag(CFlags::FlagDisVisible)))
					{
						info.Format(_T("外采相机%d:采集总帧 %ld"),nID&0x0f+1, iad);
						_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
					}
				}
				if (blastPaint.count(nID)==0 ||(blastPaint[nID] ^bPaint))
					pContain->pWnd->PostMessage(WM_USER_INVALIDATE);
				blastPaint[nID] = bPaint;
			}
			else
			{
#ifdef _DEBUG4
				info.Format(_T("锁占用%x"), m_hImgBuffMutex);
				theApp.AddedProcessMsg(LOG_WARN, info);
#endif			
			}
            pContain->bShow = 0x01;
		}
	}
	else if(wParam)
	{
		CMyCamera* pCam = (CMyCamera*)wParam;
		switch (lParam & 0xffff)
		{
		case 0:
			if (pContain->pWnd&&pContain->bShow)
			{
				UINT nCount = pCam->GetFrameCounter();
				std::shared_ptr<CLightDrawObj> p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
				if ((p != NULL) && p->GetVisible())
				{
					Obj_Cfg* pCfg = p->GetDrawObj(0);
					if (pCfg && (0 == pCfg->GetFlag(CFlags::FlagDisVisible)))
					{
						info.Format(_T("采集/显示间隔:%d/%.0f ms\r\n%s:刷新%.1f ms 总帧 %ld"),pCam->GetAcquisitionInterval(), pCam->GetDisplayLimitFPS(), pCam->Camera_GetName(), pCam->m_fDisplayFps, nCount);
						_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
					}
				}
				BYTE * pData = NULL;
				int nWidth, nHeight, nBitCount;
				if (pCam->GetImageBuffer(pData, nWidth, nHeight, nBitCount))
				{
					pContain->pWnd->SetImg(pData, nWidth, nHeight, nBitCount,1);
					SAFE_DELETEARRAY(pData);
				}
			}
			break;
		case 1:
			break;
		case 2:
			break;
		case 3:
			if (pContain->pWnd&&pContain->bShow)
			{
				std::shared_ptr<CLightDrawObj> p = pContain->pWnd->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, BASIC_INFO_LAYER);
				if ((p != NULL) && p->GetVisible())
				{
					Obj_Cfg* pCfg = p->GetDrawObj(0);
					if (pCfg && (0 == pCfg->GetFlag(CFlags::FlagDisVisible)))
					{
						info.Format(_T("%s图像静止"), pCam->Camera_GetName());
						_tcsncpy_s(pCfg->name, _countof(pCfg->name), info, _TRUNCATE);
					}
					pContain->pWnd->PostMessage(WM_USER_INVALIDATE);
				}
			}
			break;
		}
	}
	return 0;
}

LRESULT CImageView::OnUpdateROI(WPARAM wParam, LPARAM lParam)
{
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	pTabWnd->GetParent()->PostMessage(WM_USER_ROI, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), lParam- CONTAINER_BASE);
	return 1;
}

Container_Cfg* CImageView::GetViewContainer(BYTE num)
{
	std::map<BYTE, Container_Cfg>::iterator i = m_groupView.find(num);
	if (i != m_groupView.end())
		return &(i->second);
	return NULL;
}

void CImageView::ModifyView(BYTE nViewID, BOOL bForceStart)
{
	if (nViewID^m_nMainView)
		m_nMainView = nViewID;
	CRect ClientRc;
	CSize wnd_size;
	switch (m_nArrangStyle)
	{
	case SINGLE:
		for (auto &c : m_groupView)
		{
			if (nViewID != c.second.nCameraID)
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
		for (auto &c : m_groupView)
		{
			if (c.second.pWnd)
			{
				c.second.pWnd->MoveWindow(c.second.rc);
				c.second.pWnd->ShowWindow(SW_SHOW);
			}
			if ((nViewID == c.second.nCameraID)&&c.first != 0)
			{
				BYTE n = c.second.nCameraID;
				c.second.nCameraID = m_groupView[0].nCameraID;
				m_groupView[0].nCameraID = n;
				break;
			}
		}
		break;
	}
}

void CImageView::RecalcuView()
{
	CRect ClientRc;
	GetClientRect(ClientRc);
	BYTE nViewNum = m_groupView.size();
	int x, y,lx(0),ly(0);
	switch (m_nArrangStyle)
	{
	case SINGLE:
		for (auto& i:m_groupView)
			i.second.rc = ClientRc;
		break;
	case EQUALITY:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupView)
				i.second.rc = ClientRc;
			break;
		case 2:
		case 3:
			x = ClientRc.Width() / nViewNum;
			for (auto& i : m_groupView)
			{
				i.second.rc.left = lx;
				lx += x;
				i.second.rc.right = lx;
				i.second.rc.bottom = ClientRc.bottom;
				i.second.rc.top = ClientRc.top;
			}
			break;
		case 4:
			x = ClientRc.Width()*0.5;
			y = ClientRc.Height()*0.5;
			for (auto& i : m_groupView)
			{
				i.second.rc.left = ClientRc.left + (i.first & 0x01)*x;
				i.second.rc.right = i.second.rc.left + x;
				i.second.rc.top = ClientRc.top + (i.first >> 1)*y;
				i.second.rc.bottom = i.second.rc.top +y;
			}
			break;
		}
		break;
	case BIGLITE1:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupView)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupView[3].rc.right = ClientRc.right;
			m_groupView[3].rc.left = ClientRc.right - ClientRc.Width() / 6;
			m_groupView[3].rc.top = ClientRc.top + ClientRc.Width() / 4;
			m_groupView[3].rc.bottom = m_groupView[2].rc.top + ClientRc.Width() / 8;
		case 3:
			m_groupView[2].rc.right = ClientRc.right;
			m_groupView[2].rc.left = ClientRc.right - ClientRc.Width() / 6;
			m_groupView[2].rc.top = ClientRc.top + ClientRc.Width() / 8;
			m_groupView[2].rc.bottom = m_groupView[2].rc.top + ClientRc.Width() / 8;
		case 2:
			m_groupView[0].rc.TopLeft() = ClientRc.TopLeft();
			m_groupView[0].rc.right = ClientRc.right - ClientRc.Width() / 6;
			m_groupView[0].rc.bottom = ClientRc.bottom;

			m_groupView[1].rc.right = ClientRc.right;
			m_groupView[1].rc.left = m_groupView[0].rc.right;
			m_groupView[1].rc.top = ClientRc.top;
			m_groupView[1].rc.bottom = ClientRc.top + ClientRc.Width() / 8;
			break;
		}
		break;
	case BIGLITE2:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupView)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupView[3].rc.top = ClientRc.bottom - ClientRc.Height() / 8;
			m_groupView[3].rc.bottom = ClientRc.bottom;
			m_groupView[3].rc.left = ClientRc.left + ClientRc.Height() / 3;
			m_groupView[3].rc.right = m_groupView[3].rc.left + ClientRc.Height() / 6;
		case 3:
			m_groupView[2].rc.top = ClientRc.bottom - ClientRc.Height() / 8;
			m_groupView[2].rc.bottom = ClientRc.bottom;
			m_groupView[2].rc.left = ClientRc.left + ClientRc.Height() / 6;
			m_groupView[2].rc.right = m_groupView[2].rc.left + ClientRc.Height() / 6;
		case 2:
			m_groupView[0].rc.TopLeft() = ClientRc.TopLeft();
			m_groupView[0].rc.right = ClientRc.right;
			m_groupView[0].rc.bottom = ClientRc.bottom - ClientRc.Height() / 8;

			m_groupView[1].rc.top = m_groupView[0].rc.bottom;
			m_groupView[1].rc.bottom = ClientRc.bottom;
			m_groupView[1].rc.left = ClientRc.left;
			m_groupView[1].rc.right = ClientRc.left + ClientRc.Height() / 6;
			break;
		}
		break;
	case BIGLITE3:
		switch (nViewNum)
		{
		case 1:
			for (auto& i : m_groupView)
				i.second.rc = ClientRc;
			break;
		case 4:
			m_groupView[3].rc.top = ClientRc.top;
			m_groupView[3].rc.bottom = ClientRc.top - ClientRc.Height() / 8;
			m_groupView[3].rc.left = ClientRc.left + ClientRc.Height() / 3;
			m_groupView[3].rc.right = m_groupView[3].rc.left + ClientRc.Height() / 6;
		case 3:
			m_groupView[2].rc.top = ClientRc.top;
			m_groupView[2].rc.bottom = ClientRc.top - ClientRc.Height() / 8;
			m_groupView[2].rc.left = ClientRc.left + ClientRc.Height() / 6;
			m_groupView[2].rc.right = m_groupView[2].rc.left + ClientRc.Height() / 6;
		case 2:
			m_groupView[0].rc.BottomRight() = ClientRc.BottomRight();
			m_groupView[0].rc.left = ClientRc.left;
			m_groupView[0].rc.top = ClientRc.top + ClientRc.Height() / 8;

			m_groupView[1].rc.top = ClientRc.top;
			m_groupView[1].rc.bottom = m_groupView[0].rc.top;
			m_groupView[1].rc.left = ClientRc.left;
			m_groupView[1].rc.right = ClientRc.left + ClientRc.Height() / 6;
			break;
		}
		break;
	default:
		return;
		break;
	}
	ModifyView(m_nMainView);
}

void CImageView::SetViewStyle(BYTE nStyle)
{
	m_nArrangStyle = nStyle;
}

void CImageView::EnableViewTracker(BYTE nViewID, BYTE bOn, Obj_Cfg * Cfg, BYTE nObjID)
{
	if (nViewID < m_vWndList.size())
		m_vWndList.at(nViewID)->EnableViewTracker(bOn,Cfg);
}

Obj_Cfg* CImageView::GetViewTracker(BYTE nViewID, BYTE nObjID)
{
	if (nViewID < m_vWndList.size())
		return m_vWndList.at(nViewID)->GetViewTracker(nObjID);
	return NULL;
}

void CImageView::SetViewNum(BYTE num)
{
	CRect ClientRc;
	GetClientRect(ClientRc);
	if (num)
	{
		for (BYTE i = 0; i < num; i++)
		{
			if (m_groupView.find(i) == m_groupView.end())
			{
				m_groupView[i].pWnd = NULL;
				m_groupView[i].nCameraID = 0xff;
				m_groupView[i].bShow = TRUE;
				m_groupView[i].rc = ClientRc;
				ZeroMemory(m_groupView[i].FilePath,sizeof(m_groupView[i].FilePath));
			}
		}
		if (num^m_groupView.size())
		{
			std::map<BYTE, Container_Cfg>::iterator iter = m_groupView.find(num - 1);
			if (iter!=m_groupView.end())
				m_groupView.erase(++iter, m_groupView.end());
		}
		for (BYTE i = m_vWndList.size(); i < num; i++)
		{
			CImageDisPlayer* pLabel = new CImageDisPlayer;
			DWORD dwStyle = (WS_CHILD | WS_BORDER | SS_CENTER | SS_NOTIFY | SS_CENTERIMAGE)&(~WS_VISIBLE);
			if (pLabel->Create(_T(""), dwStyle, CRect(10, 10, 100, 80), this, CONTAINER_BASE +i))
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
				m_groupView[i].pWnd = m_vWndList.at(i);
				i++;
			}
			else{
				SAFE_DELETEDLG(m_vWndList.back());
				m_vWndList.pop_back();
			}
		}
	}
	else{
		m_groupView.clear();
		for (auto&p:m_vWndList)
			SAFE_DELETEDLG(p);
		m_vWndList.clear();
	}
}

void CImageView::SetShareImageMode(BYTE bOn, BYTE nViewID, BYTE nIMGID, CString filepath)
{ 
	for (auto& i : m_groupView)
	{
		if (i.first == nViewID)
		{
			if (bOn)
			{
				i.second.nCameraID = (nIMGID&0x0f)|0x10;
				CreatShareImageBuffer();
				_tcsncpy_s(i.second.FilePath, _countof(i.second.FilePath), filepath, _TRUNCATE);
				SetTimer(1, 100, NULL);
			}
			else if (i.second.nCameraID^0xff)
				i.second.nCameraID &= 0xef;
			break;
		}
	}
}

void CImageView::SetViewId(BYTE num, BYTE nCamid)
{
	if (num >= m_groupView.size())
		SetViewNum(num+1);
	if (1==(nCamid>>4))
	{
		CreatShareImageBuffer();
		SetTimer(1, 100, NULL);
	}
	m_groupView[num].nCameraID = nCamid;
}

void CImageView::SetViewZoomStyle(BYTE nViewID, ImgViewZoom & nStyle)
{
	if (!m_groupView[nViewID].pWnd)
		return;
	m_groupView[nViewID].pWnd->SetAutoAdjust(nStyle.nZoomType, nStyle.fZoomlimit[1],FALSE);
	m_groupView[nViewID].pWnd->SetZoom(nStyle.fZoom, nStyle.offset, FALSE);
}

void CImageView::OnDraw(CDC* pDC)
{
	// TODO: 在此添加专用代码和/或调用基类
	CFormView::OnDraw(pDC);
// 	CRect rc;
// 	GetClientRect(rc);
// 	pDC->FillSolidRect(rc, RGB(16, 16, 16));
}

void CImageView::OnDestroy()
{
	KillTimer(1);
	CFormView::OnDestroy();
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);

	// TODO:  在此处添加消息处理程序代码
}

BOOL CImageView::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO:  在此添加专用代码和/或调用基类
	for (auto &g : m_groupView)
	{
		CImageDisPlayer* p = g.second.pWnd;
		if (p)
		{
			if (p->GetDlgCtrlID()^wParam)
				continue;
			NMIMAGEDISPLAYER nm = *(NMIMAGEDISPLAYER*)lParam;
			if (p->GetSafeHwnd() != nm.hdr.hwndFrom)
				continue;
			switch (nm.hdr.code)
			{
			case NM_DBLCLK:
				if(m_nArrangStyle>EQUALITY)
				{
					if (g.first!=0)
						ModifyView(g.first);
				}
			case NM_CLICK:
			default:
			case VD_ROICHANGE:
			case VD_ZOOMTYPECHANGE:
			case VD_OFFSETCHANGE:
			case VD_ZOOMCHANGE:
			case VD_LMMOVE:
			case VD_RMMOVE:
				CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
				ASSERT_VALID(pTabWnd);
				pTabWnd->GetParent()->SendMessage(WM_NOTIFY, wParam, lParam);
				goto sendnotify;
				break;
			}
			if (nm.iItem != -1)
			{
				std::shared_ptr<CLightDrawObj> pobj = p->GetDrawObj(CImageDisPlayer::WINDOW_LAYER, nm.iItem);
				pobj->GetDrawObj(nm.iSubItem);
			}
		}	
	}
sendnotify:
	return CFormView::OnNotify(wParam, lParam, pResult);
}

void CImageView::UpdateOverlay(CLightDrawObj& src, BYTE nWndID, UINT nLayer, UINT nDstGp, UINT nSrcIndex)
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

void CImageView::ClearOverlay(BYTE nWndID, UINT nLayer, UINT nGp, UINT nIndex /*= 0*/)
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
void CImageView::DrawBigCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp,UINT nIndex, COLORREF* crText /*= NULL*/, UINT nHalfSize /*= 0*/)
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
void CImageView::DrawCross(stPointT<T>& pt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawLine(CLineT<T>& line, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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

void CImageView::DrawArc(ArcInfo& arc, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawRect(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp , UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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

void CImageView::DrawAnnl(sAnnulus& ann, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawOval(stRotatedRect<T>* pRoRect, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawCloseContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawOpenContour(stPointT<T>* pt, UINT numPt, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
void CImageView::DrawTextInfo(CString info, CPointT<T> pt, BYTE Font_szie, BYTE nWndID, UINT nLayer, UINT nGp /*= 0*/, UINT nIndex /*= 0*/, COLORREF* crText /*= NULL*/)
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
