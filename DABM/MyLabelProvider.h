#pragma once
#include "ChartXYSerie.h"
#include "ChartLabel.h"

class CMyLabelProvider :
	public CChartLabelProvider<SChartXYPoint>
{
public:
	CMyLabelProvider();
	~CMyLabelProvider();
	TChartString m_strHead;
	TChartString m_strX;
	TChartString m_strY;
	virtual TChartString GetText(CChartSerieBase<SChartXYPoint>* pSerie, unsigned PointIndex) override;

};

