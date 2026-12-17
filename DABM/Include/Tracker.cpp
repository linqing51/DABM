// Tracker.cpp: implementation of the CTracker class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Tracker.h"
#include <math.h>
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTracker::CTracker()
{
	m_dSaveCircleY=0.0;
	m_dSaveCircleX=0.0;
	m_dSaveRadius=0.0;
	m_bDrawCentre=FALSE;
	m_nProfileType=RECT_PROFILE;
	m_nHitTest=-1;
	m_nOffset=3;
	m_nChangeBit=0;
	m_bEnableChange=FALSE;
	m_bEnableInvese=FALSE;
	m_nArcDirection=-1;
	m_fRotateAngle=0.0;
	m_nRectState=255;
	for(int i=0;i<4;i++)
	{
		m_ptArcEndPoint[i].x=0;
		m_ptArcEndPoint[i].y=0;
	}
	m_nGridColumns=3;
	m_nGridRows=3;
	m_bEnableCross=false;
	m_bEnableGrid=false;
	m_bEnableOuterCircle=true;
	m_bEnableInnerCircle=false;
	m_dInnerRate=0.9;
	SetProfileDefaultValue();
	SetOldRectDefaultValue();
}

CTracker::~CTracker()
{

}

//***********Set Default Value according to Profile Type*********
void CTracker::SetProfileDefaultValue()
{
	m_rcArea.SetRect(0, 0, 3000, 3000);
	m_rcOutProfile.SetRect(50,100,150,200);
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_bDrawCentre=TRUE;
		m_rcInProfile.SetRect(45,90,125,180);
		m_nOutRadius=m_rcOutProfile.Height();
		m_nInRadius=m_rcInProfile.Height();
	}
	else
	{
		m_rcInProfile.SetRectEmpty();
		m_nOutRadius=m_rcOutProfile.Height();
		m_nInRadius=0;
	}
	m_ptCentre=m_rcOutProfile.CenterPoint();
	if(m_nProfileType==ARC_PROFILE)
	{
		m_ptArcCentre.x=100;
		m_ptArcCentre.y=100;
		m_nOutRadius=100;
		m_nInRadius=40;
		m_fSweepAngle=60.0;
		m_fStartAngle=0.0;
		m_nArcDirection=AD_COUNTERCLOCKWISE;
		CalculateArcEndPoint();
	}
	else
	{
		m_ptArcCentre.x=0;
		m_ptArcCentre.y=0;
		m_nOutRadius=0;
		m_nInRadius=0;
		m_fSweepAngle=0.0;
		m_fStartAngle=0.0;
		for(int i=0;i<4;i++)
		{
			m_ptArcEndPoint[i].x=0;
			m_ptArcEndPoint[i].y=0;
		}
	}
	CalculateTraceRect();
}

//*************Calculate small Rectangle size(total 8)******************
void CTracker::CalculateTraceRect()
{
	CPoint tmpPoint(0,0);
	int i=0;
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		//***********Outer Circle**********************
		tmpPoint=m_rcOutProfile.CenterPoint();
		m_rcRect[0].left=tmpPoint.x-m_nOffset;
		m_rcRect[0].top=m_rcOutProfile.top-m_nOffset;
		m_rcRect[0].right=tmpPoint.x+m_nOffset;
		m_rcRect[0].bottom=m_rcOutProfile.top+m_nOffset;

		m_rcRect[1].left=m_rcOutProfile.right-m_nOffset;
		m_rcRect[1].top=tmpPoint.y-m_nOffset;
		m_rcRect[1].right=m_rcOutProfile.right+m_nOffset;
		m_rcRect[1].bottom=tmpPoint.y+m_nOffset;

		m_rcRect[2].left=tmpPoint.x-m_nOffset;
		m_rcRect[2].top=m_rcOutProfile.bottom-m_nOffset;
		m_rcRect[2].right=tmpPoint.x+m_nOffset;
		m_rcRect[2].bottom=m_rcOutProfile.bottom+m_nOffset;
		
		m_rcRect[3].left=m_rcOutProfile.left-m_nOffset;
		m_rcRect[3].top=tmpPoint.y-m_nOffset;
		m_rcRect[3].right=m_rcOutProfile.left+m_nOffset;
		m_rcRect[3].bottom=tmpPoint.y+m_nOffset;
		//***************Inner Circle********************
		tmpPoint=m_rcInProfile.CenterPoint();
		m_rcRect[4].left=tmpPoint.x-m_nOffset;
		m_rcRect[4].top=m_rcInProfile.top-m_nOffset;
		m_rcRect[4].right=tmpPoint.x+m_nOffset;
		m_rcRect[4].bottom=m_rcInProfile.top+m_nOffset;

		m_rcRect[5].left=m_rcInProfile.right-m_nOffset;
		m_rcRect[5].top=tmpPoint.y-m_nOffset;
		m_rcRect[5].right=m_rcInProfile.right+m_nOffset;
		m_rcRect[5].bottom=tmpPoint.y+m_nOffset;

		m_rcRect[6].left=tmpPoint.x-m_nOffset;
		m_rcRect[6].top=m_rcInProfile.bottom-m_nOffset;
		m_rcRect[6].right=tmpPoint.x+m_nOffset;
		m_rcRect[6].bottom=m_rcInProfile.bottom+m_nOffset;
		
		m_rcRect[7].left=m_rcInProfile.left-m_nOffset;
		m_rcRect[7].top=tmpPoint.y-m_nOffset;
		m_rcRect[7].right=m_rcInProfile.left+m_nOffset;
		m_rcRect[7].bottom=tmpPoint.y+m_nOffset;
	}
	else if(m_nProfileType==RECT_PROFILE)
	{
		m_rcRect[0].left=m_rcOutProfile.left-m_nOffset;
		m_rcRect[0].top=m_rcOutProfile.top-m_nOffset;
		m_rcRect[0].right=m_rcOutProfile.left+m_nOffset;
		m_rcRect[0].bottom=m_rcOutProfile.top+m_nOffset;

		m_rcRect[1].left=m_rcOutProfile.right-m_nOffset;
		m_rcRect[1].top=m_rcOutProfile.top-m_nOffset;
		m_rcRect[1].right=m_rcOutProfile.right+m_nOffset;
		m_rcRect[1].bottom=m_rcOutProfile.top+m_nOffset;

		m_rcRect[2].left=m_rcOutProfile.right-m_nOffset;
		m_rcRect[2].top=m_rcOutProfile.bottom-m_nOffset;
		m_rcRect[2].right=m_rcOutProfile.right+m_nOffset;
		m_rcRect[2].bottom=m_rcOutProfile.bottom+m_nOffset;
		
		m_rcRect[3].left=m_rcOutProfile.left-m_nOffset;
		m_rcRect[3].top=m_rcOutProfile.bottom-m_nOffset;
		m_rcRect[3].right=m_rcOutProfile.left+m_nOffset;
		m_rcRect[3].bottom=m_rcOutProfile.bottom+m_nOffset;	

		tmpPoint=m_rcOutProfile.CenterPoint();
		m_rcRect[4].left=tmpPoint.x-m_nOffset;
		m_rcRect[4].top=m_rcOutProfile.top-m_nOffset;
		m_rcRect[4].right=tmpPoint.x+m_nOffset;
		m_rcRect[4].bottom=m_rcOutProfile.top+m_nOffset;

		m_rcRect[5].left=m_rcOutProfile.right-m_nOffset;
		m_rcRect[5].top=tmpPoint.y-m_nOffset;
		m_rcRect[5].right=m_rcOutProfile.right+m_nOffset;
		m_rcRect[5].bottom=tmpPoint.y+m_nOffset;

		m_rcRect[6].left=tmpPoint.x-m_nOffset;
		m_rcRect[6].top=m_rcOutProfile.bottom-m_nOffset;
		m_rcRect[6].right=tmpPoint.x+m_nOffset;
		m_rcRect[6].bottom=m_rcOutProfile.bottom+m_nOffset;
		
		m_rcRect[7].left=m_rcOutProfile.left-m_nOffset;
		m_rcRect[7].top=tmpPoint.y-m_nOffset;
		m_rcRect[7].right=m_rcOutProfile.left+m_nOffset;
		m_rcRect[7].bottom=tmpPoint.y+m_nOffset;
	}
	else if(m_nProfileType==ARC_PROFILE)
	{
		CalculateArcEndPoint();
		for(i=0;i<4;i++)
		{
			m_rcRect[i].left=m_ptArcEndPoint[i].x-m_nOffset;
			m_rcRect[i].top=m_ptArcEndPoint[i].y-m_nOffset;
			m_rcRect[i].right=m_ptArcEndPoint[i].x+m_nOffset;
			m_rcRect[i].bottom=m_ptArcEndPoint[i].y+m_nOffset;
		}
		for(i=4;i<8;i++)
		{
			m_rcRect[i].left=0;
			m_rcRect[i].top=0;
			m_rcRect[i].right=0;
			m_rcRect[i].bottom=0;
		}
	}
	else{}
	for(i=0;i<8;i++)
		m_rcRect[i].NormalizeRect();
}

//************Set Offset to change Trace-Rectange Size***********
void CTracker::SetOffset(int nOffsetValue)
{
	if((nOffsetValue<0)||(nOffsetValue>10))
	{
		AfxMessageBox(_T("Value Error!"));
		return;
	}
	m_nOffset=nOffsetValue;
}

//***********Retrieve Offset****************************
int CTracker::GetOffset()
{
	return m_nOffset;
}

//******************Show Profile in pDC****************
void CTracker::Draw(CDC *pDC, COLORREF clrColor, int nPenStyle, int nPenWidth)
{
	int nbitValue=0;
	if(pDC==NULL)
		return;
	if(m_nProfileType==RECT_PROFILE)
	{
		if(m_bEnableCross)
		{
			DrawRectCross(pDC,clrColor);
		}
	//	else
	//	{
		DrawRect(m_rcOutProfile, pDC, nPenStyle, nPenWidth, clrColor);
	//	}
		if(m_bEnableGrid)
		{
			DrawGrid(pDC,RGB(0,255,0));
			DrawGridCentre(pDC,RGB(192,192,192));
		}
	}
	else if(m_nProfileType==CIRCLE_PROFILE)
	{
		if(m_bEnableOuterCircle)
		{
			DrawCircle(m_rcOutProfile, pDC, nPenStyle, nPenWidth, clrColor);
		}
		if(m_bEnableInnerCircle)
		{
			DrawCircle(m_rcInProfile, pDC, nPenStyle, nPenWidth, RGB(255, 0, 0));
		}
		if(m_bDrawCentre)
		{
			DrawCenterCross(pDC,clrColor);
		}
	}
	else if(m_nProfileType==ARC_PROFILE)
	{
		DrawArc(m_ptArcCentre, m_nInRadius, m_fStartAngle, m_fSweepAngle, pDC, PS_SOLID, nPenWidth, RGB(255, 0, 0));
		DrawArc(m_ptArcCentre, m_nOutRadius, m_fStartAngle, m_fSweepAngle, pDC, PS_SOLID, nPenWidth, RGB(0, 0, 255));
	}
	else
	{}
	for(int i=0;i<8;i++)
	{
		nbitValue=1<<i;
		if(m_nRectState & nbitValue)
			DrawSolidRect(m_rcRect[i], pDC, PS_SOLID, nPenWidth, clrColor);
	}
	m_bEnableInvese=FALSE;
	m_nChangeBit=0;
}

//**************Draw Rectangle by defined Pen,Color and width*************************
void CTracker::DrawRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->MoveTo(rc.left,rc.top);
	pDC->LineTo(rc.right,rc.top);
	pDC->LineTo(rc.right,rc.bottom);
	pDC->LineTo(rc.left,rc.bottom);
	pDC->LineTo(rc.left,rc.top);
	pDC->SelectObject(oldpen);
}

//**************Draw Inverse color Rectangle by defined Pen,Color and width****************
void CTracker::DrawInverRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->MoveTo(rc.left,rc.top);
	pDC->LineTo(rc.right,rc.top);
	pDC->LineTo(rc.right,rc.bottom);
	pDC->LineTo(rc.left,rc.bottom);
	pDC->LineTo(rc.left,rc.top);
	pDC->SelectObject(oldpen);
}

void CTracker::DrawSolidRect(CRect rc, CDC *pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	CBrush newBrush(clrPen);
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	CBrush* oldbrush=pDC->SelectObject(&newBrush);
	pDC->Rectangle(rc);
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldbrush);
}

//**************Draw Circle by defined Pen,Color and width*************************
void CTracker::DrawCircle(CRect rc,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CBrush* pOldBrush=NULL;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->SetBkMode(TRANSPARENT);
	pOldBrush=(CBrush*)pDC->SelectStockObject(NULL_BRUSH);
	pDC->Ellipse(rc);
	pDC->SelectObject(pOldBrush);
	pDC->SelectObject(oldpen);
}

//**************Draw inverse color Circle by defined Pen,Color and width*********************
void CTracker::DrawInverCircle(CRect rc,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->SetBkMode(TRANSPARENT);
	pDC->Ellipse(rc);
	pDC->SelectObject(oldpen);
}

//**************Draw inverse color Arc by defined Pen,Color and width****************************
//**************fStartAngle:Start Angle of Arc;fSweepAngle-Sweep Angle of Arc*************
void CTracker::DrawInverArc(CPoint ptCentre, int nRadius, float fStartAngle, float fSweepAngle,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->MoveTo(ptCentre);
	pDC->AngleArc(ptCentre.x,ptCentre.y,nRadius,fStartAngle,fSweepAngle);
	pDC->LineTo(ptCentre.x,ptCentre.y);
	pDC->SelectObject(oldpen);
}

//**************Draw Arc by defined Pen,Color and width****************************
//**************fStartAngle:Start Angle of Arc;fSweepAngle-Sweep Angle of Arc*************
void CTracker::DrawArc(CPoint ptCentre, int nRadius, float fStartAngle, float fSweepAngle,CDC* pDC,int nPenType,int nPenWidth,COLORREF clrPen)
{
	if(pDC==NULL)
		return;
	CPen newpen;
	newpen.CreatePen(nPenType,nPenWidth,clrPen);
	CPen* oldpen=pDC->SelectObject(&newpen);
	pDC->MoveTo(ptCentre);
	pDC->AngleArc(ptCentre.x,ptCentre.y,nRadius,fStartAngle,fSweepAngle);
	pDC->LineTo(ptCentre.x,ptCentre.y);
	pDC->SelectObject(oldpen);
}

//*************Set Cursor shape according to cursor position*******************
BOOL CTracker::SetCursor(CWnd *pWnd, CPoint point)
{
	HitTest(point);
	HCURSOR hPointCursor=NULL;
	switch(m_nHitTest)
	{
		case 0:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENWSE);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_CROSS);
			else{}
		}
			break;
		case 1:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENESW);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_CROSS);
			else{}
			break;
		}
		case 2:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENWSE);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_CROSS);
			else
			{}
			break;
		}
		case 3:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENESW);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_CROSS);
			else
			{}
			break;
		}
		case 4:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,MAKEINTRESOURCE(32649));
			else{}
			break;
		}
		case 5:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			else if(m_nProfileType==CIRCLE_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			else if(m_nProfileType==ARC_PROFILE)
				hPointCursor=LoadCursor(NULL,MAKEINTRESOURCE(32649));
			else{}
			break;
		}
		case 6:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			else
				hPointCursor=LoadCursor(NULL,IDC_SIZENS);
			break;
		}
		case 7:
		{
			if(m_nProfileType==RECT_PROFILE)
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			else
				hPointCursor=LoadCursor(NULL,IDC_SIZEWE);
			break;
		}
		case 100:
		{
			hPointCursor=LoadCursor(NULL,IDC_SIZEALL);
			break;
		}
		default:
		{
			//hPointCursor=LoadCursor(NULL,IDC_ARROW);
			hPointCursor=NULL;
			break;
		}
	}
	if(hPointCursor!=NULL)
		::SetCursor(hPointCursor);
	return TRUE;
}

//************Test Cursor positon to identify the region for cursor****************
int CTracker::HitTest(CPoint point)
{
	BOOL bInRect=FALSE;
	for(int i=0;i<8;i++)
	{
		if(m_rcRect[i].PtInRect(point))
		{
			m_nHitTest=i;
			if(m_bEnableCross)
				m_nHitTest=100;
			return m_nHitTest;
		}
	}
	if(m_nProfileType==RECT_PROFILE)
	{
		if(m_rcOutProfile.PtInRect(point))
		{
			bInRect=TRUE;
		}
	}
	else if(m_nProfileType==CIRCLE_PROFILE)
	{
		if(IsInCircle(point,TRUE))
		{
			bInRect=TRUE;
		}
	}
	else if(m_nProfileType==ARC_PROFILE)
	{
		if(IsInArcRange(point,TRUE)||IsInArcRange(point,FALSE))
		{
			bInRect=TRUE;
		}
		if(IsRightInArc(point,TRUE))
		{
			m_nHitTest=4;
			return m_nHitTest;
		}
		if(IsRightInArc(point,FALSE))
		{
			m_nHitTest=5;
			return m_nHitTest;
		}
	}
	else
	{}
	if(bInRect)
	{
		if(m_nChangeBit<=0)
			m_nHitTest=100;
	}
	else
	{
		m_nHitTest=-1;
	}
	return m_nHitTest;
}

//*************Confirm if the point is in circle****************
//*************bIsOuter-Inner or Outer Circle*******************
BOOL CTracker::IsInCircle(CPoint point, BOOL bIsOuter)
{
	BOOL bInRange=FALSE;
	int nDistance=0;
	int nRadio=0;
	if(bIsOuter)
	{
		m_ptCentre=m_rcOutProfile.CenterPoint();
		nRadio=m_rcOutProfile.Width()/2;
	}
	else
	{
		m_ptCentre=m_rcInProfile.CenterPoint();
		nRadio=m_rcInProfile.Width()/2;
	}
	nDistance=(int)(sqrt(pow((double)(m_ptCentre.x-point.x),2)+pow((double)(m_ptCentre.y-point.y),(LONG)2)));
	if(nDistance<=nRadio)
		bInRange=TRUE;
	return bInRange;
}

//****************Excute changing point coordination operation**************
//****************It's  invoked usually in Mouse-Move function*****************
int CTracker::MoveToPoint(CPoint point)
{	
	if(!m_bEnableChange)
	{
		HitTest(point);
		SetCursor(NULL,point);
		return -1;
	}
	if(m_nHitTest!=-1)
	{
		SetOldRectDefaultValue();
		m_nChangeBit=0;
		UpdateOldPoint();
		ChangeToPoint(point);
		CalculateTraceRect();
		return 0;
	}
	else
	{
		m_bEnableChange=FALSE;
		return -1;
	}
}

void CTracker::SetChangePointState(BOOL bEnable)
{
	m_bEnableChange=bEnable;
}

void CTracker::SetOldRectDefaultValue()
{
	CRect rc(0,0,0,0);
	for(int i=0;i<8;i++)
		m_rcOldRect[i].CopyRect(&rc);
	m_rcOldInProfile.CopyRect(&rc);
	m_rcOldOutProfile.CopyRect(&rc);
	m_nOldOutRadius=0;
	m_nOldInRadius=0;
	m_fOldSweepAngle=0.0;
	m_fOldStartAngle=0.0;
	m_ptOldArcCentre.x=0;
	m_ptOldArcCentre.y=0;
}

//*********************Save Old Point Coordination***********************
void CTracker::UpdateOldPoint()
{
	int nIndex=0;
	m_nChangeBit=0;
	if((m_nProfileType==RECT_PROFILE)||(m_nProfileType==CIRCLE_PROFILE))
	{
		if(m_rcOldInProfile!=m_rcInProfile)
		{
			m_rcOldInProfile.CopyRect(&m_rcInProfile);
			nIndex=1<<1;
			m_nChangeBit|=nIndex;
		}
		if(m_rcOldOutProfile!=m_rcOutProfile)
		{
			m_rcOldOutProfile.CopyRect(&m_rcOutProfile);
			nIndex=1<<0;
			m_nChangeBit|=nIndex;
		}
	}
	else if(m_nProfileType==ARC_PROFILE)
	{
		if(m_ptOldArcCentre!=m_ptArcCentre)
		{
			m_ptOldArcCentre=m_ptArcCentre;
			nIndex=1<<0;
		}
		if((m_fOldStartAngle!=m_fStartAngle)||(m_fOldSweepAngle!=m_fSweepAngle))
		{
			m_fOldStartAngle=m_fStartAngle;
			m_fOldSweepAngle=m_fSweepAngle;
			nIndex=1<<1;
		}
		if(m_nOldInRadius!=m_nInRadius)
		{
			m_nOldInRadius=m_nInRadius;
			nIndex=1<<6;
		}
		if(m_nOldOutRadius!=m_nOutRadius)
		{
			m_nOldOutRadius=m_nOutRadius;
			nIndex=1<<7;
		}
	}
	else{}
	int nTarget=0;
	if(m_nProfileType==ARC_PROFILE)
		nTarget=4;
	else
		nTarget=8;
	for(int i=0;i<nTarget;i++)
	{
		if(m_rcOldRect[i]!=m_rcRect[i])
		{
			m_rcOldRect[i].CopyRect(&m_rcRect[i]);
			nIndex=1<<(i+2);
			m_nChangeBit|=nIndex;
		}
	}
	if(m_nChangeBit>0)
		m_bEnableInvese=TRUE;
	else
		m_bEnableInvese=FALSE;
}	

//**************Change point coordiantion according to region and profile type**************
void CTracker::ChangeToPoint(CPoint point)
{
	if(!m_bEnableChange)
		return;
	LONG nXOffset=0;
	LONG nYOffset=0;
	int nLenOffset=0;
	CPoint ptTmpPoint;
	nXOffset=point.x-m_ptOldPoint.x;
	nYOffset=point.y-m_ptOldPoint.y;
	nLenOffset=(int)(sqrt(pow((double)nXOffset,2)+pow((double)nYOffset,2)));
	ptTmpPoint.x=m_ptOldPoint.x;
	ptTmpPoint.y=m_ptOldPoint.y;
	int nPointDirec=GetPointDirection();
	m_ptOldPoint.x=point.x;
	m_ptOldPoint.y=point.y;
	float fTmpAngle=0.0;
	switch(m_nHitTest)
	{
		case 0:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.left+=nXOffset;
				m_rcOutProfile.top+=nYOffset;
				if(IsOuterOutofRange())
				{
					m_rcOutProfile.left-=nXOffset;
					m_rcOutProfile.top-=nYOffset;
				}
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcOutProfile.InflateRect(abs(nYOffset),abs(nYOffset));
				m_rcInProfile.InflateRect(abs(nYOffset),abs(nYOffset));
				if((m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2)||IsOuterOutofRange())
				{
					m_rcOutProfile.DeflateRect(abs(nYOffset),abs(nYOffset));
					m_rcInProfile.DeflateRect(abs(nYOffset),abs(nYOffset));	
				}
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				fTmpAngle=CalculateRotateAngle(point,ptTmpPoint);
				m_fRotateAngle=fTmpAngle;
				m_fStartAngle+=fTmpAngle;
				VerifyStartAngle();
			}
			else
			{}
			break;
		}
		case 1:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.right+=nXOffset;
				m_rcOutProfile.top+=nYOffset;
				if(IsOuterOutofRange())
				{
					m_rcOutProfile.right-=nXOffset;
					m_rcOutProfile.top-=nYOffset;
				}
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcOutProfile.InflateRect(nXOffset,nXOffset);
				m_rcInProfile.InflateRect(nXOffset,nXOffset);
				if((m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2)||IsOuterOutofRange())
				{
					m_rcOutProfile.DeflateRect(nXOffset,nXOffset);
					m_rcInProfile.DeflateRect(nXOffset,nXOffset);
				}
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				fTmpAngle=CalculateRotateAngle(point,ptTmpPoint);
				m_fRotateAngle=fTmpAngle;
				m_fStartAngle+=fTmpAngle;
				VerifyStartAngle();
			}
			else{}
			break;
		}
		case 2:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.right+=nXOffset;
				m_rcOutProfile.bottom+=nYOffset;
				if(IsOuterOutofRange())
				{
					m_rcOutProfile.right-=nXOffset;
					m_rcOutProfile.bottom-=nYOffset;
				}
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcOutProfile.InflateRect(nYOffset,nYOffset);
				m_rcInProfile.InflateRect(nYOffset,nYOffset);
				
				if((m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2)||IsOuterOutofRange())
				{
					m_rcOutProfile.DeflateRect(nYOffset,nYOffset);
					m_rcInProfile.DeflateRect(nYOffset,nYOffset);
				}
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				fTmpAngle=CalculateRotateAngle(point,ptTmpPoint);
				m_fRotateAngle=fTmpAngle;
				m_fSweepAngle+=fTmpAngle;
				if((m_fSweepAngle<=0.0)||(m_fSweepAngle>360.0))
					m_fSweepAngle-=fTmpAngle;
			}
			else
			{}
			break;
		}
		case 3:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.left+=nXOffset;
				m_rcOutProfile.bottom+=nYOffset;
				if(IsOuterOutofRange())
				{
					m_rcOutProfile.left-=nXOffset;
					m_rcOutProfile.bottom-=nYOffset;
				}
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcOutProfile.DeflateRect(nXOffset,nXOffset);
				m_rcInProfile.DeflateRect(nXOffset,nXOffset);
				if((m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2)||IsOuterOutofRange())
				{
					m_rcOutProfile.InflateRect(nXOffset,nXOffset);
					m_rcInProfile.InflateRect(nXOffset,nXOffset);
				}
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				fTmpAngle=CalculateRotateAngle(point,ptTmpPoint);
				m_fRotateAngle=fTmpAngle;
				m_fSweepAngle+=fTmpAngle;
				if((m_fSweepAngle<=0.0)||(m_fSweepAngle>360.0))
					m_fSweepAngle-=fTmpAngle;
			}
			else{}
			break;
		}
		case 4:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.top+=nYOffset;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcInProfile.DeflateRect(nYOffset,nYOffset);
				if((m_rcInProfile.Width()>=m_rcOutProfile.Width())||
				  (m_rcInProfile.Height()>=m_rcOutProfile.Height())||
				  (m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2))
				{
				  m_rcInProfile.InflateRect(nYOffset,nYOffset); 
				}
				
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				ChangeRadius(nPointDirec,nXOffset,nYOffset,nLenOffset,m_nOutRadius);
				if((m_nOutRadius<=m_nInRadius)||(m_nOutRadius<=0))
					ChangeRadius(nPointDirec,nXOffset,nYOffset,-nLenOffset,m_nOutRadius);
			}
			else{}
			break;
		}
		case 5:
		{
			if(m_nProfileType==RECT_PROFILE)
				m_rcOutProfile.right+=nXOffset;
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcInProfile.InflateRect(nXOffset,nXOffset);
				if((m_rcInProfile.Width()>=m_rcOutProfile.Width())||
				  (m_rcInProfile.Height()>=m_rcOutProfile.Height())||
				  (m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2))
				{
				  m_rcInProfile.DeflateRect(nXOffset,nXOffset);
				}
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				ChangeRadius(nPointDirec,nXOffset,nYOffset,nLenOffset,m_nInRadius);
				if((m_nInRadius>=m_nOutRadius)||(m_nInRadius<=0))
					ChangeRadius(nPointDirec,nXOffset,nYOffset,-nLenOffset,m_nInRadius);
			}
			else
			{}
			break;
		}
		case 6:
		{		
			if(m_nProfileType==RECT_PROFILE)
			{
				m_rcOutProfile.bottom+=nYOffset;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcInProfile.InflateRect(nYOffset,nYOffset);
				if((m_rcInProfile.Width()>=m_rcOutProfile.Width())||
				  (m_rcInProfile.Height()>=m_rcOutProfile.Height())||
				  (m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2))
				{
				  m_rcInProfile.DeflateRect(nYOffset,nYOffset);
				}	
			}
			else
			{}
			break;
		}
		case 7:
		{
			if(m_nProfileType==RECT_PROFILE)
				m_rcOutProfile.left+=nXOffset;
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_rcInProfile.DeflateRect(nXOffset,nXOffset);
				if((m_rcInProfile.Width()>=m_rcOutProfile.Width())||
				  (m_rcInProfile.Height()>=m_rcOutProfile.Height())||
				  (m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2))
				{
				  m_rcInProfile.InflateRect(nXOffset,nXOffset);
				}
			}
			else
			{}
			break;
		}
		case 100:
		{
			if(m_nProfileType!=ARC_PROFILE)
			{
				m_rcOutProfile.OffsetRect(nXOffset,nYOffset);
				if(IsOuterOutofRange())
				{
					m_rcOutProfile.OffsetRect(-nXOffset,-nYOffset);
					return;
				}
				if(m_nProfileType==CIRCLE_PROFILE)
				{
					m_rcInProfile.OffsetRect(nXOffset,nYOffset);
				}
			}
			else
			{
				m_ptArcCentre.Offset(nXOffset,nYOffset);
			}
			break;
		}
		default:
			break;
	}
	m_rcInProfile.NormalizeRect();
	m_rcOutProfile.NormalizeRect();
}

//****************Start changing point coordination operation**************
//****************It's  invoked usually in LButtonDown function************
int CTracker::StartToChange(CPoint point)
{
	HitTest(point);
	SetCursor(NULL,point);
	if(m_nHitTest<0)
	{
		SetChangePointState(FALSE);
		return m_nHitTest;
	}
	BOOL bChangeState=FALSE;
	switch(m_nHitTest)
	{
		case 0:
		{
			if(m_nProfileType==RECT_PROFILE)
				m_ptOldPoint=m_rcOutProfile.TopLeft();
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcOutProfile.top;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=m_ptArcEndPoint[0];
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 1:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.right;
				m_ptOldPoint.y=m_rcOutProfile.top;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.right;
				m_ptOldPoint.y=m_rcOutProfile.CenterPoint().y;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=m_ptArcEndPoint[1];
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 2:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint=m_rcOutProfile.BottomRight();
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcOutProfile.bottom;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=m_ptArcEndPoint[2];
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 3:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.left;
				m_ptOldPoint.y=m_rcOutProfile.bottom;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.left;
				m_ptOldPoint.y=m_rcOutProfile.CenterPoint().y;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=m_ptArcEndPoint[3];
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 4:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcOutProfile.top;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcInProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcInProfile.top;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=point;
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 5:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.right;
				m_ptOldPoint.y=m_rcOutProfile.CenterPoint().y;
			}
			else if(m_nProfileType==CIRCLE_PROFILE)
			{
				m_ptOldPoint.x=m_rcInProfile.right;
				m_ptOldPoint.y=m_rcInProfile.CenterPoint().y;
			}
			else if(m_nProfileType==ARC_PROFILE)
			{
				m_ptOldPoint=point;
			}
			else
			{}
			bChangeState=TRUE;
			break;
		}
		case 6:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcOutProfile.bottom;
			}
			else
			{
				m_ptOldPoint.x=m_rcInProfile.CenterPoint().x;
				m_ptOldPoint.y=m_rcInProfile.bottom;
			}
			bChangeState=TRUE;
			break;
		}
		case 7:
		{
			if(m_nProfileType==RECT_PROFILE)
			{
				m_ptOldPoint.x=m_rcOutProfile.left;
				m_ptOldPoint.y=m_rcOutProfile.CenterPoint().y;
			}
			else
			{
				m_ptOldPoint.x=m_rcInProfile.left;
				m_ptOldPoint.y=m_rcInProfile.CenterPoint().y;
			}
			bChangeState=TRUE;
			break;
		}
		case 100:
		{
			m_ptOldPoint=point;
			bChangeState=TRUE;
			break;
		}
		default:
			bChangeState=FALSE;
			break;
	}
	SetChangePointState(bChangeState);
	return m_nHitTest;
}

//****************End changing point coordination operation**************
//****************It's  invoked usually in LButtonUp function************
void CTracker::EndChangePoint(CPoint point)
{
	SetChangePointState(FALSE);
	m_ptOldPoint.x=point.x;
	m_ptOldPoint.y=point.y;
	HitTest(point);
	SetCursor(NULL,point);
	SetOldRectDefaultValue();
	m_nChangeBit=0;
}

//*******Calculate End Point Coordination in Arc*****************************************
void CTracker::CalculateArcEndPoint()
{
	m_ptArcEndPoint[0].x=m_ptArcCentre.x+(long)(m_nInRadius*cos(ArcAngle(m_fStartAngle)));
	m_ptArcEndPoint[0].y=m_ptArcCentre.y-(long)(m_nInRadius*sin(ArcAngle(m_fStartAngle)));
	m_ptArcEndPoint[1].x=m_ptArcCentre.x+(long)(m_nOutRadius*cos(ArcAngle(m_fStartAngle)));
	m_ptArcEndPoint[1].y=m_ptArcCentre.y-(long)(m_nOutRadius*sin(ArcAngle(m_fStartAngle)));
	
	float fTemp=m_fStartAngle+m_fSweepAngle;
	m_ptArcEndPoint[2].x=m_ptArcCentre.x+(long)(m_nInRadius*cos(ArcAngle(fTemp)));
	m_ptArcEndPoint[2].y=m_ptArcCentre.y-(long)(m_nInRadius*sin(ArcAngle(fTemp)));
	m_ptArcEndPoint[3].x=m_ptArcCentre.x+(long)(m_nOutRadius*cos(ArcAngle(fTemp)));
	m_ptArcEndPoint[3].y=m_ptArcCentre.y-(long)(m_nOutRadius*sin(ArcAngle(fTemp)));
}

//***************Confirm if the point is in range of Arc(not including arc)*******************
BOOL CTracker::IsInArcRange(CPoint point,BOOL bIsOuter)
{
	BOOL bIsInRange=FALSE;
	int nDistance=0;
	float fAngle=0.0;
	float fTmpAngleStart=0.0;
	float fTmpAngleEnd=0.0;
	nDistance=(int)(sqrt(pow(m_ptArcCentre.x-point.x,(double)2)+pow(m_ptArcCentre.y-point.y,(double)2)));
	if(bIsOuter)
	{
		if(nDistance>(m_nOutRadius-1))
			return FALSE;
	}
	else
	{
		if(nDistance>(m_nInRadius-1))
			return FALSE;
	}
	fAngle=CalculatePointAngle(point,m_ptArcCentre);
	if(m_fStartAngle>=0)
	{
		if((m_fStartAngle+m_fSweepAngle)>=360.0)
		{
			fTmpAngleStart=(m_fStartAngle>=m_fSweepAngle)?m_fStartAngle:m_fSweepAngle;
			fTmpAngleEnd=m_fStartAngle+m_fSweepAngle-(float)360.0;
			if(((fAngle>=fTmpAngleStart)&&(fAngle<=360.0))||
				((fAngle>=0.0)&&(fAngle<=fTmpAngleEnd)))
				return TRUE;
		}
		else
		{
			if((fAngle>=m_fStartAngle)&&(fAngle<=(m_fStartAngle+m_fSweepAngle)))
				return TRUE;
		}
	}
	else
	{
		int nSel=0;
		fTmpAngleStart=(float)360.0+m_fStartAngle;
		if((m_fStartAngle+m_fSweepAngle)<=0)
		{
			fTmpAngleEnd=(float)360.0+m_fStartAngle+m_fSweepAngle;
			nSel=1;
		}
		else
		{
			fTmpAngleEnd=m_fStartAngle+m_fSweepAngle;
			nSel=2;
		}
		if(nSel==1)
		{
			if((fAngle>=fTmpAngleStart)&&(fAngle<=fTmpAngleEnd))
				return TRUE;
		}
		else if(nSel==2)
		{
			if(((fAngle>=fTmpAngleStart)&&(fAngle<(float)360.0))||((fAngle>=0.0)&&(fAngle<=fTmpAngleEnd)))
				return TRUE;
		}
		else{}
	}
	return FALSE;
}

//***************Set Arc Direction (Clockwise or counterclockwise)***************************
void CTracker::SetArcDirection(int nDirection)
{
	if((nDirection!=AD_COUNTERCLOCKWISE)&&(nDirection!=AD_CLOCKWISE))
		return;
	m_nArcDirection=AD_COUNTERCLOCKWISE;
}

int CTracker::GetArcDirection()
{
	return m_nArcDirection;
}

//***************Confirm if the point is on Arc(just only arc)*******************
BOOL CTracker::IsRightInArc(CPoint point,BOOL bIsOuter)
{
	BOOL bIsInRange=FALSE;
	int nDistance=0;
	float fAngle=0.0;
	float fDelta=0.0;
	float fTmpAngleStart=0.0;
	float fTmpAngleEnd=0.0;
	nDistance=(int)(sqrt(pow(m_ptArcCentre.x-point.x,(double)2)+pow(m_ptArcCentre.y-point.y,(double)2)));
	if(bIsOuter)
	{
		fDelta=fabs((float)nDistance-(float)m_nOutRadius);
	}
	else
	{
		fDelta=fabs((float)nDistance-(float)m_nInRadius);
	}
	if(fDelta>2.0)
		return FALSE;
	fAngle=CalculatePointAngle(point,m_ptArcCentre);
	if(m_fStartAngle>=0)
	{
		if((m_fStartAngle+m_fSweepAngle)>=360.0)
		{
			fTmpAngleStart=(m_fStartAngle>=m_fSweepAngle)?m_fStartAngle:m_fSweepAngle;
			fTmpAngleEnd=m_fStartAngle+m_fSweepAngle-(float)360.0;
			if(((fAngle>=fTmpAngleStart)&&(fAngle<=360.0))||
				((fAngle>=0.0)&&(fAngle<=fTmpAngleEnd)))
				return TRUE;
		}
		else
		{
			if((fAngle>=m_fStartAngle)&&(fAngle<=(m_fStartAngle+m_fSweepAngle)))
				return TRUE;
		}
	}
	else
	{
		int nSel=0;
		fTmpAngleStart=(float)360.0+m_fStartAngle;
		if((m_fStartAngle+m_fSweepAngle)<=0)
		{
			fTmpAngleEnd=(float)360.0+m_fStartAngle+m_fSweepAngle;
			nSel=1;
		}
		else
		{
			fTmpAngleEnd=m_fStartAngle+m_fSweepAngle;
			nSel=2;
		}
		if(nSel==1)
		{
			if((fAngle>=fTmpAngleStart)&&(fAngle<=fTmpAngleEnd))
				return TRUE;
		}
		else if(nSel==2)
		{
			if(((fAngle>=fTmpAngleStart)&&(fAngle<360.0))||((fAngle>=0.0)&&(fAngle<=fTmpAngleEnd)))
				return TRUE;
		}
		else{}
	}
	return FALSE;	
}

//***************Calculate arc rotate angle***************************
float CTracker::CalculateRotateAngle(CPoint point,CPoint OldPoint)
{
	float fResultAngle;
	float fOldPointAngle=0.0;
	float fPointAngle=0.0;
	fPointAngle=CalculatePointAngle(point,m_ptArcCentre);
	fOldPointAngle=CalculatePointAngle(OldPoint,m_ptArcCentre);
	fResultAngle=fPointAngle-fOldPointAngle;
	return fResultAngle;
}

//*****************Calculate the angle of point***********************
float CTracker::CalculatePointAngle(CPoint point, CPoint ptOrigin)
{
	float fAngle=0.0;
	float fTmpAngle=0.0;
	int nXPointOffset=0;
	int nYPointOffset=0;
	nXPointOffset=point.x-ptOrigin.x;
	nYPointOffset=point.y-ptOrigin.y;
	if(nXPointOffset==0)
	{
		if(nYPointOffset>0)
			fAngle=270.0;
		else if(nYPointOffset<0)
			fAngle=90.0;
		else
			fAngle=0.0;
	}
	else
	{
		if(nYPointOffset==0)
		{
			if(nXPointOffset>0)
				fAngle=0.0;
			else
				fAngle=(float)180.0;
		}
		else
		{
			fTmpAngle=(float)(ArcRadian(atan(fabs((float)nYPointOffset)/fabs((float)nXPointOffset))));
			if(nXPointOffset>0)
			{
				if(nYPointOffset<0)
					fAngle=fTmpAngle;
				else
					fAngle=(float)360.0-fTmpAngle;
			}
			else
			{
				if(nYPointOffset<0)
				{
					fAngle=(float)180.0-fTmpAngle;
				}
				else
				{
					fAngle=(float)180.0+fTmpAngle;
				}
			}	
		}
	}
	return fAngle;
}

//****************Verify the range of Start Angle.*******************************
void CTracker::VerifyStartAngle()
{
	float fTmpAngle=0.0;
	int i=0;
	BOOL bIsContinue=TRUE;
	fTmpAngle=m_fStartAngle;
	if(m_fStartAngle>=360.0)
	{
		do
		{
			fTmpAngle-=(float)360.0;
			if(fTmpAngle<360.0)
				bIsContinue=FALSE;	
		}while(bIsContinue==TRUE);
		m_fStartAngle=fTmpAngle;
	}
	else if((m_fStartAngle<360.0)&&(m_fStartAngle>=0.0))
	{
		m_fStartAngle=fTmpAngle;
	}
	else
	{
		if(m_fStartAngle<=-360.0)
		{
			do
			{
				fTmpAngle+=(float)360.0;
				if(fTmpAngle>-360.0)
					bIsContinue=FALSE;	
			}while(bIsContinue==TRUE);
		}
		m_fStartAngle=fTmpAngle;
	}
}

//*******************Retrieve the coordination of Rectangle********************
//*******************Return 0 if Success,Return -1 if failure******************
int CTracker::GetRectangleRect(CRect &rc,bool bInner)
{
	if(m_nProfileType==RECT_PROFILE)
	{
		rc.CopyRect(&m_rcOutProfile);
		return 0;
	}
	else if(m_nProfileType==CIRCLE_PROFILE)
	{
		if(bInner)
		{
			rc.CopyRect(&m_rcInProfile);
		}
		else
		{
			rc.CopyRect(&m_rcOutProfile);
		}
		return 0;
	}
	else
	{
	}
	return -1;
}

int  CTracker::GetRectangleRect(RECT& rc,bool bInner)
{
	if(m_nProfileType==RECT_PROFILE)
	{
		rc.left=m_rcOutProfile.left;
		rc.top=m_rcOutProfile.top;
		rc.right=m_rcOutProfile.right;
		rc.bottom=m_rcOutProfile.bottom;
		return 0;
	}
	else if(m_nProfileType==CIRCLE_PROFILE)
	{
		if(bInner)
		{
			rc.left=m_rcInProfile.left;
			rc.top=m_rcInProfile.top;
			rc.right=m_rcInProfile.right;
			rc.bottom=m_rcInProfile.bottom;
		}
		else
		{
			rc.left=m_rcOutProfile.left;
			rc.top=m_rcOutProfile.top;
			rc.right=m_rcOutProfile.right;
			rc.bottom=m_rcOutProfile.bottom;
		}
		return 0;
	}
	else
	{
	}
	return -1;
}

//*******************Retrieve the height of Rectangle********************
//*******************Return 0 if Success,Return -1 if failure******************
int CTracker::GetRectangleHeight()
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	return m_rcOutProfile.Height();
}

//*******************Retrieve the width of Rectangle********************
//*******************Return 0 if Success,Return -1 if failure******************
int CTracker::GetRectangleWidth()
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	return m_rcOutProfile.Width();
}

//*******************Retrieve the coordination of Rectangle Centre point***************
//*******************Return 0 if Success,Return -1 if failure******************
int CTracker::GetRectangleCentre(CPoint& pt)
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	pt=m_rcOutProfile.CenterPoint();
	return 0;
}

//*******************Retrieve the coordination of Rectangle Left-Bottom corner***************
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetRectangleBomLeft(CPoint& pt)
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	pt.x=m_rcOutProfile.left;
	pt.y=m_rcOutProfile.bottom;
	return 0;
}

//*******************Retrieve the coordination of Rectangle Right-Bottom corner*************
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetRectangleBomRight(CPoint& pt)
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	pt.x=m_rcOutProfile.right;
	pt.y=m_rcOutProfile.bottom;
	return 0;
}

//*******************Retrieve the coordination of Rectangle Right-Top corner***************
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetRectangleTopRight(CPoint& pt)
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	pt.x=m_rcOutProfile.right;
	pt.y=m_rcOutProfile.top;
	return 0;
}

//*******************Retrieve the coordination of Rectangle Left-Top corner***************
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetRectangleTopLeft(CPoint& pt)
{
	if(m_nProfileType!=RECT_PROFILE)
		return -1;
	pt.x=m_rcOutProfile.left;
	pt.y=m_rcOutProfile.top;
	return 0;
}

//*******************Retrieve the radius of Outer Circle*******************************
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetOutCircleRadius()
{
	if(m_nProfileType!=CIRCLE_PROFILE)
		return 0;
	m_nOutRadius=m_rcOutProfile.Width()/2;
	return m_nOutRadius;
}

int CTracker::GetInCircleRadius()
{
	if(m_nProfileType!=CIRCLE_PROFILE)
		return 0;
	m_nInRadius=m_rcInProfile.Width()/2;
	return m_nInRadius;
}
//*************Retrieve the coordination of Circle Centre(including inner and outer)*****
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetCircleCentre(CPoint& pt)
{
	if(m_nProfileType!=CIRCLE_PROFILE)
		return -1;
	pt=m_rcOutProfile.CenterPoint();
	return 0;
}

//*************Retrieve the coordination of Arc Centre(including inner and outer)*****
//*******************Return 0 if Success,Return -1 if failure**************************
int CTracker::GetArcCentre(CPoint& pt)
{
	if(m_nProfileType!=ARC_PROFILE)
		return -1;
	pt.x=m_ptArcCentre.x;
	pt.y=m_ptArcCentre.y;
	return 0;
}

//*************Retrieve the radius of Outer Arc************************************** 
//*******************Return 0 if Success,Return -1 if failure************************
int CTracker::GetOutArcRadius()
{
	if(m_nProfileType!=ARC_PROFILE)
		return -1;
	return m_nOutRadius;
}

//*************Retrieve the radius of Inner Arc************************************** 
//*******************Return 0 if Success,Return -1 if failure************************
int CTracker::GetInArcRadius()
{
	if(m_nProfileType!=ARC_PROFILE)
		return -1;
	return m_nInRadius;
}

//*************Retrieve the type of objection************************************* 
int  CTracker::GetProfileType()
{
	return m_nProfileType;
}

int CTracker::SetProfileType(int nNewType)
{
	if((nNewType!=RECT_PROFILE)&&(nNewType!=CIRCLE_PROFILE)&&(nNewType!=ARC_PROFILE))
		return -1;
	int nOldType=m_nProfileType;
	m_nProfileType=nNewType;
	CalculateTraceRect();
	if(m_nProfileType==RECT_PROFILE)
		m_nRectState=255;
	else
		m_nRectState=255;
	return nOldType;
}

void CTracker::SetProfileNewValue(int nX1,int nY1,int nX2,int nY2)
{
	CRect rc;
	if(m_nProfileType==RECT_PROFILE)
	{
		m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
	}
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_bDrawCentre=TRUE;
		m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
		int nWidth=(int)(m_rcOutProfile.Width()*m_dInnerRate);
		m_rcInProfile.SetRect(nX1+nWidth,nY1+nWidth,nX2-nWidth,nY2-nWidth);
	}
	m_ptCentre=m_rcOutProfile.CenterPoint();
	if(m_nProfileType==ARC_PROFILE)
	{
		m_ptArcCentre.x=nX1;
		m_ptArcCentre.y=nY1;
		m_nOutRadius=nY2;
		m_nInRadius=nX2;
		m_fSweepAngle=60.0;
		m_fStartAngle=0.0;
		m_nArcDirection=AD_COUNTERCLOCKWISE;
		CalculateArcEndPoint();
	}
	else
	{
		m_ptArcCentre.x=0;
		m_ptArcCentre.y=0;
		m_nOutRadius=0;
		m_nInRadius=0;
		m_fSweepAngle=0.0;
		m_fStartAngle=0.0;
		for(int i=0;i<4;i++)
		{
			m_ptArcEndPoint[i].x=0;
			m_ptArcEndPoint[i].y=0;
		}
	}
	CalculateTraceRect();
}

void CTracker::SetProfileNewValue(CRect rcProfile)
{
	CRect rc;
	int nX1,nY1,nX2,nY2;
	nX1=rcProfile.left;
	nY1=rcProfile.top;
	nX2=rcProfile.right;
	nY2=rcProfile.bottom;
	if(m_nProfileType==RECT_PROFILE)
	{
		m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
	}
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_bDrawCentre=TRUE;
		m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
		int nWidth=(int)(m_rcOutProfile.Width()*m_dInnerRate);
		m_rcInProfile.SetRect(nX1+nWidth,nY1+nWidth,nX2-nWidth,nY2-nWidth);
	}
	m_ptCentre=m_rcOutProfile.CenterPoint();
	if(m_nProfileType==ARC_PROFILE)
	{
		m_ptArcCentre.x=nX1;
		m_ptArcCentre.y=nY1;
		m_nOutRadius=nY2;
		m_nInRadius=nX2;
		m_fSweepAngle=60.0;
		m_fStartAngle=0.0;
		m_nArcDirection=AD_COUNTERCLOCKWISE;
		CalculateArcEndPoint();
	}
	else
	{
		m_ptArcCentre.x=0;
		m_ptArcCentre.y=0;
		m_nOutRadius=0;
		m_nInRadius=0;
		m_fSweepAngle=0.0;
		m_fStartAngle=0.0;
		for(int i=0;i<4;i++)
		{
			m_ptArcEndPoint[i].x=0;
			m_ptArcEndPoint[i].y=0;
		}
	}
	CalculateTraceRect();
}

void CTracker::SetCircleProfile(int nX1,int nY1,int nX2,int nY2,bool bInner)
{
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_bDrawCentre=TRUE;
		if(bInner)
		{
			m_rcInProfile.SetRect(nX1,nY1,nX2,nY2);
			m_ptCentre=m_rcInProfile.CenterPoint();
		}
		else
		{
			m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
			m_ptCentre=m_rcOutProfile.CenterPoint();
		}
		
	}
	CalculateTraceRect();
}

void CTracker::SetCircleProfile(CRect rcIn,CRect rcOut)
{
	int nX1,nY1,nX2,nY2;
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_bDrawCentre=FALSE;
		nX1=rcIn.left;
		nY1=rcIn.top;
		nX2=rcIn.right;
		nY2=rcIn.bottom;
		m_rcInProfile.SetRect(nX1,nY1,nX2,nY2);
		nX1=rcOut.left;
		nY1=rcOut.top;
		nX2=rcOut.right;
		nY2=rcOut.bottom;
		m_rcOutProfile.SetRect(nX1,nY1,nX2,nY2);
		m_ptCentre=m_rcInProfile.CenterPoint();	
	}
	CalculateTraceRect();
}

int CTracker::GetPointDirection()
{
	int nDirection=-1;
	if(m_ptOldPoint.x>=m_ptArcCentre.x)
	{
		if(m_ptOldPoint.y<=m_ptArcCentre.y)
			nDirection=0;//Right-top
		else
			nDirection=1;//Right-bom
	}
	else
	{
		if(m_ptOldPoint.y<=m_ptArcCentre.y)
		{
			nDirection=2;//Left-top
		}
		else
		{
			nDirection=3;//Left-bom
		}
	}
	return nDirection;
}

void CTracker::ChangeRadius(int nDirection,int nXOffset, int nYOffset, int nOffset, int& nRadius)
{
	switch(nDirection)
	{
		case 0://Right-Top
		{
			if((nXOffset>=0)&&(nYOffset<=0))
				nRadius+=nOffset;
			else
				nRadius-=nOffset;
			break;
		}
		case 1://Right-Bom
		{
			if((nXOffset>=0)&&(nYOffset>=0))
				nRadius+=nOffset;
			else
				nRadius-=nOffset;
			break;
		}
		case 2://Left-Top
		{
			if((nXOffset<=0)&&(nYOffset<=0))
				nRadius+=nOffset;
			else
				nRadius-=nOffset;
			break;
		}
		case 3:
		{
			if((nXOffset<=0)&&(nYOffset>=0))
				nRadius+=nOffset;
			else
				nRadius-=nOffset;
			break;
		}
		default:
			break;
	}
}

//*************Retrieve the Sweep angle of  Arc************************************** 
float CTracker::GetArcSweepAngle()
{
	if(m_nProfileType!=ARC_PROFILE)
		return 0.0;
	return m_fSweepAngle;
}
	
//*************Retrieve the Start angle of  Arc************************************** 
float CTracker::GetArcStartAngle()
{
	if(m_nProfileType!=ARC_PROFILE)
		return 0.0;
	return m_fStartAngle;
}

void CTracker::DrawCenterCross(CDC* pDC,COLORREF clrPenColor)
{
	CPen newpen;
	newpen.CreatePen(PS_SOLID,1,clrPenColor);
	CPen* oldpen=pDC->SelectObject(&newpen);
	m_ptCentre=m_rcOutProfile.CenterPoint();
	pDC->MoveTo(m_ptCentre.x-5,m_ptCentre.y);
	pDC->LineTo(m_ptCentre.x+5,m_ptCentre.y);
	pDC->MoveTo(m_ptCentre.x,m_ptCentre.y-5);
	pDC->LineTo(m_ptCentre.x,m_ptCentre.y+5);
	pDC->SelectObject(oldpen);
}

int CTracker::GetCircleDiameter(bool bOuter)
{
	if(bOuter)
	{
		m_nOutRadius=m_rcOutProfile.Width()/2;
		return m_nOutRadius;
	}
	else
	{
		m_nInRadius=m_rcInProfile.Width()/2;
		return m_nInRadius;
	}
}

void CTracker::SaveTempFloatCircleValue(double dRadius, double dCenterX, double dCenterY)
{
	int x1,x2,y1,y2;
	m_dSaveRadius=dRadius;
	m_dSaveCircleX=dCenterX;
	m_dSaveCircleY=dCenterY;
	x1=(int)(dCenterX-dRadius);
	y1=(int)(dCenterY-dRadius);
	x2=(int)(dCenterX+dRadius);
	y2=(int)(dCenterY+dRadius);
	SetProfileNewValue(x1,y1,x2,y2);
}

void CTracker::SetGrid(int nRows,int nColumns)
{
	if((nRows<=0)||(nColumns<=0))
		return;
	if((nRows<=1)&&(nColumns<=1))
		return;
	m_nGridRows=nRows;
	m_nGridColumns=nColumns;
}

int  CTracker::GetGridColumns()
{
	return m_nGridColumns;
}

int  CTracker::GetGridRows()
{
	return m_nGridRows;
}

void CTracker::DrawGrid(CDC* pDC,COLORREF clrPenColor)
{
	if((m_nGridColumns<=0)||(m_nGridRows<=0)||(pDC==NULL))
		return;
	int nXPos1,nYPos1;
	int nXPos2,nYPos2;
	CPen newpen;
	newpen.CreatePen(PS_SOLID,1,clrPenColor);
	CPen* oldpen=pDC->SelectObject(&newpen);
	int nWidth=m_rcOutProfile.Width()/m_nGridColumns;
	int nHeight=m_rcOutProfile.Height()/m_nGridRows;
	//**************Draw Rectangle**********************
	nXPos1=m_rcOutProfile.left+1;
	nYPos1=m_rcOutProfile.top+1;
	nXPos2=m_rcOutProfile.right-1;
	nYPos2=m_rcOutProfile.bottom-1;
	pDC->MoveTo(nXPos1,nYPos1);
	pDC->LineTo(nXPos2,nYPos1);
	pDC->LineTo(nXPos2,nYPos2);
	pDC->LineTo(nXPos1,nYPos2);
	pDC->LineTo(nXPos1,nYPos1);
	//**************Draw Vertical Line******************
	
	for(int i=1;i<m_nGridColumns;i++)
	{
		nXPos1=m_rcOutProfile.left+i*nWidth;
		nYPos1=m_rcOutProfile.top+1;
		nXPos2=m_rcOutProfile.left+i*nWidth;
		nYPos2=m_rcOutProfile.bottom-1;
		pDC->MoveTo(nXPos1,nYPos1);
		pDC->LineTo(nXPos2,nYPos2);
	}

	for(int j=1;j<m_nGridRows;j++)
	{
		nXPos1=m_rcOutProfile.left+1;
		nYPos1=m_rcOutProfile.top+j*nHeight;
		nXPos2=m_rcOutProfile.right-1;
		nYPos2=m_rcOutProfile.top+j*nHeight;
		pDC->MoveTo(nXPos1,nYPos1);
		pDC->LineTo(nXPos2,nYPos2);
	}
	pDC->SelectObject(oldpen);
}

void CTracker::SetRectState(int nState)
{
	if((nState<0)||(nState>255))
		return;
	m_nRectState=nState;
}

void CTracker::DrawRectCross(CDC* pDC,COLORREF clrPenColor)
{
	CPoint ptCentre;
	CPen newpen;
	newpen.CreatePen(PS_SOLID,1,clrPenColor);
	CPen* oldpen=pDC->SelectObject(&newpen);
	ptCentre=m_rcOutProfile.CenterPoint();
	pDC->MoveTo(ptCentre.x-10,ptCentre.y);
	pDC->LineTo(ptCentre.x+10,ptCentre.y);
	pDC->MoveTo(ptCentre.x,ptCentre.y-10);
	pDC->LineTo(ptCentre.x,ptCentre.y+10);
	pDC->SelectObject(oldpen);
}

void CTracker::DrawGridCentre(CDC* pDC,COLORREF clrPenColor)
{
	CPoint ptCentre;
	CPen newpen;
	newpen.CreatePen(PS_SOLID,1,clrPenColor);
	CPen* oldpen=pDC->SelectObject(&newpen);
	for(int i=1;i<=m_nGridRows;i++)
	{
		for(int j=1;j<=m_nGridColumns;j++)
		{
			ptCentre=GetGridCentre(i,j);
			pDC->MoveTo(ptCentre.x-4,ptCentre.y);
			pDC->LineTo(ptCentre.x+4,ptCentre.y);
			pDC->MoveTo(ptCentre.x,ptCentre.y-4);
			pDC->LineTo(ptCentre.x,ptCentre.y+4);
		}
	}
	pDC->SelectObject(oldpen);
}

CPoint CTracker::GetGridCentre(int nRows,int nColumns)
{
	CRect rc;
	int nWidth=m_rcOutProfile.Width()/m_nGridColumns;
	int nHeight=m_rcOutProfile.Height()/m_nGridRows;
	rc.left=m_rcOutProfile.left+(nColumns-1)*nWidth;
	rc.top=m_rcOutProfile.top+(nRows-1)*nHeight;
	rc.right=rc.left+nWidth;
	rc.bottom=rc.top+nHeight;
	return rc.CenterPoint();
}

void CTracker::SetInOutRate(double dRate)
{
	int nX1,nY1,nX2,nY2;
	CPoint ptPoint1,ptPoint2;
	m_dInnerRate=dRate;
	int nWidth=(int)(m_rcOutProfile.Width()*m_dInnerRate);
	ptPoint1=m_rcOutProfile.TopLeft();
	ptPoint2=m_rcOutProfile.BottomRight();
	nX1=ptPoint1.x+(m_rcOutProfile.Width()-nWidth)/2;
	nY1=ptPoint1.y+(m_rcOutProfile.Width()-nWidth)/2;
	nX2=ptPoint2.x-(m_rcOutProfile.Width()-nWidth)/2;
	nY2=ptPoint2.y-(m_rcOutProfile.Width()-nWidth)/2;
	m_rcInProfile.SetRect(nX1,nY1,nX2,nY2);
}

int  CTracker::GetGridRectByIndex(CRect& rc,int nRows,int nColumns)
{
	if((nRows<1)||(nColumns<1)||(nRows>m_nGridRows)||(nColumns>m_nGridColumns))
		return -1;
	int nWidth=m_rcOutProfile.Width()/m_nGridColumns;
	int nHeight=m_rcOutProfile.Height()/m_nGridRows;
	rc.left=m_rcOutProfile.left+(nColumns-1)*nWidth;
	rc.top=m_rcOutProfile.top+(nRows-1)*nHeight;
	rc.right=rc.left+nWidth;
	rc.bottom=rc.top+nHeight;
	return 0;
}

void CTracker::GetGrid(int& nRows,int& nColumns)
{
	nRows=m_nGridRows;
	nColumns=m_nGridColumns;
}

void CTracker::ExpandToPoint(CPoint point)
{
	if(!m_bEnableChange)
		return;
	double nXOffset=0;
	double nYOffset=0;
	int nLenOffset=0;
	CPoint ptTmpPoint;
	nXOffset=point.x-m_ptOldPoint.x;
	nYOffset=point.y-m_ptOldPoint.y;
	nLenOffset=(int)(sqrt(pow(nXOffset,2)+pow(nYOffset,2)));
	nLenOffset=(int)(nLenOffset*0.707);
	ptTmpPoint.x=m_ptOldPoint.x;
	ptTmpPoint.y=m_ptOldPoint.y;
	m_ptOldPoint.x=point.x;
	m_ptOldPoint.y=point.y;
	if(nYOffset>0)
		nLenOffset=-1*nLenOffset;
	if((nYOffset==0)&&(nXOffset<0))
		nLenOffset=-1*nLenOffset;
	if(m_nProfileType==CIRCLE_PROFILE)
	{
		m_rcOutProfile.InflateRect(nLenOffset,nLenOffset);
		m_rcInProfile.InflateRect(nLenOffset,nLenOffset);
		//if((m_rcOutProfile.Width()<=m_rcInProfile.Width())||(m_rcOutProfile.Height()<=m_rcInProfile.Height()))
		if((m_rcInProfile.Width()<=2)||(m_rcInProfile.Height()<=2))
		{
			m_rcOutProfile.DeflateRect(nLenOffset,nLenOffset);
			m_rcInProfile.DeflateRect(nLenOffset,nLenOffset);
		}
	}
}

void CTracker::EnableDrawCentreCross(bool bEnable)
{
	m_bEnableCross=bEnable;
}

BOOL CTracker::IsOuterOutofRange()
{
	BOOL bOutofRange=FALSE;
//	if((m_rcOutProfile.left<2)||(m_rcOutProfile.right>638)||(m_rcOutProfile.top<2)||(m_rcOutProfile.bottom>478))
	if ((m_rcOutProfile.left<m_rcArea.left) || (m_rcOutProfile.right>m_rcArea.right) || (m_rcOutProfile.top<m_rcArea.top) || (m_rcOutProfile.bottom>m_rcArea.bottom))
			bOutofRange=TRUE;
	return bOutofRange;
}

void CTracker::SetAreaRect(RECT& rc)
{
	if (m_rcOutProfile.left < m_rcArea.left)
		m_rcOutProfile.left = m_rcArea.left + 10;
	if (m_rcOutProfile.top < m_rcArea.top)
		m_rcOutProfile.top = m_rcArea.top + 10;
	if (m_rcOutProfile.right > m_rcArea.right)
		m_rcOutProfile.right = m_rcArea.right - 10;
	if (m_rcOutProfile.bottom > m_rcArea.bottom)
		m_rcOutProfile.bottom = m_rcArea.bottom - 10;
	m_rcArea = rc;
}
