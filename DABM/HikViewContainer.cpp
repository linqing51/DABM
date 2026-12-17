// HikViewContainer.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "HikViewContainer.h"


// CHikViewContainer

IMPLEMENT_DYNCREATE(CHikViewContainer, CFormView)

CHikViewContainer::CHikViewContainer()
	: CFormView(IDD_HIKVIEWCONTAINER)
{

}

CHikViewContainer::~CHikViewContainer()
{
}

void CHikViewContainer::CheckHikView()
{

}

void CHikViewContainer::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHikViewContainer, CFormView)
END_MESSAGE_MAP()


// CHikViewContainer 诊断

#ifdef _DEBUG
void CHikViewContainer::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CHikViewContainer::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CHikViewContainer 消息处理程序

BOOL CHikViewContainer::AttachViewHik()
{
	return 1;
}

void CHikViewContainer::DetachViewHik()
{

}

