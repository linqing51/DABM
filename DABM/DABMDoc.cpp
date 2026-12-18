
// DABMDoc.cpp : CDABMDoc 类的实现
//

#include "stdafx.h"
#include "DABM.h"

#include "DABMDoc.h"

#include <propkey.h>
#include "MainFrm.h"
#include "MyMessageBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CDABMDoc

IMPLEMENT_DYNCREATE(CDABMDoc, CDocument)

BEGIN_MESSAGE_MAP(CDABMDoc, CDocument)
END_MESSAGE_MAP()


// CDABMDoc 构造/析构

CDABMDoc::CDABMDoc()
{
	// TODO:  在此添加一次性构造代码
	m_ulVersion = 0;
	m_size.cx = 100000000;
	m_size.cy = 100000000;
}

CDABMDoc::~CDABMDoc()
{
}

BOOL CDABMDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO:  在此添加重新初始化代码
	// (SDI 文档将重用该文档)
	SetModifiedFlag();

	return TRUE;
}

// CDABMDoc 序列化

void CDABMDoc::Serialize(CArchive& ar)
{
	UINT nSize;
	if (ar.IsStoring())
	{
		ar << m_ulVersion;
		ar << MAX_VAR_COUNT;
		for (UINT i = 0; i < MAX_VAR_COUNT; i++)
		{
			ar << theApp.m_ExchangeData[i].resultName;
			switch (theApp.m_ExchangeData[i].type)
			{
			case 0:
				ar << theApp.m_ExchangeData[i].type;
				ar << theApp.m_ExchangeData[i].resultVal.dVal;
				break;
			default:
				theApp.m_ExchangeData[i].type = 1;
			case 1:
				ar << theApp.m_ExchangeData[i].type;
				ar << theApp.m_ExchangeData[i].resultVal.intVal;
				break;
			case 2:
				ar << theApp.m_ExchangeData[i].type;
				ar.Write(theApp.m_ExchangeData[i].resultVal.strVal, sizeof(theApp.m_ExchangeData[i].resultVal.strVal));
				break;
			}
		}
		nSize=theApp.m_VisionData.size();
		ar << nSize;
		for (auto& c : theApp.m_VisionData)
		{
			ar << c.first;
			ar << c.second.nIndex;
			ar << c.second.angle;
			ar << c.second.VisionData.origin.x;
			ar << c.second.VisionData.origin.y;
		}
		nSize = theApp.m_VisionData2.size();
		ar << nSize;
		for (auto& c : theApp.m_VisionData2)
		{
			ar << c.first;
			ar << c.second.nIndex;
			ar << c.second.angle;
			ar << c.second.VisionData.origin.x;
			ar << c.second.VisionData.origin.y;
		}
	}
	else
	{
		ar >> m_ulVersion;
		ar >> nSize;
		for (UINT i = 0; i < nSize; i++)
		{
			ar >> theApp.m_ExchangeData[i].resultName;
			ar >> theApp.m_ExchangeData[i].type;
			switch (theApp.m_ExchangeData[i].type)
			{
			case 0:
				ar >> theApp.m_ExchangeData[i].resultVal.dVal;
				break;
			case 1:
			default:
				ar >> theApp.m_ExchangeData[i].resultVal.intVal;
				break;
			case 2:
				ar.Read(theApp.m_ExchangeData[i].resultVal.strVal, sizeof(theApp.m_ExchangeData[i].resultVal.strVal));
				break;
			}
		}
		theApp.m_ExchangeData[0].type = 1;
		theApp.m_ExchangeData[0].resultVal.intVal = 0;
		theApp.m_ExchangeData[0].resultName = _T("系统保留");

		theApp.m_ExchangeData[1].type = 1;
		theApp.m_ExchangeData[1].resultVal.intVal = 0;
		theApp.m_ExchangeData[1].resultName = _T("当前处理拍照位置序号");

		theApp.m_ExchangeData[2].type = 1;
		theApp.m_ExchangeData[2].resultVal.intVal = 0;
		theApp.m_ExchangeData[2].resultName = _T("当前加工对象序号");

		theApp.m_ExchangeData[3].type = 1;
		theApp.m_ExchangeData[3].resultVal.intVal = 0;
		theApp.m_ExchangeData[3].resultName = _T("当前视觉结果状态");

		theApp.m_ExchangeData[4].type = 0;
		theApp.m_ExchangeData[4].resultVal.dVal = 0.0;
		theApp.m_ExchangeData[4].resultName = _T("当前视觉结果X坐标");

		theApp.m_ExchangeData[5].type = 0;
		theApp.m_ExchangeData[5].resultVal.dVal = 0.0;
		theApp.m_ExchangeData[5].resultName = _T("当前视觉结果Y坐标");

		theApp.m_ExchangeData[6].type = 0;
		theApp.m_ExchangeData[6].resultVal.dVal = 0.0;
		theApp.m_ExchangeData[6].resultName = _T("当前视觉结果R角度");

		theApp.m_ExchangeData[7].type = 0;
		theApp.m_ExchangeData[7].resultVal.dVal = 0.0;
		theApp.m_ExchangeData[7].resultName = _T("当前图像中心X坐标");

		theApp.m_ExchangeData[8].type = 0;
		theApp.m_ExchangeData[8].resultVal.dVal = 0.0;
		theApp.m_ExchangeData[8].resultName = _T("当前图像中心Y坐标");

		theApp.m_ExchangeData[9].type = 1;
		theApp.m_ExchangeData[9].resultVal.intVal = 0;
		theApp.m_ExchangeData[9].resultName = _T("当前处理计数");

		theApp.m_ExchangeData[10].type = 1;
		theApp.m_ExchangeData[10].resultVal.intVal = 0;
		theApp.m_ExchangeData[10].resultName = _T("当前加工计数");

		switch (m_ulVersion)
		{
		case 0:
		break;
		case 1:
		default:
			AfxMessageBox(_T("版本有误，文件不兼容"));
			break;
		}
		if (ar.IsBufferEmpty())
		{
			return;
		}
		theApp.m_VisionData.clear();
		UINT j;
		VisionGrp vg;
		ar >> nSize;
		ZeroMemory(&vg, sizeof(vg));
		for (UINT i = 0; i < nSize; i++)
		{
			ar >> j;
			ar >> vg.nIndex;
			ar >> vg.angle;
			ar >> vg.VisionData.origin.x;
			ar >> vg.VisionData.origin.y;
			theApp.m_VisionData[j] = vg;
		}
		theApp.m_VisionData2.clear();
		ar >> nSize;
		ZeroMemory(&vg, sizeof(vg));
		for (UINT i = 0; i < nSize; i++)
		{
			ar >> j;
			ar >> vg.nIndex;
			ar >> vg.angle;
			ar >> vg.VisionData.origin.x;
			ar >> vg.VisionData.origin.y;
			theApp.m_VisionData2[j] = vg;
		}
	}
}

// CDABMDoc 诊断

#ifdef _DEBUG
void CDABMDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CDABMDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

BOOL CDABMDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
	if (!CDocument::OnOpenDocument(lpszPathName))
		return FALSE;

	return TRUE;
}

BOOL CDABMDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
	if (theApp.m_cParam.IsFileExisted(lpszPathName))
		theApp.m_cParam.PrjFilesOP(lpszPathName, theApp.m_cParam.DefaultProjectFolder + + _T("mdata.bk"), 4);

	ResetUndoCycle();
	return CDocument::OnSaveDocument(lpszPathName);
}
// CDABMDoc 命令

bool CDABMDoc::Undo()
{
	if (m_nUndoPointer < 0) return false;
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str(_T("操作类型不支持"));
	std::shared_ptr<CUndoActionData> uc = m_vUndoList[m_nUndoPointer--];
	switch (uc->GetType())
	{
	case ActionDele:
		str = _T("撤销-删除操作 成功");
		break;
	case ActionAdd:
		str = _T("撤销-添加操作 失败");
		break;
	case ActionChange:
		str = _T("撤销-属性更改操作 失败");
		break;
	case ActionSort:
		str = _T("撤销-序号更改操作 失败");
		break;
	default: break;
	}
	theApp.AddedProcessMsg(LOG_INFO, str);
	if (m_nUndoPointer == -1)
		SetModifiedFlag(FALSE);
	return true;
}

bool CDABMDoc::Redo()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str(_T("操作异常"));
	if ((m_nUndoPointer + 1) < int(m_vUndoList.size())) {
		std::shared_ptr<CUndoActionData> uc = m_vUndoList[++m_nUndoPointer];
		switch (uc->GetType())
		{
		case ActionAdd:
			str = _T("恢复-添加操作 成功");
			break;
		case ActionDele:
			str = _T("恢复-删除操作 失败");
			break;
		case ActionChange:
			str = _T("恢复-属性更改操作 失败");
			break;
		case ActionSort:
			str = _T("恢复-序号更改操作 失败");
			break;
		default: break;
		}
		theApp.AddedProcessMsg(LOG_WARN, str);
		return true;
	}
	theApp.AddedProcessMsg(LOG_WARN, str);
	return false;
}

BOOL CDABMDoc::CanCloseFrame(CFrameWnd* pFrame)
{
	// TODO: 在此添加专用代码和/或调用基类
	theApp.m_bCanClose = CDocument::CanCloseFrame(pFrame);
	if (theApp.m_bChangeSet&&theApp.m_cParam.bSaveEnable)
	{
		CMyMessageBox dlg(_T("是否需要执行参数保存至文件动作？"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
		if ((theApp.m_cParam.bSaveEnable == 2) || (IDYES == dlg.DoModal()))
		{
			theApp.m_cParam.LoadParameter(FALSE);
			theApp.SaveHik();
		}
	}

	return theApp.m_bCanClose;
}


BOOL CDABMDoc::SaveModified()
{
	// TODO: 在此添加专用代码和/或调用基类
	BOOL bSave = IsModified();
	if (CDocument::SaveModified())
	{
		if (!IsModified())
		{
			if (bSave) {
				g_Logger.info(TIME_LOC, _T("软件关闭前记录数据"));

				theApp.m_cParam.LoadParameter(FALSE);
				theApp.SaveHik();
			}
		}
		else
			SetModifiedFlag(FALSE);
		return TRUE;
	}
	return FALSE;
}


void CDABMDoc::OnCloseDocument()
{
	// TODO: 在此添加专用代码和/或调用基类
// 	theApp.m_cParam.AutoSaveParam();
// 	CLogHelper::WriteLog(_T("软件关闭中"));
	CDocument::OnCloseDocument();
}
