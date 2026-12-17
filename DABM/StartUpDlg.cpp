// StartUpDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "StartUpDlg.h"
#include "afxdialogex.h"

// CStartUpDlg 对话框

IMPLEMENT_DYNAMIC(CStartUpDlg, CDialogEx)

CStartUpDlg::CStartUpDlg(CWnd* pParent /*=NULL*/)
: CDialogEx(CStartUpDlg::IDD, pParent)
{
	m_nCurrentLine = 0;
}

CStartUpDlg::~CStartUpDlg()
{
}

void CStartUpDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_TIPS, m_lStatus);
}


BEGIN_MESSAGE_MAP(CStartUpDlg, CDialogEx)
	ON_WM_TIMER()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CStartUpDlg 消息处理程序

CList<CString, CString&> CStartUpDlg::m_cListMsg;

BOOL CStartUpDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  在此添加额外的初始化
	m_ImgFlash.Create(IDB_BITMAP_FLASH,402,0,0);
	HRESULT hResult=m_Imgbk.Load(theApp.m_cParam.m_szCurrentFolder + _T("StartUp.bmp"));
	if (FAILED(hResult)) {
		HINSTANCE hIns = AfxGetInstanceHandle();
		m_Imgbk.LoadFromResource(hIns,IDB_BITMAP_LOGO);
	}
	m_lStatus.SetBkColor(LightGoldenrodYellow);
	m_lStatus.SetText(_T("设备正在初始化..."));
	SetTimer(2, 200, NULL);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}

void CStartUpDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CString str;
	switch (nIDEvent)
	{
	case 1:
		break;
	case 2:
		if (m_nCurrentLine < m_cListMsg.GetCount()){
			m_nCurrentLine = m_cListMsg.GetCount();
			str = m_cListMsg.GetTail();
			if (str == _T(""))
			{
				DestroyWindow();
				return;
//				PostMessage(WM_CLOSE);
			}
			else
				m_lStatus.SetText(str);
		}
		Invalidate(FALSE);
		break;
	}
	CDialogEx::OnTimer(nIDEvent);
}

void CStartUpDlg::AddMsg(CString Info)
{
	m_cListMsg.AddTail(Info);
	theApp.AddedProcessMsg(LOG_WARN,Info);
}

void CStartUpDlg::PostNcDestroy()
{
	// TODO:  在此添加专用代码和/或调用基类
	CDialogEx::PostNcDestroy();
	delete this;
}


void CStartUpDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO:  在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialogEx::OnPaint()
	static int i=0;
	//添加代码对话框背景贴图
	CRect   rect;
	GetClientRect(&rect);    //获取对话框长宽      
	CDC   dcBmp;             //定义并创建一个内存设备环境
	dcBmp.CreateCompatibleDC(&dc);             //创建兼容性DC
	CBitmap   bmpBackground;
	bmpBackground.Attach(m_Imgbk);    //载入图片
	BITMAP   m_bitmap;                         //图片变量               
	bmpBackground.GetBitmap(&m_bitmap);       //将图片载入位图中
	//将位图选入临时内存设备环境
	CBitmap  *pbmpOld = dcBmp.SelectObject(&bmpBackground);
	m_ImgFlash.Draw(&dcBmp, i % 8, { 0, 0 }, ILD_TRANSPARENT);
	//调用函数显示图片StretchBlt显示形状可变
	dc.StretchBlt(0, 0, rect.Width(), rect.Height()-30, &dcBmp, 0, 0, m_bitmap.bmWidth, m_bitmap.bmHeight, SRCCOPY);
	bmpBackground.Detach();
	bmpBackground.DeleteObject();
	dcBmp.DeleteDC();
	i++;
}
