#include "stdafx.h"
#include "MyLabelProvider.h"
#include <iomanip>


CMyLabelProvider::CMyLabelProvider()
{
	m_strHead = _T("");
	m_strX = _T("");
	m_strY = _T("");
}


CMyLabelProvider::~CMyLabelProvider()
{
}

TChartString CMyLabelProvider::GetText(CChartSerieBase<SChartXYPoint>* pSerie, unsigned PointIndex)
{
	SChartXYPoint p = pSerie->GetPoint(PointIndex);
	TChartStringStream ssLabel;
	ssLabel << m_strHead << std::fixed << std::setprecision(1) << p.X << m_strX << p.Y << m_strY;
	return ssLabel.str();
}
