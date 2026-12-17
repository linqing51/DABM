// ObjPropertyDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ObjPropertyDlg.h"
#include "afxdialogex.h"


// CObjPropertyDlg 对话框

IMPLEMENT_DYNAMIC(CObjPropertyDlg, CDialogEx)

CObjPropertyDlg::CObjPropertyDlg(CDrawObj* pObj,BOOL bEnable)
	: CDialogEx(CObjPropertyDlg::IDD)
{
	m_pObj = pObj;
	m_bModified = FALSE;
	m_bEnbaleModify = bEnable;
}

CObjPropertyDlg::~CObjPropertyDlg()
{
}

void CObjPropertyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCPROPERTYGRID1, m_crlPG);
}


BEGIN_MESSAGE_MAP(CObjPropertyDlg, CDialogEx)
	ON_REGISTERED_MESSAGE(AFX_WM_PROPERTY_CHANGED, OnPropertyChanged)
END_MESSAGE_MAP()


// CObjPropertyDlg 消息处理程序


BOOL CObjPropertyDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	m_crlPG.SetVSDotNetLook();
	m_crlPG.MarkModifiedProperties();
	HDITEM item;
	item.cxy = 120;
	item.mask = HDI_WIDTH;
	m_crlPG.GetHeaderCtrl().SetItem(0, &item/*new HDITEM(item)*/);
	if (m_pObj)
	{
		PropsList pList;
		UINT nCount;
		nCount = m_pObj->OnGetPropsCount();
		pList.pProps = new CMFCPropertyGridProperty*[nCount];
		pList.nCount = nCount;
		ZeroMemory(pList.pProps, sizeof(pList.pProps));
		m_pObj->OnGetProperties(pList);

		for (UINT i = 0; i < nCount; i++)
			m_crlPG.AddProperty(pList.pProps[i]);
		m_crlPG.SetGroupNameFullWidth(TRUE, TRUE);
		m_crlPG.ExpandAll();
		m_crlPG.AdjustLayout();
		SAFE_DELETEARRAY(pList.pProps);
	}
//	m_crlPG.EnableWindow(theApp.GetUserType());
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}


void CObjPropertyDlg::OnOK()
{
	// TODO:  在此添加专用代码和/或调用基类

	CDialogEx::OnOK();
}


void CObjPropertyDlg::OnCancel()
{
	// TODO:  在此添加专用代码和/或调用基类

	CDialogEx::OnCancel();
}

LRESULT CObjPropertyDlg::OnPropertyChanged(WPARAM wParam, LPARAM lParam)
{
	if (!m_bEnbaleModify)
		return 1;
	int num;
	CString str;
	CMFCPropertyGridProperty* pProp = (CMFCPropertyGridProperty*)lParam;
	CPoint pt;
	m_bModified = TRUE;
	int nIndex = pProp->GetData();
	switch (nIndex)
	{
	case 0:
		break;
	case 1://线宽
	{
		int nsize = pProp->GetValue().fltVal * 10000;
		m_pObj->SetLineWidth(nsize);
	}
	break;
	case 2:
	case 3:
		if (m_pObj->GetShapeType() == CDrawObj::Shape_RoundRect)//倒角
		{
			CPoint pt = { 0 };
			((CDrawRect*)m_pObj)->GetRoundness(pt);
			if (nIndex ^ 2)
				pt.y = abs(pProp->GetValue().fltVal * 10000);
			else
				pt.x = abs(pProp->GetValue().fltVal * 10000);
			((CDrawRect*)m_pObj)->SetRoundness(pt);
		}
		else if (m_pObj->GetShapeType() == CDrawObj::Shape_LinePoly )//顶点
		{
			if (nIndex == 2)
			{
				long nCount = pProp->GetValue().uintVal;
				if (nCount < 2)
				{
					nCount = 2;
					pProp->SetValue(nCount);
				}
				((CDrawPoly*)m_pObj)->SetPointNum(nCount);
			}
			else {
				str = (LPCTSTR)(_bstr_t)pProp->GetValue();
				if (str == _T("是"))
					((CDrawPoly*)m_pObj)->SetOpen(FALSE);
				else
					((CDrawPoly*)m_pObj)->SetOpen(TRUE);
			}
		}
		break;
	case 4://填充
		str = (LPCTSTR)(_bstr_t)pProp->GetValue();
		if (str == _T("有"))
			m_pObj->EnableFill(TRUE);
		else
			m_pObj->EnableFill(FALSE);
		break;
	case 5://边框颜色
		m_pObj->SetLineColor(pProp->GetValue().ulVal);
		break;
	case 6://填充颜色
		m_pObj->SetFillColor(pProp->GetValue().ulVal);
		break;
	case 7://保留

		break;
	case 8://保留
		m_pObj->SetPosType(pProp->GetValue().intVal);
		m_pObj->GetPosPoint(pt);
		m_crlPG.FindItemByData(9)->SetValue(pt.x / 10000.0);
		m_crlPG.FindItemByData(10)->SetValue(pt.y / 10000.0);
		break;
	case 9://位置X
	case 10://位置Y
		pt.x = m_crlPG.FindItemByData(9)->GetValue().dblVal * 10000;
		pt.y = m_crlPG.FindItemByData(10)->GetValue().dblVal * 10000;
		m_pObj->SetPosPoint(pt);
		break;
	case 11://高度
	case 12://宽度
	{
		CSize sz;
		sz.cx = m_crlPG.FindItemByData(12)->GetValue().dblVal * 10000;
		sz.cy = m_crlPG.FindItemByData(11)->GetValue().dblVal * 10000;
		m_pObj->SetSize(sz);
	}
	break;
	case 13://
		m_pObj->SetShapeAngle(m_crlPG.FindItemByData(13)->GetValue().fltVal);
		break;
	case 14://
		str = (LPCTSTR)(_bstr_t)pProp->GetValue();
		if (str == _T("是"))
			m_pObj->SetDisabled(TRUE);
		else
			m_pObj->SetDisabled(FALSE);
		break;
	case 15://
		switch (m_pObj->GetObjType())
		{
		case DRAWTYPE_TARGET:
			num = pProp->GetValue().uiVal;
			if(num>64|| num==0)
				pProp->SetValue(short(m_pObj->m_extData.Pen_No+1));
			else
				m_pObj->m_extData.Pen_No = (num -1);
			break;
		case DRAWTYPE_HOLDER:
			//加工文件路径
			str = (LPCTSTR)(_bstr_t)pProp->GetValue();
			m_pObj->SetAssociatedFile(str);
			break;
		case DRAWTYPE_REF:
			m_pObj->m_extData.RefMark = pProp->GetValue().uintVal;
			break;
		}
		break;
	case 16:
		switch (m_pObj->GetObjType())
		{
		case DRAWTYPE_TARGET:
		case DRAWTYPE_REF:
			m_pObj->m_extData.dZ = pProp->GetValue().dblVal;
			break;
		case DRAWTYPE_HOLDER:
			break;
		}
		break;
	case 17:
		switch (m_pObj->GetObjType())
		{
		case DRAWTYPE_TARGET:
			m_pObj->m_extData.RefMark = pProp->GetValue().uintVal;
			break;
		case DRAWTYPE_HOLDER:
			break;
		case DRAWTYPE_REF:
			break;
		}
		break;
	}
	return 0;
}
