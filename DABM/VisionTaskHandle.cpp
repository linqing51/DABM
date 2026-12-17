// VisionTaskHandle.cpp : 实现文件
//

#include "stdafx.h"
// #include "Pangu.h"
#include "VisionTaskHandle.h"


// VisionTaskHandle
UINT VisionTaskHandle::vt_nCount = 0;
std::vector<Image*>			VisionTaskHandle::m_vpCaliImg;//校正图片
std::vector<Image*>			VisionTaskHandle::m_vpReferImg;//基准图片
std::vector<CoordinateSystem>	VisionTaskHandle::m_vdReferCoord;//基准坐标
std::vector<Image*>			VisionTaskHandle::m_vpbufImg;//任务缓存图片
std::vector<TemplateData>	VisionTaskHandle::m_vTemplate;//模板对象
std::vector<HTemplateData>	VisionTaskHandle::m_vHTemplate;//H模板对象
std::vector<HANDLE>			VisionTaskHandle::m_vhEventHandle;//事件对象
CStringArray				VisionTaskHandle::m_strEventNameList;//事件名称
Image*						VisionTaskHandle::m_pProcessImg = NULL;

// VisionTaskHandle 成员函数
VisionTaskHandle::VisionTaskHandle()
{
	m_nEndTask = -1;
	m_nCurrentTask = 0;
	m_nReference = 0;
	m_nEndTaskFlag = 0;
	vt_nCount++;
}

VisionTaskHandle::VisionTaskHandle(VisionTaskHandle& vth)
{
	vt_nCount++;
	m_nReference = vth.m_nReference;
	m_nCurrentTask = vth.m_nCurrentTask;
	m_nEndTask = vth.m_nEndTask;
	PointList.Copy(vth.PointList);
	AngleList.Copy(vth.AngleList);
	POSITION pos = vth.VisionTaskList.GetHeadPosition();
	while (pos)
	{
		CVisionFncParam* pCreate = NULL;
		CVisionFncParam* pv = vth.VisionTaskList.GetNext(pos);

		switch (pv->GetType())
		{
		case 0:
		default:
			pCreate = new CVisionFncParam;
			*pCreate = *pv;
			break;
		case 1:
			pCreate = new CTemplateFncParam;
			*(CTemplateFncParam*)pCreate = *(CTemplateFncParam*)pv;
			break;
		case 2:
			pCreate = new CEdgeFncParam;
			*(CEdgeFncParam*)pCreate = *(CEdgeFncParam*)pv;
			break;
		case 3:
			pCreate = new CFiltersFncParam;
			*(CFiltersFncParam*)pCreate = *(CFiltersFncParam*)pv;
			break;
		case 4:
			pCreate = new CMorphFncParam;
			*(CMorphFncParam*)pCreate = *(CMorphFncParam*)pv;
			break;
		case 5:
			pCreate = new CThresholdFncParam;
			*(CThresholdFncParam*)pCreate = *(CThresholdFncParam*)pv;
			break;
		case 6:
			pCreate = new CObjFiltersFncParam;
			*(CObjFiltersFncParam*)pCreate = *(CObjFiltersFncParam*)pv;
			break;
		case 7:
			pCreate = new CMeasureFncParam;
			*(CMeasureFncParam*)pCreate = *(CMeasureFncParam*)pv;
			break;
		case 8:
			pCreate = new CCoordFncParam;
			*(CCoordFncParam*)pCreate = *(CCoordFncParam*)pv;
			break;
		case 9:
			pCreate = new CObjAnalysisFncParam;
			*(CObjAnalysisFncParam*)pCreate = *(CObjAnalysisFncParam*)pv;
			break;
		case 10:
			pCreate = new CMsgEventFncParam;
			*(CMsgEventFncParam*)pCreate = *(CMsgEventFncParam*)pv;
			break;
		case 11:
			pCreate = new CImageLoaderFncParam;
			*(CImageLoaderFncParam*)pCreate = *(CImageLoaderFncParam*)pv;
			break;
		case 12:
			pCreate = new CShapeFncParam;
			*(CShapeFncParam*)pCreate = *(CShapeFncParam*)pv;
			break;
		case 13:
			pCreate = new CCodeReaderFncParam;
			*(CCodeReaderFncParam*)pCreate = *(CCodeReaderFncParam*)pv;
			break;
		case TYPE_VARMANAGE:
			pCreate = new CVarFncParam;
			*(CVarFncParam*)pCreate = *(CVarFncParam*)pv;
			break;
		case TYPE_FLOW:
			pCreate = new CFlowJumpFncParam;
			*(CFlowJumpFncParam*)pCreate = *(CFlowJumpFncParam*)pv;
			break;
		case TYPE_DRAWLABEL:
			pCreate = new CDrawLabelFncParam;
			*(CDrawLabelFncParam*)pCreate = *(CDrawLabelFncParam*)pv;
			break;
		case TYPE_MOTIONMANAGE:
			pCreate = new CMotionFncParam;
			*(CMotionFncParam*)pCreate = *(CMotionFncParam*)pv;
			break;
		case TYPE_MARKMANAGE:
			pCreate = new CMarkFncParam;
			*(CMarkFncParam*)pCreate = *(CMarkFncParam*)pv;
			break;
		case TYPE_LIGHTMANAGE:
			pCreate = new CLightFncParam;
			*(CLightFncParam*)pCreate = *(CLightFncParam*)pv;
			break;
		case TYPE_END:
			pCreate = new CEndFlagFncParam;
			*(CEndFlagFncParam*)pCreate = *(CEndFlagFncParam*)pv;
			break;
		}
		VisionTaskList.AddTail(pCreate);
	}

}

VisionTaskHandle & VisionTaskHandle::operator=(const VisionTaskHandle &other)
{
	if (this != &other)
	{
		m_nEndTask = other.m_nEndTask;
		m_nCurrentTask = other.m_nCurrentTask;
		m_nReference = other.m_nReference;
		PointList.Copy(other.PointList);
		AngleList.Copy(other.AngleList);

		CVisionFncParam* pCreate = NULL;
		CVisionFncParam* pv = NULL;
		InitVisionParamList();
		POSITION pos = other.VisionTaskList.GetHeadPosition();
		while (pos)
		{
			pv = other.VisionTaskList.GetNext(pos);
			if (pv == NULL)
				break;
			switch (pv->GetType())
			{
			case TYPE_BASE_PROCESS:
			default:
				pCreate = new CVisionFncParam;
				*pCreate = *pv;

				break;
			case TYPE_TEMPLATE:
				pCreate = new CTemplateFncParam;
				*(CTemplateFncParam*)pCreate = *(CTemplateFncParam*)pv;

				break;
			case TYPE_EDGE:
				pCreate = new CEdgeFncParam;
				*(CEdgeFncParam*)pCreate = *(CEdgeFncParam*)pv;
				break;
			case TYPE_FILTER:
				pCreate = new CFiltersFncParam;
				*(CFiltersFncParam*)pCreate = *(CFiltersFncParam*)pv;
				break;
			case TYPE_MORPH:
				pCreate = new CMorphFncParam;
				*(CMorphFncParam*)pCreate = *(CMorphFncParam*)pv;
				break;
			case TYPE_THRESHOLD:
				pCreate = new CThresholdFncParam;
				*(CThresholdFncParam*)pCreate = *(CThresholdFncParam*)pv;
				break;
			case TYPE_OBJFILTER:
				pCreate = new CObjFiltersFncParam;
				*(CObjFiltersFncParam*)pCreate = *(CObjFiltersFncParam*)pv;
				break;
			case TYPE_MEASURE:
				pCreate = new CMeasureFncParam;
				*(CMeasureFncParam*)pCreate = *(CMeasureFncParam*)pv;
				break;
			case TYPE_COORD:
				pCreate = new CCoordFncParam;
				*(CCoordFncParam*)pCreate = *(CCoordFncParam*)pv;
				break;
			case TYPE_OBJANALYSE:
				pCreate = new CObjAnalysisFncParam;
				*(CObjAnalysisFncParam*)pCreate = *(CObjAnalysisFncParam*)pv;
				break;
			case TYPE_MSG:
				pCreate = new CMsgEventFncParam;
				*(CMsgEventFncParam*)pCreate = *(CMsgEventFncParam*)pv;
				break;
			case TYPE_IMG:
				pCreate = new CImageLoaderFncParam;
				*(CImageLoaderFncParam*)pCreate = *(CImageLoaderFncParam*)pv;
				break;
			case TYPE_SHAPE:
				pCreate = new CShapeFncParam;
				*(CShapeFncParam*)pCreate = *(CShapeFncParam*)pv;
				break;
			case TYPE_DECODER:
				pCreate = new CCodeReaderFncParam;
				*(CCodeReaderFncParam*)pCreate = *(CCodeReaderFncParam*)pv;
				break;
			case TYPE_VARMANAGE:
				pCreate = new CVarFncParam;
				*(CVarFncParam*)pCreate = *(CVarFncParam*)pv;
				break;
			case TYPE_FLOW:
				pCreate = new CFlowJumpFncParam;
				*(CFlowJumpFncParam*)pCreate = *(CFlowJumpFncParam*)pv;
				break;
			case TYPE_DRAWLABEL:
				pCreate = new CDrawLabelFncParam;
				*(CDrawLabelFncParam*)pCreate = *(CDrawLabelFncParam*)pv;
				break;
			case TYPE_MOTIONMANAGE:
				pCreate = new CMotionFncParam;
				*(CMotionFncParam*)pCreate = *(CMotionFncParam*)pv;
				break;
			case TYPE_MARKMANAGE:
				pCreate = new CMarkFncParam;
				*(CMarkFncParam*)pCreate = *(CMarkFncParam*)pv;
				break;
			case TYPE_LIGHTMANAGE:
				pCreate = new CLightFncParam;
				*(CLightFncParam*)pCreate = *(CLightFncParam*)pv;
				break;
			case TYPE_END:
				pCreate = new CEndFlagFncParam;
				*(CEndFlagFncParam*)pCreate = *(CEndFlagFncParam*)pv;
				break;
			}
			if (pCreate == NULL)
				break;
			VisionTaskList.AddTail(pCreate);
		}
	}
	return *this;

}

VisionTaskHandle::~VisionTaskHandle()
{
	InitVisionParamList();
	vt_nCount--;
	if (vt_nCount == 0)
	{
		m_vdReferCoord.clear();
		InitImageData(m_vpbufImg);
		InitImageData(m_vpReferImg);
		InitImageData(m_vpCaliImg);
		InitTemplateData();
		CloseAllEventHandle();
		//		m_strEventNameList.RemoveAll();
		if (m_pProcessImg)
		{
			imaqDispose(m_pProcessImg);
			m_pProcessImg = NULL;
		}
	}
}

void VisionTaskHandle::_Serialize(CArchive& ar, std::vector<MotionPoint>& mp)
{
	UINT i(0), j(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = mp.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			for (j = 0; j < 4; j++)
				ar << mp.at(i).EndPoint[j];
		}
	}
	else
	{
		ar >> nSize;
		mp.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			for (j = 0; j < 4; j++)
				ar >> mp.at(i).EndPoint[j];
		}
	}
}

void VisionTaskHandle::_Serialize(CArchive& ar, std::vector<VisionTaskNode>& vtn)
{
	UINT i(0), j(0);
	UINT nSize(0);
	if (ar.IsStoring())
	{
		// TODO:  在此添加存储代码
		nSize = vtn.size();
		ar << nSize;
		for (i = 0; i < nSize; i++)
		{
			ar << vtn.at(i).nRoot;
			ar << vtn.at(i).nIndex;
			ar << vtn.at(i).nMark;
			ar << vtn.at(i).nDir;

			// 			ar << vtn.at(i).uSrc_InputType;
			ar << vtn.at(i).uVisionType;
			ar << vtn.at(i).uImageIndex;
			ar << vtn.at(i).uCoordType;
			for (j = 0; j < 256; j++)
				ar << vtn.at(i).stepName[j];
		}
	}
	else
	{
		ar >> nSize;
		vtn.resize(nSize);
		for (i = 0; i < nSize; i++)
		{
			ar >> vtn.at(i).nRoot;
			ar >> vtn.at(i).nIndex;
			ar >> vtn.at(i).nMark;
			ar >> vtn.at(i).nDir;

			// 				ar >> vtn.at(i).uSrc_InputType;
			ar >> vtn.at(i).uVisionType;
			ar >> vtn.at(i).uImageIndex;
			ar >> vtn.at(i).uCoordType;
			for (j = 0; j < 256; j++)
				ar >> vtn.at(i).stepName[j];
		}
	}

}

void VisionTaskHandle::_Serialize(CArchive& ar, std::vector<TemplateData>& td)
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
			ar << td.at(i).rcTemp.top;
			ar << td.at(i).rcTemp.left;
			ar << td.at(i).rcTemp.height;
			ar << td.at(i).rcTemp.width;
			ar << td.at(i).bType;
			ar << td.at(i).bIndexRefer;
			ar << td.at(i).nContrast;
			ar << td.at(i).nIndexFile;
			ar << td.at(i).nOffset[0];
			ar << td.at(i).nOffset[1];
		}
	}
	else
	{
		InitTemplateData(td);
		ar >> nSize;
		if (nSize)
		{
			TemplateData temp = { 0 };
			td.assign(nSize, temp);
			for (i = 0; i < nSize; i++)
			{
				ar >> td.at(i).rcTemp.top;
				ar >> td.at(i).rcTemp.left;
				ar >> td.at(i).rcTemp.height;
				ar >> td.at(i).rcTemp.width;
				ar >> td.at(i).bType;
				ar >> td.at(i).bIndexRefer;
				ar >> td.at(i).nContrast;
				ar >> td.at(i).nIndexFile;
				ar >> td.at(i).nOffset[0];
				ar >> td.at(i).nOffset[1];
				td.at(i).pTemplate = NULL;
			}

		}
	}
}

void VisionTaskHandle::_Serialize(CArchive& ar, std::vector<HTemplateData>& td)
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
			ar << td.at(i).rcTemp.top;
			ar << td.at(i).rcTemp.left;
			ar << td.at(i).rcTemp.height;
			ar << td.at(i).rcTemp.width;
			ar << td.at(i).bType;
			ar << td.at(i).bIndexRefer;
			ar << td.at(i).nContrast;
			ar << td.at(i).nMinContrast;
			ar << td.at(i).fAngleStart;
			ar << td.at(i).fAngleExtent;
			ar << td.at(i).fScaleMin;
			ar << td.at(i).fScaleMax;
			ar << td.at(i).nOffset[0];
			ar << td.at(i).nOffset[1];
			ar << td.at(i).bFromXld;
			ar << td.at(i).nMedianSize;
			ar << td.at(i).nPolarity;
			ar << td.at(i).nMinDiameter;
			ar << td.at(i).nXldOffset[0];
			ar << td.at(i).nXldOffset[1];
		}
	}
	else
	{
		InitTemplateData(td);
		ar >> nSize;
		if (nSize)
		{
			HTemplateData temp = { 0 };
			td.assign(nSize, temp);
			for (i = 0; i < nSize; i++)
			{
				ar >> td.at(i).rcTemp.top;
				ar >> td.at(i).rcTemp.left;
				ar >> td.at(i).rcTemp.height;
				ar >> td.at(i).rcTemp.width;
				ar >> td.at(i).bType;
				ar >> td.at(i).bIndexRefer;
				ar >> td.at(i).nContrast;
				ar >> td.at(i).nMinContrast;
				ar >> td.at(i).fAngleStart;
				ar >> td.at(i).fAngleExtent;
				ar >> td.at(i).fScaleMin;
				ar >> td.at(i).fScaleMax;
				ar >> td.at(i).nOffset[0];
				ar >> td.at(i).nOffset[1];
				ar >> td.at(i).bFromXld;
				ar >> td.at(i).nMedianSize;
				ar >> td.at(i).nPolarity;
				ar >> td.at(i).nMinDiameter;
				ar >> td.at(i).nXldOffset[0];
				ar >> td.at(i).nXldOffset[1];
				td.at(i).pTemplate.Clear();
			}

		}
	}
}

void VisionTaskHandle::Serialize(CArchive& ar)
{
	UINT nUse(0);
	int axis;

	_Serialize(ar, m_vTemplate);
	_Serialize(ar, m_vHTemplate);
	if (ar.IsLoading())
	{
		//清除旧数据
		InitVisionParamList();
		m_strEventNameList.RemoveAll();
		VisionTaskList.Serialize(ar);
		m_strEventNameList.Serialize(ar);
		ar >> m_nReference;
		ar >> nUse;
		InitImageData(m_vpReferImg);
		CoordinateSystem tc_old = { 0 };
		m_vdReferCoord.assign(m_nReference, tc_old);
		CloseAllEventHandle();
		if (m_nReference)
		{
			Image* temp = NULL;
			m_vpReferImg.assign(m_nReference, temp);
			for (size_t i = 0; i < m_nReference; i++)
			{
				ar >> m_vdReferCoord.at(i).origin.x;
				ar >> m_vdReferCoord.at(i).origin.y;
				ar >> m_vdReferCoord.at(i).angle;
				ar >> axis;
				m_vdReferCoord.at(i).axisOrientation = (AxisOrientation)axis;
			}
		}
		for (size_t i = 0; i < nUse; i++)
		{
			HANDLE pe = ::CreateEventW(NULL, TRUE, FALSE, NULL);
			m_vhEventHandle.push_back(pe);
			if (i == m_strEventNameList.GetCount())
			{
				CString str;
				BYTE j = 0;
				BYTE bfind;
				do
				{
					bfind = 0;
					str.Format(_T("未命名自定义事件%d"), j + i + 1);
					for (int k = 0; k < m_strEventNameList.GetSize(); k++)
					{
						if (m_strEventNameList.GetAt(k) == str)
						{
							bfind = TRUE;
							break;
						}
					}
					j++;
				} while (bfind);
				m_strEventNameList.Add(str);
			}
		}
		FindTaskEndIndex();
	}
	else
	{
		VisionTaskList.Serialize(ar);
		m_strEventNameList.Serialize(ar);
		m_nReference = m_vpReferImg.size();
		nUse = m_vhEventHandle.size();
		ar << m_nReference;
		ar << nUse;
		for (size_t i = 0; i < m_nReference; i++)
		{
			if (i < m_vdReferCoord.size())
			{
				ar << m_vdReferCoord.at(i).origin.x;
				ar << m_vdReferCoord.at(i).origin.y;
				ar << m_vdReferCoord.at(i).angle;
				axis = m_vdReferCoord.at(i).axisOrientation;
				ar << axis;
			}
			else
			{
				float tp = 0.0;
				ar << tp;
				ar << tp;
				ar << tp;
				ar << (int)0;
				m_vdReferCoord.push_back({ 0.0, 0.0 });
			}
		}
	}
}

void VisionTaskHandle::InitTaskBuffer()
{
	InitImageData(m_vpbufImg);
	POSITION pos = VisionTaskList.GetHeadPosition();
	while (pos != NULL)
		VisionTaskList.GetNext(pos)->ClearProcessResults();
}

void VisionTaskHandle::InitVisionParamList(std::vector<CVisionFncParam*>& pList)
{
	for (UINT i = 0; i < pList.size(); i++)
	{
		SAFE_DELETE(pList.at(i));
	}
	pList.clear();
}

void VisionTaskHandle::InitVisionParamList(CFncParamList& pList)
{
	POSITION pos = pList.GetHeadPosition();
	while (pos != NULL)
		delete pList.GetNext(pos);
	pList.RemoveAll();
}

void VisionTaskHandle::InitVisionParamList()
{
	InitVisionParamList(VisionTaskList);
}

CVisionFncParam* VisionTaskHandle::GetFncAt(int nIndex)
{
	POSITION pos = VisionTaskList.FindIndex(nIndex);
	if (pos != NULL)
	{
		CVisionFncParam* pObj = VisionTaskList.GetAt(pos);
		return pObj;
	}

	return NULL;
}

void VisionTaskHandle::Add(CVisionFncParam* pObj)
{
	m_nCurrentTask = VisionTaskList.GetSize();
	VisionTaskList.AddTail(pObj);
	if (pObj->GetType() == TYPE_END)
		m_nEndTask = m_nCurrentTask;
}

void VisionTaskHandle::Remove(CVisionFncParam* pObj)
{
	POSITION pos = VisionTaskList.Find(pObj);
	if (pos != NULL)
	{
		if (pObj->GetType() == TYPE_END)
			m_nEndTask = -1;
		VisionTaskList.RemoveAt(pos);
	}
}

void VisionTaskHandle::Remove(int nIndex)
{
	if (nIndex == -1)
	{
		m_nEndTask = -1;
		m_nCurrentTask = 0;
		InitVisionParamList();
		return;
	}
	POSITION pos = VisionTaskList.FindIndex(nIndex);
	if (pos != NULL)
	{
		VisionTaskList.RemoveAt(pos);
		if (nIndex == m_nEndTask)
			m_nEndTask = -1;
	}
}

POSITION VisionTaskHandle::Insert(int nIndex, CVisionFncParam* pObj)
{
	POSITION pos = VisionTaskList.FindIndex(nIndex);
	if (pos != NULL)
	{
		pos = VisionTaskList.InsertBefore(pos, pObj);
		if (pObj->GetType() == TYPE_END)
			m_nEndTask = nIndex;
	}
	else
	{
		pos = VisionTaskList.AddTail(pObj);
		if (pObj->GetType() == TYPE_END)
			m_nEndTask = VisionTaskList.GetSize()-1;
	}
	return pos;
}

int VisionTaskHandle::GetTaskCount()
{
	return VisionTaskList.GetSize();
}

void VisionTaskHandle::InitTemplateData()
{
	InitTemplateData(m_vTemplate);
	InitTemplateData(m_vHTemplate);
}

void VisionTaskHandle::InitTemplateData(std::vector<TemplateData>& td)
{
	for (UINT i = 0; i < td.size(); i++)
	{
		if (td.at(i).pTemplate)
			imaqDispose(td.at(i).pTemplate);
	}
	td.clear();
}

void VisionTaskHandle::InitTemplateData(std::vector<HTemplateData>& td)
{
	for (UINT i = 0; i < td.size(); i++)
	{
		if (td.at(i).pTemplate.Length() != 0)
		{
			td.at(i).pTemplate.Clear();
			//			HalconCpp::ClearShapeModel(td.at(i).pTemplate);
		}
	}
	td.clear();
}

void VisionTaskHandle::InitImageData(std::vector<Image*>& pi)
{
	for (UINT i = 0; i < pi.size(); i++)
	{
		if (pi.at(i))
			imaqDispose(pi.at(i));
	}
	pi.clear();
}

UINT VisionTaskHandle::ReviewAllPoint()
{
	CString str;
	CString str2;
	CVisionFncParam* pVfp = NULL;
	POSITION pos = VisionTaskList.GetHeadPosition();
	PointList.RemoveAll();
	for (int i = 0; i < VisionTaskList.GetCount(); i++)
	{
		pVfp = VisionTaskList.GetNext(pos);
		str.Format(_T("%02d)-%s"), i + 1, pVfp->m_TaskNode.stepName);
		switch (pVfp->m_TaskNode.uVisionType)
		{
		case TYPE_TEMPLATE:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;
				PointList.Add(str2 + _T("像素代表点-No.01"));
				PointList.Add(str2 + _T("像素顶点1-No.02"));
				PointList.Add(str2 + _T("像素顶点2-No.03"));
				PointList.Add(str2 + _T("像素顶点3-No.04"));
				PointList.Add(str2 + _T("像素顶点4-No.05"));
				PointList.Add(str2 + _T("实际代表点-No.06"));
				PointList.Add(str2 + _T("实际顶点1-No.07"));
				PointList.Add(str2 + _T("实际顶点2-No.08"));
				PointList.Add(str2 + _T("实际顶点3-No.09"));
				PointList.Add(str2 + _T("实际顶点4-No.10"));
			}
			break;
		case TYPE_EDGE:
			if (pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;
					PointList.Add(str2 + _T("像素圆心-No.01"));
					PointList.Add(str2 + _T("实际圆心-No.02"));
				}
			}
			else
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					PointList.Add(str2 + _T("直线像素起点-No.01"));
					PointList.Add(str2 + _T("直线像素尾点-No.02"));
					PointList.Add(str2 + _T("直线实际起点-No.03"));
					PointList.Add(str2 + _T("直线实际尾点-No.04"));
					PointList.Add(str2 + _T("直线像素中点-No.05"));
					PointList.Add(str2 + _T("直线实际中点-No.06"));
				}
			}
			break;
		case TYPE_MEASURE:
			if (pVfp->GetSizeOfResults() == 0)
				break;
			switch (pVfp->m_TaskNode.uSubType)
			{
			case 1://中点
			case 2://投影
			case 3:
			case 10:
			case 13:
				PointList.Add(str + _T("结果01坐标点-No.01"));
				break;
			case 8:
			case 9:
			case 12:
				PointList.Add(str + _T("结果01直线起点-No.01"));
				PointList.Add(str + _T("结果01直线尾点-No.02"));
				break;
			case 14:
				PointList.Add(str + _T("结果01椭圆坐标点-No.01"));
				PointList.Add(str + _T("结果01长轴起点-No.02"));
				PointList.Add(str + _T("结果01长轴尾点-No.03"));
				PointList.Add(str + _T("结果01短轴起点-No.04"));
				PointList.Add(str + _T("结果01短轴尾点-No.05"));
				break;
			default:
				break;
			}
			break;
		case TYPE_COORD:
			break;
		case TYPE_OBJANALYSE:
			if (pVfp->m_TaskNode.uSubType < 6)
			{
				UINT ncount = pVfp->GetSizeOfResults();
				if (ncount < 4)
					break;
				int num = ((std::vector<double>*)pVfp->GetProcessResults())->at(1) + 0.01;
				if (num)
					ncount = (ncount - 2) / num;
				else
					break;
				CString str3(_T("像素"));
				if (((ObjAnalysData*)pVfp->GetParam(0))->bCalib)
					str3 = _T("实际");

				for (UINT i = 0; i < ncount; i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2 + str3;
					switch (pVfp->m_TaskNode.uSubType)
					{
					case 0:
						PointList.Add(str2 + _T("质心-No.01"));
						break;
					case 1://左上角
						PointList.Add(str2 + _T("起点-No.01"));
						break;
					case 2://外接矩形
						PointList.Add(str2 + _T("矩形左上点-No.01"));
						PointList.Add(str2 + _T("矩形右下点-No.02"));
						break;
					case 3:
						PointList.Add(str2 + _T("粒径起点-No.01"));
						break;
					case 4:
						PointList.Add(str2 + _T("粒径尾点-No.01"));
						break;
					case 5:
						PointList.Add(str2 + _T("水平切片起点-No.01"));
						break;
					}
				}
			}
			break;
		case TYPE_SHAPE:
			if (pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					PointList.Add(str2 + _T("像素矩形中心-No.01"));
					PointList.Add(str2 + _T("像素顶点1-No.02"));
					PointList.Add(str2 + _T("像素顶点2-No.03"));
					PointList.Add(str2 + _T("像素顶点3-No.04"));
					PointList.Add(str2 + _T("像素顶点4-No.05"));
					PointList.Add(str2 + _T("实际矩形中心-No.06"));
					PointList.Add(str2 + _T("实际顶点1-No.07"));
					PointList.Add(str2 + _T("实际顶点2-No.08"));
					PointList.Add(str2 + _T("实际顶点3-No.09"));
					PointList.Add(str2 + _T("实际顶点4-No.10"));
				}
			}
			else
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;
					PointList.Add(str2 + _T("像素圆心-No.01"));
					PointList.Add(str2 + _T("实际圆心-No.02"));
				}
			}
			break;
		case TYPE_DECODER:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;

				PointList.Add(str2 + _T("码左上像素点1-No.01"));
				PointList.Add(str2 + _T("码右上像素点2-No.02"));
				PointList.Add(str2 + _T("码右下像素点3-No.03"));
				PointList.Add(str2 + _T("码左下像素点4-No.04"));
			}

			break;
		default:
			break;
		}
	}
	return PointList.GetCount();
}

UINT VisionTaskHandle::ReviewAllAngle()
{
	CString str;
	CString str2;
	CVisionFncParam* pVfp = NULL;
	POSITION pos = VisionTaskList.GetHeadPosition();
	AngleList.RemoveAll();
	for (int i = 0; i < VisionTaskList.GetCount(); i++)
	{
		pVfp = VisionTaskList.GetNext(pos);
		str.Format(_T("%02d)-%s"), i + 1, pVfp->m_TaskNode.stepName);
		switch (pVfp->m_TaskNode.uVisionType)
		{
		case TYPE_TEMPLATE:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;

				AngleList.Add(str2 + _T("像素角度-No.01"));
				AngleList.Add(str2 + _T("实际角度-No.02"));
			}
			break;
		case TYPE_EDGE:
			if (!pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					AngleList.Add(str2 + _T("像素角度-No.01"));
					AngleList.Add(str2 + _T("实际角度-No.02"));
				}
			}
			break;
		case TYPE_MEASURE:
			if (pVfp->GetSizeOfResults() == 0)
				break;
			switch (pVfp->m_TaskNode.uSubType)
			{
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 12:
			case 14:
				AngleList.Add(str + _T("结果01角度-No.01"));
				break;
			default:
				break;
			}
			break;
		case TYPE_OBJANALYSE:
			if (pVfp->m_TaskNode.uSubType == 22 || pVfp->m_TaskNode.uSubType == 23)
			{
				UINT ncount = pVfp->GetSizeOfResults();
				if (ncount < 3)
					break;
				CString str3(_T("像素"));
				if (((ObjAnalysData*)pVfp->GetParam(0))->bCalib)
					str3 = _T("实际");
				ncount -= 2;
				for (UINT i = 0; i < ncount; i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2 + str3;
					switch (pVfp->m_TaskNode.uSubType)
					{
					case 22:
						AngleList.Add(str2 + _T("方向角-No.01"));
						break;
					case 23:
						AngleList.Add(str2 + _T("粒径方向角-No.01"));
						break;
					}
				}
			}
			break;
		case TYPE_SHAPE:
			if (pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					AngleList.Add(str2 + _T("像素矩形角度-No.01"));
					AngleList.Add(str2 + _T("实际矩形角度-No.02"));
				}
			}
			break;
		case TYPE_DECODER:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;
				AngleList.Add(str2 + _T("像素矩形角度-No.01"));
			}

			break;
		default:
			break;
		}
	}
	return AngleList.GetCount();
}

void VisionTaskHandle::ReviewAllPointAngle()
{
	CString str;
	CString str2;
	CString str3(_T("像素"));
	CVisionFncParam* pVfp = NULL;
	POSITION pos = VisionTaskList.GetHeadPosition();
	PointList.RemoveAll();
	AngleList.RemoveAll();
	UINT ncount;
	for (int i = 0; i < VisionTaskList.GetCount(); i++)
	{
		pVfp = VisionTaskList.GetNext(pos);
		str.Format(_T("%02d)-%s"), i + 1, pVfp->m_TaskNode.stepName);
		switch (pVfp->m_TaskNode.uVisionType)
		{
		case TYPE_TEMPLATE:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;

				PointList.Add(str2 + _T("像素代表点-No.01"));
				PointList.Add(str2 + _T("像素顶点1-No.02"));
				PointList.Add(str2 + _T("像素顶点2-No.03"));
				PointList.Add(str2 + _T("像素顶点3-No.04"));
				PointList.Add(str2 + _T("像素顶点4-No.05"));
				PointList.Add(str2 + _T("实际代表点-No.06"));
				PointList.Add(str2 + _T("实际顶点1-No.07"));
				PointList.Add(str2 + _T("实际顶点2-No.08"));
				PointList.Add(str2 + _T("实际顶点3-No.09"));
				PointList.Add(str2 + _T("实际顶点4-No.10"));

				AngleList.Add(str2 + _T("像素角度-No.01"));
				AngleList.Add(str2 + _T("实际角度-No.02"));
			}
			break;
		case TYPE_EDGE:
			if (pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;
					PointList.Add(str2 + _T("像素圆心-No.01"));
					PointList.Add(str2 + _T("实际圆心-No.02"));
				}
			}
			else
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					PointList.Add(str2 + _T("直线像素起点-No.01"));
					PointList.Add(str2 + _T("直线像素尾点-No.02"));
					PointList.Add(str2 + _T("直线实际起点-No.03"));
					PointList.Add(str2 + _T("直线实际尾点-No.04"));
					PointList.Add(str2 + _T("直线像素中点-No.05"));
					PointList.Add(str2 + _T("直线实际中点-No.06"));

					AngleList.Add(str2 + _T("像素角度-No.01"));
					AngleList.Add(str2 + _T("实际角度-No.02"));
				}
			}

			break;
		case TYPE_MEASURE:
			if (pVfp->GetSizeOfResults() == 0)
				break;
			switch (pVfp->m_TaskNode.uSubType)
			{
			case 1://中点
			case 2://投影
			case 3:
			case 10:
			case 13:
				PointList.Add(str + _T("结果01坐标点-No.01"));
				break;
			case 8:
			case 9:
			case 12:
				PointList.Add(str + _T("结果01直线起点-No.01"));
				PointList.Add(str + _T("结果01直线尾点-No.02"));
				AngleList.Add(str + _T("结果01直线角度-No.01"));
				break;
			case 14:
				PointList.Add(str + _T("结果01椭圆坐标点-No.01"));
				PointList.Add(str + _T("结果01长轴起点-No.02"));
				PointList.Add(str + _T("结果01长轴尾点-No.03"));
				PointList.Add(str + _T("结果01短轴起点-No.04"));
				PointList.Add(str + _T("结果01短轴尾点-No.05"));
			case 4:
			case 5:
			case 6:
			case 7:
				AngleList.Add(str + _T("结果01角度-No.01"));
				break;
			default:
				break;
			}
			break;
		case TYPE_OBJANALYSE:
			ncount = pVfp->GetSizeOfResults();
			if (pVfp->m_TaskNode.uSubType < 6)
			{
				if (ncount < 4)
					break;
				int num = ((std::vector<double>*)pVfp->GetProcessResults())->at(1) + 0.01;
				if (num)
					ncount = (ncount - 2) / num;
				else
					break;
				if (((ObjAnalysData*)pVfp->GetParam(0))->bCalib)
					str3 = _T("实际");

				for (UINT i = 0; i < ncount; i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2 + str3;
					switch (pVfp->m_TaskNode.uSubType)
					{
					case 0:
						PointList.Add(str2 + _T("质心-No.01"));
						break;
					case 1://左上角
						PointList.Add(str2 + _T("起点-No.01"));
						break;
					case 2://外接矩形
						PointList.Add(str2 + _T("矩形左上点-No.01"));
						PointList.Add(str2 + _T("矩形右下点-No.02"));
						break;
					case 3:
						PointList.Add(str2 + _T("粒径起点-No.01"));
						break;
					case 4:
						PointList.Add(str2 + _T("粒径尾点-No.01"));
						break;
					case 5:
						PointList.Add(str2 + _T("水平切片起点-No.01"));
						break;
					}
				}
			}
			else if (pVfp->m_TaskNode.uSubType == 22 || pVfp->m_TaskNode.uSubType == 23)
			{
				if (ncount < 3)
					break;
				if (((ObjAnalysData*)pVfp->GetParam(0))->bCalib)
					str3 = _T("实际");
				ncount -= 2;
				for (UINT i = 0; i < ncount; i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2 + str3;
					switch (pVfp->m_TaskNode.uSubType)
					{
					case 22:
						AngleList.Add(str2 + _T("方向角-No.01"));
						break;
					case 23:
						AngleList.Add(str2 + _T("粒径方向角-No.01"));
						break;
					}
				}
			}
			break;
		case TYPE_SHAPE:
			if (pVfp->m_TaskNode.uSubType)
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;

					PointList.Add(str2 + _T("像素矩形中心-No.01"));
					PointList.Add(str2 + _T("像素顶点1-No.02"));
					PointList.Add(str2 + _T("像素顶点2-No.03"));
					PointList.Add(str2 + _T("像素顶点3-No.04"));
					PointList.Add(str2 + _T("像素顶点4-No.05"));
					PointList.Add(str2 + _T("实际矩形中心-No.06"));
					PointList.Add(str2 + _T("实际顶点1-No.07"));
					PointList.Add(str2 + _T("实际顶点2-No.08"));
					PointList.Add(str2 + _T("实际顶点3-No.09"));
					PointList.Add(str2 + _T("实际顶点4-No.10"));

					AngleList.Add(str2 + _T("矩形像素角度-No.01"));
					AngleList.Add(str2 + _T("矩形实际角度-No.02"));
				}
			}
			else
			{
				for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
				{
					str2.Format(_T("结果%02d"), i + 1);
					str2 = str + str2;
					PointList.Add(str2 + _T("像素圆心-No.01"));
					PointList.Add(str2 + _T("实际圆心-No.02"));
				}
			}

			break;
		case TYPE_DECODER:
			for (UINT i = 0; i < pVfp->GetSizeOfResults(); i++)
			{
				str2.Format(_T("结果%02d"), i + 1);
				str2 = str + str2;

				PointList.Add(str2 + _T("码左上像素点1-No.01"));
				PointList.Add(str2 + _T("码右上像素点2-No.02"));
				PointList.Add(str2 + _T("码右下像素点3-No.03"));
				PointList.Add(str2 + _T("码左下像素点4-No.04"));

				AngleList.Add(str2 + _T("矩形像素角度-No.01"));
			}

			break;
		default:
			break;
		}
	}

}

CString VisionTaskHandle::GetNameofPointFrom(int nIndex)
{
	return PointList.GetAt(nIndex);
}

CString VisionTaskHandle::GetNameofAngleFrom(int nIndex)
{
	return AngleList.GetAt(nIndex);
}

int VisionTaskHandle::GetPointCount(int nSeg)
{
	if (nSeg < 0)
		return 0;
	CString str;
	int nCount(0);
	int nTotal = PointList.GetCount();
	if (nSeg)
	{
		for (int i = 0; i < nTotal; i++)
		{
			str = PointList.GetAt(i);
			if (STR_INT(str.Left(2)) <= nSeg)
			{
				nCount++;
			}
			else
				break;
		}
	}
	else
		nCount = nTotal;
	return nCount;
}

int VisionTaskHandle::GetAngleCount(int nSeg)
{
	CString str;
	int nTotal = AngleList.GetCount();
	int nCount(0);
	if (nSeg)
	{
		for (int i = 0; i < nTotal; i++)
		{
			str = AngleList.GetAt(i);
			if (STR_INT(str.Left(2)) <= nSeg)
			{
				nCount++;
			}
			else
				break;
		}
	}
	else
		nCount = nTotal;
	return nCount;
}

BOOL VisionTaskHandle::CheckTaskValidity()
{
	BOOL bSuccess(TRUE);

	return bSuccess;
}

int VisionTaskHandle::FindFncIndex(const CVisionFncParam* pFnc)
{
	int nIndex(0);
	POSITION pos = VisionTaskList.GetHeadPosition();
	while (pos)
	{
		CVisionFncParam* pv = VisionTaskList.GetNext(pos);
		if (pFnc == pv)
			return nIndex;
		nIndex++;
	}
	return -1;
}

int VisionTaskHandle::FindTaskEndIndex()
{
	int nIndex(0);
	m_nEndTask = -1;
	POSITION pos = VisionTaskList.GetHeadPosition();
	while (pos)
	{
		CVisionFncParam* pv = VisionTaskList.GetNext(pos);
		if (pv->GetType() == TYPE_END)
		{
			m_nEndTask = nIndex;
			break;
		}
		nIndex++;
	}
	return m_nEndTask;
}

void VisionTaskHandle::CloseAllEventHandle()
{
	for (size_t i = 0; i < m_vhEventHandle.size(); i++)
	{
		CloseHandle(m_vhEventHandle.at(i));
		m_vhEventHandle.at(i) = NULL;
	}
	m_vhEventHandle.clear();
}

BOOL VisionTaskHandle::GetPointFromResult(PointFrom &nTask, PointFloat& vData)
{
	BOOL bSuccess(FALSE);

	CVisionFncParam* pStep = GetFncAt(nTask.nResultFrom);
	if (pStep == NULL)
		return bSuccess;
	UINT nCount = pStep->GetSizeOfResults();
	if (nTask.nResultIndex < nCount)
	{
		switch (pStep->GetType())
		{
		case TYPE_TEMPLATE:
			switch (nTask.nSubIndex)
			{
			case 0:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).pos;
				nTask.nType = 0;
				break;
			case 1:
			case 2:
			case 3:
			case 4:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).corner[nTask.nSubIndex - 1];
				nTask.nType = 0;
				break;
			case 5:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliPos;
				nTask.nType = 1;
				break;
			case 6:
			case 7:
			case 8:
			case 9:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliCorner[nTask.nSubIndex - 6];
				nTask.nType = 1;
				break;
			default:
				return bSuccess;
				break;
			}
			break;
		case TYPE_EDGE:
			if (pStep->m_TaskNode.uSubType)//弧边
			{
				if (nTask.nSubIndex)
					vData = ((std::vector<CirclReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).centerCali;
				else
					vData = ((std::vector<CirclReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).center;
				nTask.nType = nTask.nSubIndex;
			}
			else
			{
				switch (nTask.nSubIndex)
				{
				case 0:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).EdgeCoords.start;
					nTask.nType = 0;
					break;
				case 1:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).EdgeCoords.end;
					nTask.nType = 0;
					break;
				case 2:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliEdgeCoords.start;
					nTask.nType = 1;
					break;
				case 3:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliEdgeCoords.end;
					nTask.nType = 1;
					break;
				case 4:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).LineCenter;
					nTask.nType = 0;
					break;
				case 5:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).LineCenterCali;
					nTask.nType = 1;
					break;
				default:
					return bSuccess;
				}
			}
			break;
		case TYPE_SHAPE:
			if (pStep->m_TaskNode.uSubType)//矩形
			{
				switch (nTask.nSubIndex)
				{
				case 0:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).pos;
					nTask.nType = 0;
					break;
				case 1:
				case 2:
				case 3:
				case 4:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).corner[nTask.nSubIndex - 1];
					nTask.nType = 0;
					break;
				case 5:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliPos;
					nTask.nType = 1;
					break;
				case 6:
				case 7:
				case 8:
				case 9:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliCorner[nTask.nSubIndex - 6];
					nTask.nType = 1;
					break;
				default:
					return bSuccess;
					break;
				}
			}
			else
			{
				if (nTask.nSubIndex)//
					vData = ((std::vector<CirclReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).centerCali;
				else
					vData = ((std::vector<CirclReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).center;
				nTask.nType = nTask.nSubIndex;
			}
			break;
		case TYPE_MEASURE:

			switch (pStep->m_TaskNode.uSubType)
			{
			case 1:
			case 2:
			case 3:
			case 10:
			case 13:
				if (nCount < 2)
					return bSuccess;
				vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(0);
				vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(1);
				nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
				break;
			case 8:
			case 9:
			case 12:
				if (nCount < 5)
					return bSuccess;
				if (nTask.nSubIndex)
				{
					vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(2);
					vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(3);
				}
				else
				{
					vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(0);
					vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(1);
				}
				nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
				break;
			case 14:
				if (nCount < 12)
					return bSuccess;
				switch (nTask.nSubIndex)
				{
				case 0:
				case 1:
				case 2:
				case 3:
				case 4:
					vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(nTask.nSubIndex * 2);
					vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(nTask.nSubIndex * 2 + 1);
					nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
					break;
				default:
					return bSuccess;
				}
				break;
			default:
				return bSuccess;
				break;
			}
			break;
		case TYPE_OBJANALYSE:
			if (pStep->m_TaskNode.uSubType < 6)
			{
				if (nCount < 4)
					return bSuccess;
				UINT nres(0);
				int num = ((std::vector<double>*)pStep->GetProcessResults())->at(1);
				nres = num*(nTask.nResultIndex + 1) + 2;
				if (num<2 || nres>nCount)
					return bSuccess;
				nres -= num;
				if (pStep->m_TaskNode.uSubType == 2)
				{
					if (nTask.nSubIndex)
					{
						vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(nres + 2);
						vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(nres + 3);
					}
					else
					{
						vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(nres);
						vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(nres + 1);
					}
				}
				else
				{
					vData.x = ((std::vector<double>*)pStep->GetProcessResults())->at(nres);
					vData.y = ((std::vector<double>*)pStep->GetProcessResults())->at(nres + 1);
				}
				break;
			}
			return bSuccess;
			break;
		case TYPE_DECODER:
			if (nTask.nSubIndex < 4)
			{
				vData = ((std::vector<CodeDataReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).rcBox[nTask.nSubIndex];
				nTask.nType = 0;
			}
			else
				return bSuccess;
			break;
		}
		bSuccess = TRUE;
	}
	return bSuccess;
}

BOOL VisionTaskHandle::GetAngleFromResult(PointFrom &nTask, float& vData)
{
	BOOL bSuccess(FALSE);

	CVisionFncParam* pStep = GetFncAt(nTask.nResultFrom);
	if (pStep == NULL)
		return bSuccess;
	UINT nCount = pStep->GetSizeOfResults();
	if (nTask.nResultIndex < nCount)
	{
		switch (pStep->GetType())
		{
		case TYPE_TEMPLATE:
			switch (nTask.nSubIndex)
			{
			case 0:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).rotation;
				nTask.nType = 0;
				break;
			case 1:
				vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliRotation;
				nTask.nType = 1;
				break;
			default:
				return bSuccess;
				break;
			}
			break;
		case TYPE_EDGE:
			if (pStep->m_TaskNode.uSubType)//弧边
			{
				return bSuccess;
			}
			else
			{
				switch (nTask.nSubIndex)
				{
				case 0:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).angle;
					nTask.nType = 0;
					break;
				case 1:
					vData = ((std::vector<MyEdgeReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliAngle;
					nTask.nType = 1;
					break;
				default:
					return bSuccess;
				}
			}
			break;
		case TYPE_SHAPE:
			if (pStep->m_TaskNode.uSubType)//矩形
			{
				switch (nTask.nSubIndex)
				{
				case 0:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).rotation;
					nTask.nType = 0;
					break;
				case 1:
					vData = ((std::vector<MatchRectReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).caliRotation;
					nTask.nType = 1;
					break;
				default:
					return bSuccess;
					break;
				}
			}
			else
				return bSuccess;
			break;
		case TYPE_MEASURE:
			switch (pStep->m_TaskNode.uSubType)
			{
			case 4:
			case 5:
			case 6:
			case 7:
				vData = ((std::vector<double>*)pStep->GetProcessResults())->at(0);
				nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
				break;
			case 8:
			case 9:
			case 12:
				if (nCount < 5)
					return bSuccess;
				vData = ((std::vector<double>*)pStep->GetProcessResults())->at(4);
				nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
				break;
			case 14:
				if (nCount < 12)
					return bSuccess;
				vData = ((std::vector<double>*)pStep->GetProcessResults())->at(11);
				nTask.nType = ((PointFrom*)pStep->GetParam(0))->nType;
				break;
			default:
				return bSuccess;
				break;
			}
			break;
		case TYPE_OBJANALYSE:
			if (pStep->m_TaskNode.uSubType == 22 || pStep->m_TaskNode.uSubType == 23)
			{
				if (nCount < 3)
					return bSuccess;
				int num = ((std::vector<double>*)pStep->GetProcessResults())->at(1) + 0.01;
				if (num < 1)
					return bSuccess;
				vData = ((std::vector<double>*)pStep->GetProcessResults())->at(nTask.nResultIndex + 2);
				break;
			}
			return bSuccess;
			break;
		case TYPE_DECODER:
			vData = ((std::vector<CodeDataReport>*)pStep->GetProcessResults())->at(nTask.nResultIndex).dAngle;
			nTask.nType = 0;
			break;
		}
		bSuccess = TRUE;
	}
	return bSuccess;
}
