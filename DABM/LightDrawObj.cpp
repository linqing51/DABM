#include "stdafx.h"
#include "VTypeDef.h"
#include "LightDrawObj.h"
#include "RotatedRect.h"
#include "RotatedRect.cpp"
#include "Common.h"


CLightDrawObj::CLightDrawObj()
{
	_mutex = std::make_shared<std::mutex>();
	m_globalPenWidth = 1;
}


CLightDrawObj::~CLightDrawObj()
{
}

void CLightDrawObj::Draw(CDC* pDC)
{
	CPoint pt;
	CPoint sept[4];
	if (pDC == NULL)
		return;
	if (GetFlag(FlagDisVisible))
		return;
	CBrush* pOldBrush;
	CFont cf;
	LOGFONT			lf;
	CFont* pOldFont = pDC->GetCurrentFont();
	if (pOldFont != NULL)
		pOldFont->GetLogFont(&lf);
	else
		_tcsncpy_s(lf.lfFaceName, _countof(lf.lfFaceName), _T("Î¢ÈíÑÅºÚ"), _TRUNCATE);
	UINT nMode = pDC->SetBkMode(TRANSPARENT);
	COLORREF cl = pDC->GetTextColor();
	pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	std::unique_lock<std::mutex> _lock( *_mutex);
	int nn = m_mapDrawObj.size();
	if (!nn)
		return;
	std::map<UINT, Obj_Cfg>&			mapDrawObj= m_mapDrawObj;
	for (auto& c : mapDrawObj)
	{
		if (c.second.GetFlag(FlagDisVisible))
			continue;
		CRect rc(0, 0, 1000, 1000);
		CPen NewPen(c.second.nPenStyle, (c.second.nPenWidth? c.second.nPenWidth :m_globalPenWidth)|0x01, c.second.color);
		CPen* oldPen = pDC->SelectObject(&NewPen);
		cf.CreatePointFont((m_globalPenWidth*c.second.nFontWidth * 10)|0x01, lf.lfFaceName);
		pOldFont = pDC->SelectObject(&cf);
		pDC->DrawText(c.second.name, rc, DT_CALCRECT | c.second.TextAlign);
		CSize text_size1 = rc.Size();

		switch (c.second.nType)
		{
		case 0:
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox.rc_center.x = c.second.obj.point.x;
				c.second.rcBox.rc_center.y = c.second.obj.point.y;
				c.second.rcBox.rc_size.cx = 2;
				c.second.rcBox.rc_size.cy = 2;
// 				c.second.rcBox.rc_angle = 0;
				c.second.DelFlag(FlagUpdate);
			}
			pDC->MoveTo(c.second.obj.point.x-1, c.second.obj.point.y-1);
			pDC->LineTo(c.second.obj.point.x + 1, c.second.obj.point.y + 1);
			pDC->MoveTo(c.second.obj.point.x + 1, c.second.obj.point.y - 1);
			pDC->LineTo(c.second.obj.point.x - 1, c.second.obj.point.y + 1);
			pt.x = c.second.obj.point.x - text_size1.cx *0.5;
			pt.y = c.second.obj.point.y + 1;
			break;
		case -1:
			pt.x = c.second.obj.point.x ;
			pt.y = c.second.obj.point.y ;
			switch (c.second.TextAlign&0x0f)
			{
			case DT_LEFT:
				break;
			case DT_CENTER:
				pt.x -=  text_size1.cx *0.5;
				break;
			case DT_RIGHT:
				pt.x -= text_size1.cx;
				break;
			case DT_VCENTER:
				pt.y -= text_size1.cy *0.5;
				break;
			case DT_BOTTOM:
				pt.y -= text_size1.cy;
				break;
			}
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox.rc_center.x = c.second.obj.point.x;
				c.second.rcBox.rc_center.y = c.second.obj.point.y;
				c.second.rcBox.rc_size.cx =  text_size1.cx;
				c.second.rcBox.rc_size.cy =  text_size1.cy;
				c.second.DelFlag(FlagUpdate);
			}
			break;
		case 1:
			if (c.second.GetFlag(FlagUpdate))
			{
				CPointT<double> ptt;
				ptt.x = -c.second.obj.line.start.x + c.second.obj.line.end.x;
				ptt.y = -c.second.obj.line.start.y + c.second.obj.line.end.y;
				c.second.rcBox.rc_center.x =( c.second.obj.line.start.x+ c.second.obj.line.end.x)*0.5;
				c.second.rcBox.rc_center.y = (c.second.obj.line.start.y + c.second.obj.line.start.y)*0.5;
				c.second.rcBox.rc_size.cx = lenth(ptt);
				c.second.rcBox.rc_size.cy = 2;
				c.second.rcBox.rc_angle = CCommon::GetAngle_H(ptt,0);
				c.second.DelFlag(FlagUpdate);
			}
			pDC->MoveTo(c.second.obj.line.start.x, c.second.obj.line.start.y);
			pDC->LineTo(c.second.obj.line.end.x, c.second.obj.line.end.y);
			pt.x = (c.second.obj.line.start.x + c.second.obj.line.end.x - text_size1.cx) *0.5;
			pt.y = max(c.second.obj.line.start.y, c.second.obj.line.end.y) + 1;
			break;
		case 2://¾ØÐÎ
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox = CRotatedRectT<double>(c.second.obj.rect).copy_stRotatedRect();
				c.second.DelFlag(FlagUpdate);
			}
			pDC->Rectangle(&c.second.obj.rect);
			pt.x = c.second.rcBox.rc_center.x;
			pt.y = c.second.rcBox.rc_center.y;
			pt.Offset(-text_size1.cx *0.5, c.second.rcBox.rc_size.cy *0.5 + 1);
			break;
		case 3://ÍÖÔ²
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox = CRotatedRectT<double>(c.second.obj.rect).copy_stRotatedRect();
				c.second.DelFlag(FlagUpdate);
			}
			pDC->Ellipse(&c.second.obj.rect);
			pt.x = c.second.rcBox.rc_center.x;
			pt.y = c.second.rcBox.rc_center.y;
			pt.Offset(-text_size1.cx *0.5, c.second.rcBox.rc_size.cy *0.5 + 1);
			break;
		case 4://Ô²»¡
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox.rc_center.x = (c.second.obj.arc.boundingBox.left + c.second.obj.arc.boundingBox.right)*0.5;
				c.second.rcBox.rc_center.y = (c.second.obj.arc.boundingBox.top + c.second.obj.arc.boundingBox.bottom)*0.5;
				c.second.rcBox.rc_size.cx = -c.second.obj.arc.boundingBox.left + c.second.obj.arc.boundingBox.right;
				c.second.rcBox.rc_size.cy = -c.second.obj.arc.boundingBox.top + c.second.obj.arc.boundingBox.bottom;
				c.second.DelFlag(FlagUpdate);
			}
			pDC->Arc(&c.second.obj.arc.boundingBox, c.second.obj.arc.ptStart, c.second.obj.arc.ptEnd);
			pt.x = (c.second.obj.arc.ptStart.x+ c.second.obj.arc.ptEnd.x)*0.5;
			pt.y = (c.second.obj.arc.ptStart.y + c.second.obj.arc.ptEnd.y)*0.5;
			pt.Offset(-text_size1.cx *0.5, max(c.second.obj.arc.ptStart.y ,c.second.obj.arc.ptEnd.y)+1);
			break;
		case 5://Í¬ÐÄÔ²
			sept[0].x = c.second.obj.annulus.ptStart[0].x;
			sept[0].y = c.second.obj.annulus.ptStart[0].y;
			sept[1].x = c.second.obj.annulus.ptEnd[0].x;
			sept[1].y = c.second.obj.annulus.ptEnd[0].y;
			sept[2].x = c.second.obj.annulus.ptStart[1].x;
			sept[2].y = c.second.obj.annulus.ptStart[1].y;
			sept[3].x = c.second.obj.annulus.ptEnd[1].x;
			sept[3].y = c.second.obj.annulus.ptEnd[1].y;
			rc.left = c.second.obj.annulus.center.x - c.second.obj.annulus.innerRadius;
			rc.right = c.second.obj.annulus.center.x + c.second.obj.annulus.innerRadius;
			rc.top = c.second.obj.annulus.center.y - c.second.obj.annulus.innerRadius;
			rc.bottom = c.second.obj.annulus.center.y + c.second.obj.annulus.innerRadius;
			pDC->MoveTo(sept[0]);
			pDC->ArcTo(rc, sept[2], sept[3]);
			pDC->SetArcDirection(AD_CLOCKWISE);

			rc.left = c.second.obj.annulus.center.x - c.second.obj.annulus.outerRadius;
			rc.right = c.second.obj.annulus.center.x + c.second.obj.annulus.outerRadius;
			rc.top = c.second.obj.annulus.center.y - c.second.obj.annulus.outerRadius;
			rc.bottom = c.second.obj.annulus.center.y + c.second.obj.annulus.outerRadius;
			pDC->ArcTo(rc, sept[1], sept[0]);
			pDC->SetArcDirection(AD_COUNTERCLOCKWISE);
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox = CRotatedRectT<double>(rc).copy_stRotatedRect();
				c.second.DelFlag(FlagUpdate);
			}
			pt = rc.CenterPoint();
			pt.Offset(-text_size1.cx *0.5, c.second.obj.annulus.outerRadius + 1);
			break;
		case 6://·â±ÕÇúÏß
		case 7://¿ª·Å
			if (c.second.vContour.size() == 0)
				continue;
			if (c.second.GetFlag(FlagUpdate))
			{
				rc = CCommon::GetPolyOutRect(c.second.vContour);
				c.second.rcBox.rc_center.x = rc.CenterPoint().x;
				c.second.rcBox.rc_center.y = rc.CenterPoint().y;
				c.second.rcBox.rc_size.cx = abs(rc.Width());
				c.second.rcBox.rc_size.cy = abs(rc.Height());
				if (c.second.rcBox.rc_size.cx < c.second.rcBox.rc_size.cy)
				{
					c.second.rcBox.rc_size.cx = c.second.rcBox.rc_size.cy;
					c.second.rcBox.rc_size.cy = abs(rc.Width());
				}
				c.second.DelFlag(FlagUpdate);
			}
			if (c.second.nType==6)
				pDC->Polygon(&c.second.vContour.at(0), c.second.vContour.size());
			else
				pDC->Polyline(&c.second.vContour.at(0), c.second.vContour.size());
			pt.x = c.second.rcBox.rc_center.x;
			pt.y = c.second.rcBox.rc_center.y;
			pt.Offset(-text_size1.cx *0.50, c.second.rcBox.rc_size.cy*0.50 + 1);
		break;
		case 8://Ðý×ª¾ØÐÎ
		case 9://´óÊ®×Ö
		{
			vector<POINT> t;
			CRotatedRectT<float> rorc;
			rorc.SetRect(c.second.obj.rotatedRect);
			rorc.GetVertex(t);
			if (c.second.nType == 9) {
				pDC->MoveTo((t.at(0).x+ t.at(1).x)*0.5, (t.at(0).y+t.at(1).y)*0.5);
				pDC->LineTo((t.at(2).x + t.at(3).x)*0.5, (t.at(2).y + t.at(3).y)*0.5);
				pDC->MoveTo((t.at(0).x + t.at(3).x)*0.5, (t.at(0).y + t.at(3).y)*0.5);
				pDC->LineTo((t.at(1).x + t.at(2).x)*0.5, (t.at(1).y + t.at(2).y)*0.5);
			}else
				pDC->Polygon(&t.at(0), 4);
			if (c.second.GetFlag(FlagUpdate))
			{
				c.second.rcBox.rc_center.x = c.second.obj.rotatedRect.rc_center.x;
				c.second.rcBox.rc_center.y = c.second.obj.rotatedRect.rc_center.y;
				c.second.rcBox.rc_size.cx = c.second.obj.rotatedRect.rc_size.cx;
				c.second.rcBox.rc_size.cy = c.second.obj.rotatedRect.rc_size.cy;
				c.second.rcBox.rc_angle = c.second.obj.rotatedRect.rc_angle;
				c.second.DelFlag(FlagUpdate);
			}

			pt.x = c.second.rcBox.rc_center.x;
			pt.y = c.second.rcBox.rc_center.y;
			pt.Offset(-text_size1.cx *0.50, c.second.rcBox.rc_size.cy *0.50 + 1);
		}
			break;
		}
		pDC->SelectObject(oldPen);
		NewPen.DeleteObject();
		if (c.second.GetFlag(FlagNoLabel) || text_size1.cx == 0)
		{
			pDC->SelectObject(pOldFont);
			cf.DeleteObject();
			continue;
		}
		CRect rc_text(pt, text_size1);
		pDC->SetTextColor(c.second.color);
		rc_text.bottom += rc_text.Height();
		pDC->DrawText(c.second.name, rc_text, c.second.TextAlign);

		pDC->SelectObject(pOldFont);
		cf.DeleteObject();
	}
	pDC->SetTextColor(cl);
	pDC->SelectObject(pOldBrush);
//	pDC->SelectObject(pOldFont);
	pDC->SetBkMode(nMode);
//	m_mapDrawObj = mapDrawObj;
	return;
}

void CLightDrawObj::SetVisible(BOOL bOn)
{
	bOn ? DelFlag(FlagDisVisible) : SetFlag(FlagDisVisible);
}

BOOL CLightDrawObj::GetVisible()
{
	return !GetFlag(FlagDisVisible);
}

Obj_Cfg* CLightDrawObj::GetDrawObj(UINT nIndex)
{
	std::map<UINT, Obj_Cfg>::iterator i = m_mapDrawObj.find(nIndex);
	if (i != m_mapDrawObj.end())
		return &(i->second);
	return NULL;
}

void CLightDrawObj::SetDrawObj(UINT nIndex, Obj_Cfg* pCfg)
{
	std::unique_lock<std::mutex> _lock( *_mutex );
	if (pCfg == NULL)
	{
		Obj_Cfg cf;
//		ZeroMemory(&cf, sizeof(cf));
		cf.obj.point = { 10,10 };
		m_mapDrawObj[nIndex] = cf;
	}else
		m_mapDrawObj[nIndex] = *pCfg;
}

int CLightDrawObj::HitTest(CPoint point, int nSize)
{
	CRotatedRectT<double> rorc;
	vector<POINT> vt;
	CRect rc;
	rc.left = point.x - nSize;
	rc.right = point.x + nSize;
	rc.top = point.y - nSize;
	rc.bottom = point.y + nSize;

	std::unique_lock<std::mutex> _lock( *_mutex );
	for (auto &j : m_mapDrawObj)
	{
		rorc.SetRect<double>(j.second.rcBox);
		if (rorc.PtInRect<LONG>(point.x, point.y))
			return j.first;
		if (nSize > 1)
		{
			if (rc.PtInRect({ (LONG)rorc.rc_center.x, (LONG)rorc.rc_center.y }))
				return j.first;
			if (rorc.Width() > 2 || rorc.Height() > 2)
			{
				rorc.GetVertex(vt);
				for (auto&c:vt)
				{
					if (rc.PtInRect(c))
						return j.first;
				}
			}
		}
	}
	return -1;
}

void CLightDrawObj::RemoveDrawObj(UINT nId)
{
	std::unique_lock<std::mutex> _lock( *_mutex );
	if (nId)
		m_mapDrawObj.erase(nId - 1);
	else
		m_mapDrawObj.clear();
}

void CLightDrawObj::SetZoom(float fz, CSize nSize, BOOL bReflash)
{
}

void CLightDrawObj::SetOffset(CSize nSize)
{
}
