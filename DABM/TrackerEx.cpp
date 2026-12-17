#include "stdafx.h"
#include "TrackerEx.h"
#include "Common.h"
#include "RotatedRect.cpp"

CTrackerEx::CTrackerEx()
{
	m_nFlags = FlagDisble;
	m_nHitTest = -1;
	m_pCurrent = nullptr;
	m_ptOldPoint.SetPoint(0, 0);
	m_rcArea.SetRectEmpty();
	m_vRect.clear();
	m_vPtCenter.clear();
	m_nCur = -1;
	m_bDrawCentre=1;
	m_bEnableCross=0;
	m_bEnableGrid = 0;
	m_bEnableChange = 0;
	m_strInfo = _T("");
}

CTrackerEx::~CTrackerEx()
{

}
void CTrackerEx::SetTracePenSize(USHORT nSize)
{
	nSize = (nSize + 1) & 0xfffe;
	if (nSize > 1) {
		m_nTraceSize = 8 * nSize; m_globalPenWidth = nSize;
	}
}

void CTrackerEx::SetAreaRect(RECT& rc)
{
	m_rcArea = rc;
}

BOOL CTrackerEx::IsOuterOutofRange()
{
	BOOL bOutofRange = FALSE;
	CRotatedRectT<double> rcBox;
	CRect rc;
	if (m_pCurrent&&!m_rcArea.IsRectEmpty())
	{
		rcBox.SetRect(m_pCurrent->rcBox);
		rc = rcBox.BoundingRect();
		if ((rc.left < m_rcArea.left) || (rc.right > m_rcArea.right) || (rc.top < m_rcArea.top) || (rc.bottom > m_rcArea.bottom))
			bOutofRange = TRUE;
	}
	return bOutofRange;
}

void CTrackerEx::EnableDrawCentreCross(BOOL bEnable)
{
	m_bEnableCross = bEnable;
}

void CTrackerEx::EndChangePoint(CPoint point)
{
	SetChangePointState(FALSE);
	m_ptOldPoint.x = point.x;
	m_ptOldPoint.y = point.y;
// 	HitTest(point);
// 	SetCursor(NULL, point);
}

int CTrackerEx::StartToChange(CPoint point, int nSize )
{
	m_bEnableChange = FALSE;
	HitTest(point, nSize);
	if (m_nHitTest<0)
	{
		SetCursor(NULL, point);
		m_nCur = -1;
		m_pCurrent = 0;
		m_vRect.clear();
		return m_nHitTest;
	}
	SetCursor(NULL, point);
	m_ptOldPoint = point;
	m_bEnableChange = TRUE;	
	return m_nHitTest;
}

void CTrackerEx::ChangeToPoint(CPoint point)
{
	CPoint nOffset;
	int nLenOffset = 0;
	CPoint ptTmpPoint;
	nOffset = point - m_ptOldPoint;
	nLenOffset = (int)(sqrt(pow((double)nOffset.x, 2) + pow((double)nOffset.y, 2)));
	ptTmpPoint= m_ptOldPoint;
//	int nPointDirec = GetPointDirection();
	m_ptOldPoint = point;
	float fTmpAngle = 0.0;
	stPointT<double> stpt;
	CRotatedRectT<double> stRoRect;
	if (!m_pCurrent)
		return;
	Obj_Cfg cfg = *m_pCurrent;
	switch (m_pCurrent->nType)
	{
	default:
	case POINT_PROFILE:
		if (m_nHitTest == 0)
		{
			m_pCurrent->obj.point.x += nOffset.x;
			m_pCurrent->obj.point.y += nOffset.y;
			m_pCurrent->rcBox.rc_center.x = m_pCurrent->obj.point.x;
			m_pCurrent->rcBox.rc_center.y = m_pCurrent->obj.point.y;
			m_pCurrent->rcBox.rc_size.cx = 2;
			m_pCurrent->rcBox.rc_size.cy = 2;
		}
		break;
	case LINE_PROFILE:
		switch (m_nHitTest)
		{
		case 0:
			m_pCurrent->rcBox.rc_center.x += nOffset.x;
			m_pCurrent->rcBox.rc_center.y += nOffset.y;
		case 1:
			m_pCurrent->obj.line.start.x += nOffset.x;
			m_pCurrent->obj.line.start.y += nOffset.y;
			if(m_nHitTest==1) break;
		case 2:
			m_pCurrent->obj.line.end.x += nOffset.x;
			m_pCurrent->obj.line.end.y += nOffset.y;
			break;
		}
		if (m_nHitTest)
		{
			stpt.x = -m_pCurrent->obj.line.start.x + m_pCurrent->obj.line.end.x;
			stpt.y = -m_pCurrent->obj.line.start.y + m_pCurrent->obj.line.end.y;
			m_pCurrent->rcBox.rc_center.x = (m_pCurrent->obj.line.start.x + m_pCurrent->obj.line.end.x)*0.5;
			m_pCurrent->rcBox.rc_center.y = (m_pCurrent->obj.line.start.y + m_pCurrent->obj.line.end.y)*0.5;
			m_pCurrent->rcBox.rc_size.cx = lenth(stpt);
			m_pCurrent->rcBox.rc_size.cy = 2;
			m_pCurrent->rcBox.rc_angle = CCommon::GetAngle_H(stpt, 0);
		}
		break;
	case RECT_PROFILE:
	case CIRCLE_PROFILE:
		switch (m_nHitTest)
		{
		case 0:
			m_pCurrent->rcBox.rc_center.x += nOffset.x;
			m_pCurrent->rcBox.rc_center.y += nOffset.y;
		case 1:
			m_pCurrent->obj.rect.left += nOffset.x;
			m_pCurrent->obj.rect.top += nOffset.y;
			if (m_nHitTest == 1) 
				break;
		case 8:
			m_pCurrent->obj.rect.right += nOffset.x;
			m_pCurrent->obj.rect.bottom += nOffset.y;
			break;
		case 3:
			m_pCurrent->obj.rect.right += nOffset.x;
			m_pCurrent->obj.rect.top += nOffset.y;
			break;
		case 6:
			m_pCurrent->obj.rect.left += nOffset.x;
			m_pCurrent->obj.rect.bottom += nOffset.y;
			break;
		case 2:
			m_pCurrent->obj.rect.top += nOffset.y;
		case 5:
			m_pCurrent->obj.rect.right += nOffset.x;
			break;
		case 7:
			m_pCurrent->obj.rect.bottom += nOffset.y;
			break;
		case 4:
			m_pCurrent->obj.rect.left += nOffset.x;
			break;
		}
		if (m_nHitTest)
		{
			m_pCurrent->rcBox.rc_center.x = (m_pCurrent->obj.rect.left + m_pCurrent->obj.rect.right)*0.5;
			m_pCurrent->rcBox.rc_center.y = (m_pCurrent->obj.rect.top + m_pCurrent->obj.rect.bottom)*0.5;
			m_pCurrent->rcBox.rc_size.cx = -m_pCurrent->obj.rect.left + m_pCurrent->obj.rect.right;
			m_pCurrent->rcBox.rc_size.cy = -m_pCurrent->obj.rect.top + m_pCurrent->obj.rect.bottom;
		}

		break;
	case ARC_PROFILE:
		switch (m_nHitTest)
		{
		case 0:
			m_pCurrent->obj.arc.boundingBox.left += nOffset.x;
			m_pCurrent->obj.arc.boundingBox.right += nOffset.x;
			m_pCurrent->obj.arc.boundingBox.top += nOffset.y;
			m_pCurrent->obj.arc.boundingBox.bottom += nOffset.y;
			m_pCurrent->obj.arc.ptStart.x += nOffset.x;
			m_pCurrent->obj.arc.ptStart.y += nOffset.y;
			m_pCurrent->obj.arc.ptEnd.x += nOffset.x;
			m_pCurrent->obj.arc.ptEnd.y += nOffset.y;
			break;
		case 1://大小
			m_pCurrent->obj.arc.boundingBox.right += nOffset.x;
			m_pCurrent->obj.arc.boundingBox.bottom += nOffset.y;
			stRoRect=m_pCurrent->obj.arc.boundingBox;
			stpt = CCommon::GetEllipseArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.arc.startAngle);
			m_pCurrent->obj.arc.ptStart.x = stpt.x;
			m_pCurrent->obj.arc.ptStart.y = stpt.y;

			stpt = CCommon::GetEllipseArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.arc.endAngle);
			m_pCurrent->obj.arc.ptEnd.x = stpt.x;
			m_pCurrent->obj.arc.ptEnd.y = stpt.y;

			break;
		case 2://起尾点
		case 3:
			stRoRect=m_pCurrent->obj.arc.boundingBox;
			if (m_nHitTest==2)
			{
				stpt.x = m_pCurrent->obj.arc.ptStart.x + nOffset.x - stRoRect.rc_center.x;
				stpt.y = m_pCurrent->obj.arc.ptStart.y + nOffset.y - stRoRect.rc_center.y;
			} 
			else
			{
				stpt.x = m_pCurrent->obj.arc.ptEnd.x + nOffset.x - stRoRect.rc_center.x;
				stpt.y = m_pCurrent->obj.arc.ptEnd.y + nOffset.y - stRoRect.rc_center.y;
			}
			fTmpAngle=CCommon::GetAngle_H(stpt,0);
			stpt=CCommon::GetEllipseArcPoint<double>((stRotatedRect<double>)stRoRect,fTmpAngle);
			if (m_nHitTest == 2)
			{
				m_pCurrent->obj.arc.ptStart.x = stpt.x;
				m_pCurrent->obj.arc.ptStart.y = stpt.y;
				m_pCurrent->obj.arc.startAngle = fTmpAngle;
			}
			else
			{
				m_pCurrent->obj.arc.ptEnd.x = stpt.x;
				m_pCurrent->obj.arc.ptEnd.y = stpt.y;
				m_pCurrent->obj.arc.endAngle = fTmpAngle;
			}
			break;
		}
		m_pCurrent->rcBox.rc_center.x = (m_pCurrent->obj.arc.boundingBox.left + m_pCurrent->obj.arc.boundingBox.right)*0.5;
		m_pCurrent->rcBox.rc_center.y = (m_pCurrent->obj.arc.boundingBox.top + m_pCurrent->obj.arc.boundingBox.bottom)*0.5;
		m_pCurrent->rcBox.rc_size.cx = -m_pCurrent->obj.arc.boundingBox.left + m_pCurrent->obj.arc.boundingBox.right;
		m_pCurrent->rcBox.rc_size.cy = -m_pCurrent->obj.arc.boundingBox.top + m_pCurrent->obj.arc.boundingBox.bottom;

		break;
	case ANN_PROFILE:
		stRoRect.rc_center.x = m_pCurrent->obj.annulus.center.x;
		stRoRect.rc_center.y = m_pCurrent->obj.annulus.center.y;
		stRoRect.rc_size.cx = m_pCurrent->obj.annulus.outerRadius*2;
		stRoRect.rc_size.cy = stRoRect.rc_size.cx;
		switch (m_nHitTest)
		{
		case 0:
			for (BYTE i = 0; i < 2; i++)
			{
				m_pCurrent->obj.annulus.ptStart[i].x += nOffset.x;
				m_pCurrent->obj.annulus.ptStart[i].y += nOffset.y;
				m_pCurrent->obj.annulus.ptEnd[i].x += nOffset.x;
				m_pCurrent->obj.annulus.ptEnd[i].y += nOffset.y;
			}
			m_pCurrent->obj.annulus.center.x += nOffset.x;
			m_pCurrent->obj.annulus.center.y += nOffset.y;
			break;
		case 1://起始角
			stpt.x = m_pCurrent->obj.annulus.ptStart[0].x + nOffset.x ;
			stpt.y = m_pCurrent->obj.annulus.ptStart[0].y + nOffset.y;

			m_pCurrent->obj.annulus.ptStart[0]=CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, stpt);
			m_pCurrent->obj.annulus.startAngle = CCommon::GetAngle_H(stpt,0);

			stRoRect.rc_size.cx = m_pCurrent->obj.annulus.innerRadius*2;
			stRoRect.rc_size.cy = stRoRect.rc_size.cx;
			m_pCurrent->obj.annulus.ptStart[1] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, stpt);
			break;
		case 2://结尾角
			stpt.x = m_pCurrent->obj.annulus.ptEnd[0].x + nOffset.x;
			stpt.y = m_pCurrent->obj.annulus.ptEnd[0].y + nOffset.y;

			m_pCurrent->obj.annulus.ptEnd[0] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, stpt);
			m_pCurrent->obj.annulus.endAngle = CCommon::GetAngle_H(stpt,0);

			stRoRect.rc_size.cx = m_pCurrent->obj.annulus.innerRadius*2;
			stRoRect.rc_size.cy = stRoRect.rc_size.cx;
			m_pCurrent->obj.annulus.ptEnd[1] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, stpt);
			break;
		case 3://外径
			stpt.x = m_pCurrent->obj.annulus.ptStart[0].x + nOffset.x- stRoRect.rc_center.x;
			stpt.y = m_pCurrent->obj.annulus.ptStart[0].y + nOffset.y- stRoRect.rc_center.y;
			m_pCurrent->obj.annulus.outerRadius = (int)(sqrt(pow(stpt.x, 2) + pow(stpt.y, 2)));
			if (m_pCurrent->obj.annulus.innerRadius >= m_pCurrent->obj.annulus.outerRadius)
				m_pCurrent->obj.annulus.outerRadius = m_pCurrent->obj.annulus.innerRadius+2;
			stRoRect.rc_size.cx = m_pCurrent->obj.annulus.outerRadius * 2;
			stRoRect.rc_size.cy = stRoRect.rc_size.cx;

			m_pCurrent->obj.annulus.ptStart[0] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.annulus.ptStart[0]);
			m_pCurrent->obj.annulus.ptEnd[0] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.annulus.ptEnd[0]);
			break;
		case 4://内经
			stpt.x = m_pCurrent->obj.annulus.ptStart[1].x + nOffset.x - stRoRect.rc_center.x;
			stpt.y = m_pCurrent->obj.annulus.ptStart[1].y + nOffset.y - stRoRect.rc_center.y;
			m_pCurrent->obj.annulus.innerRadius = (int)(sqrt(pow(stpt.x, 2) + pow(stpt.y, 2)));
			if (m_pCurrent->obj.annulus.innerRadius >= m_pCurrent->obj.annulus.outerRadius)
					m_pCurrent->obj.annulus.innerRadius = m_pCurrent->obj.annulus.outerRadius - 2;
			if (m_pCurrent->obj.annulus.innerRadius <1)
				m_pCurrent->obj.annulus.innerRadius = 1;

			stRoRect.rc_size.cx = m_pCurrent->obj.annulus.innerRadius * 2;
			stRoRect.rc_size.cy = stRoRect.rc_size.cx;

			m_pCurrent->obj.annulus.ptStart[1] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.annulus.ptStart[1]);
			m_pCurrent->obj.annulus.ptEnd[1] = CCommon::GetCircleArcPoint<double>((stRotatedRect<double>)stRoRect, m_pCurrent->obj.annulus.ptEnd[1]);
			break;
		}

		m_pCurrent->rcBox.rc_center.x = m_pCurrent->obj.annulus.center.x;
		m_pCurrent->rcBox.rc_center.y = m_pCurrent->obj.annulus.center.y;
		m_pCurrent->rcBox.rc_size.cx = m_pCurrent->obj.annulus.outerRadius*2;
		m_pCurrent->rcBox.rc_size.cy = stRoRect.rc_size.cx;

		break;
	case POLYGON_PROFILE:
	case POLYLINE_PROFILE:
		if (m_nHitTest==0)
		{
			for (auto &i: m_pCurrent->vContour)
			{
				i.x += nOffset.x;
				i.y += nOffset.y;
			}
			m_pCurrent->rcBox.rc_center.x += nOffset.x;
			m_pCurrent->rcBox.rc_center.y += nOffset.y;
		}
		else if (m_nHitTest > 0)
		{
			if (m_nHitTest<(int)m_pCurrent->vContour.size())
			{
				m_pCurrent->vContour.at(m_nHitTest - 1).x += nOffset.x;
				m_pCurrent->vContour.at(m_nHitTest - 1).y += nOffset.y;
				CRect rc = CCommon::GetPolyOutRect(m_pCurrent->vContour);
				m_pCurrent->rcBox.rc_center.x = rc.CenterPoint().x;
				m_pCurrent->rcBox.rc_center.y = rc.CenterPoint().y;
				m_pCurrent->rcBox.rc_size.cx = abs(rc.Width());
				m_pCurrent->rcBox.rc_size.cy = abs(rc.Height());
				if (m_pCurrent->rcBox.rc_size.cx<m_pCurrent->rcBox.rc_size.cy)
				{
					m_pCurrent->rcBox.rc_size.cx = m_pCurrent->rcBox.rc_size.cy;
					m_pCurrent->rcBox.rc_size.cy = abs(rc.Width());
				} 
			}

		}
		break;
	case ROTARECT_PROFILE:
	case CROSS_PROFILE:
		switch (m_nHitTest)
		{
		case 0:
		case 1:
			m_pCurrent->obj.rotatedRect.rc_center.x += nOffset.x;
			m_pCurrent->obj.rotatedRect.rc_center.y += nOffset.y;
			break;
		case 2:
			m_pCurrent->obj.rotatedRect.rc_size.cx += nOffset.x;
			if (m_pCurrent->obj.rotatedRect.rc_size.cx<m_pCurrent->obj.rotatedRect.rc_size.cy)
				m_pCurrent->obj.rotatedRect.rc_size.cx = m_pCurrent->obj.rotatedRect.rc_size.cy;
			break;
		case 3:
			m_pCurrent->obj.rotatedRect.rc_size.cy += nOffset.y;
			if (m_pCurrent->obj.rotatedRect.rc_size.cx < m_pCurrent->obj.rotatedRect.rc_size.cy)
				m_pCurrent->obj.rotatedRect.rc_size.cy = m_pCurrent->obj.rotatedRect.rc_size.cx;
			break;
		case 4:
			stpt.x = point.x - m_pCurrent->obj.rotatedRect.rc_center.x;
			stpt.y = point.y - m_pCurrent->obj.rotatedRect.rc_center.y;
			m_pCurrent->obj.rotatedRect.rc_angle= CCommon::GetAngle_H(stpt,0);
			break;
		}
		m_pCurrent->rcBox.rc_center.x = m_pCurrent->obj.rotatedRect.rc_center.x;
		m_pCurrent->rcBox.rc_center.y = m_pCurrent->obj.rotatedRect.rc_center.y;
		m_pCurrent->rcBox.rc_size.cx = m_pCurrent->obj.rotatedRect.rc_size.cx;
		m_pCurrent->rcBox.rc_size.cy = m_pCurrent->obj.rotatedRect.rc_size.cy;
		m_pCurrent->rcBox.rc_angle = m_pCurrent->obj.rotatedRect.rc_angle;
		break;
	}
	if(IsOuterOutofRange())
		*m_pCurrent = cfg;
}

int CTrackerEx::MoveToPoint(CPoint point)
{
	if (!m_bEnableChange)
	{
		HitTest(point);
		SetCursor(NULL, point);
		return 0;
	}
	if (m_nHitTest != -1)
	{
		std::unique_lock<std::mutex> _lock( *_mutex, try_to_lock);
		if (_lock.owns_lock())
		{
			ChangeToPoint(point);
			CalculateTraceRect();
		}
		return 1;
	}
	m_bEnableChange = FALSE;
	return 0;
}

BOOL CTrackerEx::SetCursor(CWnd* pWnd, CPoint point)
{
	HCURSOR hPointCursor = NULL;
	switch (m_nHitTest)
	{
	case -1:
		hPointCursor = LoadCursor(NULL, IDC_ARROW);
		break;
	case 0:
		hPointCursor = LoadCursor(NULL, IDC_SIZEALL);
		break;
	default:
		hPointCursor = LoadCursor(NULL, IDC_HAND);
		break;
	}
	if (hPointCursor != NULL)
		::SetCursor(hPointCursor);
	return TRUE;
}

void CTrackerEx::Draw(CDC* pDC)
{
	if (pDC == NULL)
		return;
	__super::Draw(pDC);
	if (!m_mapDrawObj.size() || GetFlag(FlagDisVisible))
		return;
// 	pDC->SetROP2(R2_NOT);
	CPen NewPen(PS_DOT, m_globalPenWidth, 0xffffff);
	CPen* oldPen = pDC->SelectObject(&NewPen);
// 	pDC->GetCurrentPen();
	if(m_bDrawCentre)
		DrawPoints(m_vPtCenter, pDC/*, PS_DOT*/);
	if(!GetFlag(FlagDisble))
		for (auto& i : m_vRect)
			i.Draw(pDC);
	pDC->SelectObject(oldPen);
	NewPen.DeleteObject();
// 	pDC->SetROP2(R2_COPYPEN);
}

int CTrackerEx::GetProfileType()
{
	if (m_pCurrent == NULL)
		return -2;
	return m_pCurrent->nType;
}

int CTrackerEx::HitTest(CPoint point, int nSize)
{
	int nObj=__super::HitTest(point,nSize);
	m_vPtCenter.clear();
	if (m_pCurrent&&!m_pCurrent->GetFlag(FlagDisble))
	{
		for (size_t i = 0; i < m_vRect.size(); i++)
		{
			if (m_vRect[i].PtInRect(point.x, point.y))
			{
				m_nHitTest = i;
				return m_nHitTest;
			}
		}
	}
	else
	{
		if (nObj >= 0)
		{
			POINT pt;
			pt.x = m_mapDrawObj[nObj].rcBox.rc_center.x;
			pt.y = m_mapDrawObj[nObj].rcBox.rc_center.y;
			m_vPtCenter.push_back(pt);
		}
	}
	if (nObj^-1)
	{
		m_nHitTest = 0;
		m_pCurrent = &(m_mapDrawObj[nObj]);
		m_nCur = nObj;
		CalculateTraceRect();
	}
	else
	{
		m_nHitTest = -1;
		if (!m_pCurrent)
			m_strInfo = _T("");
	}
	return m_nHitTest;
}

void CTrackerEx::CalculateTraceRect()
{
	BOOL bSuccess(FALSE);
	m_vRect.clear();
	vector<stPointT<double>> vt;
	CRotatedRectT<double> rorc;
	if (m_pCurrent)
	{
		CRotatedRectT<float> rc;
		rc.rc_center.x = m_pCurrent->rcBox.rc_center.x ;
		rc.rc_center.y = m_pCurrent->rcBox.rc_center.y ;
		rc.rc_size.cx = m_nTraceSize;
		rc.rc_size.cy = m_nTraceSize;
		if (m_vPtCenter.size())
		{
			m_vPtCenter.at(0).x = rc.rc_center.x;
			m_vPtCenter.at(0).y = rc.rc_center.y;
		}
		switch (m_pCurrent->nType)
		{
		default:
		case POINT_PROFILE:
			m_vRect.push_back(rc);
			m_strInfo.Format(_T("C(%.0f,%.0f)"), rc.rc_center.x, rc.rc_center.y);
			break;
		case LINE_PROFILE:
			m_vRect.assign(3,rc);
			m_vRect[1].MoveToXY(m_pCurrent->obj.line.start);
			m_vRect[2].MoveToXY(m_pCurrent->obj.line.end);
			m_strInfo.Format(_T("S(%.0f,%.0f)C(%.0f,%.0f)E(%.0f,%.0f)"), m_pCurrent->obj.line.start.x, m_pCurrent->obj.line.start.y, rc.rc_center.x, rc.rc_center.y, m_pCurrent->obj.line.end.x, m_pCurrent->obj.line.end.y);
			break;
		case RECT_PROFILE:
		case CIRCLE_PROFILE:
			m_vRect.assign(9, rc);
			m_vRect[1].MoveToXY(m_pCurrent->obj.rect.left, m_pCurrent->obj.rect.top);
			m_vRect[2].MoveToY(m_pCurrent->obj.rect.top);
			m_vRect[3].MoveToXY(m_pCurrent->obj.rect.right, m_pCurrent->obj.rect.top);
			m_vRect[4].MoveToX(m_pCurrent->obj.rect.left);
			m_vRect[5].MoveToX(m_pCurrent->obj.rect.right);
			m_vRect[6].MoveToXY(m_pCurrent->obj.rect.left, m_pCurrent->obj.rect.bottom);
			m_vRect[7].MoveToY(m_pCurrent->obj.rect.bottom);
			m_vRect[8].MoveToXY(m_pCurrent->obj.rect.right, m_pCurrent->obj.rect.bottom);
			m_strInfo.Format(_T("C(%.0f,%.0f)W*H(%.0f,%.0f)"), rc.rc_center.x, rc.rc_center.y, m_pCurrent->rcBox.rc_size.cx, m_pCurrent->rcBox.rc_size.cy);
			break;
		case ARC_PROFILE:
			m_vRect.assign(4, rc);
// 			temp[0].x = (m_pCurrent->obj.arc.boundingBox.right + m_pCurrent->obj.arc.boundingBox.left) *0.5;
// 			temp[0].y= (m_pCurrent->obj.arc.boundingBox.bottom + m_pCurrent->obj.arc.boundingBox.top)*0.5;
//			m_vRect[0].MoveToXY(temp[0]);
			m_vRect[1].MoveToXY(m_pCurrent->obj.arc.ptStart.x, m_pCurrent->obj.arc.ptStart.y);
			m_vRect[2].MoveToXY(m_pCurrent->obj.arc.ptEnd.x, m_pCurrent->obj.arc.ptEnd.y);
			m_vRect[3].MoveToX(m_pCurrent->obj.arc.boundingBox.right);
			m_vRect[3].MoveToY(m_pCurrent->obj.arc.boundingBox.bottom);
			m_strInfo.Format(_T("C(%.0f,%.0f)S(%d,%d)E(%d,%d)"), rc.rc_center.x, rc.rc_center.y, m_pCurrent->obj.arc.ptStart.x, m_pCurrent->obj.arc.ptStart.y, m_pCurrent->obj.arc.ptEnd.x, m_pCurrent->obj.arc.ptEnd.y);
			break;
		case ANN_PROFILE:
			m_vRect.assign(5, rc);
			m_vRect[1].MoveToX((m_pCurrent->obj.annulus.ptStart[0].x + m_pCurrent->obj.annulus.ptStart[1].x) *0.5);
			m_vRect[1].MoveToY((m_pCurrent->obj.annulus.ptStart[0].y + m_pCurrent->obj.annulus.ptStart[1].y) *0.5);
			m_vRect[2].MoveToX((m_pCurrent->obj.annulus.ptEnd[0].x + m_pCurrent->obj.annulus.ptEnd[1].x) *0.5);
			m_vRect[2].MoveToY((m_pCurrent->obj.annulus.ptEnd[0].y + m_pCurrent->obj.annulus.ptEnd[1].y) *0.5);
			m_vRect[3].MoveToXY(m_pCurrent->obj.annulus.ptStart[1].x , m_pCurrent->obj.annulus.ptStart[1].y);
			m_vRect[4].MoveToXY(m_pCurrent->obj.annulus.ptStart[0].x , m_pCurrent->obj.annulus.ptStart[0].y);
			m_strInfo.Format(_T("C(%.0f,%.0f)R(%d,%d)A(%.3f,%.3f)"), rc.rc_center.x, rc.rc_center.y, m_pCurrent->obj.annulus.innerRadius, m_pCurrent->obj.annulus.outerRadius, m_pCurrent->obj.annulus.startAngle, m_pCurrent->obj.annulus.endAngle);
			break;
		case POLYGON_PROFILE:
		case POLYLINE_PROFILE:
			m_vRect.assign(m_pCurrent->vContour.size()+1, rc);

			for (UINT i=0;i< m_pCurrent->vContour.size();i++)
				m_vRect[i+1].MoveToXY(m_pCurrent->vContour.at(i).x, m_pCurrent->vContour.at(i).y);
			m_strInfo.Format(_T("C(%.0f,%.0f)W*H(%.0f,%.0f)"), rc.rc_center.x, rc.rc_center.y, m_pCurrent->rcBox.rc_size.cx, m_pCurrent->rcBox.rc_size.cy);
			break;
		case ROTARECT_PROFILE:
		case CROSS_PROFILE:
			m_vRect.assign(5, rc);
			rorc.SetRect(m_pCurrent->obj.rotatedRect);
			rorc.GetVertex(vt);
			m_vRect[2].MoveToX((vt.at(2).x + vt.at(1).x) *0.5);
			m_vRect[2].MoveToY((vt.at(2).y + vt.at(1).y) *0.5);
			m_vRect[3].MoveToX((vt.at(2).x + vt.at(3).x) *0.5);
			m_vRect[3].MoveToY((vt.at(2).y + vt.at(3).y) *0.5);
			m_vRect[4].MoveToX((m_vRect[2].rc_center.x+ m_vRect[0].rc_center.x) *0.5);
			m_vRect[4].MoveToY((m_vRect[2].rc_center.y+ m_vRect[0].rc_center.y) *0.5);
			m_strInfo.Format(_T("C(%.0f,%.0f)W*H(%.0f,%.0f)R(%.3f)"), rc.rc_center.x, rc.rc_center.y, m_pCurrent->rcBox.rc_size.cx, m_pCurrent->rcBox.rc_size.cy, -m_pCurrent->rcBox.rc_angle);
			break;
		}

	}
}

void CTrackerEx::DrawSolidRect(CRect rc, CDC *pDC, int nPenType, int nPenWidth, COLORREF clrPen)
{
	if (pDC == NULL)
		return;
	CPen newpen;
	CBrush newBrush(clrPen);
	newpen.CreatePen(nPenType, nPenWidth, clrPen);
	CPen* oldpen = pDC->SelectObject(&newpen);
	CBrush* oldbrush = pDC->SelectObject(&newBrush);
	pDC->Rectangle(rc);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldbrush);
}

void CTrackerEx::DrawPoints(vector<POINT>& vPtCenter, CDC *pDC, int nPenType, int nPenWidth, COLORREF clrPen)
{
	if (pDC == NULL|| vPtCenter.size()==0)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType, nPenWidth, clrPen);
	CPen* oldpen = pDC->SelectObject(&newpen);
	for (auto& p:vPtCenter)
	{
		pDC->MoveTo(p.x - 5, p.y - 5);
		pDC->LineTo(p.x + 5, p.y + 5);
		pDC->MoveTo(p.x + 5, p.y - 5);
		pDC->LineTo(p.x - 5, p.y + 5);
	}
	pDC->SelectObject(oldpen);
}

/*
int CTrackerEx::GetPointDirection()
{

}
void CTrackerEx::VerifyStartAngle()
{

}

float CTrackerEx::CalculatePointAngle(CPoint point, CPoint ptOrigin)
{
float fAngle = 0.0;
float fTmpAngle = 0.0;
int nXPointOffset = 0;
int nYPointOffset = 0;
nXPointOffset = point.x - ptOrigin.x;
nYPointOffset = point.y - ptOrigin.y;
if (nXPointOffset == 0)
{
if (nYPointOffset > 0)
fAngle = 270.0;
else if (nYPointOffset < 0)
fAngle = 90.0;
else
fAngle = 0.0;
}
else
{
if (nYPointOffset == 0)
{
if (nXPointOffset > 0)
fAngle = 0.0;
else
fAngle = (float)180.0;
}
else
{
fTmpAngle = (float)(ArcRadian(atan(fabs((float)nYPointOffset) / fabs((float)nXPointOffset))));
if (nXPointOffset > 0)
{
if (nYPointOffset < 0)
fAngle = fTmpAngle;
else
fAngle = (float)360.0 - fTmpAngle;
}
else
{
if (nYPointOffset < 0)
{
fAngle = (float)180.0 - fTmpAngle;
}
else
{
fAngle = (float)180.0 + fTmpAngle;
}
}
}
}
return fAngle;
}

float CTrackerEx::CalculateRotateAngle(CPoint point, CPoint OldPoint)
{
float fResultAngle;
float fOldPointAngle = 0.0;
float fPointAngle = 0.0;
fPointAngle = CalculatePointAngle(point, m_ptArcCentre);
fOldPointAngle = CalculatePointAngle(OldPoint, m_ptArcCentre);
fResultAngle = fPointAngle - fOldPointAngle;
return fResultAngle;
}

void CTrackerEx::CalculateArcEndPoint()
{

}

void CTrackerEx::ChangeRadius(int nDirection, int nXOffset, int nYOffset, int nOffset, int& nRadius)
{

}

*/
/*
switch (m_pCurrent->nType)
{
default:
case POINT_PROFILE:
	break;
case LINE_PROFILE:
	break;
case RECT_PROFILE:
case CIRCLE_PROFILE:
	break;
case ARC_PROFILE:
	break;
case ANN_PROFILE:
	break;
case POLYGON_PROFILE:
	break;
case POLYLINE_PROFILE:
	break;
case ROTARECT_PROFILE:
	break;
}
*/