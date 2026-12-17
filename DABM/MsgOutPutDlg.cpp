// MsgOutPutDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "MsgOutPutDlg.h"


// CMsgOutPutDlg 对话框

IMPLEMENT_DYNCREATE(CMsgOutPutDlg, CFormView)

CMsgOutPutDlg::CMsgOutPutDlg()
	: CFormView(CMsgOutPutDlg::IDD)
{

}

CMsgOutPutDlg::~CMsgOutPutDlg()
{
}
CCriticalSection	CMsgOutPutDlg::m_Critical;

void CMsgOutPutDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LISTBOX_MSG, m_wndOutputMsg);
}


BEGIN_MESSAGE_MAP(CMsgOutPutDlg, CFormView)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_WM_WINDOWPOSCHANGING()
	ON_MESSAGE(WM_USER_UPDATEUI, &CMsgOutPutDlg::OnUpdateDlg)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CMsgOutPutDlg 消息处理程序

LRESULT CMsgOutPutDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString strText;
	switch (wParam)
	{
	case 0:
		break;
	case 1:
		UpdateStatusMsg(lParam);
		break;
	case 2:
	{
		int nlast = m_wndOutputMsg.GetCount() - 5;
		if (nlast > 500) {
			for (; nlast > 500; nlast--)
			{
				m_wndOutputMsg.DeleteString(0);
				if (nlast > m_wndOutputMsg.GetCount())
				{
					nlast = m_wndOutputMsg.GetCount() - 1;
					break;
				}
			}
			m_wndOutputMsg.SetTopIndex(nlast < 0 ? 0 : nlast);
		}
	}
	default:
		break;
	}
	return 0;

}

void CMsgOutPutDlg::AddedStatusMsg(CString Info, BOOL bClear /*= FALSE*/)
{
	if (bClear)
	{
		PostMessage(WM_USER_UPDATEUI, 1, 1);
		return;
	}
	if (!Info.IsEmpty())
	{
		SYSTEMTIME st = { 0 };
		GetLocalTime(&st);
		CString strMsg;
		strMsg.Format(_T("[%02d:%02d:%02d.%03d]:"), st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
		ScopedLocker<CCriticalSection> ll(m_Critical);
		m_cListMsg.AddTail(strMsg + Info + _T("\r\n"));
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
	return;
}
void CMsgOutPutDlg::AddedStatusMsgNoneT(CString Info, BOOL bClear /*= FALSE*/)
{
	if (bClear)
	{
		PostMessage(WM_USER_UPDATEUI, 1, 1);
		return;
	}
	if (!Info.IsEmpty())
	{
		ScopedLocker<CCriticalSection> ll(m_Critical);
		m_cListMsg.AddTail(Info + _T("\r\n"));
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
	return;
}

void CMsgOutPutDlg::UpdateStatusMsg(BOOL bClear)
{
	CString strText;
	ScopedLocker<CCriticalSection> ll(m_Critical);
	if (bClear)
	{
		m_cListMsg.RemoveAll();
		m_wndOutputMsg.ResetContent();
	}
	else
	{
		for (; m_cListMsg.GetCount();)
		{
			strText = m_cListMsg.GetHead();
			if (strText.IsEmpty() == false)
			{
				m_wndOutputMsg.AddString(strText);
				m_cListMsg.RemoveHead();
			}
		}
		int nlast = m_wndOutputMsg.GetCount() - 5;
		m_wndOutputMsg.SetTopIndex(nlast < 0 ? 0 : nlast);
	}

}


void CMsgOutPutDlg::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
	GetWindowRect(rc);
	if (!::IsWindow(m_hWnd))
		return;
	if (IsWindow(m_wndOutputMsg.m_hWnd))
	{
		m_wndOutputMsg.GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - rc.left;
		int y = ClientRc.bottom;
		m_wndOutputMsg.MoveWindow(rc.left, rc.top, x, y);
	}
}

void CMsgOutPutDlg::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CMenu menu;
	menu.LoadMenu(IDR_CONTEXT_MSGEDIT);

	CMenu* pSumMenu = menu.GetSubMenu(0);
	CWnd* pWnd = AfxGetMainWnd();
	if (pWnd->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))
	{
		CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

		if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
			return;

		((CFrameWndEx*)pWnd)->OnShowPopupMenu(pPopupMenu);
		UpdateDialogControls(this, FALSE);
	}

	SetFocus();
}

void CMsgOutPutDlg::OnEditCopy()
{
	int nCount = m_wndOutputMsg.GetCount();
	if (0 == nCount)   return;

	CString strSelAll = _T("");
	CString strText;
	for (int i = 0; i < nCount; i++) {
		m_wndOutputMsg.GetText(i, strText);      // 根据索引获得选择的字符串
		strSelAll += strText;
	}
	size_t nAlllength = strSelAll.GetLength() + 1;
	// 复制到剪贴板
	HGLOBAL hClip;
	//定义一个HGLOBAL句柄变量用来指向分配的内存块
	if (OpenClipboard())
	{
		EmptyClipboard();                            //将剪贴板内容清空
		hClip = GlobalAlloc(GMEM_DDESHARE, nAlllength * 2);
		//在堆上分配可移动的内存块，程序返回一个内存句柄
		TCHAR * buff;                                 //定义指向字符型的指针变量
		//对分配的内存块进行加锁，将内存块句柄转化成一个指针,并将相应的引用计数器加1
		buff = (TCHAR *)GlobalLock(hClip);
		_tcsncpy_s(buff, nAlllength, strSelAll, _TRUNCATE);
		//将用户输入的数据复制到指针变量中，实际上就是复制到分配的内存块中
		GlobalUnlock(hClip);
		//数据写入完毕，进行解锁操作，并将引用计数器数字减1
		SetClipboardData(CF_UNICODETEXT, hClip);
		//将存放有数据的内存块放入剪贴板的资源管理中
		CloseClipboard();
		//关闭剪贴板
	}
}

void CMsgOutPutDlg::OnEditClear()
{
	AddedStatusMsg(NULL, TRUE);
}

void CMsgOutPutDlg::DeleteProcessMsg()
{
	PostMessage(WM_USER_UPDATEUI, 2, 0);
}
