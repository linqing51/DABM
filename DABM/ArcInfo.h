#pragma once
#include "RotatedRect.h"

class CArcInfo 
{
public:
	CArcInfo();
	CArcInfo(ArcInfo& arc);
	~CArcInfo();
	void SetSize(float cx, float cy);
	void SetAngle(float startAngle, float endAngle);
	void SetStartAngle(float startAngle);
	void SetEndAngle(float endAngle);
	void SetPoint(CPointT<double> ptStart, CPointT<double> ptEnd);
	void SetStartPoint(CPointT<double> ptStart);
	void SetEndPoint(CPointT<double> ptEnd);
	ArcInfo Transform();    //!转换到旧式的结构
	void SetFromArcInfo(ArcInfo& arc);
	CRotatedRectT<double>   m_boundingBox; //
	float m_startAngle;  //
	float m_endAngle;    // 
	CPointT<double> m_ptStart;//
	CPointT<double> m_ptEnd;//
	BYTE	 m_nDir;//方向0逆时针；1:顺时针
};

