#pragma once
#include "Flags.h"
class CDrawMarker :
	public CFlags
{
	BYTE m_bObjType;//类型：0：文本；1：点线...矩形 椭圆 闭合曲线 开放曲线 同心圆 旋转矩形；
public:
	CDrawMarker();
	~CDrawMarker();
	CDrawMarker(const CDrawMarker& vfp);
	CDrawMarker & operator =(const CDrawMarker &other);
	void SetType(BYTE ntype);
	BYTE GetType(){ return m_bObjType; };
	POINT GetCenterOfGravityPoint();
	CSize GetSize();
	virtual void Serialize(CArchive& ar);
	CString  m_strlabel;
	COLORREF m_color;
	UDrawMarker m_Obj;
	BYTE m_bActType;//类型：0更新；1擦除
	int m_nPenStyle;
	int m_nPenWidth;
	int m_nFontSize;
	int m_nWndId;
	int m_nLayerId;
};

