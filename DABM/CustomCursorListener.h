#pragma once
#include "ChartCursor.h"

class CCustomCursorListener :
	public CChartCursorListener
{
	double m_data[2];
	HWND m_hwnd;
public:
	CCustomCursorListener();
	CCustomCursorListener(HWND hWnd);
	~CCustomCursorListener();

	virtual void OnCursorMoved(CChartCursor* pCursor, double xValue, double yValue) override;
	void SetHwnd(HWND hwnd){ m_hwnd = hwnd; };
};

