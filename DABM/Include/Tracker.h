// Tracker.h: interface for the CTracker class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRACKER_H__C5554A43_A712_4842_BD92_BB77F4B81BDC__INCLUDED_)
#define AFX_TRACKER_H__C5554A43_A712_4842_BD92_BB77F4B81BDC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const int RECT_PROFILE=0;
const int CIRCLE_PROFILE=1;
const int ARC_PROFILE=2;
#ifndef PI
#define PI   3.1415926
#endif

#define ArcAngle(x) (PI*x/180.0)
#define ArcRadian(x) (x*180.0/PI)
class CTracker  
{
public:
	void  SetAreaRect(RECT& rc);
	BOOL IsOuterOutofRange();
	void EnableDrawCentreCross(bool bEnable);
	int  GetGridRectByIndex(CRect& rc,int nRows,int nColumns);
	void SetCircleProfile(CRect rcIn,CRect rcOut);
	void SetCircleProfile(int nX1,int nY1,int nX2,int nY2,bool bInner);
	void ExpandToPoint(CPoint point);
	void SetInOutRate(double dRate);
	void GetGrid(int& nRows,int& nColumns);
	int  GetGridColumns();
	int  GetGridRows();
	void SetRectState(int nState);
	void SetGrid(int nRows,int nColumns);
	void SaveTempFloatCircleValue(double dRadius,double dCenterX,double dCenterY);
	int  GetCircleDiameter(bool bOuter=true);
	int  SetProfileType(int nNewType);
	float GetArcSweepAngle();
	float GetArcStartAngle();
	int  GetOutArcRadius();
	int  GetInArcRadius();
	int  GetArcCentre(CPoint& pt);
	int  GetInCircleRadius();
	int  GetOutCircleRadius();
	int  GetCircleCentre(CPoint& pt);
	int  GetRectangleHeight();
	int  GetRectangleWidth();
	int  GetRectangleCentre(CPoint& pt);
	int  GetRectangleBomLeft(CPoint& pt);
	int  GetRectangleBomRight(CPoint& pt);
	int  GetRectangleTopRight(CPoint& pt);
	int  GetRectangleTopLeft(CPoint& pt);
	int  GetRectangleRect(CRect& rc,bool bInner);
	int  GetRectangleRect(RECT& rc,bool bInner);
	int  GetArcDirection();
	void SetArcDirection(int nDirection);
	void EndChangePoint(CPoint point);
	int  StartToChange(CPoint point);
	void ChangeToPoint(CPoint point);
	void SetChangePointState(BOOL bEnable);
	int  MoveToPoint(CPoint point);
	BOOL SetCursor(CWnd* pWnd,CPoint point);
	void Draw(CDC* pDC, COLORREF clrColor, int nPenStyle = PS_SOLID, int nPenWidth=1);
	int  GetOffset();
	void SetOffset(int nOffsetValue=1);
	void SetProfileDefaultValue();
	void SetProfileNewValue(int nX1,int nY1,int nX2,int nY2);
	void SetProfileNewValue(CRect rcProfile);
	int  GetProfileType();
	CTracker();
	virtual ~CTracker();
public:
	double m_dInnerRate;
	double m_dSaveCircleY;
	double m_dSaveCircleX;
	double m_dSaveRadius;
	BOOL   m_bDrawCentre;
	bool   m_bEnableCross;
	bool   m_bEnableGrid;
	bool   m_bEnableOuterCircle;
	bool   m_bEnableInnerCircle;

private:
	void ChangeRadius(int nDirection,int nXOffset,int nYOffset,int nOffset,int& nRadius);
	int  GetPointDirection();
	void VerifyStartAngle();
	float CalculatePointAngle(CPoint point,CPoint ptOrigin);
	float CalculateRotateAngle(CPoint point,CPoint OldPoint);
	void  CalculateArcEndPoint();
	
	void UpdateOldPoint();
	void SetOldRectDefaultValue();
	BOOL IsRightInArc(CPoint point,BOOL bIsOuter);
	BOOL IsInArcRange(CPoint point,BOOL bIsOuter);
	BOOL IsInCircle(CPoint point,BOOL bIsOuter);
	int  HitTest(CPoint point);
	CPoint GetGridCentre(int nRows,int nColumns);
	void DrawRectCross(CDC* pDC,COLORREF clrPenColor);
	void DrawGridCentre(CDC* pDC,COLORREF clrPenColor);
	void DrawGrid(CDC* pDC,COLORREF clrPenColor);
	void DrawCenterCross(CDC* pDC,COLORREF clrPenColor);
	void DrawInverArc(CPoint ptCentre, int nRadius, float fStartAngle, float fSweepAngle,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawArc(CPoint ptCentre, int nRadius, float fStartAngle, float fSweepAngle,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawInverCircle(CRect rc,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawCircle(CRect rc,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawInverRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void DrawSolidRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen);
	void CalculateTraceRect();

private:
	int  m_nGridRows;
	int  m_nGridColumns;
	BOOL m_bEnableInvese;
	BOOL m_bEnableChange;
	float m_fRotateAngle;
	int m_nArcDirection;
	CPoint m_ptArcEndPoint[4];
	int m_nOldOutRadius;
	int m_nOldInRadius;
	float m_fOldSweepAngle;
	float m_fOldStartAngle;
	CPoint m_ptOldArcCentre;
	CPoint m_ptArcCentre;
	int m_nOutRadius;
	int m_nInRadius;
	float m_fSweepAngle;
	float m_fStartAngle;
	CPoint m_ptOldPoint;
	int m_nChangeBit;
	CPoint m_ptCentre;
	int m_nRectState;
	int m_nHitTest;
	int m_nOffset;
	int m_nProfileType;
	CRect m_rcOldRect[8];
	CRect m_rcOldInProfile;
	CRect m_rcOldOutProfile;
	CRect m_rcRect[8];
	CRect m_rcOutProfile;
	CRect m_rcInProfile;
	CRect m_rcArea;
};

#endif // !defined(AFX_TRACKER_H__C5554A43_A712_4842_BD92_BB77F4B81BDC__INCLUDED_)
