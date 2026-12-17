
#pragma once
#include "flags.h"

// #include<cstdlib>
// #include<cmath>
#include<algorithm>
// 
// #include<cstdio>
#ifndef _VTYPEDEF_H_
#define _VTYPEDEF_H_
#define RGB2COLORREF(rgb)       RGB(  GetBValue(rgb),GetGValue(rgb),GetRValue(rgb) )

#ifndef ZERO_FL
#define ZERO_FL			0.000001f
#endif
const double	VLPI = 3.1415926535897932384626433832795028841971;
const double	VLSQR2 = 1.4142135623730950488016887242097;
const double	VLINVSQR2 = 0.70710678118654752440084436210485;
const double	VLGOLDEN = 0.61803398874989484820458683436564;
const double	VLGOLDENC = 1 - VLGOLDEN;
const double	RADIAN = 180.0 / VLPI;
const double	ARADIAN = VLPI / 180.0;

#define ArcAngle(x) (ARADIAN*x)
#define ArcRadian(x) (x*RADIAN)

enum DRAW_LAYER {
	BASIC_INFO_LAYER = 0, ASSISANT_INFO_LAYER, MATCH_INFO_LAYER, CALCULATED_INFO_LAYER, LINE_DETECT_INFO_LAYER, SHAPE_DETECT_INFO_LAYER,
	OBJ_INFO_LAYER, MEASURE_INFO_LAYER, SEARCH_RC_TEMPLATE, RC_TEMPLATE, SEARCH_RC_LINE, CODEFIND_LAYER, LAST_LAYER, USER_LAYER
};
enum VISION_STS { 
	NORMAL = 0, VISION_PROCESSING, VISION_POS_FAIL, VISION_POS_OK, VISION_CLASSIFY_FAIL, VISION_CLASSIFY_OK, VISION_STOP, VISION_ERROR
};//

enum UI_COLOR
{
	AliceBlue = 0xFFF8F0,
    DarkRed = 0x00008B,
	DarkCyan = 0x8B8B00,//
	DarkGoldenrod = 0x0B86B8,
	DarkGray = 0xA9A9A9,
	DarkGreen = 0x006400,
	DarkOliveGreen = 0x2F6B55,
	DarkOrange = 0x008CFF,
	DarkBlue = 0x8B0000,
	DarkSeaGreen = 0x8FBC8F,
	DarkSlateBlue = 0x8B3D48,
	DarkSlateGray = 0x4F4F2F,
	DeepPink = 0x9314FF,
	DeepSkyBlue = 0xFFBF00,
	FloralWhite = 0xF0FAFF,
	ForestGreen = 0x228B22,
	GhostWhite = 0xFFF8F8,
	Gold = 0x00D7FF,
	Goldenrod = 0x20A5DA,
	Gray = 0x808080,
	Green = 0x008000,
	GreenYellow = 0x2FFFAD,
	LawnGreen = 0x00FC7C,
	LightBlue = 0xE6D8AD,
	LightGoldenrodYellow = 0xD2FAFA,
	LightGreen = 0x90EE90,
	LightGray = 0xD3D3D3,
	LightPink = 0xC1B6FF,
	LightSeaGreen = 0xAAB220,
	LightSkyBlue = 0xFACE87,
	LightSlateGray = 0x998877,
	LightSteelBlue = 0xDEC4B0,
	LightYellow = 0xE0FFFF,
	MediumSlateBlue = 0xEE687B,
	MistyRose = 0xE1E4FF,
	Orange = 0x00A5FF,
	OrangeRed = 0x0045FF,
	Pink = 0xCBC0FF,
	PowderBlue = 0xE6E0B0,
	Purple = 0x800080,
	Red = 0x0000FF,
	RosyBrown = 0x8F8FBC,
	RoyalBlue = 0xE16941,
	SaddleBrown = 0x13458B,
	SandyBrown = 0x60A4F4,
	SeaGreen = 0x578B2E,
	Silver = 0xC0C0C0,
	SkyBlue = 0xEBCE87,
	SlateBlue = 0xCD5A6A,
	SlateGray = 0x908070,
	Snow = 0xFAFAFF,
	SpringGreen = 0x7FFF00,
	SteelBlue = 0xB48246,
	Tomato = 0x4763FF,
	Violet = 0xEE82EE,
	Wheat = 0xB3DEF5,
	White = 0xFFFFFF,
	WhiteSmoke = 0xF5F5F5,
	Yellow = 0x00FFFF,
	YellowGreen = 0x9ACD32,
};

typedef  struct Image_struct {
	BYTE*			pBufAddr;
	USHORT          nWidth;                                 ///< [OUT] \~chinese 图像宽                 \~english Image Width
	USHORT	        nHeight;                                ///< [OUT] \~chinese 图像高                 \~english Image Height
	UINT			enPixelType;                            ///< [OUT] \~chinese 像素格式               \~english Pixel Type
	UINT            nFrameLen;                              ///< [OUT] \~chinese 帧的长度               \~english The Length of Frame

	UINT            nFrameNum;                              ///< [OUT] \~chinese 帧号                   \~english Frame Number
	UINT            nTriggerIndex;                          ///< [OUT] \~chinese 触发计数               \~english Trigger Counting
	USHORT            nInput;                                 ///< [OUT] \~chinese 输入                   \~english Input
	USHORT            nOutput;                                ///< [OUT] \~chinese 输出                   \~english Output
	SYSTEMTIME		 stime;
}Image, *ImagePtr;

typedef std::shared_ptr<Image> ImageSharedPtr;

typedef struct _MY_SHARE_DATA_CONTENT_
{
	unsigned int        nUseFlag;                               ///<       \~chinese 使用标识
	unsigned int        nReserved;                               ///<       \~chinese 预留
	Image    stFrameInfo;                            ///< [OUT] \~chinese 图像信息               \~english information of the specific image
	void*      pChunkData;                                 ///< [OUT] \~chinese Chunk数据              \~english Chunk Data

}MY_SHARE_DATA_CONTENT;

/*
#ifndef ImagePtr
typedef   void*   ImagePtr;
#else
#pragma message (__FILE__ "[" STRING(__LINE__) "]: error ImagePtr Redefining!!")
#endif
*/
class IPoint
{
public:
	IPoint() {};
	virtual ~IPoint() {};
};
template<class T> struct stPointT {
	T x, y;
};
template<class T> struct stSizeT {
	T cx, cy;
};

class ILine
{
public:
	ILine() {};
	virtual ~ILine() {};
};
template<class T> struct stLineT {
	stPointT<T> start, end;
};


class ICircle
{
public:
	ICircle() {};
	virtual ~ICircle() {};
};
template<class T> struct stCircleT {
	stPointT<T> o;
	double r;
};

class IRect
{
public:
	IRect() {};
	virtual ~IRect() {};
};
template<class T> struct stRectT {
	stPointT<T> rc_center; //矩形的质心
	stSizeT<T> rc_size;
};
template<class T> struct stRotatedRect :public stRectT<T> {
	float rc_angle;  //旋转角度,当角度为0、90、180、270等时，矩形就成了一个直立的矩形
};

class IPolygon
{
public:
	IPolygon() {};
	virtual ~IPolygon() {};
};

using namespace std;
enum { MAXN = 1000 };
const double eps = 1e-8, inf = 1e50, Pi = acos(-1.0);
#if (_MSC_VER > 1800)  //vc2013
template <typename T> 
 inline constexpr int signum(T x, std::false_type is_signed) {
	 return T(0) < x;
 }
template <typename T> 
inline constexpr int signum(T x, std::true_type is_signed) {
	return (x < 0) ? -1 : (x > 0);
}

template <typename T> 
inline constexpr int signum(T x) {
	return signum(x, std::is_signed<T>());
}
#endif

#define sign(x) ((x)>eps?1:((x)<-eps?(-1):(0)))

template<class T> class CPointT :public IPoint,public stPointT<T>{
public:
// 	T x, y;
	CPointT() { x = 0; y = 0; };
	CPointT(T _x, T _y) {
		x = _x;
		y = _y;
	};
	CPointT& operator-(const stPointT ne) {
		x -= ne.x;
		y -= ne.y;
		return *this;
	};
	CPointT& operator+(const stPointT ne) {
		x += ne.x;
		y += ne.y;
		return *this;
	};
	CPointT& operator*(const T t){
		x*=t;
		y*=t;
		return *this;
	};
	CPointT& operator/(const T t){
		if (signum(t) == 0)exit(1);
		x /= t;
		y /=t;
		return *this;
	};
	CPointT& operator =(const stPointT<T> &other) {
		x = other.x;
		y = other.y;
		return *this;
	};
	// 重载小于运算符（ < ）
	bool operator <(const CPointT &d)
	{
		T a = d.x*d.x+ d.y*d.y;
		T b = x*x + y*y;
		if (abs(b-a)<ZERO_FL)
		{
			if ((d.x - x)>ZERO_FL)
				return true;
			else if (abs(x - d.x)<ZERO_FL)
				return (d.y- y)>ZERO_FL ;
			return false;
		}
		return b < a;
	};
	// 重载小于运算符（ == ）
	bool operator ==(const CPointT &d)
	{
		return (abs(x - d.x)<ZERO_FL) && (abs(y - d.y)<ZERO_FL);
	};
	// 重载小于运算符（ != ）
	bool operator !=(const CPointT &d)
	{
		return (abs(x - d.x)>ZERO_FL) || (abs(y - d.y)>ZERO_FL);
	};
};

template<class T> class CSizeT :public IPoint ,public stSizeT<T>{
public:
	CSizeT() {};
	CSizeT(T _a, T _b) {
		cx = _a;
		cy= _b;
	};
	// 重载小于运算符（ == ）
	bool operator ==(const CSizeT &d)
	{
		return (abs(cx - d.cx) < ZERO_FL) && (abs(cy - d.cy) < ZERO_FL);
	};
	// 重载小于运算符（ != ）
	bool operator !=(const CSizeT &d)
	{
		return (abs(cx - d.cx) > ZERO_FL) || (abs(cy - d.cy) > ZERO_FL);
	};

};

template<class T> class CLineT :public ILine, public stLineT<T> {
public:
// 	CPointT<T> start, end;
	CLineT() {};
	CLineT(CPointT<T> _a, CPointT<T> _b) { start = _a; end = _b; };
};
struct CLine2 {
	double a, b, c;
	CLine2() {};
	CLine2(double _a, double _b, double _c) {
		a = _a;
		b = _b;
		c = _c;
	};
};
using LineFloat=CLineT<float> ;

template<class T> class CCircleT :public stCircleT<T> ,public ICircle{
public:
	CCircleT() {};
	CCircleT(CPointT<T> _o, double _r){
		o = _o;
		r = _r;
	};
};

template<class T> class CRectT:public stRectT<T>,public IRect{
public:
	CRectT() {
		rc_center = { 0,0 };
		rc_size = { 0,0 };
	};
	// from a point and size
	CRectT(_In_ CPointT<T> center_pt,_In_ CSizeT<T> size) {
		rc_center = center_pt;
		rc_size = size;
	};
	CRectT(T _l, T _t, T _r, T _b){
		rc_center.x = (_l+_r)*0.5;
		rc_center.y = (_t + _b)*0.5;
		rc_size.cx =  _r-_l ;
		rc_size.cy = _b-_t;
	};
	// from two points
	CRectT(
		_In_ CPointT<T> topLeft,
		_In_ CPointT<T> bottomRight) {
		rc_center.x = (topLeft.x + bottomRight.x)*0.5;
		rc_center.y = (topLeft.y + bottomRight.y)*0.5;
		rc_size.cx = bottomRight.x - topLeft.x;
		rc_size.cy = bottomRight.y - topLeft.y;
	};

};

template<class T> class CRectangleT {
public:
	CPointT<T> a, b, c, d;
	CRectangleT() {};
	CRectangleT(CPointT<T> _a, CPointT<T> _b, CPointT<T> _c, CPointT<T> _d) {
		a = _a;
		b = _b;
		c = _c;
		d = _d;
	};
};

template<class T> class CPolygonT{
public:
	vector<CPointT<T>> p;
	int n;
};
template <class T>
inline double xmult(stPointT<T> a, stPointT<T> b){
	return a.x*b.y - a.y*b.x;
}
template <class T>
inline double xmult(stPointT<T> o, stPointT<T> a, stPointT<T> b) {
	return (a.x - o.x)*(b.y - o.y) - (b.x - o.x)*(a.y - o.y);
}
inline double xmult(double x1, double y1, double x2, double y2) {
	return x1*y2 - x2*y1;
}
template <class T>
inline double dmult(stPointT<T> o, stPointT<T> a, stPointT<T> b) {
	return (a.x - o.x)*(b.x - o.x) + (a.y - o.y)*(b.y - o.y);
}
template <class T>
inline double dmult(stPointT<T> a, stPointT<T> b) {
	return a.x*b.x + a.y*b.y;
}
template <class T>
inline double lenth(stPointT<T> a){
	return sqrt(dmult(a, a));
}
template <class T>
inline double dist(CPointT<T> a, CPointT<T> b){
	return lenth(b - a);
}
template <class T>
inline double dist2(CPointT<T> a, CPointT<T> b){
	return dmult(b - a, b - a);
}
//直线一般式转两点式
template <class T>
CLineT<T> toline(double a, double b, double c) {
	if (sign(b) == 0)exit(1);
	CPointT<T> A(0, -c / b), B(-c / a, 0);
	return CLineT<T>(A, B);
}
//直线两点式转一般式
template <class T>
CLine2 toline2(CPointT<T> a, CPointT<T> b) {
	double A = b.y - a.y, B = a.x - b.x, C = -B*a.y - A*a.x;
	return CLine2(A, B, C);
}
//点p绕o逆时针旋转alpha
template <class T>
CPointT<T> rotate(CPointT<T> o, CPointT<T> p, double alpha) {
	CPointT<T> tp;
	p.x -= o.x;
	p.y -= o.y;
	tp.x = p.x*cos(alpha) - p.y*sin(alpha) + o.x;
	tp.y = p.y*cos(alpha) + p.x*sin(alpha) + o.y;
	return tp;
}
//向量u的倾斜角
template <class T>
double angle(CPointT<T> u) {
	return atan2(u.y, u.x);
}
//oe与os的夹角，夹角正负满足叉积
template <class T>
double angle(CPointT<T> o, CPointT<T> s, CPointT<T> e) {
	CPointT<T> os = s - o, oe = e - o;
	double bot = sqrt(dmult(os, os)*dmult(oe, oe));
	double top = dmult(os, oe);
	double cosfi = top / bot;
	if (cosfi >= 1.0) return 0;
	if (cosfi <= -1.0) return -Pi;
	double fi = acos(cosfi);
	if (xmult(o, s, e) > 0)return fi;
	else return -fi;
}
//p在l上的投影与l关系
template <class T>
double relation(CPointT<T> p, CLineT<T> l) {
	CLineT<T> tl(l.a, p);
	return dmult(tl.b - l.a, l.b - l.a) / dist2(l.a, l.b);
}
//p在l上的垂足
template <class T>
CPointT<T> perpendicular(CPointT<T> p, CLineT<T> l) {
	double r = relation(p, l);
	return l.a + ((l.b - l.a)*r);
}
//求点p到线段l的最短距离,并返回线段上距该点最近的点np
template <class T>
double dist_p_to_seg(CPointT<T> p, CLineT<T>  l, CPointT<T> &np) {
	double r = relation(p, l);
	if (r < 0) {
		np = l.a;
		return dist(p, l.a);
	}
	if (r > 1) {
		np = l.b;
		return dist(p, l.b);
	}
	np = perpendicular(p, l);
	return dist(p, np);
}
//求点p到直线l的最短距离
template <class T>
double dist_p_to_line(CPointT<T> p, CLineT<T> l) {
	return abs(xmult(p - l.a, l.b - l.a)) / dist(l.a, l.b);
}
//线段之间最短距离
template <class T>
inline double dist_seg_to_seg(CLineT<T> p, CLineT<T> q) {
	return min((min(dist_p_to_seg(p.a, q), dist_p_to_seg(p.b, q))), (min(dist_p_to_seg(q.a, p), dist_p_to_seg(q.b, p))));
}
//求矢量线段夹角的余弦
template <class T>
double cosine(CLineT<T> u, CLineT<T> v) {
	CPointT<T> pu = u.b - u.a, pv = v.b - v.a;
	return dmult(pu, pv) / sqrt(dmult(pu, pu)*dmult(pv, pv));
}
//求矢量的夹角的余弦
template <class T>
double cosine(CPointT<T> a, CPointT<T> b){
	return dmult(a, b) / sqrt(dmult(a, a)*dmult(b, b));
}
//求线段夹角
template <class T>
double lsangle(CLineT<T> u, CLineT<T> v) {
	CPointT<T> o(0, 0), a = u.b - u.a, b = v.b - v.a;
	return angle(o, a, b);
}
//求直线斜率
template <class T>
double slope(CLine2 l) {
	if (abs(l.a) < 1e-20)
		return 0;
	if (abs(l.b) < 1e-20)
		return inf;
	return -(l.a / l.b);
}
//直线倾斜角[0,Pi]
template <class T>
double alpha(CLine2 l) {
	if (abs(l.a) < eps)
		return 0;
	if (abs(l.b) < eps)
		return Pi / 2;
	double k = slope(l);
	if (k > 0)
		return atan(k);
	else
		return Pi + atan(k);
}
//点关于直线的对称点
template <class T>
CPointT<T> symmetry(CLine2 l, CPointT<T> p){
	CPointT<T> tp;
	tp.x = ((l.b*l.b - l.a*l.a)*p.x - 2 * l.a*l.b*p.y - 2 * l.a*l.c) / (l.a*l.a + l.b*l.b);
	tp.y = ((l.a*l.a - l.b*l.b)*p.y - 2 * l.a*l.b*p.x - 2 * l.b*l.c) / (l.a*l.a + l.b*l.b);
	return tp;
}
//判多边形是否逆时针
template <class T>
bool is_unclock(CPolygonT<T> pg) {
	int n = pg.n;
	pg.p[n] = pg.p[0];
	double area = 0;
	for (int i = 0; i < n; i++)
		area += xmult(pg.p[i].x, pg.p[i].y, pg.p[i + 1].x, pg.p[i + 1].y);
	return area > -eps;
}
//改变多边形时针顺序
template <class T>
void to_unclock(CPolygonT<T> &pg) {
	for (int i = 0, j = pg.n - 1; i < j; i++, j--)
		std::swap(pg.p[i], pg.p[j]);
}

//判定凸多边形,顶点按顺时针或逆时针给出,允许相邻边共线
template <class T>
int is_convex(CPointT<T> p[], int n) {
	int i, s[3] = { 1, 1, 1 };
	for (i = 0; i < n&&s[1] | s[2]; i++)
		s[(sign(xmult(p[(i + 1) % n], p[(i + 2) % n], p[i])) + 3) % 3] = 0;
	return s[1] | s[2];
}
//判定凸多边形,顶点按顺时针或逆时针给出,不允许相邻边共线
template <class T>
int is_convex_v2(CPointT<T> p[], int n) {
	int i, s[3] = { 1, 1, 1 };
	for (i = 0; i < n&&s[0] && s[1] | s[2]; i++)
		s[(sign(xmult(p[(i + 1) % n], p[(i + 2) % n], p[i])) + 3) % 3] = 0;
	return s[0] && s[1] | s[2];
}
//判点在凸多边形内或多边形边上,顶点按顺时针或逆时针给出
template <class T>
int inside_convex(CPointT<T> q, CPointT<T> p[], int n) {
	int i, s[3] = { 1, 1, 1 };
	for (i = 0; i < n&&s[1] | s[2]; i++)
		s[(sign(xmult(p[(i + 1) % n], q, p[i])) + 3) % 3] = 0;
	return s[1] | s[2];
}
//判点在凸多边形内,顶点按顺时针或逆时针给出,在多边形边上返回0
template <class T>
int inside_convex2(CPointT<T> q, CPointT<T> p[], int n) {
	int i, s[3] = { 1, 1, 1 };
	for (i = 0; i < n&&s[0] && s[1] | s[2]; i++)
		s[(sign(xmult(p[(i + 1) % n], q, p[i])) + 3) % 3] = 0;
	return s[0] && s[1] | s[2];
}
//判点在线段上
template <class T>
inline int p_on_seg(CPointT<T> a, CPointT<T> p1, CPointT<T> p2) {
	if (fabs(xmult(a, p1, p2)) <= eps && (a.x - p1.x)*(a.x - p2.x) < eps && (a.y - p1.y)*(a.y - p2.y) < eps)
		return 1;
	return 0;
}
//判点在线段端点左方
template <class T>
inline int p_on_segvex(CPointT<T> s, CPointT<T> p) {
	return fabs(p.y - s.y) < eps && (p.x <= s.x + eps);
}
//判线段相交 <=:不规范相交
template <class T>
inline int seg_inter(CLineT<T> s, CLineT<T> p) {
	double minx1 = min(s.a.x, s.b.x), maxx1 = max(s.a.x, s.b.x);
	double minx2 = min(p.a.x, p.b.x), maxx2 = max(p.a.x, p.b.x);
	double miny1 = min(s.a.y, s.b.y), maxy1 = max(s.a.y, s.b.y);
	double miny2 = min(p.a.y, p.b.y), maxy2 = max(p.a.y, p.b.y);
	if ((minx1 > maxx2 + eps) || (minx2 > maxx1 + eps) ||
		(miny1 > maxy2 + eps) || (miny2 > maxy1 + eps))
		return 0;
	else
		return sign(xmult(s.a, s.b, p.a)*xmult(s.a, s.b, p.b)) <= 0 &&
		sign(xmult(p.a, p.b, s.a)*xmult(p.a, p.b, s.b)) <= 0;
}
//判点在多边形内部
template <class T>
inline int p_in_polygon(CPointT<T> a, CPointT<T> p[], int n) {
	int count = 0;
	CLineT<T> s, ps;
	ps.a = a, ps.b = a;
	ps.b.x = inf;
	for (int i = 0; i < n; i++) {
		s.a = p[i];
		if (i + 1 < n)s.b = p[i + 1];
		else s.b = p[0];
		if (s.a.y > s.b.y)swap(s.a, s.b);
		if (p_on_seg(a, s.a, s.b))return 2;
		if ((fabs(s.a.y - s.b.y)>eps)) {
			if (p_on_segvex(s.b, a)) count++;
			else if (seg_inter(ps, s))count++;
		}
	}
	if (count % 2)return 1;
	return 0;
}
//多边形内部最长线段
template <class T>
double seg_max_len(CLineT<T> u, CPolygonT<T> &pg){
	vector<CPointT<T>> stk;
	double ans = 0.0, tmp = inf;
	pg.p[pg.n] = pg.p[0];
	int n = pg.n;
	for (int i = 0; i < n; i++){
		CLineT<T> v(pg.p[i], pg.p[i + 1]);
		int s1 = sign(xmult(u.a, u.b, v.a)), s2 = sign(xmult(u.a, u.b, v.b));
		if (s1*s2 <= 0 && (s1 != 0 || s2 != 0)){
			stk.push_back(line_intersection(u, v));
		}
	}
	stk.push_back(u.a);
	stk.push_back(u.b);
	sort(stk.begin(),stk.end());
	int top = unique(stk.begin(), stk.end()) - stk;
	CPointT<T> mp, lp = stk[0];
	for (int i = 1; i < top; i++){
		mp = (lp + stk[i])*0.5;
		if (!p_in_polygon(mp, pg))lp = stk[i];
		ans = max(ans, dist2(lp, stk[i]));
	}
	return sqrt(ans);
}
template <class T>
double maxlenth(CPolygonT<T> &pg){
	double ans = 0.0;
	for (int i = 0; i < pg.n - 1; i++){
		for (int j = i + 1; j < pg.n; j++){
			ans = max(ans, seg_max_len(CLineT<T>(pg.p[i], pg.p[j]), pg));
			ans = max(ans, seg_max_len(CLineT<T>(pg.p[j], pg.p[i]), pg));
		}
	}
	return ans;
}
//凸包对踵点长度
template <class T>
double opposite_lenth(CPolygonT<T> &pg){
	double ans = inf;
	int a, b, c;
	pg.p[pg.n] = pg.p[0];
	for (a = 0, b = 1, c = 2; a < pg.n; a++, b++){
		while (getarea(&pg.p[a], &pg.p[b], &pg.p[c]) < getarea(pg.p[a], pg.p[b], pg.p[(c + 1) % pg.n]))c = (c + 1) % pg.n;
		ans = min(ans, dist_p_to_line(pg.p[c], CLineT<T>(pg.p[a], pg.p[b])));
	}
	return ans;
}
//判p1,p2是否在l1,l2两侧
template <class T>
inline int opposite_side(CPointT<T> p1, CPointT<T> p2, CPointT<T> l1, CPointT<T> l2) {
	return xmult(l1, l2, p1)*xmult(l1, l2, p2) < -eps;
}
//判线段在任意多边形内,顶点按顺时针或逆时针给出,与边界相交返回1
template <class T>
int seg_in_polygon(CPointT<T> l1, CPointT<T> l2, CPointT<T> p[], int n) {
	CPointT<T> t[MAXN], tt;
	int i, j, k = 0;
	if (!p_in_polygon(l1, p, n) || !p_in_polygon(l2, p, n))//不在内部
		return 0;
	for (i = 0; i < n; i++)
		if (opposite_side(l1, l2, p[i], p[(i + 1) % n]) && opposite_side(p[i], p[(i + 1) % n], l1, l2))
			return 0;
		else if (p_on_seg(l1, p[i], p[(i + 1) % n]))
			t[k++] = l1;
		else if (p_on_seg(l2, p[i], p[(i + 1) % n]))
			t[k++] = l2;
		else if (p_on_seg(p[i], l1, l2))
			t[k++] = p[i];
		for (i = 0; i < k; i++)
			for (j = i + 1; j < k; j++) {
				tt.x = (t[i].x + t[j].x) / 2;
				tt.y = (t[i].y + t[j].y) / 2;
				if (!p_in_polygon(tt, p, n))
					return 0;
			}
		return 1;
}
//求直线交点，必须存在交点，或者预判断【解析几何方法】
template <class T>
CPointT<T> line_intersection(CLineT<T> u, CLineT<T> v) {
	double a1 = u.b.y - u.a.y, b1 = u.a.x - u.b.x;
	double c1 = u.b.y*(-b1) - u.b.x*a1;
	double a2 = v.b.y - v.a.y, b2 = v.a.x - v.b.x;
	double c2 = v.b.y*(-b2) - v.b.x*a2;
	double D = xmult(a1, b1, a2, b2);
	return CPointT<T>(xmult(b1, c1, b2, c2) / D, xmult(c1, a1, c2, a2) / D);
}
//求线段交点，必须存在交点，或者预判断【平面几何方法】
template <class T>
CPointT<T> line_intersection2(CLineT<T> u, CLineT<T> v) {
	CPointT<T> ret = u.a;
	double t = xmult(u.a - v.a, v.b - v.a) / xmult(u.b - u.a, v.b - v.a);
	t = fabs(t);
	ret.x += (u.b.x - u.a.x)*t;
	ret.y += (u.b.y - u.a.y)*t;
	return ret;
}
//三角形重心
template <class T>
CPointT<T> barycenter(CPointT<T> a, CPointT<T> b, CPointT<T> c){
	return (a + b + c) / 3.0;
}
//多边形重心
template <class T>
CPointT<T> barycenter(CPointT<T> p[], int n) {
	CPointT<T> ret, t;
	double t1 = 0, t2;
	int i;
	ret.x = ret.y = 0;
	for (i = 1; i<n - 1; i++)
		if (fabs(t2 = xmult(p[i + 1], p[0], p[i]))>eps) {
			t = barycenter(p[0], p[i], p[i + 1]);
			ret.x += t.x*t2;
			ret.y += t.y*t2;
			t1 += t2;
		}
	if (fabs(t1) > eps)
		ret.x /= t1, ret.y /= t1;
	return ret;
}
//求多边形面积
template <class T>
inline double getarea(CPointT<T> pg[], int n) {
	double area = 0;
	pg[n] = pg[0];
	for (int i = 0; i < n; i++)
		area += xmult(pg[i].x, pg[i].y, pg[i + 1].x, pg[i + 1].y);
	return fabs(area) / 2.0;
}
//解方程ax^2+bx+c=0
int equaltion(double a, double b, double c, double &x1, double &x2) {
	double der = b*b - 4 * a*c;
	switch (sign(der)) {
	case -1:
		return 0;
	case 0:
		x1 = -b / (2 * a);
		return 1;
	case 1:
		der = sqrt(der);
		x1 = (-b - der) / (2 * a);
		x2 = (-b + der) / (2 * a);
		return 2;
	}
	return 2;
}
//线段与圆交点
template <class T>
int line_circle_intersection(CLineT<T> u, CCircleT<T> c, CPointT<T> &p1, CPointT<T> &p2) {
	double dis = lenth(u.b - u.a);
	CPointT<T> d = (u.b - u.a) / dis;
	CPointT<T> E = c.o - u.a;
	double a = dmult(E, d);
	double a2 = a*a;
	double e2 = dmult(E, E);
	double r2 = c.r*c.r;
	if ((r2 - e2 + a2) < 0){
		return 0;
	}
	else {
		double f = sqrt(r2 - e2 + a2);
		double t = a - f;
		int cnt = 0;
		if (t > -eps&&t - dis < eps){//去掉后面变成射线
			p1 = u.a + (d*t);
			cnt++;
		}
		t = a + f;
		if (t > -eps&&t - dis < eps) {
			p2 = u.a + (d*t);
			cnt++;
		}
		return cnt;
	}
}
//给出在任意多边形内部的一个点
template <class T>
CPointT<T> a_point_in_polygon(CPolygonT<T> pg) {
	CPointT<T> v, a, b, r;
	int i, index;
	v = pg.p[0];
	index = 0;
	for (i = 1; i < pg.n; i++) {
		if (pg.p[i].y < v.y) {
			v = pg.p[i];
			index = i;
		}
	}
	a = pg.p[(index - 1 + pg.n) % pg.n];
	b = pg.p[(index + 1) % pg.n];
	CPointT<T> q;
	CPolygonT<T> tri;
	tri.n = 3;
	tri.p[0] = a;
	tri.p[1] = v;
	tri.p[2] = b;
	double md = inf;
	int in1 = index;
	bool bin = false;
	for (i = 0; i < pg.n; i++) {
		if (i == index)continue;
		if (i == (index - 1 + pg.n) % pg.n)continue;
		if (i == (index + 1) % pg.n)continue;
		if (!inside_convex2(pg.p[i], tri.p, 3))continue;

		bin = true;
		if (dist(v, pg.p[i]) < md) {
			q = pg.p[i];
			md = dist(v, q);
		}
	}
	if (!bin) {
		r.x = (a.x + b.x) / 2;
		r.y = (a.y + b.y) / 2;
		return r;
	}
	r.x = (v.x + q.x) / 2;
	r.y = (v.y + q.y) / 2;
	return r;
}
//求在多边形外面的点到凸包的切点
template <class T>
void p_cut_polygon(CPointT<T> p, CPolygonT<T> pg, CPointT<T> &rp, CPointT<T> &lp) {
	CLineT<T> ep, en;
	bool blp, bln;
	rp = pg.p[0];
	lp = pg.p[0];
	for (int i = 1; i < pg.n; i++) {
		ep.a = pg.p[(i + pg.n - 1) % pg.n];
		ep.b = pg.p[i];
		en.a = pg.p[i];
		en.b = pg.p[(i + 1) % pg.n];
		blp = xmult(ep.b - ep.a, p - ep.a) >= 0;
		bln = xmult(en.b - en.a, p - en.a) >= 0;
		if (!blp&&bln) {
			if (xmult(pg.p[i] - p, rp - p)>0)
				rp = pg.p[i];
		}
		if (blp&&!bln) {
			if (xmult(lp - p, pg.p[i] - p) > 0)
				lp = pg.p[i];
		}
	}
	return;
}
//判断点p在圆c内
template <class T>
bool p_in_circle(CPointT<T> p, CCircleT<T> c) {
	return c.r*c.r > dist2(p, c.o);
}
//求矩形第4个点
template <class T>
CPointT<T> rect4th(CPointT<T> a, CPointT<T> b, CPointT<T> c) {
	CPointT<T> d;
	if (abs(dmult(a - c, b - c)) < eps) {
		d = a + b - c;
	}
	if (abs(dmult(a - b, c - b)) < eps) {
		d = a + c - b;
	}
	if (abs(dmult(c - a, b - a)) < eps) {
		d = c + b - a;
	}
	return d;
}
//判两圆关系
template <class T>
int CircleRelation(CCircleT<T> c1, CCircleT<T> c2){
	double d = lenth(c1.o - c2.o);
	if (fabs(d - c1.r - c2.r) < eps)
		return 2;//外切
	if (fabs(d - fabs(c1.r - c2.r)) < eps)
		return 4;//内切
	if (d > c1.r + c2.r)
		return 1;//相离
	if (d < fabs(c1.r - c2.r))
		return 5;//内含
	if (fabs(c1.r - c2.r) < d && d < c1.r + c2.r)
		return 3;//相交
	return 0; //error!
}
//判圆与矩形关系,矩形水平
template <class T>
bool Circle_In_Rec(CCircleT<T> c, CRectangleT<T> r) {
	if (r.a.x < c.o.x && c.o.x < r.b.x && r.c.y < c.o.y && c.o.y < r.b.y) {
		CLineT<T> line1(r.a, r.b);
		CLineT<T> line2(r.b, r.c);
		CLineT<T> line3(r.c, r.d);
		CLineT<T> line4(r.d, r.a);
		if (c.r < dist_p_to_line(c.o, line1) && c.r < dist_p_to_line(c.o, line2) && c.r < dist_p_to_line(c.o, line3) && c.r < dist_p_to_line(c.o, line4))
			return true;
	}
	return false;
}
//射线关于平面的反射
void reflect(CLine2 u, CLine2 v, CLine2 &l){
	double n, m;
	double tpb, tpa;
	tpb = u.b*v.b + u.a*v.a;
	tpa = v.a*u.b - u.a*v.b;
	m = (tpb*u.b + tpa*u.a) / (u.b*u.b + u.a*u.a);
	n = (tpa*u.b - tpb*u.a) / (u.b*u.b + u.a*u.a);
	if (fabs(u.a*v.b - v.a*u.b) < 1e-20) {
		l.a = v.a;
		l.b = v.b;
		l.c = v.c;
		return;
	}
	double xx, yy; //(xx,yy)是入射线与镜面的交点。
	xx = (u.b*v.c - v.b*u.c) / (u.a*v.b - v.a*u.b);
	yy = (v.a*u.c - u.a*v.c) / (u.a*v.b - v.a*u.b);
	l.a = n;
	l.b = -m;
	l.c = m*yy - xx*n;
}
//两圆交点（预判断不相交情况）
template <class T>
void c2point(CCircleT<T> c1, CCircleT<T> c2, CPointT<T> &rp1, CPointT<T> &rp2) {
	double a, b, r;
	a = c2.o.x - c1.o.x;
	b = c2.o.y - c1.o.y;
	r = (a*a + b*b + c1.r*c1.r - c2.r*c2.r) / 2;
	if (a == 0 && b != 0) {
		rp1.y = rp2.y = r / b;
		rp1.x = sqrt(c1.r*c1.r - rp1.y*rp1.y);
		rp2.x = -rp1.x;
	}
	else if (a != 0 && b == 0) {
		rp1.x = rp2.x = r / a;
		rp1.y = sqrt(c1.r*c1.r - rp1.x*rp2.x);
		rp2.y = -rp1.y;
	}
	else if (a != 0 && b != 0) {
		double delta;
		delta = b*b*r*r - (a*a + b*b)*(r*r - c1.r*c1.r*a*a);
		rp1.y = (b*r + sqrt(delta)) / (a*a + b*b);
		rp2.y = (b*r - sqrt(delta)) / (a*a + b*b);
		rp1.x = (r - b*rp1.y) / a;
		rp2.x = (r - b*rp2.y) / a;
	}
	rp1 = rp1 + c1.o;
	rp2 = rp2 + c1.o;
}
//圆外一点引圆的切线
template <class T>
void cutpoint(CCircleT<T> c, CPointT<T> sp, CPointT<T> &rp1, CPointT<T> &rp2) {
	CCircleT<T> c2;
	c2.o = (c.o + sp) / 2.0;
	c2.r = lenth(c2.o - sp);
	c2point(c, c2, rp1, rp2);
}
//圆c1上，与c2的外切点
template <class T>
void c2cuto(CCircleT<T> c1, CCircleT<T> c2, CPointT<T> &p1, CPointT<T> &p2) {
	double d = dist(c1.o, c2.o), dr = c1.r - c2.r;
	double b = acos(dr / d);
	double a = angle(c2.o - c1.o);
	double a1 = a - b, a2 = a + b;
	p1 =  CPointT<T>(cos(a1) * c1.r, sin(a1) * c1.r) + c1.o;
	p2 =  CPointT<T>(cos(a2) * c1.r, sin(a2) * c1.r) + c1.o;
}
//圆c1上，与c2的内切点
template <class T>
void c2cuti(CCircleT<T> c1, CCircleT<T> c2, CPointT<T> &p1, CPointT<T> &p2){
	 CPointT<T> dr = c2.o - c1.o;
	dr = dr / lenth(dr);
	 CPointT<T> a = c1.o - (dr*c1.r), b = c1.o + (dr*c1.r);
	 CPointT<T> c = c2.o - (dr*c2.r), d = c2.o + (dr*c2.r);
	 CCircleT<T> E((a + c) / 2.0, lenth(c - a) / 2.0), F((b + d) / 2.0, lenth(d - b) / 2.0);
	 CPointT<T> q1, q2;
	c2point(E, F, q1, q2);
	 CPointT<T> L = line_intersection2(CLineT<T>(c1.o, c2.o), CLineT<T>(q1, q2));
	 CCircleT<T> c3((c1.o + L) / 2.0, lenth(L - c1.o) / 2.0);
	c2point(c1, c3, p1, p2);
}

typedef struct Point_struct {
	int x; //The x-coordinate of the point.
	int y; //The y-coordinate of the point.
} PointInt;

typedef struct PointFloat_struct {
	float x; //The x-coordinate of the point.
	float y; //The y-coordinate of the point.
} PointFloat;

typedef struct PointDouble_struct {
	double x; //The x-coordinate of the point.
	double y; //The y-coordinate of the point.
} PointDouble;

typedef struct Annulus_struct {
	POINT  center;      //The coordinate location of the center of the annulus.
	int    innerRadius; //The internal radius of the annulus.
	int    outerRadius; //The external radius of the annulus.
	double startAngle;  //The start angle, in degrees, of the annulus.
	double endAngle;    //The end angle, in degrees, of the annulus.
	stPointT<double> ptStart[2];  //The start point of the annulus.
	stPointT<double> ptEnd[2];    //The end  point of the annulus.
} sAnnulus;

typedef struct Line_struct {
	POINT start; //The coordinate location of the start of the line.
	POINT end;   //The coordinate location of the end of the line.
} sLine;

/*
typedef struct Rect_struct {
	int top;    //Location of the top edge of the rectangle.
	int left;   //Location of the left edge of the rectangle.
	int height; //Height of the rectangle.
	int width;  //Width of the rectangle.
} RectInt;
*/

typedef struct Rotatedct_struct {
	POINT rc_center; //矩形的质心
	POINT rc_size;
	float rc_angle;  //旋转角度,当角度为0、90、180、270等时，矩形就成了一个直立的矩形
} RotatedRect;

typedef struct RotatedRectDouble_struct {
	PointDouble rc_center; //矩形的质心
	PointDouble rc_size;
	double rc_angle;  //旋转角度,当角度为0、90、180、270等时，矩形就成了一个直立的矩形
} RotatedRectDouble;

typedef struct RotatedctFloat_struct {
	PointFloat rc_center; //矩形的质心
	PointFloat rc_size;
	float rc_angle;  //旋转角度,当角度为0、90、180、270等时，矩形就成了一个直立的矩形
} RotatedRectFloat;

typedef struct Contour_struct {
	UINT    numPoints = 0; //The number of points in the array.
	POINT*  points = NULL;
}Contour;

class IContour
{
public:
	IContour() {};
	~IContour() {};

};

typedef struct ArcInfo_struct {
	RECT   boundingBox; //The coordinate location of the bounding box of the arc.
	float startAngle;  //The counterclockwise angle from the x-axis in degrees to the start of the arc.
	float endAngle;    //The counterclockwise angle from the x-axis in degrees to the end of the arc.
	POINT ptStart;//相对圆心点
	POINT ptEnd;//相对圆心点
	BYTE	 nDir;//方向0逆时针；1:顺时针
} ArcInfo;

class IDisPlayer
{
public:
	virtual BOOL SetImg(unsigned char * pData, int nWidth, int nHeight, int nBitCount, int nAligned=4) = 0;
	virtual void ClearOverlayInfo(UINT nLayer = 0, UINT nGp = 0) = 0;
	virtual void HideOverlayInfo(UINT nLayer = 0, UINT nGp = 0) = 0;
	virtual void DrawLayerOval(stRotatedRect<float> rotatedRect, CString info = _T(""), COLORREF clr = 0x00ff00, UINT nLayer = 0, UINT nGp = 0, BYTE bErase = 0) = 0;

};

typedef struct DrawMarker_union {
	POINT         point;           //Use this member when the contour is of type IMAQ_POINT.
	stLineT<float>          line;            //Use this member when the contour is of type IMAQ_LINE.
	RECT          rect;            //Use this member when the contour is of type IMAQ_RECT.
	Contour			contour;   //Use this member when the contour is of type
	sAnnulus       annulus;         //Use this member when the contour is of type IMAQ_ANNULUS.
	stRotatedRect<float>   rotatedRect;     //Use this member when the contour is of type IMAQ_ROTATED_RECT.
	ArcInfo		  arc;
} UDrawMarker;

typedef union Contour_union {
	RECT*          ovalBoundingBox; //.
	POINT*         point;           //Use this member when the contour is of type IMAQ_POINT.
	stLineT<float>*          line;            //Use this member when the contour is of type IMAQ_LINE.
	RECT*          rect;            //Use this member when the contour is of type IMAQ_RECT.
	vector<stPointT<float>>*			contour;   //Use this member when the contour is of type IMAQ_CLOSED_CONTOUR.
	sAnnulus*       annulus;         //Use this member when the contour is of type IMAQ_ANNULUS.
	stRotatedRect<float>*   rotatedRect;     //Use this member when the contour is of type IMAQ_ROTATED_RECT.
	ArcInfo*		  arc;
}ContourUnion;
typedef struct BASE_OBJ_CFG :	public CFlags
{
	TCHAR  name[512] = _T("");
	COLORREF color = 0xff0000;
	stRotatedRect<double>	rcBox;//out:外包盒
	int	nType = -1;//-1:纯文本;0:点；1线；2矩形；3椭圆；4圆弧:5同心圆;6封闭轮廓；7开放轮廓8:旋转矩形9:大十字叉
	UDrawMarker obj{0};
	int nPenStyle = 0;
	int nPenWidth = 1;
	int nFontWidth = 12;
	int TextAlign = DT_WORDBREAK| DT_CENTER;
};
typedef struct OBJ_CFG :
public BASE_OBJ_CFG
{
	vector<POINT> vContour;
}Obj_Cfg;





















#endif
