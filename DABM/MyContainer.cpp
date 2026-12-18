// MyContainer.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MyContainer.h"


// CMyContainer

IMPLEMENT_DYNCREATE(CMyContainer, CFormView)

CMyContainer::CMyContainer()
	: CFormView(IDD_MYCONTAINER)
{

}

CMyContainer::~CMyContainer()
{
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);
}

void CMyContainer::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

LRESULT CMyContainer::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{

	return 1;
}

LRESULT CMyContainer::OnUpdateDisplay(WPARAM wParam, LPARAM lParam)
{

	return 1;
}

void CMyContainer::OnTimer(UINT_PTR nIDEvent)
{
	CFormView::OnTimer(nIDEvent);

}

void CMyContainer::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	RecalcuView();
}

void CMyContainer::OnDraw(CDC* pDC)
{
	CFormView::OnDraw(pDC);
}

void CMyContainer::OnDestroy()
{
	CFormView::OnDestroy();
	for (auto& p : m_vWndList)
		SAFE_DELETEDLG(p);
}

BOOL CMyContainer::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{

sendnotify:
	return CFormView::OnNotify(wParam, lParam, pResult);
}

BEGIN_MESSAGE_MAP(CMyContainer, CFormView)
	ON_WM_TIMER()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_USER_SHOWIMAGE, OnUpdateDisplay)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
END_MESSAGE_MAP()


// CMyContainer 诊断

#ifdef _DEBUG
void CMyContainer::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CMyContainer::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

#endif
#endif //_DEBUG


// CMyContainer 消息处理程序

void CMyContainer::SetViewNum(size_t num)
{
	if (num > m_vWndpos.size())
		m_vWndpos.resize(num);
	if (num)
	{
		for (size_t i = m_vWndList.size(); i < num; i++)
		{
			CImageDisPlayer* pLabel = new CImageDisPlayer;
			DWORD dwStyle = (WS_CHILD | WS_BORDER | SS_CENTER | SS_NOTIFY | SS_CENTERIMAGE)&(~WS_VISIBLE);
			if (pLabel->Create(_T(""), dwStyle, CRect(10, 10, 100, 80), this, CONTAINER_BASE + i))
			{
				pLabel->SetFontName(_T("微软雅黑"));
				pLabel->SetFontSize(m_nDefaultFontSize);
				m_vWndList.push_back(pLabel);
			}
			else {
				SAFE_DELETEDLG(pLabel);
				AfxMessageBox(_T("新建指示器失败"));
				break;
			}
		}
		for (size_t i = num; i < m_vWndList.size(); i++)
		{
			SAFE_DELETEDLG(m_vWndList.back());
			m_vWndList.pop_back();
		}
	}
	else {
		for (auto&p : m_vWndList)
			SAFE_DELETEDLG(p);
		m_vWndList.clear();
	}
	m_vWndpos.resize(num);
}

CImageDisPlayer* CMyContainer::GetViewContainer(size_t n)
{
	if (n <m_vWndList.size())
		return m_vWndList.at(n);
	return NULL;
}

void CMyContainer::RecalcuView()
{
	CRect ClientRc;
	GetClientRect(ClientRc);

}
