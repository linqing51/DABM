#include "stdafx.h"
#include "CustomCursorListener.h"


CCustomCursorListener::CCustomCursorListener()
{
	m_hwnd = NULL;
	m_data[0] = 0.0;
	m_data[1] = 0.0;
}

CCustomCursorListener::CCustomCursorListener(HWND hWnd) :m_hwnd(hWnd)
{
	m_data[0] = 0.0;
	m_data[1] = 0.0;
}


CCustomCursorListener::~CCustomCursorListener()
{
}

void CCustomCursorListener::OnCursorMoved(CChartCursor* pCursor, double xValue, double yValue)
{
	m_data[0] = xValue;
	m_data[1] = yValue;
	SendMessage(m_hwnd, WM_USER_TIPS, 0, 0);
}
