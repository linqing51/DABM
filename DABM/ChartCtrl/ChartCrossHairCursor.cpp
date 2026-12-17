/*
 *
 *	ChartCrossHairCursor.cpp
 *
 *	Written by Cédric Moonen (cedric_moonen@hotmail.com)
 *
 *
 *
 *	This code may be used for any non-commercial and commercial purposes in a compiled form.
 *	The code may be redistributed as long as it remains unmodified and providing that the 
 *	author name and this disclaimer remain intact. The sources can be modified WITH the author 
 *	consent only.
 *	
 *	This code is provided without any garanties. I cannot be held responsible for the damage or
 *	the loss of time it causes. Use it at your own risks
 *
 *	An e-mail to notify me that you are using this code is appreciated also.
 *
 *
 */

#include "stdafx.h"
#include <iomanip>
#include "ChartCrossHairCursor.h"
#include "ChartCtrl.h"

CChartCrossHairCursor::CChartCrossHairCursor(CChartCtrl* pParent,
											 CChartAxis* pHorizAxis, 
											 CChartAxis* pVertAxis)
  : CChartCursor(pParent), m_pHorizontalAxis(pHorizAxis), m_pVerticalAxis(pVertAxis),
    m_lXPos(0), m_lYPos(0), m_strLabelText(_T("")),m_bShowLabel(false)
{
}

CChartCrossHairCursor::~CChartCrossHairCursor()
{
}

void CChartCrossHairCursor::Draw(CDC* pDC)
{
	CPen NewPen(PS_SOLID,1,m_colCursor);
	CPen* pOldPen = pDC->SelectObject(&NewPen);

	CRect plottingRect = m_pParentCtrl->GetPlottingRect();

	pDC->MoveTo(m_lXPos, plottingRect.top);
	pDC->LineTo(m_lXPos, plottingRect.bottom);
	pDC->MoveTo(plottingRect.left, m_lYPos);
	pDC->LineTo(plottingRect.right, m_lYPos);
	if (m_bShowLabel)
		DrawLabels(pDC);
	pDC->SelectObject(pOldPen);
	NewPen.DeleteObject();
}

void CChartCrossHairCursor::DrawLabels(CDC * pDC)
{
	// Calculate the size of the 
	m_Font.SelectFont(pDC);
	CSize labelSize = pDC->GetTextExtent(m_strLabelText.c_str());
	labelSize += CSize(10, 10);
	CRect labelRect(CPoint(m_lXPos - labelSize.cx / 2, m_lYPos - 19 - labelSize.cy), labelSize);
	// Draw the text
	pDC->TextOut(labelRect.left + 5, labelRect.top + 5, m_strLabelText.c_str());
	m_Font.UnselectFont(pDC);
}

void CChartCrossHairCursor::OnMouseMove(CPoint mousePoint)
{
	TChartStringStream ssLabel;
	m_lXPos = mousePoint.x;
	m_lYPos = mousePoint.y;

	double XVal = m_pHorizontalAxis->ScreenToValue(m_lXPos);
	double YVal = m_pVerticalAxis->ScreenToValue(m_lYPos);
	CursorMoved(XVal, YVal);
	ssLabel << std::fixed << std::setprecision(1) << XVal << m_strX << YVal << m_strY;
	m_strLabelText = ssLabel.str();
}
