// DataExChangeDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "DataExChangeDlg.h"
#include "afxdialogex.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"
#include "newcelltypes/GridCellNumeric.h"
#include "newcelltypes/GridCellButton.h"



// CDataExChangeDlg 对话框

IMPLEMENT_DYNAMIC(CDataExChangeDlg, CDialogEx)

CDataExChangeDlg::CDataExChangeDlg(UINT nSeg)
	: CDialogEx(CDataExChangeDlg::IDD)
{
	m_nSeg = nSeg;
	m_pCurrentFnc = theApp.m_taskEdit.GetFncAt(m_nSeg);
	m_nCurrentVar = 0;
	if (m_pCurrentFnc)
	{
		v4ExchangeParams = m_pCurrentFnc->v4ExchangeParams;
	}
}

CDataExChangeDlg::~CDataExChangeDlg()
{
}

void CDataExChangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_DATA, m_listData);
}


BEGIN_MESSAGE_MAP(CDataExChangeDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDataExChangeDlg::OnBnClickedOk)
	ON_NOTIFY(NM_CLICK, IDC_GRID_DATA, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_DATA, OnGridEndEdit)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDC_BUTTON_ADD,OnBnClickedButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
END_MESSAGE_MAP()


// CDataExChangeDlg 消息处理程序

void CDataExChangeDlg::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	if (m_pCurrentFnc)
	{
		m_pCurrentFnc->v4ExchangeParams=v4ExchangeParams;
	}
	CDialogEx::OnOK();
}

BOOL CDataExChangeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CString str = _T("无");
	CStringArray options;
	options.Add(_T("浮点"));
	options.Add(_T("整型"));
	options.Add(_T("字符串"));
	UINT ncount(0);
	for (; ncount < theApp.m_ExchangeData.size();ncount++)
	{
		str.Format(_T("%03d(%s):%s"), ncount + 1, options.GetAt(theApp.m_ExchangeData[ncount].type), theApp.m_ExchangeData[ncount].resultName);
		m_strVarNameList.Add(str);
	}
	CreateVarList();
	PostMessage(WM_USER_UPDATEUI, 1, 0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}


LRESULT CDataExChangeDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	switch (wParam)
	{
	case 0:
		if (theApp.GetUserType() && !theApp.m_bAutoThreadAlive)
		{
			m_listData.SetItemState(CCellRange(), GVIS_EDITABLE, MODIFY_ADD);
			GetDlgItem(IDOK)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(TRUE);
		}
		else
		{
			m_listData.SetItemState(CCellRange(), GVIS_EDITABLE, MODIFY_SUB);
			GetDlgItem(IDC_EDIT_NAME)->ShowWindow(SW_HIDE);
			GetDlgItem(IDOK)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(FALSE);
		}
		break;
	case 1:
		UpdateVarList(FALSE);
		break;
	case 2:
		break;
	default: break;
	}
	return 0;
}

void CDataExChangeDlg::CreateVarList()
{
	CString szNo;
	m_listData.SetListMode();
	m_listData.SetAutoSizeStyle();
	m_listData.SetRowResize(FALSE);
	m_listData.SetColumnResize(FALSE);
	m_listData.SetGridBkColor(theApp.LightSteelBlue);
	m_listData.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_listData.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_listData.SetColumnCount(3);
	m_listData.SetFixedRowCount(1);
	m_listData.SetFixedColumnSelection(FALSE);
	m_listData.SetFixedRowSelection(TRUE);
	m_listData.EnableSelection(FALSE);
	m_listData.SetDefCellHeight(25);

	m_listData.SetItemText(0, 0, _T("全局数据"));
	m_listData.SetColumnWidth(0, 130);
	m_listData.SetItemText(0, 1, _T("结果/参数"));
	m_listData.SetColumnWidth(1, 130);
	m_listData.SetItemText(0, 2, _T("目标数据"));
	m_listData.SetColumnWidth(2, 60);
	m_listData.EnableTitleTips(FALSE);
	m_listData.SetDefaultCellType(RUNTIME_CLASS(CGridCellCombo));
}

void CDataExChangeDlg::UpdateVarList(BOOL bSaveAndValidate /*= FALSE*/)
{
	UINT nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
	if (!bSaveAndValidate)
	{
		m_listData.SetRowCount(v4ExchangeParams.size() + 1);
		for (nIndex = 0; nIndex < v4ExchangeParams.size(); nIndex++)
		{
			CStringArray options;
			//变量
			CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 0);
			pCell->SetOptions(m_strVarNameList);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(v4ExchangeParams.at(nIndex).nExchangeIndex);
			//结果
			pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 1);
			options.Add(_T("输出:执行状态"));
			switch (m_pCurrentFnc->GetType())
			{
			case TYPE_MSG:
				switch (((TaskMessage*)m_pCurrentFnc->GetParam(0))->bType)
				{
				case 1://通讯
					options.Add(_T("输入:通讯对象ID"));
					options.Add(_T("输入输出:消息数据"));
					break;
				default:
					break;
				}
				break;
			case TYPE_IMG:
				switch (m_pCurrentFnc->m_TaskNode.uSubType)
				{
				case 0://抓图
				case 2://加载
					options.Add(_T("输入:校正源"));
					break;
				default:
					break;
				}
				break;
			case TYPE_COORD:
				options.Add(_T("输入:数据来源"));
				options.Add(_T("输出:偏移量"));
				break;
			case TYPE_MEASURE:
			case TYPE_DECODER:
				options.Add(_T("输出:结果"));
				break;
			case TYPE_OBJFILTER:
				break;
			case TYPE_OBJANALYSE:
				options.Add(_T("输入:指定对象或属性"));

				if (m_pCurrentFnc->GetSizeOfResults() > 1)
				{
					ObjAnalysData oad = *((ObjAnalysData*)m_pCurrentFnc->GetParam(nIndex));
					if (oad.bType != 30)
					{
						if (oad.nIndex)
						{
							szNo.Format(_T("输出:对象%d"), oad.nIndex);
							options.Add(szNo);
						}
						else {
							UINT ncount = ((std::vector<double>*)m_pCurrentFnc->GetProcessResults())->at(0) + 0.01;
							for (nNum = 0; nNum < ncount; nNum++)
							{
								szNo.Format(_T("输出:对象%d"), nNum + 1);
								options.Add(szNo);
							}
						}
					}
				}
				break;
			case TYPE_TEMPLATE:
			case TYPE_EDGE:
			case TYPE_SHAPE:
			default:
				for (nNum = 0; nNum < (m_pCurrentFnc->GetSizeOfResults() ); nNum++)
				{
					szNo.Format(_T("输出:结果%d"), nNum + 1);
					options.Add(szNo);
				}
				break;
			}
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); 
			pCell->SetCurSel(v4ExchangeParams.at(nIndex).nResultIndex);
			//数据
			options.RemoveAll();
			pCell = (CGridCellCombo*)m_listData.GetCell(nIndex + 1, 2);
			switch (m_pCurrentFnc->GetType())
			{
			case TYPE_TEMPLATE:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					options.Add(_T("像素匹配点X"));
					options.Add(_T("像素匹配点Y"));
					options.Add(_T("实际匹配点X"));
					options.Add(_T("实际匹配点Y"));
					options.Add(_T("像素角度"));
					options.Add(_T("实际角度"));
					options.Add(_T("匹配分数"));
					options.Add(_T("缩放比例"));
					options.Add(_T("像素顶点1X"));
					options.Add(_T("像素顶点1Y"));
					options.Add(_T("像素顶点2X"));
					options.Add(_T("像素顶点2Y"));
					options.Add(_T("像素顶点3X"));
					options.Add(_T("像素顶点3Y"));
					options.Add(_T("像素顶点4X"));
					options.Add(_T("像素顶点4Y"));
					options.Add(_T("实际顶点1X"));
					options.Add(_T("实际顶点1Y"));
					options.Add(_T("实际顶点2X"));
					options.Add(_T("实际顶点2Y"));
					options.Add(_T("实际顶点3X"));
					options.Add(_T("实际顶点3Y"));
					options.Add(_T("实际顶点4X"));
					options.Add(_T("实际顶点4Y"));
				}
				else
					options.Add(_T("匹配数量"));
			break;
			case TYPE_EDGE:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					if (m_pCurrentFnc->m_TaskNode.uSubType){
						options.Add(_T("实际圆心X"));
						options.Add(_T("实际圆心Y"));
						options.Add(_T("实际半径"));
						options.Add(_T("像素圆心X"));
						options.Add(_T("像素圆心Y"));
						options.Add(_T("像素半径"));
						options.Add(_T("圆度"));
						options.Add(_T("边缘强度"));
						options.Add(_T("信噪比"));
					}
					else
					{
						options.Add(_T("像素起点X"));
						options.Add(_T("像素起点Y"));
						options.Add(_T("像素尾点X"));
						options.Add(_T("像素尾点Y"));
						options.Add(_T("实际起点X"));
						options.Add(_T("实际起点Y"));
						options.Add(_T("实际尾点X"));
						options.Add(_T("实际尾点Y"));
						options.Add(_T("像素中点X"));
						options.Add(_T("像素中点Y"));
						options.Add(_T("实际中点X"));
						options.Add(_T("实际中点Y"));
						options.Add(_T("像素角度"));
						options.Add(_T("实际角度"));
						options.Add(_T("拟合分"));
						options.Add(_T("直线度"));
						options.Add(_T("信噪比"));
					}
				}else
					options.Add(_T("数量"));
			break;
			case TYPE_SHAPE:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					if (m_pCurrentFnc->m_TaskNode.uSubType){
						options.Add(_T("像素矩形中心X"));
						options.Add(_T("像素矩形中心Y"));
						options.Add(_T("实际矩形中心X"));
						options.Add(_T("实际矩形中心Y"));
						options.Add(_T("像素角度"));
						options.Add(_T("实际角度"));
						options.Add(_T("匹配分数"));
						options.Add(_T("占位-无效项"));
						options.Add(_T("像素顶点1X"));
						options.Add(_T("像素顶点1Y"));
						options.Add(_T("像素顶点2X"));
						options.Add(_T("像素顶点2Y"));
						options.Add(_T("像素顶点3X"));
						options.Add(_T("像素顶点3Y"));
						options.Add(_T("像素顶点4X"));
						options.Add(_T("像素顶点4Y"));
						options.Add(_T("实际顶点1X"));
						options.Add(_T("实际顶点1Y"));
						options.Add(_T("实际顶点2X"));
						options.Add(_T("实际顶点2Y"));
						options.Add(_T("实际顶点3X"));
						options.Add(_T("实际顶点3Y"));
						options.Add(_T("实际顶点4X"));
						options.Add(_T("实际顶点4Y"));
					}
					else
					{
						options.Add(_T("实际圆心X"));
						options.Add(_T("实际圆心Y"));
						options.Add(_T("实际半径"));
						options.Add(_T("像素圆心X"));
						options.Add(_T("像素圆心Y"));
						options.Add(_T("像素半径"));
						options.Add(_T("圆度"));
					}
				}
				else
					options.Add(_T("匹配数量"));

				break;
			case TYPE_MEASURE:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					switch (m_pCurrentFnc->m_TaskNode.uSubType)
				{
				case 0://距离
					options.Add(_T("距离"));
					break;
				case 1://中点
					options.Add(_T("中点X"));
					options.Add(_T("中点Y"));
					break;
				case 2:
					options.Add(_T("垂点X"));
					options.Add(_T("垂点Y"));
					options.Add(_T("距离"));
					break;
				case 3:
					options.Add(_T("交点X"));
					options.Add(_T("交点Y"));
					break;
				case 4:
				case 5:
				case 6:
				case 7:
					options.Add(_T("角度"));
					break;
				case 8:
				case 9:
					options.Add(_T("中分线起点X"));
					options.Add(_T("中分线起点Y"));
					options.Add(_T("中分线尾点X"));
					options.Add(_T("中分线尾点Y"));
					options.Add(_T("角度"));
					break;
				case 10:
					options.Add(_T("形心X"));
					options.Add(_T("形心Y"));
					break;
				case 11:
					options.Add(_T("面积"));
					break;
				case 12:
					options.Add(_T("拟合线起点X"));
					options.Add(_T("拟合线起点Y"));
					options.Add(_T("拟合线尾点X"));
					options.Add(_T("拟合线尾点Y"));
					options.Add(_T("角度"));
					break;
				case 13:
					options.Add(_T("圆心X"));
					options.Add(_T("圆心Y"));
					options.Add(_T("半径"));
					options.Add(_T("面积"));
					break;
				case 14:
					options.Add(_T("椭圆心X"));
					options.Add(_T("椭圆心Y"));
					options.Add(_T("长轴起点X"));
					options.Add(_T("长轴起点Y"));
					options.Add(_T("长轴尾点X"));
					options.Add(_T("长轴尾点Y"));
					options.Add(_T("短轴起点X"));
					options.Add(_T("短轴起点Y"));
					options.Add(_T("短轴尾点X"));
					options.Add(_T("短轴尾点Y"));
					options.Add(_T("角度"));
					options.Add(_T("面积"));
					break;
				}
					}
				else
					options.Add(_T("结果数据量"));
					break;
			case TYPE_IMG:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					ImagePack ip = *((ImagePack*)m_pCurrentFnc->GetParam(0));
					switch (m_pCurrentFnc->m_TaskNode.uSubType)
					{
					case 0://
					case 2://
						options.Add(_T("文件序号"));
						break;
					default:
						break;
					}
				}
				else 
					options.Add(_T("执行状态"));
					break;
			case TYPE_MSG:
				if (v4ExchangeParams.at(nIndex).nResultIndex == 2){
					TaskMessage tm = *((TaskMessage*)m_pCurrentFnc->GetParam(0));
					switch (tm.bType)
					{
					case 1://通讯
						if (tm.nDir)
							options.Add(_T("数据来源"));
						else
							options.Add(_T("数据分解"));
						break;
					default:
						break;
					}
				}
				else if (v4ExchangeParams.at(nIndex).nResultIndex == 1)
					options.Add(_T("通讯对象序号"));
				else
					options.Add(_T("执行状态"));
				break;
			case TYPE_DECODER:
				if (v4ExchangeParams.at(nIndex).nResultIndex){
					options.Add(_T("数据长度"));
					options.Add(_T("数据内容"));
					options.Add(_T("等级"));
					options.Add(_T("像素角度"));
					options.Add(_T("左上顶点1X"));
					options.Add(_T("左上顶点1Y"));
					options.Add(_T("右上顶点2X"));
					options.Add(_T("右上顶点2Y"));
					options.Add(_T("右下顶点3X"));
					options.Add(_T("右下顶点3Y"));
					options.Add(_T("左下顶点4X"));
					options.Add(_T("左下顶点4Y"));

				}
				else
					options.Add(_T("执行状态"));
				break;
			case TYPE_COORD:
				if (v4ExchangeParams.at(nIndex).nResultIndex==1) {
					options.Add(_T("坐标步骤源"));
					options.Add(_T("坐标步骤源结果序号"));
					options.Add(_T("坐标步骤源点序号"));
					options.Add(_T("R角步骤源"));
					options.Add(_T("R角步骤源结果序号"));
					options.Add(_T("R角步骤源角序号"));
				}
				else if (v4ExchangeParams.at(nIndex).nResultIndex == 2)
				{
					options.Add(_T("偏移X"));
					options.Add(_T("偏移Y"));
					options.Add(_T("旋转R"));
				}
				else
					options.Add(_T("执行状态"));
				break;
			case TYPE_OBJFILTER:
				options.Add(_T("执行状态"));
				options.Add(_T("对象数量"));
				break;
			case TYPE_OBJANALYSE:
				if (v4ExchangeParams.at(nIndex).nResultIndex>=2) {
					ObjAnalysData oad = *((ObjAnalysData*)m_pCurrentFnc->GetParam(nIndex));
					szNo = m_pCurrentFnc->GetSubTypeName(oad.bType);
					switch (oad.bType)
					{
					case 0:
					case 1:
					case 3:
					case 4:
						options.Add(szNo+_T(":X"));
						options.Add(szNo + _T(":Y"));
						break;
					case 2:
						options.Add(szNo + _T(":左上X"));
						options.Add(szNo + _T(":左上Y"));
						options.Add(szNo + _T(":右下X"));
						options.Add(szNo + _T(":右下Y"));
						break;
					case 5:
						options.Add(szNo + _T(":左X"));
						options.Add(szNo + _T(":左Y"));
						options.Add(szNo + _T(":右X"));
						break;
					case 10:
						options.Add(_T(":长轴"));
						options.Add(_T(":短轴"));
						options.Add(_T(":最大粒径短轴"));
						break;
					case 11:
						options.Add(_T(":长边"));
						options.Add(_T(":短边"));
						options.Add(_T(":对角线"));
						options.Add(_T(":最大粒径短边"));
						break;
					case 12:
						options.Add(_T(":水平"));
						options.Add(_T(":垂直"));
						break;
					default:
						if(oad.bType<m_pCurrentFnc->GetSubTypeCount())
							options.Add(szNo);
						break;
					}
				}
				else if (v4ExchangeParams.at(nIndex).nResultIndex == 1)
				{
					options.Add(_T("指定对象"));
					options.Add(_T("指定属性"));
				}
				else {
					options.Add(_T("执行状态"));
					options.Add(_T("对象数量"));
					options.Add(_T("属性数量"));
				}
				break;
			default:
				break;
			}
			pCell->SetOptions(options);
			pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
			pCell->SetCurSel(v4ExchangeParams.at(nIndex).nDataIndex);
		}
		m_listData.ExpandLastColumn();
		m_listData.Invalidate();
	}
	else
	{

	}
}

void CDataExChangeDlg::UpdateVarListSize()
{
	if (IsWindow(m_listData.m_hWnd))
	{
		CRect ClientRc;
		UINT nWidth, nHeight;
		m_listData.GetClientRect(ClientRc);
		nWidth = (ClientRc.Width() - 80) / 16.0 + 0.5;
		nHeight = ClientRc.Height() / (m_listData.GetRowCount());
	}

}

void CDataExChangeDlg::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CGridCellCombo *pCell = (CGridCellCombo*)m_listData.GetCell(pItem->iRow, pItem->iColumn);
	int nflag = pCell->GetCurSel();
	nflag = (nflag < 0) ? 0 : nflag;
// 	szNo = m_listData.GetItemText(pItem->iRow, pItem->iColumn);
	switch (pItem->iColumn)
	{
	case 0://变量
		v4ExchangeParams.at(pItem->iRow - 1).nExchangeIndex = nflag;
		break;
	case 1://结果序号
		v4ExchangeParams.at(pItem->iRow - 1).nResultIndex = nflag;
		break;
	case 2://数据序号
		v4ExchangeParams.at(pItem->iRow - 1).nDataIndex = nflag;
		break;
	default:
		return;
	}
	PostMessage(WM_USER_UPDATEUI, 1, 0);
	*pResult = 0;
}

void CDataExChangeDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	if (pItem->iRow < 0 )
	{
		m_nCurrentVar = 0;
		return;
	}
	m_nCurrentVar = pItem->iRow;
}

void CDataExChangeDlg::OnBnClickedButtonAdd()
{
	// TODO:  在此添加控件通知处理程序代码
	IVA_Results4Exchange r4e = {0};
	if (m_nCurrentVar)
		v4ExchangeParams.insert(v4ExchangeParams.begin() + m_nCurrentVar-1,r4e);
	else
		v4ExchangeParams.push_back(r4e);
	PostMessage(WM_USER_UPDATEUI, 1, 0);
}

void CDataExChangeDlg::OnBnClickedButtonDelete()
{
	// TODO:  在此添加控件通知处理程序代码
	if (m_nCurrentVar)
	{
		v4ExchangeParams.erase(v4ExchangeParams.begin() + m_nCurrentVar-1);
		if (m_nCurrentVar > v4ExchangeParams.size())
			m_nCurrentVar = v4ExchangeParams.size();
		PostMessage(WM_USER_UPDATEUI, 1, 0);
	}
}