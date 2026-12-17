#include "stdafx.h"
#include "DrawMarker.h"


CDrawMarker::CDrawMarker()
{
	m_strlabel = _T("未命名");
	m_color = 0x00aa00;
	m_Obj.point = { 20,20 };
	m_nPenStyle = 0;
	m_nPenWidth = 1;
	m_nFontSize = 20;
	m_bObjType = 0;
	m_bActType = 0;
	m_nWndId = 0;
	m_nLayerId = 0;
}

CDrawMarker::CDrawMarker(const CDrawMarker& vfp)
{
	if (m_bObjType == 5 || m_bObjType == 6)
		SAFE_DELETEARRAY(m_Obj.contour.points);
	m_strlabel = vfp.m_strlabel;
	m_color = vfp.m_color;
	m_Obj = vfp.m_Obj;
	m_nPenStyle = vfp.m_nPenStyle;
	m_nPenWidth = vfp.m_nPenWidth;
	m_nFontSize = vfp.m_nFontSize;
	m_bObjType = vfp.m_bObjType;
	m_bActType = vfp.m_bActType;
	m_nWndId = vfp.m_nWndId;
	m_nLayerId = vfp.m_nLayerId;
	m_nFlags = vfp.m_nFlags;
	if ((m_Obj.contour.points) && (m_bActType == 0) && (vfp.m_bObjType == 5 || vfp.m_bObjType == 6))
	{
		m_Obj.contour.points = new POINT[m_Obj.contour.numPoints];
		memcpy(m_Obj.contour.points, vfp.m_Obj.contour.points, m_Obj.contour.numPoints*sizeof(POINT));
	}
}

CDrawMarker::~CDrawMarker()
{
	if (m_bObjType == 5 || m_bObjType == 6)
		SAFE_DELETEARRAY(m_Obj.contour.points);
}

void CDrawMarker::SetType(BYTE ntype)
{
	if (ntype != 5 && ntype != 6 && (m_bObjType == 5 || m_bObjType == 6))
	{
		SAFE_DELETEARRAY(m_Obj.contour.points);
		m_Obj.contour.numPoints = 0;
	}
	if ((ntype == 5 || ntype == 6) && m_bObjType != 5 && m_bObjType != 6)
	{
		m_Obj.contour.points = NULL;
		m_Obj.contour.numPoints = 0;
	}
	m_bObjType = ntype;
}

POINT CDrawMarker::GetCenterOfGravityPoint()
{
	POINT pt;
	switch (m_bObjType)
	{
	case 0:
	case 1:
	default:
		pt = m_Obj.point;
		break;
	case 2:
		pt.x = m_Obj.line.start.x + m_Obj.line.end.x;
		pt.x *= 0.5;
		pt.y = m_Obj.line.start.y + m_Obj.line.end.y;
		pt.y *= 0.5;
		break;
	case 3:
	case 4:
		pt.x = m_Obj.rect.left + m_Obj.rect.width *0.5;
		pt.y = m_Obj.rect.top + m_Obj.rect.height *0.5;
		break;
	case 5:
	case 6:
		pt = GetCenter(m_Obj.contour.points, m_Obj.contour.numPoints);
		break;
	case 7:
		pt = m_Obj.annulus.center;
		break;
	case 8:
		pt.x = m_Obj.rotatedRect.left + m_Obj.rotatedRect.width *0.5;
		pt.y = m_Obj.rotatedRect.top + m_Obj.rotatedRect.height *0.5;
		break;
	}
	return pt;
}

CSize CDrawMarker::GetSize()
{
	CSize pt = {0};
	switch (m_bObjType)
	{
	case 0:
		pt.cy = m_nFontSize;
		pt.cx = m_strlabel.GetLength()*m_nFontSize;
		break;
	case 1:
	default:
		pt.cx = m_nPenWidth;
		pt.cy = m_nPenWidth;
		break;
	case 2:
		pt.cx = abs(m_Obj.line.start.x - m_Obj.line.end.x);
		pt.cy = abs(m_Obj.line.start.y + m_Obj.line.end.y);
		break;
	case 3:
	case 4:
		pt.cx = m_Obj.rect.width;
		pt.cy = m_Obj.rect.height;
		break;
	case 5:
	case 6:
		if (m_Obj.contour.points&&m_Obj.contour.numPoints) {
			CRect bounds({ m_Obj.contour.points[0].x, m_Obj.contour.points[0].y
			}, CSize(0, 0));
			for (int i = 1; i < m_Obj.contour.numPoints; ++i)
			{
				if (m_Obj.contour.points[i].x < bounds.left)
					bounds.left = m_Obj.contour.points[i].x;
				if (m_Obj.contour.points[i].x > bounds.right)
					bounds.right = m_Obj.contour.points[i].x;
				if (m_Obj.contour.points[i].y > bounds.top)
					bounds.top = m_Obj.contour.points[i].y;
				if (m_Obj.contour.points[i].y < bounds.bottom)
					bounds.bottom = m_Obj.contour.points[i].y;
			}
			pt = bounds.Size();
		}
	break;
	case 7:
		if (m_Obj.annulus.outerRadius>m_Obj.annulus.innerRadius)
			pt.cx = m_Obj.annulus.outerRadius * 2;
		else
			pt.cx = m_Obj.annulus.innerRadius * 2;
		pt.cy = pt.cx;
		break;
	case 8:
		pt.cx = m_Obj.rotatedRect.width;
		pt.cy = m_Obj.rotatedRect.height;
		break;
	}
	return pt;

}

void CDrawMarker::Serialize(CArchive& ar)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		ar << m_nFlags;
		ar << m_bObjType;
		ar << m_bActType;
		ar << m_color;
		ar << m_nPenStyle;
		ar << m_nPenWidth;
		ar << m_nFontSize;
		ar << m_nWndId;
		ar << m_nLayerId;
		ar << m_strlabel;
		switch (m_bObjType)
		{
		case 0:
		case 1:
		default:
			ar.Write(&m_Obj.point, sizeof(POINT));
			break;
		case 2:
			ar.Write(&m_Obj.line, sizeof(sLine));
			break;
		case 3:
		case 4:
			ar.Write(&m_Obj.rect, sizeof(RECT));
			break;
		case 5:
		case 6:
			ar << m_Obj.contour.numPoints;
			if (m_bActType == 0)
				ar.Write(m_Obj.contour.points, m_Obj.contour.numPoints*sizeof(POINT));
			break;
		case 7:
			ar.Write(&m_Obj.annulus, sizeof(sAnnulus));
			break;
		case 8:
			ar.Write(&m_Obj.rotatedRect, sizeof(RotatedRect));
			break;
		}
	}
	else
	{
		ar >> m_nFlags;
		ar >> m_bObjType;
		ar >> m_bActType;
		ar >> m_color;
		ar >> m_nPenStyle;
		ar >> m_nPenWidth;
		ar >> m_nFontSize;
		ar >> m_nWndId;
		ar >> m_nLayerId;
		ar >> m_strlabel;
		switch (m_bObjType)
		{
		case 0:
		case 1:
		default:
			ar.Read(&m_Obj.point, sizeof(POINT));
			break;
		case 2:
			ar.Read(&m_Obj.line, sizeof(sLine));
			break;
		case 3:
		case 4:
			ar.Read(&m_Obj.rect, sizeof(RECT));
			break;
		case 5:
		case 6:
			ar >> m_Obj.contour.numPoints;
			if (m_bActType == 0)
			{
				m_Obj.contour.points = new POINT[m_Obj.contour.numPoints];
				ar.Read(m_Obj.contour.points, m_Obj.contour.numPoints*sizeof(POINT));
			}
			break;
		case 7:
			ar.Read(&m_Obj.annulus, sizeof(sAnnulus));
			break;
		case 8:
			ar.Read(&m_Obj.rotatedRect, sizeof(RotatedRect));
			break;
		}
	}
}

CDrawMarker & CDrawMarker::operator=(const CDrawMarker &other)
{
	if (this == &other)
	{
		return *this;
	}
	if (m_bObjType == 5 || m_bObjType == 6)
	{
		SAFE_DELETEARRAY(m_Obj.contour.points);
	}
	m_strlabel = other.m_strlabel;
	m_color = other.m_color;
	m_Obj = other.m_Obj;
	m_nPenStyle = other.m_nPenStyle;
	m_nPenWidth = other.m_nPenWidth;
	m_nFontSize = other.m_nFontSize;
	m_bObjType = other.m_bObjType;
	m_bActType = other.m_bActType;
	m_nWndId = other.m_nWndId;
	m_nLayerId = other.m_nLayerId;
	m_nFlags = other.m_nFlags;
	if ((m_Obj.contour.points) && (m_bActType == 0) && (other.m_bObjType == 5 || other.m_bObjType == 6))
	{
		m_Obj.contour.points = new POINT[m_Obj.contour.numPoints];
		memcpy(m_Obj.contour.points, other.m_Obj.contour.points, m_Obj.contour.numPoints*sizeof(POINT));
	}
	return *this;
}
