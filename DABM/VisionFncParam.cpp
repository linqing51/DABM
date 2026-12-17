#include "stdafx.h"
#include "VisionFncParam.h"


const TCHAR CVisionFncParam::aVisionFnc[256] = _T("找模板,找直边,找圆弧,边缘增强,二值化,灰度形态变换,二值图形态变换,二值图形态过滤,");

IMPLEMENT_SERIAL(CVisionFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CVisionFncParam::CVisionFncParam()
{
	int curPos = 0;
	ZeroMemory(&m_TaskNode,sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("功能模板"), _TRUNCATE);
	
	CString sz(aVisionFnc);
	options.SetSize(GetSubTypeCount());
	for (BYTE i = 0; i < GetSubTypeCount(); i++)
	{
		CString str = sz.Tokenize(_T(","), curPos);
		options.SetAtGrow(i, str);
	}
	m_ulVersion = 0;
	m_pFncParam = NULL;
}

CVisionFncParam::CVisionFncParam(CVisionFncParam& vfp)
{
	m_TaskNode = vfp.m_TaskNode;
	options.Copy(vfp.options);
	v4ExchangeParams = vfp.v4ExchangeParams;
	m_ulVersion = vfp.m_ulVersion;
}

CVisionFncParam & CVisionFncParam::operator=(const CVisionFncParam &other)
{
	if (this == &other)
	{
		return *this;
	}
	m_TaskNode = other.m_TaskNode;
	options.Copy(other.options);
	v4ExchangeParams = other.v4ExchangeParams;
	m_ulVersion = other.m_ulVersion;
	return *this;
}

CVisionFncParam::~CVisionFncParam()
{
}

VisionFncType CVisionFncParam::GetType()
{
	return TYPE_BASE_PROCESS;
}

const CStringArray& CVisionFncParam::GetAllSubType() 
{
	return options;
}

CVisionFncParam::Pfun CVisionFncParam::Dispose=NULL;

UINT CVisionFncParam::GetSubTypeCount()
{
	return TypeCount;
}

CString CVisionFncParam::GetSubTypeName(UINT nIndex)
{
	if (nIndex<GetSubTypeCount())
		return options.GetAt(nIndex);
	return _T("");
}

BOOL CVisionFncParam::AddParam()
{
	return FALSE;
}

BOOL CVisionFncParam::DelParam(int nIndex)
{
	return FALSE;
}

void CVisionFncParam::SetParamSize(UINT nCount)
{
}

UINT CVisionFncParam::GetParamSize()
{
	return FALSE;
}

void CVisionFncParam::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
/*
if (ar.IsStoring())
		ar << m_ulVersion;
	else
		ar >> m_ulVersion;
*/
	_Serialize(ar,m_TaskNode);
	_Serialize(ar, v4ExchangeParams);
}

void CVisionFncParam::_Serialize(CArchive& ar, std::vector<IVA_Results4Exchange>& r4e)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = r4e.size();
		ar << nSize;
		for (auto& c:r4e)
		{
			ar << c.nExchangeIndex;
			ar << c.nResultIndex;
			ar << c.nDataIndex;
		}
	}
	else
	{
		ar >> nSize;
		r4e.resize(nSize);
		for (auto& c : r4e)
		{
			ar >> c.nExchangeIndex;
			ar >> c.nResultIndex;
			ar >> c.nDataIndex;
		}
	}
}



void CVisionFncParam::_Serialize(CArchive& ar, VisionTaskNode& vtn)
{
	UINT i(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		ar << vtn.nRoot;
		ar << vtn.nIndex;
		ar << vtn.nMark;
		ar << vtn.nDir;

// 		ar << vtn.uSrc_InputType;
		ar << vtn.uVisionType;
		ar << vtn.uSubType;
		ar << vtn.uImageIndex;
		ar << vtn.uCoordType;
		ar << vtn.uHeight;
		for (i = 0; i < 256; i++)
		{
			ar << vtn.stepName[i];
			ar << vtn.stepInfo[i];
		}
	}
	else
	{
		ar >> vtn.nRoot;
		ar >> vtn.nIndex;
		ar >> vtn.nMark;
		ar >> vtn.nDir;

// 		ar >> vtn.uSrc_InputType;
		ar >> vtn.uVisionType;
		ar >> vtn.uSubType;
		ar >> vtn.uImageIndex;
		ar >> vtn.uCoordType;
		ar >> vtn.uHeight;
		for (i = 0; i < 256; i++)
		{
			ar >> vtn.stepName[i];
			ar >> vtn.stepInfo[i];
		}
	}
}





void CVisionFncParam::_Serialize(CArchive& ar, std::vector<double>& dData)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = dData.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << dData.at(i);
		}
	}
	else
	{
		ar >> nSize;
		dData.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> dData.at(i);
		}
	}
}

void CVisionFncParam::_Serialize(CArchive& ar, vMyParamMapData& mpd)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mpd.size();
		ar << nSize;
		for (auto&a:mpd)
		{
			ar << a.nID;
			ar << a.resultName;
			switch (a.type)
			{
			case 0:
				ar << a.type;
				ar << a.resultVal.dVal;
				break;
			default:
				a.type = 1;
			case 1:
				ar << a.type;
				ar << a.resultVal.intVal;
				break;
			case 2:
				ar << a.type;
				ar.Write(a.resultVal.strVal, sizeof(a.resultVal.strVal));
				break;
			}

		}
	}
	else
	{
		ar >> nSize;
		mpd.resize(nSize);
		for (auto& m : mpd)
		{
			ar >> m.nID;
			ar >> m.resultName;
			ar >> m.type;
			switch (m.type)
			{
			case 0:
				ar >> m.resultVal.dVal;
				break;
			case 1:
				ar >> m.resultVal.intVal;
				break;
			case 2:
				ar.Read(m.resultVal.strVal, sizeof(m.resultVal.strVal));
				break;
			default:
				break;
			}
		}
	}
}






BOOL CVisionFncParam::SetParam(UINT nIndex, void* pu)
{
	return FALSE;
}

void* CVisionFncParam::GetParam(UINT nIndex)
{
	return NULL;
}

void* CVisionFncParam::GetProcessResults()
{
	return NULL;
}

UINT CVisionFncParam::GetSizeOfResults()
{
	return 0;
}

UINT CVisionFncParam::GetPointCount()
{
	return 0;
}

UINT CVisionFncParam::GetAngleCount()
{
	return 0;
}

BOOL CVisionFncParam::InsertParam(int nIndex, void* pu)
{
	return FALSE;
}

//边缘增强
IMPLEMENT_SERIAL(CFiltersFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CFiltersFncParam::CFiltersFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("边缘轮廓增强"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_FILTER;
	CString sz;
	for (BYTE i = 0; i < TypeCount;i++)
	{
		sz.Format(_T("%d"),i+1);
		options.SetAtGrow(i, sz);
	}
}
// 
// CFiltersFncParam::CFiltersFncParam(CFiltersFncParam& ffp) :CVisionFncParam(ffp)
// {
// 	vFilters = ffp.vFilters;
// }
// 
// CFiltersFncParam & CFiltersFncParam::operator=(const CFiltersFncParam &other)
// {
// 
// 	CVisionFncParam::operator=(other);
// 	vFilters = other.vFilters;
// }
// 
CFiltersFncParam::~CFiltersFncParam()
{

}

UINT CFiltersFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CFiltersFncParam::SetParamSize(UINT nCount)
{
	vFilters.resize(nCount);
}

UINT CFiltersFncParam::GetParamSize()
{
	return vFilters.size();
}

BOOL CFiltersFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vFilters.size())
	{
		vFilters.at(nIndex) = *((EdgeFilterData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CFiltersFncParam::GetParam(UINT nIndex)
{
	EdgeFilterData* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vFilters.at(nIndex);
	}
	return pa;
}

void CFiltersFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vFilters);
}

VisionFncType CFiltersFncParam::GetType()
{
	return TYPE_FILTER;
}

BOOL CFiltersFncParam::AddParam()
{
	EdgeFilterData efd = {0};
	vFilters.push_back(efd);
	return TRUE;
}

void CFiltersFncParam::_Serialize(CArchive& ar, std::vector<EdgeFilterData>& filters)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = filters.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << filters.at(i).bType;
			ar << filters.at(i).rcRange.top;
			ar << filters.at(i).rcRange.left;
			ar << filters.at(i).rcRange.height;
			ar << filters.at(i).rcRange.width;
			ar << filters.at(i).rcRange.angle;
		}
	}
	else
	{
		ar >> nSize;
		filters.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> filters.at(i).bType;
			ar >> filters.at(i).rcRange.top;
			ar >> filters.at(i).rcRange.left;
			ar >> filters.at(i).rcRange.height;
			ar >> filters.at(i).rcRange.width;
			ar >> filters.at(i).rcRange.angle;
		}
	}
}
//标准圆矩识别
IMPLEMENT_SERIAL(CShapeFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CShapeFncParam::CShapeFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("标准图形搜索"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_SHAPE;
	options.SetAtGrow(0, _T("圆形搜索"));
	options.SetAtGrow(1, _T("矩形搜索"));
}

CShapeFncParam::~CShapeFncParam()
{

}

UINT CShapeFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CShapeFncParam::GetType()
{
	return TYPE_SHAPE;
}

BOOL CShapeFncParam::AddParam()
{
	ShapeSearch ts;
	ts.bClosed = TRUE;
	ts.nMode = 0;
	ts.nEdgeType = 0;
	ts.nContrast = 15;
	ts.nScore = 800;
	ts.nTarget = 1;
	ts.nGap = 15;
	ts.nWidth = 10;
	ts.nMinLength = 25;
	ts.rcSearch = { 0, 0, 600, 400 };
	ts.nRang[0] = 10;
	ts.nRang[1] = 500;
	ts.nRang[2] = 10;
	ts.nRang[3] = 500;
	vShapeFilters.push_back(ts);
	return TRUE;

}

void CShapeFncParam::SetParamSize(UINT nCount)
{
	vShapeFilters.resize(nCount);
}

UINT CShapeFncParam::GetParamSize()
{
	return vShapeFilters.size();
}

BOOL CShapeFncParam::SetParam(UINT nIndex, void* pu)
{
	return SetShapeParam(nIndex, *((ShapeSearch*)pu));
}

void* CShapeFncParam::GetParam(UINT nIndex)
{
	ShapeSearch* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vShapeFilters.at(nIndex);
	}
	return pa;
}

void CShapeFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vShapeFilters);
}

void* CShapeFncParam::GetProcessResults()
{
	void* ru;
	if (m_TaskNode.uSubType)
		ru = &vProcessRectData;
	else
		ru = &vProcessCirclData;
	return ru;
}

void CShapeFncParam::ClearProcessResults()
{
	vProcessCirclData.clear();
	vProcessRectData.clear();
}

BOOL CShapeFncParam::SetShapeParam(UINT nIndex, const ShapeSearch& ss)
{
	if (nIndex < vShapeFilters.size())
	{
		vShapeFilters.at(nIndex) = ss;
		return TRUE;
	}
	return FALSE;
}

UINT CShapeFncParam::GetSizeOfResults()
{
	if (m_TaskNode.uSubType)
		return vProcessRectData.size();
	else
		return vProcessCirclData.size();
}

UINT CShapeFncParam::GetPointCount()
{
	if (m_TaskNode.uSubType)
		return 10*vProcessRectData.size();
	else
		return 2*vProcessCirclData.size();
}

UINT CShapeFncParam::GetAngleCount()
{
	if (m_TaskNode.uSubType)
		return 2 * vProcessRectData.size();
	else
		return 0;
}

void CShapeFncParam::_Serialize(CArchive& ar, std::vector<ShapeSearch>& ss)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = ss.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << ss.at(i).nMode;
			ar << ss.at(i).nEdgeType;
			ar << ss.at(i).nContrast;
			ar << ss.at(i).nTarget;
			ar << ss.at(i).nGap;
			ar << ss.at(i).bClosed;
			ar << ss.at(i).nScore;
			ar << ss.at(i).nWidth;
			ar << ss.at(i).nMinLength;

			ar << ss.at(i).nRang[0];
			ar << ss.at(i).nRang[1];
			ar << ss.at(i).nRang[2];
			ar << ss.at(i).nRang[3];

			ar << ss.at(i).rcSearch.top;
			ar << ss.at(i).rcSearch.left;
			ar << ss.at(i).rcSearch.height;
			ar << ss.at(i).rcSearch.width;
			ar << ss.at(i).rcSearch.angle;

		}
	}
	else
	{
		ar >> nSize;
		ss.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> ss.at(i).nMode;
			ar >> ss.at(i).nEdgeType;
			ar >> ss.at(i).nContrast;
			ar >> ss.at(i).nTarget;
			ar >> ss.at(i).nGap;
			ar >> ss.at(i).bClosed;
			ar >> ss.at(i).nScore;
			ar >> ss.at(i).nWidth;
			ar >> ss.at(i).nMinLength;

			ar >> ss.at(i).nRang[0];
			ar >> ss.at(i).nRang[1];
			ar >> ss.at(i).nRang[2];
			ar >> ss.at(i).nRang[3];

			ar >> ss.at(i).rcSearch.top;
			ar >> ss.at(i).rcSearch.left;
			ar >> ss.at(i).rcSearch.height;
			ar >> ss.at(i).rcSearch.width;
			ar >> ss.at(i).rcSearch.angle;
		}
	}
}
//模板
IMPLEMENT_SERIAL(CTemplateFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CTemplateFncParam::CTemplateFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("模板搜索"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_TEMPLATE;
	options.SetAtGrow(0, _T("灰度特征"));
	options.SetAtGrow(1, _T("轮廓特征"));
}
/*
CTemplateFncParam::CTemplateFncParam(CTemplateFncParam& tfp) :CVisionFncParam(tfp)
{
	vTempData = tfp.vTempData;
}

CTemplateFncParam & CTemplateFncParam::operator=(const CTemplateFncParam &other)
{
	if (this == &other)
	{
		return *this;
	}
	CVisionFncParam::operator=(other);
	vTempData = other.vTempData;
	vModelData = other.vModelData;
	vProcessData = other.vProcessData;
	return *this;

}
*/

CTemplateFncParam::~CTemplateFncParam()
{

}

UINT CTemplateFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CTemplateFncParam::SetParamSize(UINT nCount)
{
	vTempData.resize(nCount);
}

UINT CTemplateFncParam::GetParamSize()
{
	return vTempData.size();
}

BOOL CTemplateFncParam::GetTemplateParam(UINT nIndex, TemplateSearch& tpd)
{
	if (nIndex < vTempData.size())
	{
		tpd = vTempData.at(nIndex);
		return TRUE;
	}
	return FALSE;
}

TemplateSearch* CTemplateFncParam::GetTemplateParam(UINT nIndex)
{
	if (nIndex < vTempData.size())
		return &vTempData.at(nIndex);
	return NULL;
}

BOOL CTemplateFncParam::SetTemplateParam(UINT nIndex, const TemplateSearch& tpd)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex) = tpd;
		return TRUE;
	}
	return FALSE;
}

BOOL CTemplateFncParam::SetGTemplate_Contrast(UINT nIndex, BYTE nContrast)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).nContrast = nContrast;
		return TRUE;
	}
	return FALSE;
}

BOOL CTemplateFncParam::SetTemplate_Score(UINT nIndex, int nScore)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).nScore = nScore;
		return TRUE;
	}
	return FALSE;
}
/*
BOOL CTemplateFncParam::SetTemplate_Rect(UINT nIndex, Rect& rc)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).rcTemp = rc;
		return TRUE;
	}
	return FALSE;

}

BOOL CTemplateFncParam::SetTemplate_Type(UINT nIndex, BYTE nType)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).bType = nType;
		return TRUE;
	}
	return FALSE;
}

BOOL CTemplateFncParam::SetTemplate_Refer(UINT nIndex, BYTE nRefer)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).bIndexRefer = nRefer;
		return TRUE;
	}
	return FALSE;
}
*/
BOOL CTemplateFncParam::SetTemplate_Search(UINT nIndex, BYTE nSearch)
{
	if (nIndex < vTempData.size())
	{
		vTempData.at(nIndex).bIndexSearch = nSearch;
		return TRUE;
	}
	return FALSE;
}

void CTemplateFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vTempData);
}


BOOL CTemplateFncParam::SetParam(UINT nIndex, void* pu)
{
	return SetTemplateParam(nIndex, *((TemplateSearch*)pu));
}

void* CTemplateFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vTempData.at(nIndex);
	}
	return pa;
}

VisionFncType CTemplateFncParam::GetType()
{
	return TYPE_TEMPLATE;
}

BOOL CTemplateFncParam::AddParam()
{
	TemplateSearch ts;
	ts.bIndexSearch = 0;
	ts.bIndexTemplate = 0;
	ts.nContrast = 10;
	ts.nScore = 800;
	ts.nTarget = 1;
	ts.fAngleStart = -15;
	ts.fAngleExtent = 30;
	ts.fGreediness = 0.8;
	ts.fMaxOverlap = 0;
	ts.fScaleMin = 1;
	ts.fScaleMax = 1;

	ts.rcSearch = { 0, 0, 600, 400 };
	vTempData.push_back(ts);
	return TRUE;
}

void* CTemplateFncParam::GetProcessResults()
{
	void* ru;
	ru = &vProcessData;
	return ru;
}

void CTemplateFncParam::ClearProcessResults()
{
	vProcessData.clear();
}

UINT CTemplateFncParam::GetSizeOfResults()
{
	return vProcessData.size();
}

UINT CTemplateFncParam::GetPointCount()
{
	return 10 * vProcessData.size();
}

UINT CTemplateFncParam::GetAngleCount()
{
	return 2 * vProcessData.size();
}

void CTemplateFncParam::_Serialize(CArchive& ar, std::vector<TemplateSearch>& td)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = td.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << td.at(i).bIndexSearch;
			ar << td.at(i).bIndexTemplate;
			ar << td.at(i).nContrast;
			ar << td.at(i).nTarget;
			ar << td.at(i).nScore;
			ar << td.at(i).fAngleStart;
			ar << td.at(i).fAngleExtent;
			ar << td.at(i).fScaleMin;
			ar << td.at(i).fScaleMax;
			ar << td.at(i).fGreediness;

			ar << td.at(i).rcSearch.top;
			ar << td.at(i).rcSearch.left;
			ar << td.at(i).rcSearch.height;
			ar << td.at(i).rcSearch.width;
			ar << td.at(i).rcSearch.angle;
		}
	}
	else
	{
		ar >> nSize;
		td.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> td.at(i).bIndexSearch;
			ar >> td.at(i).bIndexTemplate;
			ar >> td.at(i).nContrast;
			ar >> td.at(i).nTarget;
			ar >> td.at(i).nScore;
			ar >> td.at(i).fAngleStart;
			ar >> td.at(i).fAngleExtent;
			ar >> td.at(i).fScaleMin;
			ar >> td.at(i).fScaleMax;
			ar >> td.at(i).fGreediness;

			ar >> td.at(i).rcSearch.top;
			ar >> td.at(i).rcSearch.left;
			ar >> td.at(i).rcSearch.height;
			ar >> td.at(i).rcSearch.width;
			ar >> td.at(i).rcSearch.angle;
		}
	}
}

void CTemplateFncParam::_Serialize(CArchive& ar, std::vector<MatchRectReport>& mr)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mr.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << mr.at(i).pos.x;
			ar << mr.at(i).pos.y;
			ar << mr.at(i).caliPos.x;
			ar << mr.at(i).caliPos.y;
			ar << mr.at(i).rotation;
			ar << mr.at(i).caliRotation;
			ar << mr.at(i).score;
			ar << mr.at(i).scale;
			ar << mr.at(i).corner[0].x;
			ar << mr.at(i).corner[0].y;
			ar << mr.at(i).corner[1].x;
			ar << mr.at(i).corner[1].y;
			ar << mr.at(i).corner[2].x;
			ar << mr.at(i).corner[2].y;
			ar << mr.at(i).corner[3].x;
			ar << mr.at(i).corner[3].y;
			ar << mr.at(i).caliCorner[0].x;
			ar << mr.at(i).caliCorner[0].y;
			ar << mr.at(i).caliCorner[1].x;
			ar << mr.at(i).caliCorner[1].y;
			ar << mr.at(i).caliCorner[2].x;
			ar << mr.at(i).caliCorner[2].y;
			ar << mr.at(i).caliCorner[3].x;
			ar << mr.at(i).caliCorner[3].y;
		}
	}
	else
	{
		ar >> nSize;
		mr.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> mr.at(i).pos.x;
			ar >> mr.at(i).pos.y;
			ar >> mr.at(i).caliPos.x;
			ar >> mr.at(i).caliPos.y;
			ar >> mr.at(i).rotation;
			ar >> mr.at(i).caliRotation;
			ar >> mr.at(i).score;
			ar >> mr.at(i).scale;
			ar >> mr.at(i).corner[0].x;
			ar >> mr.at(i).corner[0].y;
			ar >> mr.at(i).corner[1].x;
			ar >> mr.at(i).corner[1].y;
			ar >> mr.at(i).corner[2].x;
			ar >> mr.at(i).corner[2].y;
			ar >> mr.at(i).corner[3].x;
			ar >> mr.at(i).corner[3].y;
			ar >> mr.at(i).caliCorner[0].x;
			ar >> mr.at(i).caliCorner[0].y;
			ar >> mr.at(i).caliCorner[1].x;
			ar >> mr.at(i).caliCorner[1].y;
			ar >> mr.at(i).caliCorner[2].x;
			ar >> mr.at(i).caliCorner[2].y;
			ar >> mr.at(i).caliCorner[3].x;
			ar >> mr.at(i).caliCorner[3].y;
		}
	}
}

//边缘线
IMPLEMENT_SERIAL(CEdgeFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CEdgeFncParam::CEdgeFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("找边"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_EDGE;
	options.SetAtGrow(0, _T("找直边"));
	options.SetAtGrow(1, _T("找圆弧"));
	options.SetAtGrow(2, _T("找圆弧2"));
}

// CEdgeFncParam::CEdgeFncParam(CEdgeFncParam& efp) :CVisionFncParam(efp)
// {
// 	vEdgeData = efp.vEdgeData;
// 	vArcSearch = efp.vArcSearch;
// }

CEdgeFncParam::~CEdgeFncParam()
{

}

BOOL CEdgeFncParam::GetRotatedRect(UINT nIndex, RotatedRect& rorc)
{
	if (nIndex < vRcSearch.size())
	{
		rorc = vRcSearch.at(nIndex);
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::GetRect(UINT nIndex, Rect& rc)
{
	if (nIndex < vRcSearch.size())
	{
		rc.left = vRcSearch.at(nIndex).left;
		rc.top = vRcSearch.at(nIndex).top;
		rc.height = vRcSearch.at(nIndex).height;
		rc.width = vRcSearch.at(nIndex).width;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetRotatedRect(UINT nIndex, const Rect& rc, double fAngle /*= 0*/)
{
	if (nIndex < vRcSearch.size())
	{
		vRcSearch.at(nIndex).left = rc.left;
		vRcSearch.at(nIndex).top = rc.top;
		vRcSearch.at(nIndex).height = rc.height;
		vRcSearch.at(nIndex).width = rc.width;
		vRcSearch.at(nIndex).angle = fAngle;
		return TRUE;
	}
	return FALSE;

}

BOOL CEdgeFncParam::SetRotatedRect(UINT nIndex, const RotatedRect& rorc)
{
	if (nIndex < vRcSearch.size())
	{
		vRcSearch.at(nIndex) = rorc;
		return TRUE;
	}
	return FALSE;

}

void CEdgeFncParam::SetAreaCount(UINT nCount)
{
	if (m_TaskNode.uSubType)
		vArcSearch.resize(nCount);
	else
		vRcSearch.resize(nCount);
}

UINT CEdgeFncParam::GetAreaCount()
{
	if (m_TaskNode.uSubType)
		return vArcSearch.size();
	else
		return vRcSearch.size();
}

UINT CEdgeFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CEdgeFncParam::SetParamSize(UINT nCount)
{
	vEdgeData.resize(nCount);
}

UINT CEdgeFncParam::GetParamSize()
{
	return vEdgeData.size();
}

void CEdgeFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	if (m_TaskNode.uSubType==1)
	{
		_Serialize(ar, vArcSearch);
	}
	else
	{
		_Serialize(ar, vRcSearch);
	}
	_Serialize(ar, vEdgeData);

}


BOOL CEdgeFncParam::GetEdgeParam(UINT nIndex, EdgeDataEx& ed)
{
	if (nIndex < vEdgeData.size())
	{
		ed = vEdgeData.at(nIndex);
		return TRUE;
	}
	return FALSE;

}

BOOL CEdgeFncParam::SetEdgeParam(UINT nIndex, const EdgeDataEx& ed)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex) = ed;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Type(UINT nIndex, BYTE nType)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).bType = nType;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Search(UINT nIndex, BYTE nSearch)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).bIndexSearch = nSearch;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Dir(UINT nIndex, BYTE nDir)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).nDir = nDir;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Contrast(UINT nIndex, BYTE nContrast)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).nEdgeStrength = nContrast;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Gap(UINT nIndex, int nGap)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).nGap = nGap;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_KernelSize(UINT nIndex, BYTE nkernel)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).nKernelSize = nkernel;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetEdge_Width(UINT nIndex, BYTE nwidth)
{
	if (nIndex < vEdgeData.size())
	{
		vEdgeData.at(nIndex).nWidth = nwidth;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::GetAnnulus(UINT nIndex, Annulus& annls)
{
	if (nIndex < vArcSearch.size())
	{
		annls = vArcSearch.at(nIndex);
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetAnnulus(UINT nIndex, const Annulus& annls)
{
	if (nIndex < vArcSearch.size())
	{
		vArcSearch.at(nIndex) = annls;
		return TRUE;
	}
	return FALSE;
}

BOOL CEdgeFncParam::SetParam(UINT nIndex, void* pu)
{
	return SetEdgeParam(nIndex, *((EdgeDataEx*)pu));
}

void* CEdgeFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vEdgeData.at(nIndex);
	}
	return pa;
}

VisionFncType CEdgeFncParam::GetType()
{
	return TYPE_EDGE;
}

BOOL CEdgeFncParam::AddParam()
{
	EdgeDataEx ed;
	ZeroMemory(&ed,sizeof(ed));
	ed.nGap = 10;
	ed.nEdgeStrength = 15;
	ed.nEdgeStrengthMax = 15;
	if (m_TaskNode.uSubType==1)
	{

		Annulus an;
		an.center = { 0, 0 };
		an.innerRadius = 10;
		an.outerRadius = 100;
		an.startAngle = 0;
		an.endAngle = 359;
		vArcSearch.push_back(an);
		ed.SearchArea.annulus = &vArcSearch.back();
		ed.bIndexSearch = vArcSearch.size() - 1;
	}
	else{
		RotatedRect rorc = { 0 };
		rorc.width = 200;
		rorc.height = 100;
		vRcSearch.push_back(rorc);
		ed.SearchArea.rotatedRect = &vRcSearch.back();
		ed.bIndexSearch = vRcSearch.size() - 1;
	}
	ed.bType = m_TaskNode.uSubType;
	vEdgeData.push_back(ed);
	return TRUE;
}

void* CEdgeFncParam::GetProcessResults()
{
	void* ru;
	if (m_TaskNode.uSubType)
		ru = &vProcessCirclData;
	else
		ru = &vProcessLineData;
	return ru;
}

void CEdgeFncParam::ClearProcessResults()
{
	vProcessCirclData.clear();
	vProcessLineData.clear();
}

UINT CEdgeFncParam::GetSizeOfResults()
{
	if (m_TaskNode.uSubType)
		return vProcessCirclData.size();
	return vProcessLineData.size();
}

UINT CEdgeFncParam::GetPointCount()
{
	if (m_TaskNode.uSubType)
		return 2*vProcessCirclData.size();
	return 6*vProcessLineData.size();
}

UINT CEdgeFncParam::GetAngleCount()
{
	if (m_TaskNode.uSubType)
		return 0;
	return 2*vProcessLineData.size();
}


void CEdgeFncParam::_Serialize(CArchive& ar, std::vector<EdgeDataEx>& ed)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = ed.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << ed.at(i).bType;
			ar << ed.at(i).bIndexSearch;
			ar << ed.at(i).nDir;
			ar << ed.at(i).nEdgeStrength;
			ar << ed.at(i).nKernelSize;
			ar << ed.at(i).nWidth;
			ar << ed.at(i).nGap;
			ar << ed.at(i).nEdgeStrengthMax;
			ar << ed.at(i).nEdgeLengthMin;
			ar << ed.at(i).nEdgeLengthMax;
			ar << ed.at(i).nRadiusMin;
			ar << ed.at(i).nRadiusMax;
		}
	}
	else
	{
		ar >> nSize;
		ed.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> ed.at(i).bType;
			ar >> ed.at(i).bIndexSearch;
			ar >> ed.at(i).nDir;
			ar >> ed.at(i).nEdgeStrength;
			ar >> ed.at(i).nKernelSize;
			ar >> ed.at(i).nWidth;
			ar >> ed.at(i).nGap;
			ar >> ed.at(i).nEdgeStrengthMax;
			ar >> ed.at(i).nEdgeLengthMin;
			ar >> ed.at(i).nEdgeLengthMax;
			ar >> ed.at(i).nRadiusMin;
			ar >> ed.at(i).nRadiusMax;
		}
	}
}

void CEdgeFncParam::_Serialize(CArchive& ar, std::vector<RotatedRect>& rorc)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = rorc.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << rorc.at(i).top;
			ar << rorc.at(i).left;
			ar << rorc.at(i).height;
			ar << rorc.at(i).width;
			ar << rorc.at(i).angle;
		}
	}
	else
	{
		ar >> nSize;
		rorc.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> rorc.at(i).top;
			ar >> rorc.at(i).left;
			ar >> rorc.at(i).height;
			ar >> rorc.at(i).width;
			ar >> rorc.at(i).angle;
		}
	}
}

void CEdgeFncParam::_Serialize(CArchive& ar, std::vector<Annulus>& anlus)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = anlus.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << anlus.at(i).center.x;
			ar << anlus.at(i).center.y;
			ar << anlus.at(i).innerRadius;
			ar << anlus.at(i).outerRadius;
			ar << anlus.at(i).startAngle;
			ar << anlus.at(i).endAngle;
		}
	}
	else
	{
		ar >> nSize;
		anlus.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> anlus.at(i).center.x;
			ar >> anlus.at(i).center.y;
			ar >> anlus.at(i).innerRadius;
			ar >> anlus.at(i).outerRadius;
			ar >> anlus.at(i).startAngle;
			ar >> anlus.at(i).endAngle;
		}
	}
}

void CEdgeFncParam::_Serialize(CArchive& ar, std::vector<MyEdgeReport>& er)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = er.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << er.at(i).EdgeCoords.start.x;
			ar << er.at(i).EdgeCoords.start.y;
			ar << er.at(i).EdgeCoords.end.x;
			ar << er.at(i).EdgeCoords.end.y;
			ar << er.at(i).caliEdgeCoords.start.x;
			ar << er.at(i).caliEdgeCoords.start.y;
			ar << er.at(i).caliEdgeCoords.end.x;
			ar << er.at(i).caliEdgeCoords.end.y;
			ar << er.at(i).LineCenter.x;
			ar << er.at(i).LineCenter.y;
			ar << er.at(i).LineCenterCali.x;
			ar << er.at(i).LineCenterCali.y;
			ar << er.at(i).angle;
			ar << er.at(i).caliAngle;
			ar << er.at(i).score;
			ar << er.at(i).straightness;
			ar << er.at(i).avgSNR;
		}
	}
	else
	{
		ar >> nSize;
		er.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> er.at(i).EdgeCoords.start.x;
			ar >> er.at(i).EdgeCoords.start.y;
			ar >> er.at(i).EdgeCoords.end.x;
			ar >> er.at(i).EdgeCoords.end.y;
			ar >> er.at(i).caliEdgeCoords.start.x;
			ar >> er.at(i).caliEdgeCoords.start.y;
			ar >> er.at(i).caliEdgeCoords.end.x;
			ar >> er.at(i).caliEdgeCoords.end.y;
			ar >> er.at(i).LineCenter.x;
			ar >> er.at(i).LineCenter.y;
			ar >> er.at(i).LineCenterCali.x;
			ar >> er.at(i).LineCenterCali.y;
			ar >> er.at(i).angle;
			ar >> er.at(i).caliAngle;
			ar >> er.at(i).score;
			ar >> er.at(i).straightness;
			ar >> er.at(i).avgSNR;
		}
	}
}

void CEdgeFncParam::_Serialize(CArchive& ar, std::vector<CirclReport>& cr)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = cr.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << cr.at(i).centerCali.x;
			ar << cr.at(i).centerCali.y;
			ar << cr.at(i).radiusCali;
			ar << cr.at(i).center.x;
			ar << cr.at(i).center.y;
			ar << cr.at(i).radius;
			ar << cr.at(i).roundness;
			ar << cr.at(i).avgStrength;
			ar << cr.at(i).avgSNR;
		}
	}
	else
	{
		ar >> nSize;
		cr.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> cr.at(i).centerCali.x;
			ar >> cr.at(i).centerCali.y;
			ar >> cr.at(i).radiusCali;
			ar >> cr.at(i).center.x;
			ar >> cr.at(i).center.y;
			ar >> cr.at(i).radius;
			ar >> cr.at(i).roundness;
			ar >> cr.at(i).avgStrength;
			ar >> cr.at(i).avgSNR;
		}
	}
}


//灰度形态变换
/************************************************************************/
/*                                                                      */
//扩张，灰阶扩张术。
//膨胀增加了具有更高强度的邻居所包围的每个像素的亮度。

//侵蚀，灰度侵蚀操作。
//侵蚀降低了具有较低强度的邻居所围绕的像素的亮度。
//
//关闭，灰度扩张，然后是灰度侵蚀。
//关闭可消除明亮区域中分离的暗点并使边界平滑。

//开放，灰度侵蚀，然后是灰度扩张。
//打开可消除黑暗区域中隔离的亮点并平滑边界。
//
//关闭和打开操作的正确关闭，有限和双重组合。
//正确关闭可消除明亮区域中隔离的暗像素，并平滑暗区域的边界。

//打开和关闭操作的正确打开，有限和双重组合。
//正确打开可消除暗区中隔离的明亮像素，并平滑明亮区域的边界。
//
//Gradient In提取粒子的内部轮廓。

//Gradient Out提取粒子的外部轮廓。

//自动中位数，开合的双重组合。
//基于结构元素，简化对象，以便它们具有更少的细节。

//厚,通过向对象添加与结构元素中指定的模式匹配的零件来更改对象的形状。
//增厚有助于填充孔并沿物体边缘平滑直角。

//细化,通过消除与结构元素中指定的模式匹配的对象部分来更改对象的形状。
//细化对于移除背景中隔离的单个像素和沿对象边缘的直角非常有用。

//删除小对象,删除小对象。
//小对象由移除对象所需的侵蚀次数（在迭代次数中指定）定义。

//删除大对象,删除大对象。
//大对象由未删除对象的侵蚀次数（在迭代中指定）定义。

//删除边框对象,消除触摸图像边框的粒子。

//填充孔,填充粒子中的孔。孔的像素值为1.

//凸壳,计算物体的凸包。

//Danielsson,创建一个距离图。为每个像素指定一个灰度值，该灰度值等于到对象边界的最短距离，该距离可能是对象内的一个洞。

//标签,对象使用等于图像中对象数量的灰度值加上背景区域中使用的灰度0来生成带标签的图像。

/************************************************************************/
IMPLEMENT_SERIAL(CMorphFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CMorphFncParam::CMorphFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("形态变换"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_MORPH;
	/*灰度*/
	options.SetAtGrow(0, _T("膨胀"));
	options.SetAtGrow(1, _T("侵蚀"));
	options.SetAtGrow(2, _T("消暗点1"));
	options.SetAtGrow(3, _T("消亮点1"));
	options.SetAtGrow(4, _T("消暗点2"));
	options.SetAtGrow(5, _T("消亮点2"));
	options.SetAtGrow(6, _T("中和"));
	/*二值图*/
	options.SetAtGrow(7, _T("外轮廓"));
	options.SetAtGrow(8, _T("内轮廓"));
	options.SetAtGrow(9, _T("增厚"));
	options.SetAtGrow(10, _T("细化"));
	/*二值图高级*/
	options.SetAtGrow(11, _T("移除小对象"));
	options.SetAtGrow(12, _T("移除大对象"));
	options.SetAtGrow(13, _T("移除边缘对象"));
	options.SetAtGrow(14, _T("填充孔洞"));
	options.SetAtGrow(15, _T("包裹对象"));
	options.SetAtGrow(16, _T("生成距离图"));
}

// CMorphFncParam::CMorphFncParam(CMorphFncParam& mfp) :CVisionFncParam(mfp)
// {
// 
// }

CMorphFncParam::~CMorphFncParam()
{

}

UINT CMorphFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CMorphFncParam::SetParamSize(UINT nCount)
{
	vMorphData.resize(nCount);
}

UINT CMorphFncParam::GetParamSize()
{
	return vMorphData.size();
}

BOOL CMorphFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vMorphData.size())
	{
		vMorphData.at(nIndex) = *((MorphotogyData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CMorphFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vMorphData.at(nIndex);
	}
	return pa;
}

void CMorphFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar,vMorphData);
}


VisionFncType CMorphFncParam::GetType()
{
	return TYPE_MORPH;
}

BOOL CMorphFncParam::AddParam()
{
	MorphotogyData md = {0,1,1,1};
	vMorphData.push_back(md);
	return TRUE;

}

void CMorphFncParam::_Serialize(CArchive& ar, std::vector<MorphotogyData>& gm)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = gm.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << gm.at(i).bType;
			ar << gm.at(i).bIteration;
			ar << gm.at(i).bKernelType;
			ar << gm.at(i).bKernelSize;
		}
	}
	else
	{
		ar >> nSize;
		gm.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> gm.at(i).bType;
			ar >> gm.at(i).bIteration;
			ar >> gm.at(i).bKernelType;
			ar >> gm.at(i).bKernelSize;
		}
	}
}
//二值图高级过滤
/************************************************************************/
/*                                                                      */
/************************************************************************/
IMPLEMENT_SERIAL(CObjFiltersFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CObjFiltersFncParam::CObjFiltersFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("对象过滤"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_OBJFILTER;
	options.SetAtGrow(0, _T("对象质心X"));
	options.SetAtGrow(1, _T("对象质心Y"));
	options.SetAtGrow(2, _T("对象起点X"));
	options.SetAtGrow(3, _T("对象起点Y"));

	options.SetAtGrow(4, _T("粒径起点X"));
	options.SetAtGrow(5, _T("粒径起点Y"));
	options.SetAtGrow(6, _T("粒径尾点X"));
	options.SetAtGrow(7, _T("粒径尾点Y"));

	options.SetAtGrow(8, _T("最长水平段起点X"));
	options.SetAtGrow(9, _T("最长水平段尾点X"));
	options.SetAtGrow(10, _T("最长水平段Y"));

	options.SetAtGrow(11, _T("外矩形宽"));
	options.SetAtGrow(12, _T("外矩形高"));
	options.SetAtGrow(13, _T("外矩形对角线长"));

	options.SetAtGrow(14, _T("对象周长"));
	options.SetAtGrow(15, _T("包裹周长"));
	options.SetAtGrow(16, _T("孔洞周长"));
	options.SetAtGrow(17, _T("粒径长"));

	options.SetAtGrow(18, _T("等效椭圆长轴"));
	options.SetAtGrow(19, _T("等效椭圆短轴"));
	options.SetAtGrow(20, _T("等效椭圆短轴2"));

	options.SetAtGrow(21, _T("等效矩形长轴"));
	options.SetAtGrow(22, _T("等效矩形短轴"));
	options.SetAtGrow(23, _T("等效矩形对角线"));
	options.SetAtGrow(24, _T("等效矩形短轴2"));

	options.SetAtGrow(25, _T("平均水平长"));
	options.SetAtGrow(26, _T("平均垂直高"));

	options.SetAtGrow(27, _T("面积/周长"));
	options.SetAtGrow(28, _T("等面积圆径"));
	options.SetAtGrow(29, _T("有效像素面积"));
	options.SetAtGrow(30, _T("空孔面积和"));
	options.SetAtGrow(31, _T("占地面积"));
	options.SetAtGrow(32, _T("包裹面积"));

	options.SetAtGrow(33, _T("空孔数"));
	options.SetAtGrow(34, _T("水平段数"));
	options.SetAtGrow(35, _T("垂直段数"));
	options.SetAtGrow(36, _T("方向角"));
	options.SetAtGrow(37, _T("粒径方向角"));
	options.SetAtGrow(38, _T("有效/占地面积"));

	options.SetAtGrow(39, _T("等效椭圆长宽比"));
	options.SetAtGrow(40, _T("等效矩形长宽比"));
	options.SetAtGrow(41, _T("延伸系数"));
	options.SetAtGrow(42, _T("矩形率"));
	options.SetAtGrow(43, _T("圆形率"));

}

CObjFiltersFncParam::~CObjFiltersFncParam()
{

}

UINT CObjFiltersFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CObjFiltersFncParam::SetParamSize(UINT nCount)
{
	vObjFilters.resize(nCount);
}

UINT CObjFiltersFncParam::GetParamSize()
{
	return vObjFilters.size();
}

BOOL CObjFiltersFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vObjFilters.size())
	{
		vObjFilters.at(nIndex) = *((ObjFilterOptions*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CObjFiltersFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vObjFilters.at(nIndex);
	}
	return pa;
}

void CObjFiltersFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vObjFilters);
}


VisionFncType CObjFiltersFncParam::GetType()
{
	return TYPE_OBJFILTER;
}

BOOL CObjFiltersFncParam::AddParam()
{
	ObjFilterOptions ofd = {0};
	vObjFilters.push_back(ofd);
	return TRUE;
}
void CObjFiltersFncParam::_Serialize(CArchive& ar, std::vector<ObjFilterOptions>& ofd)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = ofd.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << ofd.at(i).bAction;
			ar << ofd.at(i).bUse8C;
			ar << ofd.at(i).bRejectBorder;
			ar << ofd.at(i).bFillHoles;

			ar << ofd.at(i).cArea.top;
			ar << ofd.at(i).cArea.left;
			ar << ofd.at(i).cArea.height;
			ar << ofd.at(i).cArea.width;
			ar << ofd.at(i).cArea.angle;
			_Serialize(ar,ofd.at(i).vObjFilters);
		}
	}
	else
	{
		ar >> nSize;
		ofd.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> ofd.at(i).bAction;
			ar >> ofd.at(i).bUse8C;
			ar >> ofd.at(i).bRejectBorder;
			ar >> ofd.at(i).bFillHoles;

			ar >> ofd.at(i).cArea.top;
			ar >> ofd.at(i).cArea.left;
			ar >> ofd.at(i).cArea.height;
			ar >> ofd.at(i).cArea.width;
			ar >> ofd.at(i).cArea.angle;
			_Serialize(ar, ofd.at(i).vObjFilters);
		}
	}
}

void CObjFiltersFncParam::_Serialize(CArchive& ar, std::vector<ObjFilterData>& ofd)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = ofd.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << ofd.at(i).bType;
			ar << ofd.at(i).bExclude;
			ar << ofd.at(i).fMin;
			ar << ofd.at(i).fMax;
		}
	}
	else
	{
		ar >> nSize;
		ofd.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> ofd.at(i).bType;
			ar >> ofd.at(i).bExclude;
			ar >> ofd.at(i).fMin;
			ar >> ofd.at(i).fMax;
		}
	}
}

//二值图对象属性提取
/************************************************************************/
/*                                                                      */
/************************************************************************/
IMPLEMENT_SERIAL(CObjAnalysisFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CObjAnalysisFncParam::CObjAnalysisFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("提取对象属性"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_OBJANALYSE;
	options.SetAtGrow(0, _T("对象质心"));
	options.SetAtGrow(1, _T("对象起点"));
	options.SetAtGrow(2, _T("外接矩形"));//对角线

	options.SetAtGrow(3, _T("粒径起点"));
	options.SetAtGrow(4, _T("粒径尾点"));

	options.SetAtGrow(5, _T("水平切片最长段"));//起点+右X


	options.SetAtGrow(6, _T("对象周长"));
	options.SetAtGrow(7, _T("包裹周长"));
	options.SetAtGrow(8, _T("孔洞周长"));
	options.SetAtGrow(9, _T("粒径长"));

	options.SetAtGrow(10, _T("等效椭圆轴长"));//长、短轴+短轴2

	options.SetAtGrow(11, _T("等效矩形边长"));//长、短边+对角线长+短边2

	options.SetAtGrow(12, _T("水平及垂直平均长"));//水平平均长+垂直平均长

	options.SetAtGrow(13, _T("面积/周长比"));//水力半径
	options.SetAtGrow(14, _T("等面积圆径"));
	options.SetAtGrow(15, _T("有效像素面积"));
	options.SetAtGrow(16, _T("空孔面积和"));
	options.SetAtGrow(17, _T("占地面积"));
	options.SetAtGrow(18, _T("包裹面积"));

	options.SetAtGrow(19, _T("空孔数"));
	options.SetAtGrow(20, _T("水平切片数"));
	options.SetAtGrow(21, _T("垂直切片数"));
	options.SetAtGrow(22, _T("方向角"));//惯性矩线角
	options.SetAtGrow(23, _T("粒径方向角"));
	options.SetAtGrow(24, _T("有效/占地面积比"));
	options.SetAtGrow(25, _T("等效椭圆长/短比"));
	options.SetAtGrow(26, _T("等效矩形长/短比"));

	options.SetAtGrow(27, _T("延伸系数"));
	options.SetAtGrow(28, _T("矩形度"));
	options.SetAtGrow(29, _T("圆形度"));
	options.SetAtGrow(30, _T("粒子总数"));

}

CObjAnalysisFncParam::~CObjAnalysisFncParam()
{

}

UINT CObjAnalysisFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CObjAnalysisFncParam::SetParamSize(UINT nCount)
{
	vObjAnalysis.resize(nCount);
}

UINT CObjAnalysisFncParam::GetParamSize()
{
	return vObjAnalysis.size();
}

BOOL CObjAnalysisFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vObjAnalysis.size())
	{
		vObjAnalysis.at(nIndex) = *((ObjAnalysData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CObjAnalysisFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vObjAnalysis.at(nIndex);
	}
	return pa;
}

void CObjAnalysisFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vObjAnalysis);
}


VisionFncType CObjAnalysisFncParam::GetType()
{
	return TYPE_OBJANALYSE;
}

BOOL CObjAnalysisFncParam::AddParam()
{
	ObjAnalysData ofd = { 0 };
	ofd.bUse8C = TRUE;
	vObjAnalysis.push_back(ofd);
	return TRUE;
}

void* CObjAnalysisFncParam::GetProcessResults()
{
	void* ru;
	ru = &vProcessData;
	return ru;
}

void CObjAnalysisFncParam::ClearProcessResults()
{
	vProcessData.clear();
}

UINT CObjAnalysisFncParam::GetSizeOfResults()
{
	return vProcessData.size();
}

UINT CObjAnalysisFncParam::GetPointCount()
{
	UINT ncount(0);
	UINT nTotal(0);
	if (vObjAnalysis.empty() || vProcessData.empty())
		return 0;
	nTotal = vProcessData.size();
	switch (vObjAnalysis.at(0).bType)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
		nTotal /= 2;
		ncount = nTotal;
		break;
	case 5:
		nTotal /= 3;
		ncount = nTotal;
		break;
	default:
		break;
	}
	return ncount;
}

UINT CObjAnalysisFncParam::GetAngleCount()
{
	UINT ncount(0);
	UINT nTotal(0);
	if (vObjAnalysis.empty() || vProcessData.empty())
		return 0;
	nTotal = vProcessData.size();
	switch (vObjAnalysis.at(0).bType)
	{
	case 22:
	case 23:
		ncount = nTotal;
		break;
	default:
		break;
	}
	return ncount;
}

void CObjAnalysisFncParam::_Serialize(CArchive& ar, std::vector<ObjAnalysData>& oad)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = oad.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << oad.at(i).bType;
			ar << oad.at(i).bUse8C;
			ar << oad.at(i).bCalib;
			ar << oad.at(i).nIndex;
		}
	}
	else
	{
		ar >> nSize;
		oad.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> oad.at(i).bType;
			ar >> oad.at(i).bUse8C;
			ar >> oad.at(i).bCalib;
			ar >> oad.at(i).nIndex;
		}
	}
}
//二值化
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CThresholdFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CThresholdFncParam::CThresholdFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("图像二值化"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_THRESHOLD;
	options.SetAtGrow(0, _T("手动"));
	options.SetAtGrow(1, _T("自动1"));
	options.SetAtGrow(2, _T("自动2"));
	options.SetAtGrow(3, _T("自动3"));
	options.SetAtGrow(4, _T("自动4"));
	options.SetAtGrow(5, _T("自动5"));
	options.SetAtGrow(6, _T("局部参考1"));
	options.SetAtGrow(7, _T("局部参考2"));
	options.SetAtGrow(8, _T("局部参考3"));
	options.SetAtGrow(9, _T("局部参考4"));
}

// CThresholdFncParam::CThresholdFncParam(CThresholdFncParam& vfp) :CVisionFncParam(vfp)
// {
// 
// }

CThresholdFncParam::~CThresholdFncParam()
{

}

UINT CThresholdFncParam::GetSubTypeCount()
{
	return TypeCount;
}

void CThresholdFncParam::SetParamSize(UINT nCount)
{
	vThresholdData.resize(nCount);
}

UINT CThresholdFncParam::GetParamSize()
{
	return vThresholdData.size();
}

BOOL CThresholdFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vThresholdData.size())
	{
		vThresholdData.at(nIndex) = *((ThData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CThresholdFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vThresholdData.at(nIndex);
	}
	return pa;
}

void CThresholdFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vThresholdData);
}


VisionFncType CThresholdFncParam::GetType()
{
	return TYPE_THRESHOLD;
}

BOOL CThresholdFncParam::AddParam()
{
	ThData td = {0};
	vThresholdData.push_back(td);
	return TRUE;
}

void CThresholdFncParam::_Serialize(CArchive& ar, std::vector<ThData>& thd)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = thd.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << thd.at(i).bType;
			ar << thd.at(i).bLookfor;
			ar << thd.at(i).nMode;
			ar << thd.at(i).bMin;
			ar << thd.at(i).bMax;
			ar << thd.at(i).fSigma;
			ar << thd.at(i).fCharPercent;

			ar << thd.at(i).rcRange.top;
			ar << thd.at(i).rcRange.left;
			ar << thd.at(i).rcRange.height;
			ar << thd.at(i).rcRange.width;
			ar << thd.at(i).rcRange.angle;
		}
	}
	else
	{
		ar >> nSize;
		thd.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> thd.at(i).bType;
			ar >> thd.at(i).bLookfor;
			ar >> thd.at(i).nMode;
			ar >> thd.at(i).bMin;
			ar >> thd.at(i).bMax;
			ar >> thd.at(i).fSigma;
			ar >> thd.at(i).fCharPercent;
			ar >> thd.at(i).rcRange.top;
			ar >> thd.at(i).rcRange.left;
			ar >> thd.at(i).rcRange.height;
			ar >> thd.at(i).rcRange.width;
			ar >> thd.at(i).rcRange.angle;
		}
	}
}

//测量
// Distance—Computes the distance between two selected points.
// Mid Point—Finds the center of a segment defined by two selected points.
// Perpendicular Projection—Locates the perpendicular projection of the third point you selected onto a line specified by the first two points you selected.
// Lines Intersection—Locates the intersection of the lines specified by the first two points you select and the last two points you select.
// Angle from Horizontal—Finds the counterclockwise angle from the horizontal axis to a line specified by two points.
// Angle from Vertical—Finds the counterclockwise angle from the vertical axis to a line specified by two points.
// Angle Defined by 3 Points—Finds the counterclockwise angle between three points, where the second point is the vertex.
// Angle Defined by 4 Points—Finds the counterclockwise angle between the lines specified by the first two points you select and the last two points you select.
// Bisecting Line—Finds the line bisecting the counterclockwise angle formed by two lines, where the first two points you select create the first line and the second two points you select create the second line.
// Mid Line—Finds a line midway between the line specified by the first two points you select and the third point you select.The new line is parallel to the line specified by the first two points you select.
// Center of Mass—Finds the center of mass of two or more points you select.
// Area—Computes the area of a polygon, where the vertices are points you select.
// Line Fit—Fits a straight line to a set of two or more points.
// Circle Fit—Fits a circle to a set of three or more points.
// Ellipse Fit—Fits an ellipse to a set of six or more points.
IMPLEMENT_SERIAL(CMeasureFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CMeasureFncParam::CMeasureFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("测量与拟合"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_MEASURE;
	options.SetAtGrow(0, _T("求两点间距"));//2-double
	options.SetAtGrow(1, _T("求两点中点"));//2-double*2(1点)
	options.SetAtGrow(2, _T("求点到线投影\r\n"));//3-double*3(1点)(距离)
	options.SetAtGrow(3, _T("求两线交点"));//4-double*2(1点)
	options.SetAtGrow(4, _T("求水平角\r\n"));//2-double(角)
	options.SetAtGrow(5, _T("求垂直角\r\n"));//2-double(角)
	options.SetAtGrow(6, _T("3点夹角\r\n"));//3-double(角)
	options.SetAtGrow(7, _T("4点夹角\r\n"));//4-double(角)
	options.SetAtGrow(8, _T("求两线等分线\r\n"));//4-double*5(2点)(角)
	options.SetAtGrow(9, _T("求点线中间线\r\n"));//3-double*5(2点)(角)
	options.SetAtGrow(10, _T("求形心\r\n"));//2-double*2(1点)
	options.SetAtGrow(11, _T("求封闭面积\r\n"));//3-double
	options.SetAtGrow(12, _T("拟合直线\r\n"));//2-double*5(2点)(角)
	options.SetAtGrow(13, _T("拟合圆\r\n"));//3-double*4(1点)(半径)(面积)
	options.SetAtGrow(14, _T("拟合椭圆\r\n"));//6-double*12(1点)(2线)(面积)(角)
}

CMeasureFncParam::~CMeasureFncParam()
{

}

UINT CMeasureFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CMeasureFncParam::GetType()
{
	return TYPE_MEASURE;
}

BOOL CMeasureFncParam::AddParam()
{
	UINT nCount;
	PointFrom pa = { 0 };
	switch (m_TaskNode.uSubType)
	{
	case 0:
	case 1:
	case 4:
	case 5:
		nCount = 2;
		break;
	case 2:
	case 6:
	case 9:
		nCount = 3;
		break;
	case 3:
	case 7:
	case 8:
		nCount = 4;
		break;
	case 10:
	case 12:
		nCount = 2;
		break;
	case 13:
	case 11:
		nCount = 3;
	case 14:
		nCount = 6;
		break;
	default:
		vParamsFrom.clear();
		return FALSE;
		break;
	}
	vParamsFrom.assign(nCount, pa);
	return TRUE;
}

BOOL CMeasureFncParam::AddParam(PointFrom& add)
{
	vParamsFrom.push_back(add);
	return vParamsFrom.size();
}

void CMeasureFncParam::SetParamSize(UINT nCount)
{
	if (nCount)
	{
		PointFrom pa = { 0 };
		vParamsFrom.assign(nCount, pa);
	}
	else
		vParamsFrom.clear();
}

UINT CMeasureFncParam::GetParamSize()
{
	return vParamsFrom.size();
}

BOOL CMeasureFncParam::SetParam(UINT nIndex, void* pu)
{
	PointFrom pa = *((PointFrom*)pu);
	if (nIndex < vParamsFrom.size())
	{
		vParamsFrom.at(nIndex) = pa;
		return TRUE;
	}
	return FALSE;
}

void* CMeasureFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < vParamsFrom.size())
	{
		pa = &vParamsFrom.at(nIndex);
	}
	return pa;
}

void CMeasureFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vParamsFrom);
}

void* CMeasureFncParam::GetProcessResults()
{
	void* ru;
	ru = &vProcessData;
	return ru;
}

void CMeasureFncParam::ClearProcessResults()
{
	vProcessData.clear();
}

UINT CMeasureFncParam::GetSizeOfResults()
{
	return vProcessData.size();
}

UINT CMeasureFncParam::GetPointCount()
{
	UINT ncount(0);
	UINT nTotal(0);
	if (vParamsFrom.empty() || vProcessData.empty())
		return 0;
	nTotal = vProcessData.size();
	switch (m_TaskNode.uSubType)
	{
	case 1:
	case 3:
	case 10:
		nTotal /= 2;
		ncount = nTotal;
		break;
	case 2:
		nTotal /= 3;
		ncount = nTotal;
		break;
	case 8:
	case 9:
	case 12:
		nTotal /= 5;
		ncount = nTotal;
		break;
	case 13:
	case 14:
		nTotal /= 4;
		ncount = nTotal;
		break;
	default:
		break;
	}
	return ncount;
}

UINT CMeasureFncParam::GetAngleCount()
{
	UINT ncount(0);
	UINT nTotal(0);
	if (vParamsFrom.empty() || vProcessData.empty())
		return 0;
	nTotal = vProcessData.size();
	switch (m_TaskNode.uSubType)
	{
	case 4:
	case 5:
	case 6:
	case 7:
		ncount = nTotal;
		break;
	case 8:
	case 9:
	case 12:
		nTotal /= 5;
		ncount = nTotal;
		break;
	case 14:
		nTotal /= 12;
		ncount = nTotal;
		break;
	default:
		break;
	}
	return ncount;
}

void CMeasureFncParam::_Serialize(CArchive& ar, std::vector<PointFrom>& mn)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mn.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			//			ar << mn.at(i).nType;
			ar << mn.at(i).nResultFrom;
			ar << mn.at(i).nResultIndex;
			ar << mn.at(i).nSubIndex;
		}
	}
	else
	{
		ar >> nSize;
		mn.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			//			ar >> mn.at(i).nType;
			ar >> mn.at(i).nResultFrom;
			ar >> mn.at(i).nResultIndex;
			ar >> mn.at(i).nSubIndex;
		}
	}
}

IMPLEMENT_SERIAL(CCoordFncParam, CObject, 0 | VERSIONABLE_SCHEMA)

CCoordFncParam::CCoordFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("参考坐标系"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_COORD;
	options.SetAtGrow(0, _T("XY坐标与角度"));//
	options.SetAtGrow(1, _T("XY坐标"));//
// 	options.SetAtGrow(2, _T("角度"));//
}

CCoordFncParam::~CCoordFncParam()
{
}

UINT CCoordFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CCoordFncParam::GetType()
{
	return TYPE_COORD;
}

void CCoordFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vCoordParams);
	_Serialize(ar, vModelData);
}

void CCoordFncParam::SetParamSize(UINT nCount)
{
	CoordBuilder pa = { 0 };
	vCoordParams.assign(nCount, pa);
	CoordinateSystem cs = { 0 };
	vModelData.assign(nCount, cs);
}

UINT CCoordFncParam::GetParamSize()
{
	return vCoordParams.size();
}

BOOL CCoordFncParam::SetParam(UINT nIndex, void* pu)
{
	CoordBuilder pa = *((CoordBuilder*)pu);
	if (nIndex < vCoordParams.size())
	{
		vCoordParams.at(nIndex) = pa;
		return TRUE;
	}
	return FALSE;
}

BOOL CCoordFncParam::AddParam()
{
	CoordBuilder pa = { 0};
	vCoordParams.push_back(pa);
	CoordinateSystem cs = { 0 };
	vModelData.push_back(cs);
	return TRUE;
}

void* CCoordFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vCoordParams.at(nIndex);
	}
	return pa;
}

void* CCoordFncParam::GetModelResults()
{
	void* ru;
	ru = &vModelData;
	return ru;
}

void* CCoordFncParam::GetProcessResults()
{
	void* ru;
	ru = &vProcessData;
	return ru;
}

CoordinateSystem CCoordFncParam::GetProcessResultsDiff(UINT nIndex)
{
	CoordinateSystem cs = {0};
	if (nIndex<vProcessData.size())
	{
		cs = vProcessData.at(nIndex);
	}
	if (nIndex < vModelData.size())
	{
		cs.origin.x -= vModelData.at(nIndex).origin.x;
		cs.origin.y -= vModelData.at(nIndex).origin.y;
		cs.angle -= vModelData.at(nIndex).angle;
	}
	return cs;
}

void CCoordFncParam::ClearProcessResults()
{
	vProcessData.clear();
}

UINT CCoordFncParam::GetSizeOfModelResults()
{
	return vModelData.size();
}

UINT CCoordFncParam::GetSizeOfResults()
{
	return vProcessData.size();
}

UINT CCoordFncParam::GetPointCount()
{
	return GetSizeOfResults();
}

UINT CCoordFncParam::GetAngleCount()
{
	return GetSizeOfResults();
}

void CCoordFncParam::_Serialize(CArchive& ar, std::vector<CoordinateSystem>& tc)
{
	UINT i(0), j(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = tc.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			j = tc.at(i).axisOrientation;
			ar << tc.at(i).origin.x;
			ar << tc.at(i).origin.y;
			ar << tc.at(i).angle;
			ar << j;
		}
	}
	else
	{
		ar >> nSize;
		tc.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> tc.at(i).origin.x;
			ar >> tc.at(i).origin.y;
			ar >> tc.at(i).angle;
			ar >> j;
			tc.at(i).axisOrientation = (AxisOrientation)j;
		}
	}
}

void CCoordFncParam::_Serialize(CArchive& ar, std::vector<CoordBuilder>& cb)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = cb.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << cb.at(i).nType;
			ar << cb.at(i).nPointFrom;
			ar << cb.at(i).nResultIndex4Point;
			ar << cb.at(i).nPointIndex;
			ar << cb.at(i).nAngleFrom;
			ar << cb.at(i).nResultIndex4Angle;
			ar << cb.at(i).nAngleIndex;
		}
	}
	else
	{
		ar >> nSize;
		cb.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> cb.at(i).nType;
			ar >> cb.at(i).nPointFrom;
			ar >> cb.at(i).nResultIndex4Point;
			ar >> cb.at(i).nPointIndex;
			ar >> cb.at(i).nAngleFrom;
			ar >> cb.at(i).nResultIndex4Angle;
			ar >> cb.at(i).nAngleIndex;
		}
	}
}

//事件与IO
IMPLEMENT_SERIAL(CMsgEventFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CMsgEventFncParam::CMsgEventFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("通讯事件"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_MSG;
	options.SetAtGrow(0, _T("内部事件"));//
	options.SetAtGrow(1, _T("通讯消息"));//
	options.SetAtGrow(2, _T("外部IO"));//
}

CMsgEventFncParam::~CMsgEventFncParam()
{

}

UINT CMsgEventFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CMsgEventFncParam::GetType()
{
	return TYPE_MSG;
}

BOOL CMsgEventFncParam::AddParam()
{
	TaskMessage tm = {0};
	tm.nPort = -1;
	vMsgParams.push_back(tm);
	return TRUE;
}

void CMsgEventFncParam::SetParamSize(UINT nCount)
{
	TaskMessage tm = { 0 };
	tm.nPort = -1;
	vMsgParams.assign(nCount,tm);
}

UINT CMsgEventFncParam::GetParamSize()
{
	return vMsgParams.size();
}

BOOL CMsgEventFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vMsgParams.size())
	{
		vMsgParams.at(nIndex) = *((TaskMessage*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CMsgEventFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vMsgParams.at(nIndex);
	}
	return pa;
}

void CMsgEventFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vMsgParams);
}

void CMsgEventFncParam::_Serialize(CArchive& ar, std::vector<TaskMessage>& tm)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = tm.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << tm.at(i).bType;
			ar << tm.at(i).nDir;
			ar << tm.at(i).bStatus;
			ar << tm.at(i).nEvent;
			ar << tm.at(i).nPort;
			ar << tm.at(i).nTime;
			ar << tm.at(i).msg;
		}
	}
	else
	{
		ar >> nSize;
		tm.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> tm.at(i).bType;
			ar >> tm.at(i).nDir;
			ar >> tm.at(i).bStatus;
			ar >> tm.at(i).nEvent;
			ar >> tm.at(i).nPort;
			ar >> tm.at(i).nTime;
			ar >> tm.at(i).msg;
		}
	}
}

//图片操作
IMPLEMENT_SERIAL(CImageLoaderFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CImageLoaderFncParam::CImageLoaderFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("图像操作"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_IMG;
	options.SetAtGrow(0, _T("CCD抓取"));//
	options.SetAtGrow(1, _T("保存图片"));//
	options.SetAtGrow(2, _T("加载图像"));//
	options.SetAtGrow(3, _T("录制视频"));//
	options.SetAtGrow(4, _T("停止录制"));//
}

CImageLoaderFncParam::~CImageLoaderFncParam()
{
}

UINT CImageLoaderFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CImageLoaderFncParam::GetType()
{
	return TYPE_IMG;
}

BOOL CImageLoaderFncParam::AddParam()
{
	ImagePack ip = {0};
	ZeroMemory(ip.ImgFilepath, sizeof(ip.ImgFilepath));
	vImageParams.push_back(ip);
	return TRUE;
}

void CImageLoaderFncParam::SetParamSize(UINT nCount)
{
	vImageParams.resize(nCount);
}

UINT CImageLoaderFncParam::GetParamSize()
{
	return vImageParams.size();
}

BOOL CImageLoaderFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vImageParams.size())
	{
		vImageParams.at(nIndex) = *((ImagePack*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CImageLoaderFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vImageParams.at(nIndex);
	}
	return pa;
}

void CImageLoaderFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vImageParams);
}

void CImageLoaderFncParam::_Serialize(CArchive& ar, std::vector<ImagePack>& ip)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = ip.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << ip.at(i).bType;
			ar << ip.at(i).nIndex;
			ar << ip.at(i).nTime;
			for (int j = 0; j < 256; j++)
				ar << ip.at(i).ImgFilepath[j];
		}
	}
	else
	{
		ar >> nSize;
		ip.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> ip.at(i).bType;
			ar >> ip.at(i).nIndex;
			ar >> ip.at(i).nTime;
			for (int j = 0; j < 256; j++)
				ar >> ip.at(i).ImgFilepath[j];
		}
	}
}

//读码操作
IMPLEMENT_SERIAL(CCodeReaderFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CCodeReaderFncParam::CStringMap	CCodeReaderFncParam::mGradeStandard = CreateSupportStand();
CCodeReaderFncParam::CStringMap	CCodeReaderFncParam::mSupportType = CreateSupportType();

CCodeReaderFncParam::CStringMap& CCodeReaderFncParam::CreateSupportStand(BYTE bCreate )
{
	Dispose = Destroy;
	static CStringMap gradestand;
	static std::vector<CStringArray*> vgradestand;
	CStringArray typelist;
	CStringArray* pNew(NULL);
	for (auto &a : vgradestand)
		SAFE_DELETE(a);
	gradestand.clear();
	if (bCreate == 0)
		return gradestand;
	vgradestand.reserve(4);

	typelist.SetSize(1);
	typelist.SetAtGrow(0, _T("quality_isoiec15416"));
	pNew = new CStringArray;
	pNew->Copy(typelist);
	gradestand[_T("一维码")]=pNew;
	vgradestand.push_back(pNew);

	typelist.SetAtGrow(0, _T("quality_isoiec15415"));
	pNew = new CStringArray;
	pNew->Copy(typelist);
	gradestand[_T("PDF417")] = pNew;
	vgradestand.push_back(pNew);

	typelist.SetSize(2);
	typelist.SetAtGrow(1, _T("quality_aimdpm_1_2006"));
	pNew = new CStringArray;
	pNew->Copy(typelist);
	gradestand[_T("Aztec Code")] = pNew;
	gradestand[_T("QR Code")]=pNew;
	gradestand[_T("Micro QR Code")]=pNew;
	gradestand[_T("GS1 Aztec Code")]=pNew;
	gradestand[_T("GS1 QR Code")]=pNew;
	vgradestand.push_back(pNew);

	typelist.SetSize(3);
	typelist.SetAtGrow(2, _T("quality_semi_t10"));
	pNew = new CStringArray;
	pNew->Copy(typelist);
	gradestand[_T("Data Matrix ECC 200")]=pNew;
	gradestand[_T("GS1 DataMatrix")]=pNew;
	vgradestand.push_back(pNew);
	return gradestand;
}

CCodeReaderFncParam::CStringMap& CCodeReaderFncParam::CreateSupportType(BYTE bCreate )
{
	Dispose = Destroy;
	static CStringMap smType;
	CStringArray* pNew(NULL);
	for (auto &a : smType)
		SAFE_DELETE(a.second);
	smType.clear();
	if (bCreate == 0)
		return smType;

	pNew = new CStringArray;
	pNew->SetSize(8);
	pNew->SetAtGrow(0, _T("Aztec Code"));
	pNew->SetAtGrow(1, _T("Data Matrix ECC 200"));
	pNew->SetAtGrow(2, _T("Micro QR Code"));
	pNew->SetAtGrow(3, _T("PDF417"));
	pNew->SetAtGrow(4, _T("QR Code"));
	pNew->SetAtGrow(5, _T("GS1 Aztec Code"));
	pNew->SetAtGrow(6, _T("GS1 DataMatrix"));
	pNew->SetAtGrow(7, _T("GS1 QR Code"));
	smType[_T("二维码")] = pNew;

	pNew = new CStringArray;
	pNew->SetSize(29);
	pNew->SetAtGrow(0, _T("auto"));
	pNew->SetAtGrow(1, _T("2/5 Industrial"));
	pNew->SetAtGrow(2, _T("2/5 Interleaved"));
	pNew->SetAtGrow(3, _T("Codabar"));
	pNew->SetAtGrow(4, _T("Code 128"));
	pNew->SetAtGrow(5, _T("Code 39"));
	pNew->SetAtGrow(6, _T("Code 93"));
	pNew->SetAtGrow(7, _T("EAN-13 Add-On 2"));
	pNew->SetAtGrow(8, _T("EAN-13 Add-On 5"));
	pNew->SetAtGrow(9, _T("EAN-13"));
	pNew->SetAtGrow(10, _T("EAN-8 Add-On 2"));
	pNew->SetAtGrow(11, _T("EAN-8 Add-On 5"));
	pNew->SetAtGrow(12, _T("EAN-8"));
	pNew->SetAtGrow(13, _T("GS1 DataBar Expanded Stacked"));
	pNew->SetAtGrow(14, _T("GS1 DataBar Expanded"));
	pNew->SetAtGrow(15, _T("GS1 DataBar Limited"));
	pNew->SetAtGrow(16, _T("GS1 DataBar Omnidir"));
	pNew->SetAtGrow(17, _T("GS1 DataBar Stacked Omnidir"));
	pNew->SetAtGrow(18, _T("GS1 DataBar Stacked"));
	pNew->SetAtGrow(19, _T("GS1 DataBar Truncated"));
	pNew->SetAtGrow(20, _T("GS1-128"));
	pNew->SetAtGrow(21, _T("MSI"));
	pNew->SetAtGrow(22, _T("UPC-A Add-On 2"));
	pNew->SetAtGrow(23, _T("UPC-A Add-On 5"));
	pNew->SetAtGrow(24, _T("UPC-A"));
	pNew->SetAtGrow(25, _T("UPC-E Add-On 2"));
	pNew->SetAtGrow(26, _T("UPC-E Add-On 5"));
	pNew->SetAtGrow(27, _T("UPC-E"));
	pNew->SetAtGrow(28, _T("PharmaCode"));
	smType[_T("一维码")]=pNew;
	return smType;
}

void CCodeReaderFncParam::Destroy()
{
	CreateSupportStand(0);
	CreateSupportType(0);
}

CCodeReaderFncParam::CCodeReaderFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("读码"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_DECODER;
	options.SetAtGrow(0, _T("一维码"));//
	options.SetAtGrow(1, _T("二维码"));//
}

CCodeReaderFncParam::~CCodeReaderFncParam()
{

}

UINT CCodeReaderFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CCodeReaderFncParam::GetType()
{
	return TYPE_DECODER;
}

BOOL CCodeReaderFncParam::AddParam()
{
	ReadCodeData rcd = {1,0,0};
	rcd.uOverTime = 1000;
	rcd.strGrade = _T("");
	rcd.strCodeType = _T("Data Matrix ECC 200");
	vCodeParam.push_back(rcd);
	return TRUE;
}

void CCodeReaderFncParam::SetParamSize(UINT nCount)
{
	vCodeParam.resize(nCount);
}

UINT CCodeReaderFncParam::GetParamSize()
{
	return 	vCodeParam.size();

}

BOOL CCodeReaderFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vCodeParam.size())
	{
		vCodeParam.at(nIndex) = *((ReadCodeData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CCodeReaderFncParam::GetParam(UINT nIndex)
{
	void* pcp;
	pcp = NULL;
	if (nIndex < vCodeParam.size())
	{
		pcp = &vCodeParam.at(nIndex);
	}
	return pcp;
}

void* CCodeReaderFncParam::GetProcessResults()
{
	void* ru;
	ru = &vProcessData;
	return ru;
}

UINT CCodeReaderFncParam::GetSizeOfResults()
{
	return vProcessData.size();
}

void CCodeReaderFncParam::ClearProcessResults()
{
	vProcessData.clear();
}

UINT CCodeReaderFncParam::GetPointCount()
{
	return 4 * vProcessData.size();
}

UINT CCodeReaderFncParam::GetAngleCount()
{
	return vProcessData.size();
}

void CCodeReaderFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vCodeParam);
}

void CCodeReaderFncParam::_Serialize(CArchive& ar, std::vector<ReadCodeData>& rcd)
{
	UINT i(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = rcd.size();
		ar << nSize;
		for (auto& a:rcd)
		{
			ar << a.bType;
			ar << a.bFixedType;
			ar << a.uOverTime;
			ar << a.nPreMorph;
			ar << a.nMaskSize;
			ar << a.rcSearch.top;
			ar << a.rcSearch.left;
			ar << a.rcSearch.height;
			ar << a.rcSearch.width;
			ar << a.rcSearch.angle;
			ar << a.strGrade;
			ar << a.strCodeType;
		}
	}
	else
	{
		ar >> nSize;
		rcd.resize(nSize);
		for (auto& a : rcd)
		{
			ar >> a.bType;
			ar >> a.bFixedType;
			ar >> a.uOverTime;
			ar >> a.nPreMorph;
			ar >> a.nMaskSize;
			ar >> a.rcSearch.top;
			ar >> a.rcSearch.left;
			ar >> a.rcSearch.height;
			ar >> a.rcSearch.width;
			ar >> a.rcSearch.angle;
			ar >> a.strGrade;
			ar >> a.strCodeType;
		}
	}
}

CStringArray* CCodeReaderFncParam::GetGradeStandard(CString codetype)
{
	if (codetype.IsEmpty())
		return NULL;
	CStringMap::iterator it;
	it = mGradeStandard.find(codetype);
	if (it!=mGradeStandard.end())
		return mGradeStandard.at(codetype);
	else 
	{
		if (codetype != _T("一维码"))
		{
			CStringArray* p = mSupportType.at(_T("一维码"));
			for (int i=0;p->GetSize();i++)
			{
				if (p->GetAt(i) == codetype)
					return mGradeStandard.at(_T("一维码"));
			}
		}
		return NULL;
	}
}

CStringArray* CCodeReaderFncParam::GetSupporType(CString codetype)
{
	if (codetype.IsEmpty())
		return NULL;
	CStringMap::iterator it;
	it = mSupportType.find(codetype);
	if (it != mSupportType.end())
		return mSupportType.at(codetype);
	else
		return NULL;
}

CStringArray* CCodeReaderFncParam::GetSupporType(int codetype)
{
	if (codetype>=TypeCount)
		return NULL;
	CString str = options.GetAt(codetype);
	CStringMap::iterator it;
	it = mSupportType.find(str);
	if (it != mSupportType.end())
		return mSupportType.at(str);
	else
		return NULL;
}

int CCodeReaderFncParam::GetSupporTypeID(CString codetype)
{
	CStringMap::iterator it;
	for (UINT i = 0; i < GetSubTypeCount();i++)
	{
		const CString& str = options.GetAt(i);
		for (int j = 0; j < mSupportType[str]->GetSize(); j++)
		{
			if (mSupportType[str]->GetAt(j) == codetype)
			{
				return i;
			}
		}
	}
	return -1;
}

//变量操作
IMPLEMENT_SERIAL(CVarFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CVarFncParam::CVarFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("变量操作"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_VARMANAGE;
	options.SetAtGrow(0, _T("赋值"));//
	options.SetAtGrow(1, _T("比较"));//
	options.SetAtGrow(2, _T("运算"));//
}

CVarFncParam::~CVarFncParam()
{
}

UINT CVarFncParam::GetSubTypeCount()
{
	return TypeCount;

}

VisionFncType CVarFncParam::GetType()
{
	return TYPE_VARMANAGE;
}

BOOL CVarFncParam::AddParam()
{
	VarManage vm={0};
	switch (m_TaskNode.uSubType)
	{
	case 0://赋值
		break;
	case 1://比较
		break;
	case 2://运算
		break;
	}
	vm.bType = m_TaskNode.uSubType;
	vVarManageParams.push_back(vm);
	return TRUE;
}

void CVarFncParam::SetParamSize(UINT nCount)
{
	vVarManageParams.resize(nCount);
}

UINT CVarFncParam::GetParamSize()
{
	return vVarManageParams.size();
}

BOOL CVarFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vVarManageParams.size())
	{
		vVarManageParams.at(nIndex) = *((VarManage*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CVarFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vVarManageParams.at(nIndex);
	}
	return pa;
}

void CVarFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vVarManageParams);
}

void CVarFncParam::_Serialize(CArchive& ar, std::vector<VarManage>& vm)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	std::vector<MyParamData>::iterator it;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = vm.size();
		ar << nSize;
		for (auto& c : vm)
		{
			ar << c.bType;
			ar << c.nDir;
			CVisionFncParam::_Serialize(ar, c.m_Data);
		}
	}
	else
	{
		ar >> nSize;
		vm.resize(nSize);
		for (auto& c : vm)
		{
			ar >> c.bType;
			ar >> c.nDir;
			CVisionFncParam::_Serialize(ar, c.m_Data);
		}
	}
}

//运动控制
IMPLEMENT_SERIAL(CMotionFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CMotionFncParam::CMotionFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("运动设置"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_MOTIONMANAGE;
	options.SetAtGrow(0, _T("振镜"));//
	options.SetAtGrow(1, _T("扩展轴"));//
	options.SetAtGrow(2, _T("平台"));//
}

CMotionFncParam::~CMotionFncParam()
{
}

UINT CMotionFncParam::GetSubTypeCount()
{
	return TypeCount;

}

VisionFncType CMotionFncParam::GetType()
{
	return TYPE_MOTIONMANAGE;
}

BOOL CMotionFncParam::AddParam()
{
	MyParamData mpd;
	mpd.nID = 0;
	mpd.type = 0;
	mpd.resultName = _T("X");
	mpd.resultVal.dVal = 0.0;
	MotionParam vm = { 0 };
	vm.bType = 0;
	vm.dSpeed = 2000;
	vm.m_Data.push_back(mpd);
	mpd.resultName = _T("Y");
	vm.m_Data.push_back(mpd);
	vMotionParams.push_back(vm);
	return TRUE;
}

void CMotionFncParam::SetParamSize(UINT nCount)
{
	vMotionParams.resize(nCount);
}

UINT CMotionFncParam::GetParamSize()
{
	return vMotionParams.size();
}

BOOL CMotionFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vMotionParams.size())
	{
		vMotionParams.at(nIndex) = *((MotionParam*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CMotionFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vMotionParams.at(nIndex);
	}
	return pa;
}

void CMotionFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vMotionParams);
}

void CMotionFncParam::_Serialize(CArchive& ar, std::vector<MotionParam>& mp)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	std::vector<MyParamData>::iterator it;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mp.size();
		ar << nSize;
		for (auto& c : mp)
		{
			ar << c.bType;
			ar << c.nDir;
			ar << c.bWaitDone;
			ar << c.nWaitTime;
			ar << c.dSpeed;
			CVisionFncParam::_Serialize(ar, c.m_Data);
		}
	}
	else
	{
		ar >> nSize;
		mp.resize(nSize);
		for (auto& c : mp)
		{
			ar >> c.bType;
			ar >> c.nDir;
			ar >> c.bWaitDone;
			ar >> c.nWaitTime;
			ar >> c.dSpeed;
			CVisionFncParam::_Serialize(ar, c.m_Data);
		}
	}
}
//打标控制
IMPLEMENT_SERIAL(CMarkFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CMarkFncParam::CMarkFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("打标设置"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_MARKMANAGE;
// 	options.SetAtGrow(0, _T("振镜"));//
// 	options.SetAtGrow(1, _T("平台"));//
}

CMarkFncParam::~CMarkFncParam()
{
}

UINT CMarkFncParam::GetSubTypeCount()
{
	return TypeCount;

}

VisionFncType CMarkFncParam::GetType()
{
	return TYPE_MARKMANAGE;
}

BOOL CMarkFncParam::AddParam()
{
	MarkParam vm = { 0 };
	vm.sFilepath.nID = 0;
	vm.sFilepath.resultName = _T("");
	vm.sFilepath.type = 2;
	vm.sFilepath.resultVal.intVal = 0;

	vMarkParams.push_back(vm);
	return TRUE;
}

void CMarkFncParam::SetParamSize(UINT nCount)
{
	vMarkParams.resize(nCount);
}

UINT CMarkFncParam::GetParamSize()
{
	return vMarkParams.size();
}

BOOL CMarkFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vMarkParams.size())
	{
		vMarkParams.at(nIndex) = *((MarkParam*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CMarkFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vMarkParams.at(nIndex);
	}
	return pa;
}

void CMarkFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vMarkParams);
}

void CMarkFncParam::_Serialize(CArchive& ar, std::vector<MarkParam>& mp)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	CString strObjName;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mp.size();
		ar << nSize;
		for (auto& c : mp)
		{
			ar << c.bType;
			ar << c.sFilepath.nID;
			ar << c.sFilepath.resultName;
			switch (c.sFilepath.type)
			{
			case 0:
				ar << c.sFilepath.type;
				ar << c.sFilepath.resultVal.dVal;
				break;
			default:
				c.sFilepath.type = 1;
			case 1:
				ar << c.sFilepath.type;
				ar << c.sFilepath.resultVal.intVal;
				break;
			case 2:
				ar << c.sFilepath.type;
				ar.Write(c.sFilepath.resultVal.strVal, sizeof(c.sFilepath.resultVal.strVal));
				break;
			}
			nSize = c.vMarkTask.size();
			ar << nSize;
			for (auto& m : c.vMarkTask)
			{
				ar << m.nLayer;
				ar << m.bNotAll;
				nSize = m.vMarkOrder.size();
				ar << nSize;
				ar << m.layerMark.bMark;
				CVisionFncParam::_Serialize(ar, m.layerMark.vContent);
				CVisionFncParam::_Serialize(ar, m.layerMark.vPos);

				for (auto& a : m.vMarkOrder)
				{
					ar << a.first;
					ar << a.second.bMark;
					CVisionFncParam::_Serialize(ar, a.second.vContent);
					CVisionFncParam::_Serialize(ar, a.second.vPos);
				}
			}
		}
	}
	else
	{
		ar >> nSize;
		mp.resize(nSize);
		for (auto& c : mp)
		{
			ar >> c.bType;
			ar >> c.sFilepath.nID;
			ar >> c.sFilepath.resultName;
			ar >> c.sFilepath.type;
			switch (c.sFilepath.type)
			{
			case 0:
				ar >> c.sFilepath.resultVal.dVal;
				break;
			default:
			case 1:
				ar >> c.sFilepath.resultVal.intVal;
				break;
			case 2:
				ar.Read(c.sFilepath.resultVal.strVal, sizeof(c.sFilepath.resultVal.strVal));
				break;
			}
			ar >> nSize;
			c.vMarkTask.resize(nSize);
			for (auto& m : c.vMarkTask)
			{
				ar >> m.nLayer;
				ar >> m.bNotAll;
				ar >> nSize;
				ar >> m.layerMark.bMark;
				CVisionFncParam::_Serialize(ar, m.layerMark.vContent);
				CVisionFncParam::_Serialize(ar, m.layerMark.vPos);

				m.vMarkOrder.clear();
				for (i = 0; i < nSize;i++ )
				{
					ar >> strObjName;
					ar >> m.vMarkOrder[strObjName].bMark;
//					ar >> m.vMarkOrder[strObjName].strObjName;
					CVisionFncParam::_Serialize(ar, m.vMarkOrder[strObjName].vContent);
					CVisionFncParam::_Serialize(ar, m.vMarkOrder[strObjName].vPos);
				}
			}
		}
	}
}

//条件跳转
IMPLEMENT_SERIAL(CFlowJumpFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CFlowJumpFncParam::CFlowJumpFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("流程跳转"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_FLOW;
	options.SetAtGrow(0, _T("任一满足"));//
	options.SetAtGrow(1, _T("全部满足"));//
	options.SetAtGrow(2, _T("任一不满足"));//
	options.SetAtGrow(3, _T("全部不满足"));//
	options.SetAtGrow(4, _T("无条件"));//
}

CFlowJumpFncParam::~CFlowJumpFncParam()
{
}

UINT CFlowJumpFncParam::GetSubTypeCount()
{
	return TypeCount;

}

VisionFncType CFlowJumpFncParam::GetType()
{
	return TYPE_FLOW;
}

BOOL CFlowJumpFncParam::AddParam()
{
	JumpParam jp = { 0 };
	vFlowJumpParam.push_back(jp);
	return TRUE;
}

void CFlowJumpFncParam::SetParamSize(UINT nCount)
{
	vFlowJumpParam.resize(nCount);
}

UINT CFlowJumpFncParam::GetParamSize()
{
	return vFlowJumpParam.size();
}

BOOL CFlowJumpFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vFlowJumpParam.size())
	{
		vFlowJumpParam.at(nIndex) = *((JumpParam*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CFlowJumpFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vFlowJumpParam.at(nIndex);
	}
	return pa;
}

void CFlowJumpFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vFlowJumpParam);
}

void CFlowJumpFncParam::_Serialize(CArchive& ar, std::vector<JumpParam>& jp)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = jp.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << jp.at(i).bType;
			ar << jp.at(i).nStep;
			ar << (UINT)jp.at(i).vContext.size();
			for (UINT d : jp.at(i).vContext){
				ar << d;
			}
		}
	}
	else
	{
		ar >> nSize;
		jp.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> jp.at(i).bType;
			ar >> jp.at(i).nStep;
			ar >> j;
			jp.at(i).vContext.resize(j);
			for (UINT k = 0; k < j; k++)
			{
				ar >> jp.at(i).vContext[k];
			}
		}
	}
}
//图层绘制
IMPLEMENT_SERIAL(CDrawLabelFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CDrawLabelFncParam::CDrawLabelFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("绘制标记"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_DRAWLABEL;
	options.SetAtGrow(0, _T("文本"));//
	options.SetAtGrow(1, _T("点"));//
	options.SetAtGrow(2, _T("线"));//
	options.SetAtGrow(3, _T("矩形"));//
	options.SetAtGrow(4, _T("椭圆"));//
	options.SetAtGrow(5, _T("闭合曲线"));//
	options.SetAtGrow(6, _T("开放曲线"));//
	options.SetAtGrow(7, _T("同心圆"));//
	options.SetAtGrow(8, _T("旋转矩形"));//
}

CDrawLabelFncParam::~CDrawLabelFncParam()
{
}

UINT CDrawLabelFncParam::GetSubTypeCount()
{
	return TypeCount;

}

VisionFncType CDrawLabelFncParam::GetType()
{
	return TYPE_DRAWLABEL;
}

BOOL CDrawLabelFncParam::AddParam()
{
	CDrawMarker jp;
	vOverlayParam.push_back(jp);
	return TRUE;
}

BOOL CDrawLabelFncParam::DelParam(int nIndex)
{
	if ((UINT)nIndex < vOverlayParam.size())
	{
		vOverlayParam.erase(vOverlayParam.begin() + nIndex) ;
		return TRUE;
	}
	return FALSE;
}

BOOL CDrawLabelFncParam::InsertParam(int nIndex, void* pu)
{
	if ((UINT)nIndex < vOverlayParam.size())
	{
		vOverlayParam.insert(vOverlayParam.begin() + nIndex, *((CDrawMarker*)pu));
	}
	else
		vOverlayParam.push_back(*((CDrawMarker*)pu));
	return TRUE;
}

void CDrawLabelFncParam::SetParamSize(UINT nCount)
{
	vOverlayParam.resize(nCount);
}

UINT CDrawLabelFncParam::GetParamSize()
{
	return vOverlayParam.size();
}

BOOL CDrawLabelFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vOverlayParam.size())
	{
		vOverlayParam.at(nIndex) = *((CDrawMarker*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CDrawLabelFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vOverlayParam.at(nIndex);
	}
	return pa;
}

void CDrawLabelFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vOverlayParam);
}

void CDrawLabelFncParam::_Serialize(CArchive& ar, std::vector<CDrawMarker>& jp)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = jp.size();
		ar << nSize;
	}
	else
	{
		jp.clear();
		ar >> nSize;
		jp.resize(nSize);
	}
	for (i = 0; i < nSize; i++)
	{
		jp.at(i).Serialize(ar);
	}
}
//光源控制
IMPLEMENT_SERIAL(CLightFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CLightFncParam::CLightFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("光源控制"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_LIGHTMANAGE;
	options.SetAtGrow(0, _T("嘉励"));//
}

CLightFncParam::~CLightFncParam()
{
}
UINT CLightFncParam::GetSubTypeCount()
{
	return TypeCount;
}

VisionFncType CLightFncParam::GetType()
{
	return TYPE_LIGHTMANAGE;
}

BOOL CLightFncParam::AddParam()
{
	LightData jp;
	jp.nDevID = 0;
	jp.bAction = 0;
	jp.nChn = 0;
	jp.nValue = 128;
	jp.nReserve = 0;
	vLightParam.push_back(jp);
	return TRUE;
}

BOOL CLightFncParam::DelParam(int nIndex)
{
	if ((UINT)nIndex < vLightParam.size())
	{
		vLightParam.erase(vLightParam.begin() + nIndex);
		return TRUE;
	}
	return FALSE;
}

BOOL CLightFncParam::InsertParam(int nIndex, void* pu)
{
	if ((UINT)nIndex < vLightParam.size())
	{
		vLightParam.insert(vLightParam.begin() + nIndex, *((LightData*)pu));
	}
	else
		vLightParam.push_back(*((LightData*)pu));
	return TRUE;
}

void CLightFncParam::SetParamSize(UINT nCount)
{
	vLightParam.resize(nCount);
}

UINT CLightFncParam::GetParamSize()
{
	return vLightParam.size();
}

BOOL CLightFncParam::SetParam(UINT nIndex, void* pu)
{
	if (nIndex < vLightParam.size())
	{
		vLightParam.at(nIndex) = *((LightData*)pu);
		return TRUE;
	}
	return FALSE;
}

void* CLightFncParam::GetParam(UINT nIndex)
{
	void* pa;
	pa = NULL;
	if (nIndex < GetParamSize())
	{
		pa = &vLightParam.at(nIndex);
	}
	return pa;
}

void CLightFncParam::Serialize(CArchive& ar)
{
	CVisionFncParam::Serialize(ar);
	_Serialize(ar, vLightParam);
}

void CLightFncParam::_Serialize(CArchive& ar, std::vector<LightData>& vld)
{
	UINT i(0);
	UINT j = 0;
	UINT nSize(0);
	UINT nIndex = 0;
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = vld.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << vld.at(i).nDevID;
			ar << vld.at(i).bAction;
			ar << vld.at(i).nChn;
			ar << vld.at(i).nValue;
			ar << vld.at(i).nReserve;
		}
	}
	else
	{
		vld.clear();
		ar >> nSize;
		vld.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> vld.at(i).nDevID;
			ar >> vld.at(i).bAction;
			ar >> vld.at(i).nChn;
			ar >> vld.at(i).nValue;
			ar >> vld.at(i).nReserve;
		}
	}
}

IMPLEMENT_SERIAL(CEndFlagFncParam, CObject, 0 | VERSIONABLE_SCHEMA)
CEndFlagFncParam::CEndFlagFncParam()
{
	ZeroMemory(&m_TaskNode, sizeof(m_TaskNode));
	_tcsncpy_s(m_TaskNode.stepName, _countof(m_TaskNode.stepName), _T("任务轮回"), _TRUNCATE);
	m_TaskNode.uVisionType = TYPE_END;
}

CEndFlagFncParam::~CEndFlagFncParam()
{
}

VisionFncType CEndFlagFncParam::GetType()
{
	return TYPE_END;
}
