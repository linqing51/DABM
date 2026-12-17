#pragma once
template<class T>
class CRotatedRectT :public stRotatedRect<T>
{
public:
	CRotatedRectT();
	~CRotatedRectT();
	// from left, top, width, and height
	CRotatedRectT(
		_In_ T l,
		_In_ T t,
		_In_ T w,
		_In_ T h,
		_In_ T a=0
		) ;

	CRotatedRectT(const stPointT<T>& center, const stSizeT<T>& size, float angle=0);
	CRotatedRectT(const CRect& box, float angle=0);
	stRotatedRect<T> copy_stRotatedRect();
	template<class T2>
	CRotatedRectT& CreateFromRectangle(CRectangleT<T2>*);
	template<class T2>
	stPointT<T2> GetVertex(BYTE nIndex);
	template<class T2>
	void GetVertex(vector<stPointT<T2>>& vt);
	template<class T2>
	void GetVertex(vector<T2>& vt);
	CRect BoundingRect() ; //返回包含旋转矩形的最小矩形
	CRect Transform();    //!转换到旧式的结构

	// retrieves the width
	T Width() const { return rc_size.cx; };
	// returns the height
	T Height() const { return rc_size.cy; };
	// returns the size
	stSizeT<T> Size() const { return rc_size; };
	// the geometric center point of the rectangle
	stPointT<T> CenterPoint() const { return rc_center; };

	template<class T2>
	// returns TRUE if point is within rectangle
	BOOL PtInRect(_In_ stPointT<T2> point) const;
	template<class T2>
	// returns TRUE if point x y is within rectangle
	BOOL PtInRect(_In_ T2 x, _In_ T2 y) const;
	// returns TRUE if rectangle has no area
	BOOL IsRectEmpty() const {	return rc_size.cx < ZERO_FL || rc_size.cy < ZERO_FL;};
	// returns TRUE if rectangle is at (0,0) and has no area
	BOOL IsRectNull() const {	return (rc_size.cx < ZERO_FL || rc_size.cy < ZERO_FL) && (abs(rc_center.x)<ZERO_FL) && (abs(rc_center.y)<ZERO_FL);};

	// Operations

	// set rectangle from left, top, right, and bottom
	template<class T2>
	void SetRect(const stPointT<T2>& center, const stSizeT<T2>& size, float angle = 0) ;
	template<class T2>
	void SetRect(const stRotatedRect<T2>& rr);
	void SetRect(const CRect& box, float angle = 0);
	// empty the rectangle
	void SetRectEmpty() { rc_size.cx = 0; rc_size.cy=0; };

	// translate the rectangle by moving its top and left
	template<class T2>
	void OffsetRect(
		_In_ T2 x,
		_In_ T2 y) ;

	// absolute position of rectangle
	template<class T2>
	void MoveToY(_In_ T2 y) ;
	template<class T2>
	void MoveToX(_In_ T2 x) ;
	template<class T2>
	void MoveToXY(
		_In_ T2 x,
		_In_ T2 y) ;
	template<class T2>
	void MoveToXY(_In_ stPointT<T2> point) ;

	// Additional Operations
	void operator=(_In_ const RECT& srcRect) ;
	BOOL operator==(_In_ const RECT& rect) const ;
	BOOL operator!=(_In_ const RECT& rect) const ;
	virtual void Draw(CDC* pDC);

};

template<class T>
void CRotatedRectT<T>::Draw(CDC* pDC)
{
	if (rc_size.cx < ZERO_FL || rc_size.cy < ZERO_FL)
		return;
	vector<POINT> pt;
	GetVertex(pt);
	if (pt.size())
	{
		pDC->MoveTo(pt.at(0));
		pDC->LineTo(pt.at(1));
		pDC->LineTo(pt.at(2));
		pDC->LineTo(pt.at(3));
		pDC->LineTo(pt.at(0));
	}

}
