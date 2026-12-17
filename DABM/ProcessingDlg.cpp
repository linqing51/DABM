// ProcessingDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ProcessingDlg.h"
#include "afxdialogex.h"


// CProcessingDlg 对话框

IMPLEMENT_DYNAMIC(CProcessingDlg, CDialogEx)

CProcessingDlg::CProcessingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CProcessingDlg::IDD, pParent)
{

}

CProcessingDlg::~CProcessingDlg()
{
}
CList<CString, CString&>  CProcessingDlg::m_cListMsg;

void CProcessingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_TIPS, m_lStatus);
	DDX_Control(pDX, IDC_STATIC_AM, m_picGif);
}


BEGIN_MESSAGE_MAP(CProcessingDlg, CDialogEx)
	ON_WM_CLOSE()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDCANCEL, &CProcessingDlg::OnBnClickedButtonStop)
	ON_MESSAGE(WM_USER_PROCESS_MESSAGE, &CProcessingDlg::OnProcessing)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CProcessingDlg 消息处理程序


void CProcessingDlg::OnClose()
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	m_picGif.Stop();

	CDialogEx::OnClose();
}

void CProcessingDlg::OnBnClickedButtonStop()
{
	// TODO:  在此添加控件通知处理程序代码
	::SendMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_CLOSEWND, 1, 0);
	m_picGif.Stop();
	CDialogEx::OnCancel();
}

BOOL CProcessingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CRect rc,rect;
	// TODO:  在此添加额外的初始化
	if(m_picGif.Load(MAKEINTRESOURCE(IDR_GIFWAIT2), _T("GIFTYPE")))
		m_picGif.Draw();
	SIZE t=m_picGif.GetSize();
	GetDlgItem(IDCANCEL)->GetClientRect(rc);
	rect.left = 0;
	rect.right = rc.Width()+t.cx+20;
	GetDlgItem(IDC_STATIC_TIPS)->GetClientRect(rc);
	rect.top = 0;
	rect.bottom = rc.Height()+t.cy+20;
	MoveWindow(rect);
	m_lStatus.SetBkColor(LightGoldenrodYellow);
	m_lStatus.SetText(_T("加工进行中..."));
	SetTimer(2, 200, NULL);
	CenterWindow();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CProcessingDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CString str;
	int num(0);
	switch (nIDEvent)
	{
	case 1:
		break;
	case 2:
		num=m_cListMsg.GetCount();
		if (num>0){
			str = m_cListMsg.RemoveHead();
			if (str == _T(""))
			{
				m_cListMsg.RemoveAll();
				PostMessage(WM_CLOSE);
				return;
			}
			else
				m_lStatus.SetText(str);
		}
//		Invalidate(FALSE);
		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CProcessingDlg::AddMsg(CString Info)
{
	m_cListMsg.AddTail(Info);

}

void CProcessingDlg::OnPaint()
{
	return;
	CPaintDC dc(this); // device context for painting
	// TODO:  在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialogEx::OnPaint()
	static int i = 0;
	//添加代码对话框背景贴图
	CRect   rect;
	
	GetDlgItem(IDC_STATIC_AM)->GetClientRect(&rect);    //获取对话框长宽   
	CDC   dcBmp;             //定义并创建一个内存设备环境
	dcBmp.CreateCompatibleDC(&dc);             //创建兼容性DC
	CBitmap   bmpBackground;
	bmpBackground.LoadBitmap(IDB_BITMAP_LOGO);    //载入资源中图片
	BITMAP   m_bitmap;                         //图片变量               
	bmpBackground.GetBitmap(&m_bitmap);       //将图片载入位图中
	//将位图选入临时内存设备环境
	CBitmap  *pbmpOld = dcBmp.SelectObject(&bmpBackground);
// 	m_ImgFlash.Draw(&dcBmp, i % 8, { 0, 0 }, ILD_TRANSPARENT);
	//调用函数显示图片StretchBlt显示形状可变
	dc.StretchBlt(0, 0, rect.Width(), rect.Height(), &dcBmp, 0, 0, m_bitmap.bmWidth, m_bitmap.bmHeight, SRCCOPY);
	bmpBackground.DeleteObject();
	dcBmp.DeleteDC();
	i++;
}

LRESULT CProcessingDlg::OnProcessing(WPARAM wParam, LPARAM lParam)
{
	CString info;
	m_picGif.Draw();
	switch ((UINT)wParam)
	{
	case 0:
		m_lStatus.SetText(_T("红光预览进行中..."));
		break;
	case 1:
		m_lStatus.SetText(_T("激光加工进行中..."));
		break;
	default:
		break;
	}
	return 0;
}


void CProcessingDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
	GetWindowRect(rc);
	if (!::IsWindow(m_hWnd))
		return;
	if (IsWindow(m_picGif.m_hWnd))
	{
		m_lStatus.GetWindowRect(rc);
		ScreenToClient(rc);
		int y = ClientRc.bottom - rc.Height()-5;
		m_lStatus.MoveWindow(rc.left,y,rc.Width(),rc.Height());

		GetDlgItem(IDCANCEL)->GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - rc.Width()-5;
		y = ClientRc.bottom - rc.Height() ;
		y *= 0.5;
		GetDlgItem(IDCANCEL)->MoveWindow(x, y, rc.Width(), rc.Height());
	}
	// TODO: 在此处添加消息处理程序代码
}
