#pragma once
#include "DrawMarker.h"
//
typedef enum VisionFncType_Enum { TYPE_BASE_PROCESS, TYPE_TEMPLATE, TYPE_EDGE, TYPE_FILTER, 
TYPE_MORPH, TYPE_THRESHOLD, TYPE_OBJFILTER, TYPE_MEASURE, TYPE_COORD, TYPE_OBJANALYSE, TYPE_MSG,
TYPE_IMG, TYPE_SHAPE, TYPE_DECODER, TYPE_VARMANAGE, TYPE_FLOW, TYPE_DRAWLABEL, TYPE_MOTIONMANAGE,TYPE_MARKMANAGE, TYPE_LIGHTMANAGE, TYPE_END
} VisionFncType; // 

class CVisionFncParam :public CObject
{
	DECLARE_SERIAL(CVisionFncParam);
	const static TCHAR aVisionFnc[256];
	DWORD m_ulVersion;

protected:
	CStringArray options;
public:
	CVisionFncParam();
	~CVisionFncParam();
	CVisionFncParam(CVisionFncParam& vfp);
	CVisionFncParam & operator =(const CVisionFncParam &other);
	void*		m_pFncParam;
	typedef void(*Pfun)();
	std::vector<IVA_Results4Exchange>		v4ExchangeParams;//数据交换来源
private:
	enum
	{
		TypeCount = 1,
	};
public:
	VisionTaskNode m_TaskNode;
	static  Pfun Dispose;

	virtual UINT GetSubTypeCount();
	virtual const CStringArray& GetAllSubType();
	virtual CString GetSubTypeName(UINT nIndex);
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual BOOL DelParam(int nIndex);
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual BOOL InsertParam(int nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	/*结果查询相关接口*/
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults(){};
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角
	/***************/
	virtual void Serialize(CArchive& ar);

	void _Serialize(CArchive& ar, VisionTaskNode& vtn);
	void _Serialize(CArchive& ar, std::vector<IVA_Results4Exchange>& r4e);
	void _Serialize(CArchive& ar, std::vector<double>& dData);
	void _Serialize(CArchive& ar, std::vector<MyNode>& mn);
	void _Serialize(CArchive& ar, vMyParamMapData& mpd);
};

typedef CTypedPtrList<CObList, CVisionFncParam*> CFncParamList;

//流程出口标识
class CEndFlagFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CEndFlagFncParam);
	enum
	{
		TypeCount = 1
	};
public:
	CEndFlagFncParam();
	~CEndFlagFncParam();
	virtual VisionFncType GetType();

};

//光源控制
class CLightFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CLightFncParam);

	std::vector<LightData>	vLightParam;
	enum
	{
		TypeCount = 1
	};
	void _Serialize(CArchive& ar, std::vector<LightData>& vld);
public:
	CLightFncParam();
	~CLightFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual BOOL DelParam(int nIndex);
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual BOOL InsertParam(int nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//图层绘制
class CDrawLabelFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CDrawLabelFncParam);

	std::vector<CDrawMarker>	vOverlayParam;
	enum
	{
		TypeCount = 9
	};
	void _Serialize(CArchive& ar, std::vector<CDrawMarker>& jp);
public:
	CDrawLabelFncParam();
	~CDrawLabelFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual BOOL DelParam(int nIndex);
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual BOOL InsertParam(int nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//条件跳转
class CFlowJumpFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CFlowJumpFncParam);

	std::vector<JumpParam>	vFlowJumpParam;
	enum
	{
		TypeCount = 5
	};
	void _Serialize(CArchive& ar, std::vector<JumpParam>& jp);
public:
	CFlowJumpFncParam();
	~CFlowJumpFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//变量赋值
class CVarFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CVarFncParam);

	std::vector<VarManage>	vVarManageParams;
	enum
	{
		TypeCount = 3
	};
	void _Serialize(CArchive& ar, std::vector<VarManage>& vm);
public:
	CVarFncParam();
	~CVarFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//运动控制
class CMotionFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CMotionFncParam);

	std::vector<MotionParam>	vMotionParams;
	enum
	{
		TypeCount = 3
	};
	void _Serialize(CArchive& ar, std::vector<MotionParam>& mp);
public:
	CMotionFncParam();
	~CMotionFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//打标控制
class CMarkFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CMarkFncParam);

	std::vector<MarkParam>	vMarkParams;
	enum
	{
		TypeCount = 0
	};
	void _Serialize(CArchive& ar, std::vector<MarkParam>& mp);
public:
	CMarkFncParam();
	~CMarkFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//抓取图片
class CImageLoaderFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CImageLoaderFncParam);

	std::vector<ImagePack>				vImageParams;//

	enum
	{
		TypeCount = 5
	};
	void _Serialize(CArchive& ar, std::vector<ImagePack>& ip);
public:
	CImageLoaderFncParam();
	~CImageLoaderFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};

//建立参照系
class CCoordFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CCoordFncParam);
	std::vector<CoordBuilder>				vCoordParams;//输入参数点来源
	std::vector<TransformCoordinate>		vModelData;//
	std::vector<TransformCoordinate>		vProcessData;//

	enum
	{
		TypeCount = 2
	};
	void _Serialize(CArchive& ar, std::vector<CoordBuilder>& cb);
	void _Serialize(CArchive& ar, std::vector<TransformCoordinate>& tc);
public:
	CCoordFncParam();
	~CCoordFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetModelResults();
	virtual void* GetProcessResults();
	virtual TransformCoordinate GetProcessResultsDiff(UINT nIndex);
	virtual	UINT	GetSizeOfModelResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);
};

//建立消息接受与发送
class CMsgEventFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CMsgEventFncParam);
	std::vector<TaskMessage>		vMsgParams;//配置

	enum
	{
		TypeCount = 3
	};
	void _Serialize(CArchive& ar, std::vector<TaskMessage>& tm);
public:
	CMsgEventFncParam();
	~CMsgEventFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);
};
/*
//测量拟合
class CMeasureFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CMeasureFncParam);
	std::vector<PointFrom>		vParamsFrom;//输入参数点来源
	std::vector<double>		vProcessData;//

	enum
	{
		TypeCount = 15
	};
	void _Serialize(CArchive& ar, std::vector<PointFrom>& mn);
public:
	CMeasureFncParam();
	~CMeasureFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual BOOL AddParam(PointFrom& add);
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);
};

//边缘增强
class CFiltersFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CFiltersFncParam);
	std::vector<EdgeFilterData>		vFilters;
	enum
	{
		TypeCount = 6
	};
	void _Serialize(CArchive& ar, std::vector<EdgeFilterData>& f);
public:
	CFiltersFncParam();
	~CFiltersFncParam();
// 	CFiltersFncParam(CFiltersFncParam& ffp);
// 	CFiltersFncParam & operator =(const CFiltersFncParam &other);
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
// 	virtual ResultUnion GetModelResults();
// 	virtual ResultUnion GetProcessResults();

	virtual void Serialize(CArchive& ar);

};

//二值化
class CThresholdFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CThresholdFncParam);
	std::vector<ThData>		vThresholdData;
	enum
	{
		TypeCount = 10
	};
	void _Serialize(CArchive& ar, std::vector<ThData>& thd);
public:
	CThresholdFncParam();
	~CThresholdFncParam();
// 	CThresholdFncParam(CThresholdFncParam& vfp);
// 	CThresholdFncParam & operator =(const CThresholdFncParam &other);
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
// 	virtual ResultUnion GetModelResults();
// 	virtual ResultUnion GetProcessResults();

	virtual void Serialize(CArchive& ar);
};

//标准图形识别(圆与矩形)
class CShapeFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CShapeFncParam);
	std::vector<ShapeSearch>		vShapeFilters;

	std::vector<CirclReport>			vProcessCirclData;
	std::vector<MatchRectReport>			vProcessRectData;
	enum
	{
		TypeCount = 2
	};
	void _Serialize(CArchive& ar, std::vector<ShapeSearch>& ss);
public:
	CShapeFncParam();
	~CShapeFncParam();
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);
	BOOL SetShapeParam(UINT nIndex, const ShapeSearch& ss);

};

//模板参数
class CTemplateFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CTemplateFncParam);
	enum
	{
		TypeCount = 2
	};
	std::vector<TemplateSearch>			vTempData;
	std::vector<MatchRectReport>			vProcessData;
	void _Serialize(CArchive& ar, std::vector<MatchRectReport>& mr);

	void _Serialize(CArchive& ar, std::vector<TemplateSearch>& td);
public:
	CTemplateFncParam();
	~CTemplateFncParam();
// 	CTemplateFncParam(CTemplateFncParam& tfp);
// 	CTemplateFncParam & operator =(const CTemplateFncParam &other);


	virtual VisionFncType GetType();
	virtual UINT GetSubTypeCount();
	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);

	BOOL GetTemplateParam(UINT nIndex, TemplateSearch& tpd);
	TemplateSearch* GetTemplateParam(UINT nIndex);
	BOOL SetTemplateParam(UINT nIndex, const TemplateSearch& tpd);

	BOOL SetGTemplate_Contrast(UINT nIndex, BYTE nContrast);
	BOOL SetTemplate_Score(UINT nIndex, int nScore);
	BOOL SetTemplate_Search(UINT nIndex, BYTE nSearch);


};

//找圆弧找直边
class CEdgeFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CEdgeFncParam);
	enum
	{
		TypeCount = 3
	};
	std::vector<RotatedRect>			vRcSearch;
	std::vector<Annulus>				vArcSearch;
	std::vector<EdgeDataEx>				vEdgeData;

	std::vector<MyEdgeReport>			vProcessLineData;
	std::vector<CirclReport>			vProcessCirclData;
	void _Serialize(CArchive& ar, std::vector<MyEdgeReport>& er);
	void _Serialize(CArchive& ar, std::vector<CirclReport>& cr);
	void _Serialize(CArchive& ar, std::vector<Annulus>& ad);
	void _Serialize(CArchive& ar, std::vector<EdgeDataEx>& ed);
	void _Serialize(CArchive& ar, std::vector<RotatedRect>& rorc);

public:
	CEdgeFncParam();
	~CEdgeFncParam();
// 	CEdgeFncParam(CEdgeFncParam& efp);
// 	CEdgeFncParam & operator =(const CEdgeFncParam &other);


	virtual VisionFncType GetType();
	virtual UINT GetSubTypeCount();
	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);
	BOOL GetEdgeParam(UINT nIndex, EdgeDataEx& ed);
	BOOL SetEdgeParam(UINT nIndex, const EdgeDataEx& ed);

	BOOL SetEdge_Type(UINT nIndex, BYTE nType);
	BOOL SetEdge_Search(UINT nIndex, BYTE nSearch);
	BOOL SetEdge_Dir(UINT nIndex, BYTE nDir);
	BOOL SetEdge_Contrast(UINT nIndex, BYTE nContrast);
	BOOL SetEdge_Gap(UINT nIndex, int nGap);
	BOOL SetEdge_KernelSize(UINT nIndex, BYTE nkernel);
	BOOL SetEdge_Width(UINT nIndex, BYTE nwidth);
	
	void SetAreaCount(UINT nCount);
	UINT GetAreaCount();
	//直线

	BOOL GetRotatedRect(UINT nIndex, RotatedRect& rorc);
	BOOL GetRect(UINT nIndex, Rect& rc);
	BOOL SetRotatedRect(UINT nIndex, const Rect& rc, double fAngle = 0);
	BOOL SetRotatedRect(UINT nIndex, const RotatedRect& rorc);
	//圆

	BOOL GetAnnulus(UINT nIndex, Annulus& annls);
	BOOL SetAnnulus(UINT nIndex, const Annulus& annls);
};


//形态变换
class CMorphFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CMorphFncParam);
	std::vector<MorphotogyData>		vMorphData;
	enum
	{
		TypeCount = 17
	};
	void _Serialize(CArchive& ar, std::vector<MorphotogyData>& md);
public:
	CMorphFncParam();
	~CMorphFncParam();
// 	CMorphFncParam(CMorphFncParam& mfp);
// 	CMorphFncParam & operator =(const CMorphFncParam &other);
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);
};

//二值图高级过滤
class CObjFiltersFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CObjFiltersFncParam);
	std::vector<ObjFilterOptions>		vObjFilters;
	enum
	{
		TypeCount = 44
	};
	void _Serialize(CArchive& ar, std::vector<ObjFilterOptions>& ofo);
	void _Serialize(CArchive& ar, std::vector<ObjFilterData>& ofd);
public:
	CObjFiltersFncParam();
	~CObjFiltersFncParam();
// 	CObjFiltersFncParam(CObjFiltersFncParam& ofp);
// 	CObjFiltersFncParam & operator =(const CObjFiltersFncParam &other);
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);

	virtual void Serialize(CArchive& ar);

};
//二值图对象属性提取
class CObjAnalysisFncParam :public CVisionFncParam
{
	DECLARE_SERIAL(CObjAnalysisFncParam);
	std::vector<double>		vProcessData;//
	std::vector<ObjAnalysData>		vObjAnalysis;
	enum
	{
		TypeCount = 31
	};
	void _Serialize(CArchive& ar, std::vector<ObjAnalysData>& oad);
public:
	CObjAnalysisFncParam();
	~CObjAnalysisFncParam();

	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角

	virtual void Serialize(CArchive& ar);

};

//读码
class CCodeReaderFncParam :public CVisionFncParam
{
	typedef std::map<CString, CStringArray*> CStringMap;
	enum
	{
		TypeCount = 2
	};
	DECLARE_SERIAL(CCodeReaderFncParam);
	std::vector<CodeDataReport>		vProcessData;//
	std::vector<ReadCodeData>		vCodeParam;
	static CStringMap	mGradeStandard;
	static CStringMap	mSupportType;
	void _Serialize(CArchive& ar, std::vector<ReadCodeData>& rcd);
	static CStringMap&	CreateSupportStand(BYTE bCreate=1);
	static CStringMap&	CreateSupportType(BYTE bCreate = 1);
public:
	CCodeReaderFncParam();
	~CCodeReaderFncParam();

	static  void Destroy() ;
	virtual UINT GetSubTypeCount();
	virtual VisionFncType GetType();

	virtual BOOL AddParam();
	virtual void SetParamSize(UINT nCount);
	virtual UINT GetParamSize();
	virtual BOOL SetParam(UINT nIndex, void* pu);
	virtual void* GetParam(UINT nIndex);
	virtual void* GetProcessResults();
	virtual	UINT	GetSizeOfResults();
	virtual void ClearProcessResults();
	virtual UINT GetPointCount();//结果点数量
	virtual UINT GetAngleCount();//结果角
	virtual void Serialize(CArchive& ar);

	CStringArray* GetGradeStandard(CString codetype);
	CStringArray* GetSupporType(CString codetype);
	CStringArray* GetSupporType(int ntype);
	int		GetSupporTypeID(CString codetype);

};
*/