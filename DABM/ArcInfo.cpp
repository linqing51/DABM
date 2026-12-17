#include "stdafx.h"
#include "ArcInfo.h"
#include "Common.h"
#include "RotatedRect.cpp"


CArcInfo::CArcInfo()
{
	m_startAngle=0;  //
	m_endAngle=0;    // 
	m_nDir=0;//方向0逆时针；1:顺时针
}


CArcInfo::CArcInfo(ArcInfo& arc)
{
	SetFromArcInfo(arc);
}

CArcInfo::~CArcInfo()
{
}

void CArcInfo::SetSize(float cx, float cy)
{
	m_boundingBox.rc_size.cx = cx;
	m_boundingBox.rc_size.cy = cy;

	m_ptStart = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_startAngle- m_boundingBox.rc_angle);
	m_ptEnd = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_endAngle - m_boundingBox.rc_angle);
}

void CArcInfo::SetAngle(float startAngle, float endAngle)
{
	SetStartAngle(startAngle);
	SetEndAngle(endAngle);
}

void CArcInfo::SetStartAngle(float startAngle)
{
	m_startAngle = startAngle;
	m_ptStart = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_startAngle - m_boundingBox.rc_angle);
}

void CArcInfo::SetEndAngle(float endAngle)
{
	m_endAngle = endAngle;
	m_ptEnd = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_endAngle - m_boundingBox.rc_angle);
}

void CArcInfo::SetPoint(CPointT<double> ptStart, CPointT<double> ptEnd)
{
	SetStartPoint(ptStart);
	SetEndPoint(ptEnd);
}

void CArcInfo::SetStartPoint(CPointT<double> ptStart)
{
	m_startAngle = CCommon::GetAngle_H(ptStart- m_boundingBox.rc_center, 0);
	m_ptStart = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_startAngle - m_boundingBox.rc_angle);
}

void CArcInfo::SetEndPoint(CPointT<double> ptEnd)
{
	m_endAngle = CCommon::GetAngle_H(ptEnd - m_boundingBox.rc_center, 0);
	m_ptEnd = CCommon::GetEllipseArcPoint<double>(m_boundingBox, m_endAngle - m_boundingBox.rc_angle);
}

void CArcInfo::SetFromArcInfo(ArcInfo& arc)
{
	m_startAngle=arc.startAngle;
	m_endAngle = arc.endAngle;
	m_ptStart.x = arc.ptStart.x;
	m_ptStart.y = arc.ptStart.y;
	m_ptEnd.x = arc.ptEnd.x;
	m_ptEnd.y = arc.ptEnd.y;
	m_nDir=arc.nDir;
	m_boundingBox.SetRect(arc.boundingBox);
}

ArcInfo CArcInfo::Transform()
{
	ArcInfo arc;
	arc.nDir = m_nDir;
	arc.boundingBox=m_boundingBox.Transform();
	arc.startAngle = m_startAngle;
	arc.endAngle = m_endAngle;
	if ((1.0-cos(ArcAngle(m_boundingBox.rc_angle)))<ZERO_FL)
	{
		arc.ptStart.x = m_ptStart.x;
		arc.ptStart.y = m_ptStart.y;
		arc.ptEnd.x = m_ptEnd.x;
		arc.ptEnd.y = m_ptEnd.y;
	}
	else
	{
		std::vector<stPointT<double>> vstpt;
		TransformCoordinate tc;
		tc.angle = -m_boundingBox.rc_angle;
		tc.origin.x = m_boundingBox.rc_center.x;
		tc.origin.y = m_boundingBox.rc_center.y;
		vstpt.push_back(m_ptStart);
		vstpt.push_back(m_ptEnd);
		CCommon::TransformPane(vstpt, vstpt, tc);
		arc.ptStart.x = vstpt[0].x;
		arc.ptStart.y = vstpt[0].y;
		arc.ptEnd.x = vstpt[1].x;
		arc.ptEnd.y = vstpt[1].y;
		arc.startAngle -=  m_boundingBox.rc_angle;
		arc.endAngle -=  m_boundingBox.rc_angle;
	}
	return arc;
}
