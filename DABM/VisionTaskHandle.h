#pragma once

// VisionTaskHandle 命令目标
#include "VisionFncParam.h"

class VisionTaskHandle
{
	static UINT vt_nCount;
	UINT m_nReference;
	int m_nEndTask;
public:
	VisionTaskHandle();
	virtual ~VisionTaskHandle();
	VisionTaskHandle(VisionTaskHandle& vth);
	VisionTaskHandle & operator =(const VisionTaskHandle &other);

	int m_nCurrentTask;
	int m_nEndTaskFlag;

	CFncParamList* GetFncParamList() { return &VisionTaskList; }
	CVisionFncParam* GetFncAt(int nIndex);
	int FindFncIndex(const CVisionFncParam* pFnc);
	int FindTaskEndIndex();
	int GetTaskCount();
	int GetTaskEndStep() {return m_nEndTask;};
	void Add(CVisionFncParam* pObj);
	POSITION Insert(int nIndex, CVisionFncParam* pObj);//前插
	void Remove(CVisionFncParam* pObj);
	void Remove(int nIndex);
	//参考坐标功能
	UINT ReviewAllPoint();
	UINT ReviewAllAngle();
	void ReviewAllPointAngle();
	int GetPointCount(int nSeg);//前nseg步骤所有结果点数量
	int GetAngleCount(int nSeg);//前nseg步骤所有结果角
	CString GetNameofPointFrom(int nIndex);
	CString GetNameofAngleFrom(int nIndex);
	BOOL GetPointFromResult(PointFrom& nTask, PointFloat& fData);
	BOOL GetAngleFromResult(PointFrom& nTask, float& fData);

	void InitTaskBuffer();
	void InitVisionParamList(std::vector<CVisionFncParam*>& pList);
	void InitVisionParamList(CFncParamList& pList);
	void InitVisionParamList();
	void InitTemplateData(std::vector<TemplateData>& td);
	void InitTemplateData(std::vector<HTemplateData>& td);
	void InitTemplateData();
	void InitImageData(std::vector<Image*>& pi);
	void CloseAllEventHandle();
	BOOL CheckTaskValidity();

	virtual void Serialize(CArchive& ar);
	void _Serialize(CArchive& ar, std::vector<MotionPoint>& mp);
	void _Serialize(CArchive& ar, std::vector<VisionTaskNode>& vtn);
	void _Serialize(CArchive& ar, std::vector<TemplateData>& td);
	void _Serialize(CArchive& ar, std::vector<HTemplateData>& td);

	static std::vector<HANDLE>					m_vhEventHandle;//自定义事件句柄
	static std::vector<Image*>					m_vpbufImg;//缓存图片
	static std::vector<Image*>					m_vpCaliImg;//校正图片
	static std::vector<Image*>					m_vpReferImg;//基准图片
	static std::vector<CoordinateSystem>				m_vdReferCoord;//基准坐标
	static std::vector<TemplateData>			m_vTemplate;//模板对象
	static std::vector<HTemplateData>			m_vHTemplate;//模板对象
	static CStringArray							m_strEventNameList;
	static Image*								m_pProcessImg;
protected:
	CFncParamList			VisionTaskList;
	CStringArray			PointList;
	CStringArray			AngleList;

#pragma region obsolete


#pragma endregion

};


