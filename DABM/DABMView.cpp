
// DABMView.cpp : CDABMView 类的实现
//

#include "stdafx.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "DABM.h"
#endif

#include "DABMDoc.h"
#include "DABMView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CDABMView

IMPLEMENT_DYNCREATE(CDABMView, CView)

BEGIN_MESSAGE_MAP(CDABMView, CView)
END_MESSAGE_MAP()

// CDABMView 构造/析构

CDABMView::CDABMView()
{
	// TODO:  在此处添加构造代码

}

CDABMView::~CDABMView()
{
}

BOOL CDABMView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO:  在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// CDABMView 绘制

void CDABMView::OnDraw(CDC* /*pDC*/)
{
	CDABMDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO:  在此处为本机数据添加绘制代码
}


// CDABMView 诊断

#ifdef _DEBUG
void CDABMView::AssertValid() const
{
	CView::AssertValid();
}

void CDABMView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CDABMDoc* CDABMView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDABMDoc)));
	return (CDABMDoc*)m_pDocument;
}
#endif //_DEBUG


// CDABMView 消息处理程序
