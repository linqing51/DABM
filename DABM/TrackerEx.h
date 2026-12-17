// TrackerEx.h: interface for the CTrackerEx class.
//
//////////////////////////////////////////////////////////////////////

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "LightDrawObj.h"
#include "RotatedRect.h"
enum ShapeEnum
{
	POINT_PROFILE,
	LINE_PROFILE,
	RECT_PROFILE,
	CIRCLE_PROFILE,
	ARC_PROFILE,
	ANN_PROFILE,
	POLYGON_PROFILE,
	POLYLINE_PROFILE,
	ROTARECT_PROFILE,
	CROSS_PROFILE,
};

class CTrackerEx:public CLightDrawObj
{
public:
	CTrackerEx();
	virtual ~CTrackerEx();
public:
	void  SetTracePenSize(USHORT nSize);
	void  SetAreaRect(RECT& rc);
	RECT  GetAreaRect() { return m_rcArea; };
	BOOL IsOuterOutofRange();
	void EnableDrawCentreCross(BOOL bEnable);
	void EndChangePoint(CPoint point);
	int  StartToChange(CPoint point, int nSize = 0);
	void ChangeToPoint(CPoint point);
	void SetChangePointState(BOOL bEnable) { m_bEnableChange = bEnable; };
	int  MoveToPoint(CPoint point);
	BOOL SetCursor(CWnd* pWnd,CPoint point);
	virtual void Draw(CDC* pDC);
	int  GetProfileType();
	CString  GetCurInfo() { return m_strInfo; };
	int  GetCurSel() { return m_nCur; };

private:
/*	
	void ChangeRadius(int nDirection,int nXOffset,int nYOffset,int nOffset,int& nRadius);
 	
	int  GetPointDirection();
	void VerifyStartAngle();
	float CalculatePointAngle(CPoint point,CPoint ptOrigin);
	float CalculateRotateAngle(CPoint point,CPoint OldPoint);
	void  CalculateArcEndPoint();
*/	
	virtual int  HitTest(CPoint point, int nSize = 0);
	void CalculateTraceRect();

	void DrawSolidRect(CRect rc, CDC *pDC, int nPenType = PS_SOLID, int nPenWidth=1, COLORREF clrPen = 0x00ff00);
	void DrawPoints(vector<POINT>& m_vPtCenter, CDC *pDC, int nPenType= PS_SOLID, int nPenWidth=1, COLORREF clrPen=0x00ff00);
	BYTE m_nTraceSize;
	BYTE   m_bDrawCentre;
	BYTE   m_bEnableCross;
	BYTE   m_bEnableGrid;
	BYTE m_bEnableChange;
	int m_nHitTest;
	int m_nCur;
	Obj_Cfg* m_pCurrent;
	CPoint m_ptOldPoint;
	CPoint m_ptArcEndPoint[4];
	CRect m_rcArea;
	vector<POINT> m_vPtCenter;
	vector<CRotatedRectT<float>> m_vRect;
	CString m_strInfo;
};
