#include "stdafx.h"
#include "RotatedRect.h"


template<class T>
CRotatedRectT<T>::CRotatedRectT()
{
	rc_center.x = 0;
	rc_center.y = 0;
	rc_size.cx = 0;
	rc_size.cy = 0;
	rc_angle = 0;
}


template<class T>
CRotatedRectT<T>::~CRotatedRectT()
{
}

template<class T>
CRotatedRectT<T>::CRotatedRectT(T l, T t, T w, T h, T a)
{
	rc_center.x = l+w*0.5;
	rc_center.y = t+h*0.5;
	rc_size.cx = max(w,h);
	rc_size.cy = min(w, h);
	rc_angle = a;
	if(w<h)
		rc_angle += 90;
}

template<class T>
CRotatedRectT<T>::CRotatedRectT(const stPointT<T>& center, const stSizeT<T>& sz, float ag)
{
	SetRect(center, sz, ag);
}

template<class T>
CRotatedRectT<T>::CRotatedRectT(const CRect & box, float ag)
{
	SetRect(box,ag);
}

template<class T>
stRotatedRect<T> CRotatedRectT<T>::copy_stRotatedRect()
{
	stRotatedRect<T> a;
	a.rc_center = rc_center;
	a.rc_size = rc_size;
	a.rc_angle = rc_angle;
	return a;
}

template<class T>
template<class T2>
CRotatedRectT<T> & CRotatedRectT<T>::CreateFromRectangle(CRectangleT<T2>* rorc)
{
	// TODO: 在此处插入 return 语句
	rc_angle = 0;
	rc_center.x = (rorc->a.x + rorc->b.x+ rorc->c.x + rorc->d.x) *0.25;
	rc_center.y = (rorc->a.y + rorc->b.y + rorc->c.y + rorc->d.y) *0.25;
	rc_size.cx = abs(rorc->a.x - rc_center.x)*2.0;
	rc_size.cy = abs(rorc->a.y - rc_center.y)*2.0;
	if (rc_size.cx<rc_size.cy)
	{
		rc_size.cx ^= rc_size.cy;
		rc_size.cy ^= rc_size.cx;
		rc_size.cx ^= rc_size.cy;
		rc_angle += 90;
	}
	return *this;
}

template<class T>
template<class T2>
stPointT<T2> CRotatedRectT<T>::GetVertex(BYTE nIndex)
{
	float w = rc_size.cx *0.5;
	float h = rc_size.cy *0.5;
	stPointT<T> point;
	switch (nIndex)
	{
	default:
	case 0://--
		point.x = -w;
		point.y = -h;
		break;
	case 1://+-
		point.x = w;
		point.y = -h;
		break;
	case 2://++
		point.x = w;
		point.y = h;
		break;
	case 3://-+
		point.x = -w;
		point.y = h;
		break;
	}
	stPointT<T2> tp;
	double rad = rc_angle*ARADIAN;
	double s = sin(rad);
	double cs = cos(rad);
	tp.x = point.x*cs - point.y*s + rc_center.x;
	tp.y = point.y*cs + point.x*s + rc_center.y;
	return tp;
}

template<class T>
template<class T2>
void CRotatedRectT<T>::GetVertex(vector<stPointT<T2>>& vt)
{
	float w = rc_size.cx *0.5;
	float h = rc_size.cy *0.5;
	vector<stPointT<double>> pt;
	vt.resize(4);
	pt.resize(4);
	pt[0].x = -w;
	pt[0].y = -h;
	pt[1].x = w;
	pt[1].y = -h;
	pt[2].x = w;
	pt[2].y = h;
	pt[3].x = -w;
	pt[3].y = h;

	double rad = rc_angle*ARADIAN;
	double s = sin(rad);
	double cs = cos(rad);
	for (USHORT i=0;i<4;i++)
	{
		vt[i].x = pt[i].x*cs - pt[i].y*s + rc_center.x;
		vt[i].y = pt[i].y*cs + pt[i].x*s + rc_center.y;
	}
}

template<class T>
template<class T2>
void CRotatedRectT<T>::GetVertex(vector<T2>& vt)
{
	float w = rc_size.cx *0.5;
	float h = rc_size.cy *0.5;
	vector<stPointT<double>> pt;
	vt.resize(4);
	pt.resize(4);
	pt[0].x = -w;
	pt[0].y = -h;
	pt[1].x = w;
	pt[1].y = -h;
	pt[2].x = w;
	pt[2].y = h;
	pt[3].x = -w;
	pt[3].y = h;

	double rad = rc_angle*ARADIAN;
	double s = sin(rad);
	double cs = cos(rad);
	for (USHORT i = 0; i<4; i++)
	{
		vt[i].x = pt[i].x*cs - pt[i].y*s + rc_center.x;
		vt[i].y = pt[i].y*cs + pt[i].x*s + rc_center.y;
	}
}

template<class T>
CRect CRotatedRectT<T>::BoundingRect() 
{
	vector<stPointT<T>> pt;
	GetVertex(pt);
	int l = min(min(pt[0].x, pt[3].x), min(pt[1].x, pt[2].x));
	int t = min(min(pt[0].y, pt[3].y), min(pt[1].y, pt[2].y));
	int r = max(max(pt[0].x, pt[3].x), max(pt[1].x, pt[2].x));
	int b = max(min(pt[0].y, pt[3].y), max(pt[1].y, pt[2].y));
	return CRect(l,t,r,b);
}

template<class T>
CRect CRotatedRectT<T>::Transform()
{
	float w = rc_size.cx*0.5;
	float h = rc_size.cy *0.5;
	return CRect(rc_center.x-w, rc_center.y -h , rc_center.x +w, rc_center.y + h);
}

template<class T>
template<class T2>
BOOL CRotatedRectT<T>::PtInRect(stPointT<T2> point) const
{
	stPointT<T> tp;
	float fpx,fpy;
	fpx= point.x -rc_center.x;
	fpy= point.y -rc_center.y;
	tp.x = fpx*cos(-rc_angle*ARADIAN) - fpy*sin(-rc_angle*ARADIAN) + rc_center.x;
	tp.y = fpy*cos(-rc_angle*ARADIAN) + fpx*sin(-rc_angle*ARADIAN) + rc_center.y;
	float hw = abs(rc_size.cx *0.5);
	float hh = abs(rc_size.cy *0.5);
	
	if ((tp.x>(rc_center.x+hw))|| (tp.x<(rc_center.x - hw))|| (tp.y>(rc_center.y + hh)) || (tp.y<(rc_center.y - hh)))
		return 0;
	return 1;
}

template<class T>
template<class T2>
BOOL CRotatedRectT<T>::PtInRect(T2 x, T2 y) const
{
	stPointT<T> tp;
	float fpx, fpy;
	fpx = x - rc_center.x;
	fpy = y - rc_center.y;
	tp.x = fpx*cos(-rc_angle*ARADIAN) - fpy*sin(-rc_angle*ARADIAN) + rc_center.x;
	tp.y = fpy*cos(-rc_angle*ARADIAN) + fpx*sin(-rc_angle*ARADIAN) + rc_center.y;
	float hw = abs(rc_size.cx *0.5);
	float hh = abs(rc_size.cy *0.5);

	if ((tp.x > (rc_center.x + hw)) || (tp.x < (rc_center.x - hw)) || (tp.y > (rc_center.y + hh)) || (tp.y < (rc_center.y - hh)))
		return 0;
	return 1;
}

template<class T>
template<class T2>
void CRotatedRectT<T>::SetRect(const stPointT<T2>& center, const stSizeT<T2>& sz, float ag)
{
	rc_center.x = center.x;
	rc_center.y = center.y;
	rc_size.cx = sz.cx;
	rc_size.cy = sz.cy;
	if (rc_size.cx<rc_size.cy)
	{
		T v = rc_size.cx;
		rc_size.cx = rc_size.cy;
		rc_size.cy = v;
	}
	rc_angle = ag;
}

template<class T>
void CRotatedRectT<T>::SetRect(const CRect & box, float ag)
{
	rc_center.x = (box.left + box.right) *0.5;
	rc_center.y = (box.top + box.bottom) *0.5;
	rc_size.cx = box.right - box.left;
	rc_size.cy = box.bottom - box.top;
	rc_angle = ag;
	if (rc_size.cx<rc_size.cy)
	{
		T v= rc_size.cx;
		rc_size.cx = rc_size.cy;
		rc_size.cy = v;
		rc_angle += 90;
	}
}

template<class T>
template<class T2>
void CRotatedRectT<T>::SetRect(const stRotatedRect<T2>& rr)
{
	SetRect<T2>(rr.rc_center,rr.rc_size,rr.rc_angle);
}

template<class T>
template<class T2>
void CRotatedRectT<T>::OffsetRect(T2 x, T2 y)
{
	rc_center.x += x;
	rc_center.y += y;
}

template<class T>
template<class T2>
void CRotatedRectT<T>::MoveToY(T2 y)
{
	rc_center.y = y;
}

template<class T>
template<class T2>
void CRotatedRectT<T>::MoveToX(T2 x)
{
	rc_center.x = x;
}

template<class T>
template<class T2>
void CRotatedRectT<T>::MoveToXY(T2 x, T2 y)
{
	rc_center.x = x;
	rc_center.y = y;

}

template<class T>
template<class T2>
void CRotatedRectT<T>::MoveToXY(stPointT<T2> point)
{
	rc_center.x = point.x;
	rc_center.y = point.y;
}

template<class T>
void CRotatedRectT<T>::operator=(const RECT & srcRect)
{
	rc_center.x = (srcRect.left + srcRect.right) *0.5;
	rc_center.y = (srcRect.top + srcRect.bottom) *0.5;
	rc_size.cx = srcRect.right - srcRect.left;
	rc_size.cy = srcRect.bottom - srcRect.top;
	rc_angle = 0;
}

template<class T>
BOOL CRotatedRectT<T>::operator==(const RECT & rect) const
{
	CRotatedRectT<T> rt;
	rt.SetRect(rect);

	if(rc_center!=rt.rc_center)
		return FALSE;
	if (rc_size != rt.rc_size)
		return FALSE;
	return TRUE;
}

template<class T>
BOOL CRotatedRectT<T>::operator!=(const RECT & rect) const
{
	CRotatedRectT<T> rt;
	rt.SetRect(rect);

	if (rc_center != rt.rc_center)
		return TRUE;
	if (rc_size != rt.rc_size)
		return TRUE;
	return FALSE;
}
