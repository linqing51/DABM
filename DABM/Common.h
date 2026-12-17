#pragma once
#include "MyMessageBox.h"
#pragma comment(lib, "version.lib")

class CCommon
{
public:
	CCommon();
	~CCommon();
	static double		randf(double min, double max);

	static COLORREF GetColorBisector(USHORT nGroup, USHORT nIndex, BYTE bComplementary = 1);
	static CString GetAppVersion(LPCTSTR szFileName);
	static BOOL KillProcessByName(LPCTSTR szFileName);
	static BOOL FindProcessByName(LPCTSTR szFileName, PROCESSENTRY32& pe);
	static BOOL ReleaseRes(CString strFileName, WORD wResID, CString strFileType);
	static float SqrtByCarmack(float number);
	static CRect GetPolyOutRect(vector<POINT>& vContour);
	static BOOL	ImageCopy(CImage &destImage, const CImage &srcImage);

	static int FindCommPort(CComboBox *pComboBox, BYTE nIndex);
	static BOOL RecreateComboBox(CComboBox* pCombo, LPVOID lpParam=0);
	template <class T>
	static BOOL TransformPane(std::vector<T> &tdst, const std::vector<T> &tTracks, TransformCoordinate &trans);
	template <class T, class T2>
	static BOOL TransformPane(stPointT<T> &out_pt, stPointT<T2> &in_pt, TransformCoordinate &trans);
	template <class T>
	static BOOL TransformPaneEx(std::vector<T> &tdst, const std::vector<T> &tTracks, TransformCoordinate &trans);
	template <class T>
	static BOOL TransformPaneEx(T &tdst, T &tTracks, std::vector<double>  &transMatrix);
	template <class T>
	static BOOL TransformPaneEx(T &tdst, T &tTracks, TransformCoordinate &trans);
	template <class T, class T2>
	static BOOL TransformPaneEx(stPointT<T> &out_pt, stPointT<T2> &in_pt, TransformCoordinate &trans);
	template <class T, class T2, class T3>
	static BOOL GetCrossformCircle(stPointT<T> &out_pt, stPointT<T2> &center_pt,double dRad, stPointT<T3> &cross_pt);
	template<class T, class T2>
	static stPointT<T> GetEllipseArcPoint(const stRotatedRect<T2>& lpRect, const float& angle);
	template<class T, class T2, class T3>
	static stPointT<T> GetCircleArcPoint(const stRotatedRect<T2>& lpRect, const stPointT<T3>& u);
	template<class T>
	static double GetAngle_H(stPointT<T> u,BYTE bRad=1);
};

template<class T>
BOOL CCommon::TransformPane(std::vector<T>& tdst, const std::vector<T>& tsrc, TransformCoordinate & trans)
{
	UINT nCount = tsrc.size();
	if (!nCount)
		return FALSE;
	tdst.resize(nCount);
	double aMatrix[3][3] = { { cos(trans.angle*ARADIAN), sin(trans.angle*ARADIAN), 0 },{ -sin(trans.angle*ARADIAN), cos(trans.angle*ARADIAN), 0 },{ trans.dOffset.x, trans.dOffset.y, 1 } };
	for (UINT i = 0; i < nCount; i++)
	{
		double bMatrix[3];
		double ResultMatrix[3] = { 0, 0, 0 };
		//目标点变换
		bMatrix[0] = tsrc.at(i).x;
		bMatrix[1] = tsrc.at(i).y;
		bMatrix[2] = 1;
		for (int m = 0; m < 3; m++)
		{
			for (int inner = 0; inner < 3; inner++) {
				ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
			}
		}
		tdst.at(i).x = ResultMatrix[0];
		tdst.at(i).y = ResultMatrix[1];
	}
	return TRUE;
}

template<class T, class T2>
BOOL CCommon::TransformPane(stPointT<T>& out_pt, stPointT<T2>& in_pt, TransformCoordinate & trans)
{
	double aMatrix[3][3] = { { cos(trans.angle*ARADIAN), sin(trans.angle*ARADIAN), 0 },{ -sin(trans.angle*ARADIAN), cos(trans.angle*ARADIAN), 0 },{ trans.dOffset.x, trans.dOffset.y, 1 } };
	double bMatrix[3];
	double ResultMatrix[3] = { 0, 0, 0 };
	//目标点变换
	bMatrix[0] = in_pt.x;
	bMatrix[1] = in_pt.y;
	bMatrix[2] = 1;
	for (int m = 0; m < 3; m++)
	{
		for (int inner = 0; inner < 3; inner++) {
			ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
		}
	}
	out_pt.x = ResultMatrix[0];
	out_pt.y = ResultMatrix[1];
	return TRUE;
}

template<class T>
BOOL CCommon::TransformPaneEx(T& tdst, T& tsrc, TransformCoordinate & trans)
{
	double aMatrix[3][3] = { { cos(trans.angle*ARADIAN), sin(trans.angle*ARADIAN), 0 },{ -sin(trans.angle*ARADIAN), cos(trans.angle*ARADIAN), 0 },{ trans.origin.x + trans.dOffset.x, trans.origin.y + trans.dOffset.y, 1 } };
	double bMatrix[3];
	double ResultMatrix[3] = { 0, 0, 0 };
	//目标点变换
	bMatrix[0] = tsrc.x - trans.origin.x;
	bMatrix[1] = tsrc.y - trans.origin.y;
	bMatrix[2] = 1;
	for (int m = 0; m < 3; m++)
	{
		for (int inner = 0; inner < 3; inner++) {
			ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
		}
	}
	tdst.x = ResultMatrix[0];
	tdst.y = ResultMatrix[1];
	return TRUE;
}

template<class T>
BOOL CCommon::TransformPaneEx(std::vector<T>& tdst, const std::vector<T>& tsrc, TransformCoordinate & trans)
{
	UINT nCount = tsrc.size();
	if (!nCount)
		return FALSE;
	tdst.resize(nCount);
	double aMatrix[3][3] = { { cos(trans.angle*ARADIAN), sin(trans.angle*ARADIAN), 0 },{ -sin(trans.angle*ARADIAN), cos(trans.angle*ARADIAN), 0 },{ trans.origin.x + trans.dOffset.x, trans.origin.y + trans.dOffset.y, 1 } };
	for (UINT i = 0; i < nCount; i++)
	{
		double bMatrix[3];
		double ResultMatrix[3] = { 0, 0, 0 };
		//目标点变换
		bMatrix[0] = tsrc.at(i).x- trans.origin.x;
		bMatrix[1] = tsrc.at(i).y- trans.origin.y;
		bMatrix[2] = 1;
		for (int m = 0; m < 3; m++)
		{
			for (int inner = 0; inner < 3; inner++) {
				ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
			}
		}
		tdst.at(i).x = ResultMatrix[0];
		tdst.at(i).y = ResultMatrix[1];
	}
	return TRUE;
}

template<class T>
inline BOOL CCommon::TransformPaneEx(T & tdst, T & tsrc, std::vector<double>& transMatrix)
{
	UINT nCount = transMatrix.size();
	if (nCount<6)
		return FALSE;
	double aMatrix[3][3] = { { transMatrix[0], transMatrix[3], 0 },{ transMatrix[1], transMatrix[4], 0 },{ transMatrix[2], transMatrix[5], 1 } };
	double bMatrix[3];
	double ResultMatrix[3] = { 0, 0, 0 };
	//目标点变换
	bMatrix[0] = tsrc.x ;
	bMatrix[1] = tsrc.y;
	bMatrix[2] = 1;
	for (int m = 0; m < 3; m++)
	{
		for (int inner = 0; inner < 3; inner++) {
			ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
		}
	}
	tdst.x = ResultMatrix[0];
	tdst.y = ResultMatrix[1];
	return TRUE;
}

template<class T, class T2>
BOOL CCommon::TransformPaneEx(stPointT<T>& out_pt, stPointT<T2>& in_pt, TransformCoordinate & trans)
{
	double aMatrix[3][3] = { { cos(trans.angle*ARADIAN), sin(trans.angle*ARADIAN), 0 },{ -sin(trans.angle*ARADIAN), cos(trans.angle*ARADIAN), 0 },{ trans.dOffset.x, trans.dOffset.y, 1 } };
	double bMatrix[3];
	double ResultMatrix[3] = { 0, 0, 0 };
	//目标点变换
	bMatrix[0] = in_pt.x-trans.origin.x;
	bMatrix[1] = in_pt.y- trans.origin.y;
	bMatrix[2] = 1;
	for (int m = 0; m < 3; m++)
	{
		for (int inner = 0; inner < 3; inner++) {
			ResultMatrix[m] += bMatrix[inner] * aMatrix[inner][m];
		}
	}
	out_pt.x = ResultMatrix[0];
	out_pt.y = ResultMatrix[1];
	return TRUE;
}

template<class T, class T2, class T3>
BOOL CCommon::GetCrossformCircle(stPointT<T>& out_pt, stPointT<T2>& center_pt, double dRad, stPointT<T3>& cross_pt)
{
	CPointT<double> dpt[4];
	dpt[0].x = out_pt.x;
	dpt[0].y = out_pt.y;
	dpt[1].x = center_pt.x;
	dpt[1].y = center_pt.y;
	if (dpt[0] == dpt[1])
		return FALSE;
	dpt[2] = dpt[0] - dpt[1];
	double dis = lenth(out_pt - center_pt);
	dpt[3] = dpt[1] + dpt[2] * dRad / dis;
	cross_pt.x = dpt[3].x;
	cross_pt.y = dpt[3].y;
	return TRUE;
}

template<class T, class T2>
stPointT<T> CCommon::GetEllipseArcPoint(const stRotatedRect<T2>& lpRect, const float& angle)
{
	stPointT<T> pt;
	pt.x = lpRect.rc_center.x;
	pt.y = lpRect.rc_center.y;
	double a = lpRect.rc_size.cx *0.5f;
	double b = lpRect.rc_size.cy *0.5f;
	if (a == 0 || b == 0) return pt;

	//弧度
	double radian = ArcAngle(angle);

	//获取弧度正弦值
	double yc = sin(radian);
	//获取弧度余弦值
	double xc = cos(radian);
	//获取曲率  r = ab/\Sqrt((a.Sinθ)^2+(b.Cosθ)^2
	double radio = (a * b) / sqrt(pow(yc * a, 2.0) + pow(xc * b, 2.0));

	//计算坐标
	double ax = radio * xc;
	double ay = radio * yc;
	pt.x += ax;
	pt.y += ay;
	if ((1.0 - cos(ArcAngle(lpRect.rc_angle))) > ZERO_FL)
	{
		TransformCoordinate tc;
		tc.angle = lpRect.rc_angle;
		tc.dOffset.x = lpRect.rc_center.x;
		tc.dOffset.y = lpRect.rc_center.y;
		TransformPane(pt, pt, tc);
	}
	return pt;
}
template<class T, class T2, class T3>
stPointT<T> CCommon::GetCircleArcPoint(const stRotatedRect<T2>& lpRect, const stPointT<T3>& u)
{
	stPointT<T> pt;
		pt.x = lpRect.rc_center.x;
		pt.y = lpRect.rc_center.y;
	double drad = lpRect.rc_size.cx *0.5;
	if (drad == 0 ) return pt;
	//弧度
	double radian = atan2(u.y - lpRect.rc_center.y, u.x - lpRect.rc_center.x);

	//获取弧度正弦值
	double yc = sin(radian);
	//获取弧度余弦值
	double xc = cos(radian);
	//获取曲率  r = ab/\Sqrt((a.Sinθ)^2+(b.Cosθ)^2
	double radio = (drad * drad) / sqrt(pow(yc * drad, 2.0) + pow(xc * drad, 2.0));

	//计算坐标
	double ax = radio * xc;
	double ay = radio * yc;
	pt.x += ax;
	pt.y += ay;

	return pt;
}
//向量u的倾斜角
template <class T>
double CCommon::GetAngle_H(stPointT<T> u, BYTE bRad) {
	double dAngle=atan2(u.y, u.x);
	if (bRad)
		return dAngle;
	return ArcRadian(dAngle);
}

