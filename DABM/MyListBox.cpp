// MyListBox.cpp : 实现文件
//

#include "stdafx.h"
#include "MyListBox.h"


// CMyListBox

IMPLEMENT_DYNAMIC(CMyListBox, CListBox)

CMyListBox::CMyListBox()
{
	m_nMaxWidth = 0;
}

CMyListBox::~CMyListBox()
{
}


BEGIN_MESSAGE_MAP(CMyListBox, CListBox)
END_MESSAGE_MAP()

int CMyListBox::AddString(LPCTSTR lpszItem)
{
	int nRet = CListBox::AddString(lpszItem);
// 	SCROLLINFO scrollInfo;
// 	memset(&scrollInfo, 0, sizeof(SCROLLINFO));
// 	scrollInfo.cbSize = sizeof(SCROLLINFO);
// 	scrollInfo.fMask = SIF_ALL;
// 	GetScrollInfo(SB_VERT, &scrollInfo, SIF_ALL);

	SIZE sSize;
	CClientDC myDC(this);
	CFont* pListBoxFont = GetFont();
	if (pListBoxFont != NULL)
	{
		CFont* pOldFont =
			myDC.SelectObject(pListBoxFont);
		sSize=myDC.GetTextExtent(lpszItem);
		m_nMaxWidth = max(m_nMaxWidth, (int)sSize.cx);
		SetHorizontalExtent(m_nMaxWidth + 3);
		myDC.SelectObject(pOldFont);
	}

	return nRet;
}

void CMyListBox::ResetContent()
{
	CListBox::ResetContent();
	SetHorizontalExtent(0);
}

// CMyListBox 消息处理程序


