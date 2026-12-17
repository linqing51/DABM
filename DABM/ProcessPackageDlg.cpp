// ProcessPackage.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "ProcessPackageDlg.h"
#include "MainFrm.h"
#include "PPTaskDlg.h"
#include "ActionDlg.h"
#include "MyMessageBox.h"


// CProcessPackageDlg

IMPLEMENT_DYNCREATE(CProcessPackageDlg, CFormView)

CProcessPackageDlg::CProcessPackageDlg()
	: CFormView(IDD_DIALOG_PPACKAGE)
{


}

CProcessPackageDlg::~CProcessPackageDlg()
{
}

void CProcessPackageDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TREE1, m_obj);
	DDX_Control(pDX, IDC_COMBO_PROCESS, m_ppSelect);
}

BEGIN_MESSAGE_MAP(CProcessPackageDlg, CFormView)
	ON_WM_TIMER()
	ON_WM_CONTEXTMENU()
	ON_MESSAGE(WM_USER_UPDATEUI, &CProcessPackageDlg::OnUpdateDlg)
	ON_NOTIFY(NM_CLICK, IDC_TREE1, &CProcessPackageDlg::OnNMClickTreeEz)
	ON_COMMAND_RANGE(MENU_BEGINID, MENU_ENDID, OnCommandMy)
	ON_NOTIFY(TVN_GETINFOTIP, IDC_TREE1, &CProcessPackageDlg::OnTvnGetInfoTipTree)
	ON_CBN_SELCHANGE(IDC_COMBO_PROCESS, &CProcessPackageDlg::OnCbnSelchangeComboProcess)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CProcessPackageDlg::OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_ADD, &CProcessPackageDlg::OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CProcessPackageDlg::OnBnClickedButtonApply)
END_MESSAGE_MAP()


// CProcessPackageDlg 诊断

#ifdef _DEBUG

void CProcessPackageDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CProcessPackageDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CProcessPackageDlg 消息处理程序

LRESULT CProcessPackageDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString str;
	int num(-1);
	UINT i(0), j(0);
	UINT nIndex = wParam;
	BOOL bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode && lParam;

	switch (nIndex)
	{
	case 0://
		GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(bEnable && (m_nCurrentpp >= 0));
		GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(bEnable);
		break;
	case 1://
		num = m_ppSelect.GetCurSel();
		m_ppSelect.ResetContent();
		for (auto& p : theApp.m_cParam.UserPP)
		{
			str.Format(_T("%03d:%s"), p.first, p.second.stepName);
			i = m_ppSelect.AddString(str);
			if (!(m_nCurrentpp ^ p.first))
				num = i;
			else if (!(num ^ i))
				m_nCurrentpp = p.first;
		}
		j = 256;
		for (auto& p : theApp.m_cParam.UserCPP)
		{
			str.Format(_T("%03u:%s"), j, p.second.stepName);
			i = m_ppSelect.AddString(str);
			if (!(m_nCurrentpp ^ j))
				num = i;
			else if (!(num ^ i))
				m_nCurrentpp = j;
			j++;
		}

		m_ppSelect.SetCurSel(num);
	case 2:
		UpdateTreeData();
		break;
	case 3:
	case 4:
	case 5:
		break;
	case 6:
		break;
	case 7:////更新指示器状态
		break;
	case  8:
		break;
	case 9:
		break;
	case 10:
		break;
	}
	return 0;
}

void CProcessPackageDlg::OnNMClickTreeEz(NMHDR* pNMHDR, LRESULT* pResult)
{
	CPoint pt;
	UINT flag(0);
	GetCursorPos(&pt);
	m_obj.ScreenToClient(&pt);
	m_selTreeItem = m_obj.HitTest(pt, &flag);
	m_nCurrentAct = GetCurrentAct(m_selTreeItem);
	*pResult = 0;
}

void CProcessPackageDlg::OnContextMenu(CWnd* pWnd, CPoint point)
{
	// TODO:  在此处添加消息处理程序代码
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_bAutoThreadAlive;
	if ((pWnd != &m_obj) || !bEnable || m_nCurrentpp == -1)
		return;

	if (point != CPoint(-1, -1))
	{
		// 选择已单击的项: 
		CPoint ptTree = point;
		m_obj.ScreenToClient(&ptTree);

		UINT flags = 0;
		HTREEITEM hTreeItem = m_obj.HitTest(ptTree, &flags);
		if (hTreeItem != NULL)
			m_obj.SelectItem(hTreeItem);
		m_selTreeItem = hTreeItem;//记录下选中的ITEM
		m_nCurrentAct = GetCurrentAct(m_selTreeItem);
	}
	m_obj.SetFocus();

	CMenu menu, submenu, submenu2;
	menu.CreatePopupMenu();
	submenu.CreatePopupMenu();
	submenu2.CreatePopupMenu();
	CString str = m_obj.GetItemText(m_selTreeItem);

	if (m_nCurrentAct ^ -1)
	{
		CString str_type = str.Left(2);
		if (str_type != _T("位移"))
		{
			menu.AppendMenuW(MF_STRING, ACTION_EXETO, _T("执行动作至此"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_IO, _T("IO"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_DA, _T("模拟量"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_MOVE, _T("移动"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_DELAY, _T("延时"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_BALLING, _T("锡球焊"));
			submenu.AppendMenuW(MF_STRING, ACT_ADD_LIGHT, _T("光源"));
			if (theApp.m_cParam.nActVision)
				submenu.AppendMenuW(MF_STRING, ACT_ADD_VISION, _T("视觉"));
			menu.AppendMenuW(MF_POPUP | MF_STRING,
				(UINT)submenu.m_hMenu, _T("添加动作"));
			submenu2.AppendMenuW(MF_STRING, ACT_DELE, _T("移除当前动作"));
			submenu2.AppendMenuW(MF_STRING, ACT_DELE_FRONT, _T("移除前置动作"));
			submenu2.AppendMenuW(MF_STRING, ACT_DELE_BACK, _T("移除后置动作"));
			menu.AppendMenuW(MF_POPUP | MF_STRING,
				(UINT)submenu2.m_hMenu, _T("移除动作"));
			menu.AppendMenuW(MF_SEPARATOR);
			menu.AppendMenuW(MF_STRING, EDIT_ACT, _T("编辑动作"));
			menu.AppendMenuW(MF_SEPARATOR);
			menu.AppendMenuW(MF_STRING, ACT_COPY, _T("复制"));
			if (((m_nCurrentpp > 255) && (m_ncopy > 1)) || ((m_nCurrentpp < 256) && (m_ncopy < 2)))
				menu.AppendMenuW(MF_STRING, ACT_PASTE, _T("粘贴"));
			menu.AppendMenuW(MF_SEPARATOR);
			menu.AppendMenuW(MF_STRING, ACT_CUT, _T("剪切"));
			menu.AppendMenuW(MF_SEPARATOR);
			menu.AppendMenuW(MF_STRING, ACT_ENABLE, _T("禁用动作"));
		}
	}
	else
	{
		menu.AppendMenuW(MF_STRING, ACTION_EXE, _T("执行工艺"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_IO, _T("IO"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_DA, _T("模拟量"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_MOVE, _T("移动"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_DELAY, _T("延时"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_BALLING, _T("锡球焊"));
		submenu.AppendMenuW(MF_STRING, ACT_ADD_LIGHT, _T("光源"));
		if (theApp.m_cParam.nActVision)
			submenu.AppendMenuW(MF_STRING, ACT_ADD_VISION, _T("视觉"));
		menu.AppendMenuW(MF_POPUP | MF_STRING,
			(UINT)submenu.m_hMenu, _T("添加动作"));
		menu.AppendMenuW(MF_STRING, EDIT_ATRRIB, _T("编辑属性"));
		menu.AppendMenuW(MF_SEPARATOR);
		menu.AppendMenuW(MF_STRING, ACT_DELE_ALL, _T("移除全部动作"));
		menu.AppendMenuW(MF_SEPARATOR);
		menu.AppendMenuW(MF_STRING, ACT_COPY, _T("复制"));
		if (((m_nCurrentpp > 255) && (m_ncopy > 1)) || ((m_nCurrentpp < 256) && (m_ncopy < 2)))
			menu.AppendMenuW(MF_STRING, ACT_PASTE, _T("粘贴"));
		menu.AppendMenuW(MF_SEPARATOR);
		menu.AppendMenuW(MF_STRING, ACT_CUT, _T("剪切"));
	}
	if (menu.GetMenuItemCount())
		menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, point.x, point.y, this);
	menu.DestroyMenu();
}

void CProcessPackageDlg::OnCommandMy(UINT nID)
{
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_bAutoThreadAlive;
	if (!bEnable)
		return;
	CString sz;
	switch (nID)
	{
	case ACTION_EXE:
		if (!theApp.IsCamSafe())
		{
			sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
			theApp.AddedProcessMsg(LOG_WARN, sz);
			return;
		}
		theApp.m_nCurProcessPackage = m_nCurrentpp;
		theApp.StartSlaveThread(theApp.SLAVE_PP_ACT, 0);
		SetTimer(1, 500, NULL);
		break;
	case ACTION_EXETO:
		if (!theApp.IsCamSafe())
		{
			sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
			theApp.AddedProcessMsg(LOG_WARN, sz);
			return;
		}
		theApp.m_nCurProcessPackage = m_nCurrentpp;
		theApp.StartSlaveThread(theApp.SLAVE_PP_ACT, m_nCurrentAct + 1);
		SetTimer(1, 500, NULL);
		break;
	case ACT_ENABLE:
		if (m_nCurrentpp < 256)
		{
			BYTE& sts = theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.at(m_nCurrentAct).bOn;
			sts = sts ? 0 : 0x01;
		}
		else
		{
			BYTE& sts = theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.at(m_nCurrentAct).bOn;
			sts = sts ? 0 : 0x01;

		}
		PostMessage(WM_USER_UPDATEUI, 2);
		break;
	case EDIT_ATRRIB:
		SetPPDetail();
		break;
	case EDIT_ACT:
		SetActDetail();
		break;
	case ACT_ADD_IO:
	case ACT_ADD_DA:
	case ACT_ADD_MOVE:
	case ACT_ADD_DELAY:
	case ACT_ADD_BALLING:
		AddAct(nID - ACT_ADD_IO);
		break;
	case ACT_ADD_LIGHT:
	case ACT_ADD_VISION:
		AddAct(6 + nID - ACT_ADD_LIGHT);
		break;
	case ACT_DELE:
	{
		CMyMessageBox dlg(_T("确定移除此动作？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			if (m_nCurrentpp < 256)
			{
				theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.erase(theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.begin() + m_nCurrentAct);
			}
			else {
				theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.erase(theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.begin() + m_nCurrentAct);
			}
			PostMessage(WM_USER_UPDATEUI, 2);
		}
	}
	break;
	case ACT_DELE_FRONT:
		if (m_nCurrentAct) {
			CMyMessageBox dlg(_T("确定移除此动作的前置动作？"), _T("重要提示"), MB_YESNO, 5);
			if (dlg.DoModal() == IDYES)
			{
				if (m_nCurrentpp < 256)
				{
					theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.erase(theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.begin(), theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.begin() + m_nCurrentAct);
				}
				else
				{
					theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.erase(theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.begin(), theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.begin() + m_nCurrentAct);

				}
				PostMessage(WM_USER_UPDATEUI, 1);
			}
		}
		break;
	case ACT_DELE_BACK:
		if (m_nCurrentpp < 256)
		{
			if ((m_nCurrentAct + 1) < (int)theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.size()) {
				CMyMessageBox dlg(_T("确定移除此动作的后置动作？"), _T("重要提示"), MB_YESNO, 5);
				if (dlg.DoModal() == IDYES)
				{
					theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.resize(m_nCurrentAct + 1);
					PostMessage(WM_USER_UPDATEUI, 1);
				}
			}
		}
		else
		{
			if ((m_nCurrentAct + 1) < (int)theApp.m_cParam.UserCPP[m_nCurrentpp].cAction.vAction.size()) {
				CMyMessageBox dlg(_T("确定移除此动作的后置动作？"), _T("重要提示"), MB_YESNO, 5);
				if (dlg.DoModal() == IDYES)
				{
					theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.resize(m_nCurrentAct + 1);
					PostMessage(WM_USER_UPDATEUI, 1);
				}
			}

		}

		break;
	case ACT_DELE_ALL:
	{
		CMyMessageBox dlg(_T("确定移除全部动作？"), _T("重要提示"), MB_YESNO, 5);
		if (dlg.DoModal() == IDYES)
		{
			if (m_nCurrentpp < 256)
			{
				theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.clear();
			}
			else
			{
				theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.clear();
			}
			PostMessage(WM_USER_UPDATEUI, 2);
		}
	}
	break;
	case ACT_COPY:
		ActCopy();
		break;
	case ACT_PASTE:
		ActPaste();
		break;
	case ACT_CUT:
		ActCut();
		break;
	}
	theApp.m_bChangeSet = 1;
}

void CProcessPackageDlg::OnTvnGetInfoTipTree(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTVGETINFOTIP pGetInfoTip = reinterpret_cast<LPNMTVGETINFOTIP>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	CPoint pt;
	UINT flag(0);
	GetCursorPos(&pt);
	m_obj.ScreenToClient(&pt);
	HTREEITEM hTreeItem = m_obj.HitTest(pt, &flag);
	if (m_nCurrentpp ^ -1)
	{
		CString str;
		if (m_nCurrentpp < 256)
		{
			auto& ss = theApp.m_cParam.UserPP[m_nCurrentpp];
			str = ss.stepInfo;
		}
		else
		{
			auto& ss = theApp.m_cParam.UserCPP[m_nCurrentpp - 256];
			str = ss.stepInfo;
		}
		if (!str.IsEmpty())
		{
			str = _T("任务描述：\r\n") + str;
			_tcsncpy_s(pGetInfoTip->pszText, pGetInfoTip->cchTextMax, str, _TRUNCATE);
		}
	}
	*pResult = 0;
}

void CProcessPackageDlg::UpdateTreeData()
{
	CString str;
	UINT nIndex(1);
	HTREEITEM hItem, hSubActItem;
	m_selTreeItem = NULL;
	m_obj.DeleteAllItems();
	if (theApp.m_cParam.UserPP.size() == 0 && theApp.m_cParam.UserCPP.size() == 0)
		return;
	int nCurrentpp = m_nCurrentpp;
	std::vector<CProcessAction_NODE>* v = NULL;
	if (m_nCurrentpp < 256)
	{
		PpMap::iterator it = theApp.m_cParam.UserPP.find(m_nCurrentpp);
		if (it == theApp.m_cParam.UserPP.end())
			return;
		v = &theApp.m_cParam.UserPP[nCurrentpp].cAction.vAction;
		str.Format(_T("加工工艺%03d号:%s"), m_nCurrentpp, theApp.m_cParam.UserPP[m_nCurrentpp].stepName);
	}
	else
	{
		nCurrentpp = m_nCurrentpp - 256;
		PpMap::iterator it = theApp.m_cParam.UserCPP.find(nCurrentpp);
		if (it == theApp.m_cParam.UserCPP.end())
			return;
		v = &theApp.m_cParam.UserCPP[nCurrentpp].cAction.vAction;
		str.Format(_T("擦拭工艺%03d号:%s"), nCurrentpp + 1, theApp.m_cParam.UserCPP[nCurrentpp].stepName);
	}

	hItem = m_obj.InsertItem(str, TVI_ROOT);
	for (auto& a : *v)
	{
		switch (a.uActionType)
		{
		case 0:
			str.Format(_T("%d:IO端口-%d-%s"), nIndex, a.nPort, a.nActValue ? _T("ON") : _T("OFF"));
			hSubActItem = m_obj.InsertItem(str, hItem);
			break;
		case 1:
			str.Format(_T("%d:模拟量端口-%d-%.1fV"), nIndex, a.nPort + 1, a.nActValue * 0.1);
			hSubActItem = m_obj.InsertItem(str, hItem);
			break;
		case 2:
			str.Format(_T("%d:相对运动%d个点"), nIndex, a.vActionPoint.size());
			hSubActItem = m_obj.InsertItem(str, hItem);
			for (size_t i = 0; i < a.vActionPoint.size(); i++)
			{
				str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, a.vActionPoint.at(i).EndPoint[0], a.vActionPoint.at(i).EndPoint[1], a.vActionPoint.at(i).EndPoint[2]);
				m_obj.InsertItem(str, hSubActItem);
			}
			break;
		case 4:
			str.Format(_T("%d:锡球加工-通道%d"), nIndex, a.nPort + 1);
			hSubActItem = m_obj.InsertItem(str, hItem);
			for (size_t i = 0; i < a.vActionPoint.size(); i++)
			{
				str.Format(_T("位移%d:步距 X:%.3f Y:%.3f Z:%.3f"), i + 1, a.vActionPoint.at(i).EndPoint[0], a.vActionPoint.at(i).EndPoint[1], a.vActionPoint.at(i).EndPoint[2]);
				m_obj.InsertItem(str, hSubActItem);
			}

			break;
		case 6:
			str.Format(_T("%d:光源-%d亮度-%d"), nIndex, a.nPort, a.nActValue);
			hSubActItem = m_obj.InsertItem(str, hItem);
			break;
		case 7:
			str.Format(_T("%d:视觉输入-%d输出-%d"), nIndex, a.nPort, a.nActValue);
			hSubActItem = m_obj.InsertItem(str, hItem);
			break;
		default:
		case 3:
			str.Format(_T("%d:延时%dms"), nIndex, a.nDelayTime);
			hSubActItem = m_obj.InsertItem(str, hItem);
			break;
		}
		if (nIndex == (m_nCurrentAct + 1))
			m_selTreeItem = hItem;
		m_obj.SetStrikeOut(hSubActItem, !a.bOn);

		nIndex++;
		m_obj.Expand(hItem, TVE_EXPAND);
		m_obj.Expand(m_selTreeItem, TVE_EXPAND);
		m_obj.EnsureVisible(m_selTreeItem);
	}
}

int CProcessPackageDlg::GetCurrentAct(HTREEITEM hItem)
{
	int nIndex(-1);
	if (hItem)
	{
		CString cl_str;
		do
		{
			HTREEITEM hParent = m_obj.GetParentItem(hItem);
			if (hParent)//
			{
				if (hParent == m_obj.GetRootItem())
				{
					nIndex = 0;
					cl_str = m_obj.GetItemText(hItem);
					cl_str = cl_str.Tokenize(_T(":"), nIndex);
					nIndex = STR_INT(cl_str) - 1;
					break;
				}
				hItem = hParent;
			}
			else
				break;
		} while (1);
	}
	return nIndex;
}

void CProcessPackageDlg::AddAct(BYTE nType)
{
	CActionDlg dlg;
	dlg.m_data.uActionType = nType;
	if (dlg.DoModal() == IDOK)
	{
		int nCurrentpp;
		std::vector<CProcessAction_NODE>* v = NULL;
		if (m_nCurrentpp < 256) {
			nCurrentpp = m_nCurrentpp;
			v = &theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction;
		}
		else
		{
			nCurrentpp = m_nCurrentpp - 256;
			v = &theApp.m_cParam.UserCPP[nCurrentpp].cAction.vAction;
		}
		auto& ss = *v;
		if (m_nCurrentAct ^ -1)
			ss.insert(ss.begin() + m_nCurrentAct, dlg.m_data);
		else
			ss.push_back(dlg.m_data);
		PostMessage(WM_USER_UPDATEUI, 2);
	}
}

void CProcessPackageDlg::SetPPDetail()
{
	CPPTaskDlg dlg;
	if (m_nCurrentpp < 256)
	{
		dlg.m_data = theApp.m_cParam.UserPP[m_nCurrentpp];
	}
	else
	{
		dlg.m_data = theApp.m_cParam.UserCPP[m_nCurrentpp - 256];
	}
	if (dlg.DoModal() == IDOK)
	{
		if (m_nCurrentpp < 256)
			theApp.m_cParam.UserPP[m_nCurrentpp] = dlg.m_data;
		else
			theApp.m_cParam.UserCPP[m_nCurrentpp - 256] = dlg.m_data;
		PostMessage(WM_USER_UPDATEUI, 1);
	}
}

void CProcessPackageDlg::SetActDetail()
{
	CActionDlg dlg;
	if (m_nCurrentpp < 256)
		dlg.m_data = theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.at(m_nCurrentAct);
	else
		dlg.m_data = theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.at(m_nCurrentAct);
	if (dlg.DoModal() == IDOK)
	{
		if (m_nCurrentpp < 256)
		{
			theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.at(m_nCurrentAct) = dlg.m_data;
			CString str;
			str.Format(_T("工艺%d的动作%d属性被更新！"), m_nCurrentpp, m_nCurrentAct + 1);
			theApp.AddedProcessMsg(LOG_DEBUG, str);
		}
		else
			theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.at(m_nCurrentAct) = dlg.m_data;
		PostMessage(WM_USER_UPDATEUI, 2);
	}
}

void CProcessPackageDlg::PasteAct(COleDataObject& dataObject)
{
	// get file refering to clipboard data
	CSharedFile* pFile = (CSharedFile*)dataObject.GetFileData(theApp.m_cfAct);
	if (pFile == NULL || (m_nCurrentpp == -1))
		return;
	CProcessAction tp;
	// connect the file to the archive
	TRY
	{
		theApp.m_cParam.ActNodeRW(pFile,tp);
	}
		CATCH_ALL(e)
	{
		delete pFile;
		THROW_LAST();
	}
	END_CATCH_ALL
		if (tp.nCount)
		{
			CProcessAction* v = NULL;
			if (m_nCurrentpp < 256)
				v = &theApp.m_cParam.UserPP[m_nCurrentpp].cAction;
			else
				v = &theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction;
			auto& ss = *v;
			if (m_nCurrentAct ^ -1)
			{
				ss.vAction.insert(ss.vAction.begin() + m_nCurrentAct, tp.vAction.begin(), tp.vAction.end());
			}
			else
			{
				ss.vAction.insert(ss.vAction.end(), tp.vAction.begin(), tp.vAction.end());
			}
		}
	delete pFile;
	PostMessage(WM_USER_UPDATEUI, 2, 1);
}

BOOL CProcessPackageDlg::ActCopy()
{
	// 复制到剪贴板
	if (m_nCurrentpp == -1)
		return FALSE;
	CSharedFile file;
	COleDataSource* pDataSource = NULL;
	CProcessAction tp;
	m_ncopy = m_nCurrentpp < 256 ? 1 : 2;
	if (m_nCurrentAct == -1)
	{
		if (m_nCurrentpp < 256)
			tp = theApp.m_cParam.UserPP[m_nCurrentpp].cAction;
		else
			tp = theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction;
	}
	else
	{
		std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
		if (vIndex.size() != 2)
			return FALSE;
		vIndex = m_obj.GetIndexOfSelect();
		tp.vAction.reserve(vIndex.size());
		for (auto i : vIndex)
		{
			if (m_nCurrentpp < 256)
				tp.vAction.push_back(theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.at(i));
			else
				tp.vAction.push_back(theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.at(i));
		}
	}

	theApp.m_cParam.ActNodeRW(&file, tp, TRUE);

	TRY
	{
		pDataSource = new COleDataSource;
	// put on local format instead of or in addation to
	pDataSource->CacheGlobalData(theApp.m_cfAct, file.Detach());
	pDataSource->SetClipboard();

	}
		CATCH_ALL(e)
	{
		delete pDataSource;
		THROW_LAST();
	}
	END_CATCH_ALL
		return TRUE;
}

BOOL CProcessPackageDlg::ActCut()
{
	if ((m_nCurrentpp == -1) || theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	ActCopy();
	if (m_nCurrentAct == -1)
	{
		if (m_nCurrentpp < 256)
			theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.clear();
		else
			theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.clear();
	}
	else
	{
		std::vector<USHORT>vIndex = m_obj.GetSelectLevels();
		if (vIndex.size() != 2)
			return FALSE;
		vIndex = m_obj.GetIndexOfSelect(TRUE);
		for (auto i : vIndex)
		{
			if (m_nCurrentpp < 256)
				theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.erase(theApp.m_cParam.UserPP[m_nCurrentpp].cAction.vAction.begin() + i);
			else
				theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.erase(theApp.m_cParam.UserCPP[m_nCurrentpp - 256].cAction.vAction.begin() + i);
		}
	}
	PostMessage(WM_USER_UPDATEUI, 2, 1);
	return TRUE;
}

BOOL CProcessPackageDlg::ActPaste()
{
	if (theApp.GetUserType() == 0 || theApp.m_nCurrentRunMode)
		return FALSE;
	COleDataObject dataObject;
	dataObject.AttachClipboard();
	if (!dataObject.IsDataAvailable(theApp.m_cfAct))
		return FALSE;
	if ((m_nCurrentpp > 255) && (m_ncopy < 2)) return  FALSE;
	if ((m_nCurrentpp < 256) && (m_ncopy > 1)) return  FALSE;
	PasteAct(dataObject);
	PostMessage(WM_USER_UPDATEUI, 2, 1);
	return TRUE;
}

void CProcessPackageDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	static int num(4);
	int sts(0);
	switch (nIDEvent)
	{
	case 1:
		if (theApp.m_nSemiBallRun == theApp.STANDBY)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			KillTimer(nIDEvent);
		}
		break;
	case 2:
	case 3:
		if (!theApp.m_bAutoThreadAlive)
		{
			PostMessage(WM_USER_UPDATEUI, 0, 1);
			KillTimer(nIDEvent);
		}
		break;
	case 4:
		break;

	}
	CFormView::OnTimer(nIDEvent);
}

void CProcessPackageDlg::OnCbnSelchangeComboProcess()
{
	// TODO: 在此添加控件通知处理程序代码
	CString cl_str;
	m_ppSelect.GetWindowTextW(cl_str);
	if (!cl_str.IsEmpty())
	{
		m_nCurrentpp = STR_INT(cl_str.Left(3));
	}
	else
		m_nCurrentpp = -1;
	PostMessage(WM_USER_UPDATEUI, 0, 1);
	PostMessage(WM_USER_UPDATEUI, 1);
}

void CProcessPackageDlg::OnBnClickedButtonDelete()
{
	// TODO: 在此添加控件通知处理程序代码
	PpMap::iterator it = theApp.m_cParam.UserPP.find(m_nCurrentpp);
	if (it == theApp.m_cParam.UserPP.end())
		return;
	CMyMessageBox dlg(_T("确认删除该工艺包？"), _T("重要提示"), MB_YESNO, 5);
	if (dlg.DoModal() == IDNO)
		return;

	theApp.m_cParam.UserPP.erase(m_nCurrentpp);
	m_nCurrentpp = -1;
	PostMessage(WM_USER_UPDATEUI, 1);
	theApp.m_bChangeSet = 1;
}

void CProcessPackageDlg::OnBnClickedButtonAdd()
{
	// TODO: 在此添加控件通知处理程序代码
	CPPTaskDlg dlg;
	dlg.m_nID = 1;
	if (theApp.m_cParam.UserPP.size() > 255)
	{
		CMyMessageBox dlg(_T("当前限制工艺包总量不超过256个，无法继续添加"), _T("失败提示"), MB_OK, 5);
		dlg.DoModal();
		return;
	}
	for (auto& ss : theApp.m_cParam.UserPP)
	{
		if (ss.first ^ dlg.m_nID)
			break;
		dlg.m_nID++;
	}
	if (dlg.DoModal() == IDOK)
	{
		theApp.m_cParam.UserPP[dlg.m_nID] = dlg.m_data;
		m_nCurrentpp = dlg.m_nID;
		PostMessage(WM_USER_UPDATEUI, 1);
		theApp.m_bChangeSet = 1;
	}
}


void CProcessPackageDlg::OnBnClickedButtonApply()
{
	// TODO: 在此添加控件通知处理程序代码
}
