// VisionTaskDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "VisionTaskDlg.h"
#include "MainFrm.h"
#include "newcelltypes/GridCellCombo.h"
#include "newcelltypes/GridCellCheck.h"
#include "newcelltypes/GridCellNumeric.h"
#include "newcelltypes/GridCellButton.h"
#include "DataExChangeDlg.h"

// CVisionTaskDlg

IMPLEMENT_DYNCREATE(CVisionTaskDlg, CFormView)

CVisionTaskDlg::CVisionTaskDlg()
	: CFormView(CVisionTaskDlg::IDD)
{
	m_nCurrentLine = -1;
}

CVisionTaskDlg::~CVisionTaskDlg()
{
}

void CVisionTaskDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID_TASK, m_lstTask);
}

BEGIN_MESSAGE_MAP(CVisionTaskDlg, CFormView)
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_CONTEXTMENU()
	ON_NOTIFY(NM_CLICK, IDC_GRID_TASK, OnGridClick)
	ON_NOTIFY(GVN_ENDLABELEDIT, IDC_GRID_TASK, OnGridTaskEndEdit)
	ON_NOTIFY(GVN_ROWSIZECHANGED, IDC_GRID_TASK, OnGridTaskEditRowHeight)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CVisionTaskDlg::OnBnClickedButtonApply)
	ON_COMMAND_RANGE(ID_TASK_TEMPLATE, ID_TASK_END, OnPopNew)
	ON_COMMAND(ID_TASK_DELETE, OnPopDelete)
	ON_COMMAND(ID_TASK_COPY, OnPopCopy)
	ON_COMMAND(ID_TASK_PASTE, OnPopPaste)
	ON_COMMAND(ID_TASK_SETTING, &CVisionTaskDlg::OnViewSetting)
	ON_COMMAND(ID_MENU_DATAEXCHANGE, OnPopViewDataExchange)
	ON_MESSAGE(WM_USER_UPDATEUI, &CVisionTaskDlg::OnUpdateDlg)

	ON_UPDATE_COMMAND_UI_RANGE(ID_TASK_TEMPLATE, ID_TASK_END, &CVisionTaskDlg::OnUpdateTaskAdd)
	ON_UPDATE_COMMAND_UI(ID_TASK_DELETE, &CVisionTaskDlg::OnUpdateTaskDelete)
	ON_UPDATE_COMMAND_UI(ID_TASK_SETTING, &CVisionTaskDlg::OnUpdateTaskSetting)
	ON_UPDATE_COMMAND_UI(ID_MENU_DATAEXCHANGE, &CVisionTaskDlg::OnUpdateTaskDataSetting)
END_MESSAGE_MAP()


// CVisionTaskDlg 诊断

#ifdef _DEBUG
void CVisionTaskDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CVisionTaskDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CVisionTaskDlg 消息处理程序


void CVisionTaskDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO:  在此添加专用代码和/或调用基类
// 	m_ImageList.Create(1280, 1024, ILC_MASK|ILC_COLOR24 , 2, 2);
// 	m_lstTask.SetImageList(&m_ImageList);

	m_lstTask.SetGridBkColor(theApp.LightSteelBlue);
	m_lstTask.SetAutoSizeStyle();
	m_lstTask.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_lstTask.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	m_lstTask.SetSingleRowSelection();
	CreateTaskList();
	PostMessage(WM_USER_UPDATEUI, 3, 0);
}

void CVisionTaskDlg::CreateTaskList()
{
	m_lstTask.SetRowCount(11);
	m_lstTask.SetColumnCount(3);
	m_lstTask.SetFixedRowCount(1);
	m_lstTask.SetFixedColumnCount(2);
	m_lstTask.SetFixedRowSelection(TRUE);
	m_lstTask.SetFixedColumnSelection(FALSE);
	m_lstTask.SetListMode();
	m_lstTask.SetSingleRowSelection();
	m_lstTask.SetSingleColSelection(FALSE);
	m_lstTask.SetColumnResize(FALSE);
	m_lstTask.SetRowResize(FALSE);
	m_lstTask.SetEditable(FALSE);

	m_lstTask.SetItemText(0, 0, _T("步骤"));
	m_lstTask.SetItemText(0, 1, _T("处理方法"));
	m_lstTask.SetItemText(0, 2, _T("信息"));
// 	m_lstTask.SetItemText(0, 3, _T(""));
	m_lstTask.SetColumnWidth(0, 35);
	m_lstTask.SetRowHeight(0, 25);
	m_lstTask.SetColumnWidth(1, 90);
	m_lstTask.SetColumnWidth(2, 100);
}

void CVisionTaskDlg::UpdateTaskList(BOOL bSaveAndValidate /*= FALSE*/)
{
	BYTE nIndex(0);
	int nflag(0);
	UINT nNum(0);
	CString szNo;
// 	BOOL bEnable = theApp.GetUserType();

	if (!bSaveAndValidate)
	{
		nNum = theApp.m_taskEdit.GetTaskCount();
		m_lstTask.SetRowCount(nNum + 1);
		m_lstTask.SetColumnWidth(2, 80);
		for (nIndex = 1; nIndex < nNum + 1; nIndex++)
		{
			//调整高度
			CVisionFncParam* p = theApp.m_taskEdit.GetFncAt(nIndex - 1);
			VisionTaskNode &vtn = p->m_TaskNode;
			m_lstTask.SetRowHeight(nIndex, vtn.uHeight>10? vtn.uHeight :30);

			//序号
			szNo.Format(_T("%d"), nIndex);
			m_lstTask.SetItemText(nIndex, 0, szNo);


			//
			szNo.Format(_T("%s\r\n[%s]\r\n"), vtn.stepName, vtn.nMark&0x01?_T("未启用"):_T("启用"));
			m_lstTask.SetItemText(nIndex, 1, szNo);
			szNo = vtn.stepInfo;
			if (szNo.IsEmpty())
			{
				switch (vtn.uVisionType)
				{
				case 0://
					szNo = _T("基础任务");
					break;
				case TYPE_END://
					szNo = _T("↑↑↑任务执行至此，跳转到首步骤↑↑↑\r\n↓↓↓此标识以下为退出流程，仅在任务退出时执行↓↓↓");
					break;
				case TYPE_TEMPLATE:
				{
					//调整高度
		//			m_lstTask.SetRowHeight(nIndex, 60);
					TemplateSearch* ps = NULL;
					if (p->GetParamSize())
						ps = (TemplateSearch*)p->GetParam(0);
					if (!ps)
						break;
					szNo.Format(_T("目标量:%d,搜索位置：(%d,%d)\r\n区域宽：%d,高：%d\r\n模板号：%d/%d,评分阈值：%d\r\n"),
						ps->nTarget,
						ps->rcSearch.left,
						ps->rcSearch.top,
						ps->rcSearch.width,
						ps->rcSearch.height,
						ps->bIndexTemplate + 1,
						theApp.m_taskEdit.m_vHTemplate.size(),
						ps->nScore);

				}break;
				case TYPE_EDGE:
				{
					//调整高度
		//			m_lstTask.SetRowHeight(nIndex, 60);
					CString strAry[] = { _T("任意"), _T("黑到白"), _T("白到黑"), _T("左到右"), _T("右到左"), _T("上到下"), _T("下到上"), _T("外到里"), _T("里向外") };
					EdgeDataEx* pEd = (EdgeDataEx*)p->GetParam(0);
					if (vtn.uSubType)
					{
						if (vtn.uSubType == 2)
							szNo.Format(_T("找弧v对比度:%d~%d,方向:%s,弧长:%d~%d,半径：%d~%d\r\n"),
								pEd->nEdgeStrength,
								pEd->nEdgeStrengthMax,
								strAry[(pEd->nDir & 0x01) + 7],
								pEd->nEdgeLengthMin,
								pEd->nEdgeLengthMax,
								pEd->nRadiusMin,
								pEd->nRadiusMax);
						else
							szNo.Format(_T("找弧边极性:%s,方向:%s,间距:%d,强度:%d\r\n边缘宽：%d,算子大小：%d\r\n"),
								strAry[(pEd->nDir >> 1) & 0x03],
								strAry[(pEd->nDir & 0x01) + 7],
								pEd->nGap,
								pEd->nEdgeStrength,
								pEd->nWidth,
								pEd->nKernelSize);
					}
					else
					{
						szNo.Format(_T("找直边对比度:%d~%d,方向:%s,可用边缘:%d~%d,投影：%d~%d\r\n"),
							pEd->nEdgeStrength,
							pEd->nEdgeStrengthMax,
							strAry[(pEd->nDir & 0x03) + 3],
							pEd->nEdgeLengthMin,
							pEd->nEdgeLengthMax,
							pEd->nRadiusMin,
							pEd->nRadiusMax);
						/*
						szNo.Format(_T("找直边极性:%s,方向:%s,间距:%d,强度:%d\r\n边缘宽：%d,算子大小：%d\r\n"),
							strAry[(pEd->nDir >> 2) & 0x03],
							strAry[(pEd->nDir & 0x03) + 3],
							pEd->nGap,
							pEd->nEdgeStrength,
							pEd->nWidth,
							pEd->nKernelSize);
							*/
					}
					break;
				}
				case TYPE_FILTER:
					break;
				case TYPE_MORPH:
				{
					MorphotogyData* ps = NULL;
					if (p->GetParamSize())
						ps = (MorphotogyData*)p->GetParam(0);
					if (!ps)
						break;
					szNo.Format(_T("%s,迭代%d次 %dx%d"), p->GetSubTypeName(ps->bType), ps->bIteration, ps->bKernelSize, ps->bKernelSize);
				}
				break;
				case TYPE_THRESHOLD:
				{
					ThData* ps = NULL;
					if (p->GetParamSize())
						ps = (ThData*)p->GetParam(0);
					if (!ps)
						break;
					if (ps->bType > 5)
					{
						szNo.Format(_T("%s,局部大小 %dx%d"), p->GetSubTypeName(ps->bType), ps->rcRange.width, ps->rcRange.height);
					}
					else
					{
						szNo.Format(_T("%s,下限 %d，上限 %d"), p->GetSubTypeName(ps->bType), ps->bMin, ps->bMax);

					}
				}

				break;
				case TYPE_OBJFILTER:
				{
					ObjFilterOptions* pEfd = (ObjFilterOptions*)p->GetParam(0);
					szNo.Format(_T("%d个规则:对象%s,孔洞%s，%s边界对象\r\n%s接触判定，作用位置：(%d,%d)区域宽：%d,高：%d\r\n"),
						pEfd->vObjFilters.size(),
						pEfd->bAction ? _T("移除") : _T("保留"),
						pEfd->bFillHoles ? _T("填充") : _T("不填充"),
						pEfd->bRejectBorder ? _T("移除") : _T("不移除"),
						pEfd->bUse8C ? _T("8向") : _T("4向"),
						pEfd->cArea.left,
						pEfd->cArea.top,
						pEfd->cArea.width,
						pEfd->cArea.height);
				}
				break;
				case TYPE_MEASURE:
					szNo.Format(_T("%s计算来源共%d个点"),
						p->GetSubTypeName(vtn.uSubType),
						p->GetParamSize());
					for (BYTE i = 0; i < p->GetParamSize(); i++)
					{
						CString str;
						str.Format(_T("，步骤%d"), ((PointFrom*)p->GetParam(i))->nResultFrom + 1);
						szNo += str;
						if (i % 4 == 0)
							szNo += _T("\r\n");
					}
					break;
				case TYPE_COORD:
				{
					CoordBuilder* pcb = (CoordBuilder*)p->GetParam(0);
					//				m_lstTask.SetRowHeight(nIndex, 60);
					switch (pcb->nType)
					{
					case 0://xyr
					default:
						szNo.Format(_T("XY:步骤%02d-结果%02d点No.%02d\r\nR：步骤%02d-结果%02d角No.%02d\r\n"), pcb->nPointFrom + 1, pcb->nResultIndex4Point + 1, pcb->nPointIndex + 1, pcb->nAngleFrom + 1, pcb->nResultIndex4Angle + 1, pcb->nAngleIndex + 1);
						break;
					case 1://xy
						szNo.Format(_T("XY:步骤%02d-结果%02d点No.%02d\r\n"), pcb->nPointFrom + 1, pcb->nResultIndex4Point + 1, pcb->nPointIndex + 1);
						break;
					}
				}
				break;
				case TYPE_OBJANALYSE:
				{
					ObjAnalysData* pEfd = (ObjAnalysData*)p->GetParam(0);
					if (pEfd->nIndex == 0 || pEfd->bType == 30)
						szNo.Format(_T("获取全部对象:%s,%s,%s判定\r\n"),
							p->GetSubTypeName(pEfd->bType),
							pEfd->bCalib ? _T("现实数据") : _T("像素数据"),
							pEfd->bUse8C ? _T("8向") : _T("4向"));
					else
						szNo.Format(_T("获取对象%d:%s,%s,%s判定\r\n"),
							pEfd->nIndex,
							p->GetSubTypeName(pEfd->bType),
							pEfd->bCalib ? _T("现实数据") : _T("像素数据"),
							pEfd->bUse8C ? _T("8向") : _T("4向"));
				}
				break;
				case TYPE_MSG:
				{
					TaskMessage* pdata;
					if (p->GetParamSize())
					{
						pdata = (TaskMessage*)p->GetParam(0);
						if (!pdata)
							break;
						switch (pdata->bType)
						{
						case 1://通讯
							if (pdata->nDir)
								szNo.Format(_T("通讯输出数据"));
							else
								szNo.Format(_T("解析通讯数据"));
							break;
						case 0://事件
						{
							CStringArray m_NameList;
							m_NameList.Copy(theApp.m_VisionHandle.m_strEventNameList);
							m_NameList.InsertAt(0, _T("全局停止"));
							m_NameList.InsertAt(1, _T("通讯信号"));
							if (!pdata->nDir)
							{
								if (pdata->nTime)
								{
									if (m_NameList.GetSize() > (int)pdata->nEvent)
									{
										szNo.Format(_T("等待触发%s事件(%d毫秒)"), m_NameList.GetAt(pdata->nEvent), pdata->nTime);
									}
									else
										szNo.Format(_T("等待触发事件%d(%d毫秒)"), pdata->nEvent + 1, pdata->nTime);
								}
								else {
									if (m_NameList.GetSize() > (int)pdata->nEvent)
										szNo.Format(_T("等待触发%s事件(不限时)"), m_NameList.GetAt(pdata->nEvent));
									else
										szNo.Format(_T("等待触发事件%d(不限时)"), pdata->nEvent + 1);
								}
							}
							else {
								if (m_NameList.GetSize() > (int)pdata->nEvent)
									szNo.Format(_T("强制%s事件状态:%d"), m_NameList.GetAt(pdata->nEvent), pdata->bStatus);
								else
									szNo.Format(_T("强制事件%d状态:%d"), pdata->nEvent + 1, pdata->bStatus);
							}
						}
						break;
						case 2://IO
						{
							int nPort = pdata->nPort % 16;
							if (pdata->nDir)
							{
								szNo.Format(_T("输出IO:%d，状态%d"), nPort + 1, pdata->bStatus);
							}
							else {
								CString	port_str[] = { _T("输入"), _T("输出") };
								BYTE port_type((pdata->nPort / 16) & 0x01);
								if (pdata->nTime == 0)
								{
									szNo.Format(_T("等待IO%s端口:%d状态%d,不限时等待"), port_str[port_type], nPort + 1, pdata->bStatus);
								}
								else
									szNo.Format(_T("等待IO%s端口:%d状态%d,%d毫秒"), port_str[port_type], nPort + 1, pdata->bStatus, pdata->nTime);
							}
						}
						break;
						default:
							break;
						}
					}
				}
				break;
				case TYPE_IMG:
					switch (vtn.uSubType)
					{
					case 0:
						szNo.Format(_T("抓取相机%d,校正源%d"),
							vtn.uImageIndex,
							((ImagePack*)p->GetParam(0))->nIndex);
						break;
					case 1:
						szNo.Format(_T("保存图像至%s"),
							((ImagePack*)p->GetParam(0))->bType ? _T("硬盘文件") : _T("流程缓存"));
						break;
					case 2:
						if (((ImagePack*)p->GetParam(0))->bType)
							szNo.Format(_T("从<%s>加载图像"),
							((ImagePack*)p->GetParam(0))->ImgFilepath);
						else
							szNo.Format(_T("从步骤<%d>获取图像"),
								vtn.uImageIndex + 1);
						break;
					case 3:
						if (((ImagePack*)p->GetParam(0))->bType)
							szNo.Format(_T("相机%d录制%d秒定长视频"), vtn.uImageIndex + 1,
							((ImagePack*)p->GetParam(0))->nTime);
						else
							szNo.Format(_T("相机%d录制不定长视频"),
								vtn.uImageIndex + 1);
						break;
					case 4:
						szNo.Format(_T("相机%d停止录制"), vtn.uImageIndex + 1);
						break;
					}
					break;
				case TYPE_SHAPE:
				{
					//调整高度
		//			m_lstTask.SetRowHeight(nIndex, 60);
					ShapeSearch* ps = NULL;
					if (p->GetParamSize())
						ps = (ShapeSearch*)p->GetParam(0);
					if (!ps)
						break;
					if (vtn.uSubType)
					{
						szNo.Format(_T("矩形目标数:%d,搜索位置：(%d,%d)\r\n区域宽：%d,高：%d\r\n目标宽：%.1f~%.1f,高：%.1f~%.1f,评分阈值：%d\r\n"),
							ps->nTarget,
							ps->rcSearch.left,
							ps->rcSearch.top,
							ps->rcSearch.width,
							ps->rcSearch.height,
							ps->nRang[0],
							ps->nRang[1],
							ps->nRang[2],
							ps->nRang[3],
							ps->nScore
						);
					}
					else
					{
						szNo.Format(_T("圆形目标数:%d,搜索位置：(%d,%d)\r\n区域宽：%d,高：%d\r\n半径范围：%.0f~%.0f,评分阈值：%d\r\n"),
							ps->nTarget,
							ps->rcSearch.left,
							ps->rcSearch.top,
							ps->rcSearch.width,
							ps->rcSearch.height,
							ps->nRang[0],
							ps->nRang[1],
							ps->nScore
						);
					}
				}break;
				case TYPE_DECODER:
				{
					ReadCodeData* ps = NULL;
					if (p->GetParamSize())
						ps = (ReadCodeData*)p->GetParam(0);
					if (!ps)
						break;
					szNo.Format(_T("%s,%s分级,%dms超时"), ps->strCodeType, ps->strGrade, ps->uOverTime);
				}
				break;
				case TYPE_VARMANAGE:
					nflag = ((VarManage*)p->GetParam(0))->m_Data.size();
					switch (vtn.uSubType)
					{
					case 0:
						szNo.Format(_T("(%d)操作数赋值"), nflag);
						break;
					case 1:
						szNo.Format(_T("(%d)操作数比较"), nflag);
						break;
					case 2:
						szNo.Format(_T("(%d)操作数运算"), nflag);
						break;
					}
					break;
				case TYPE_FLOW:
				{
					JumpParam* pdata = (JumpParam*)p->GetParam(0);
					nflag = pdata->vContext.size();
					UINT nStep = pdata->nStep + 1;
					for (IVA_Results4Exchange r4e : p->v4ExchangeParams)
					{
						if ((r4e.nResultIndex == 1) && (theApp.m_ExchangeData[r4e.nExchangeIndex].type == 1))
						{
							nStep = theApp.m_ExchangeData[r4e.nExchangeIndex].resultVal.intVal;
						}
					}

					switch (pdata->bType)
					{
					case 0:
						szNo.Format(_T("%d条件任一满足跳转步骤%d"), nflag, nStep);
						break;
					case 1:
						szNo.Format(_T("全部%d条件满足跳转步骤%d"), nflag, nStep);
						break;
					case 2:
						szNo.Format(_T("%d条件任一不满足跳转步骤%d"), nflag, nStep);
						break;
					case 3:
						szNo.Format(_T("全部%d条件不满足跳转步骤%d"), nflag, nStep);
						break;
					default:
						szNo.Format(_T("无条件跳转步骤%d"), nStep);
						break;
					}
				}break;
				case TYPE_DRAWLABEL:
					szNo.Format(_T("(%d个绘制操作"), p->GetParamSize());
					break;
				case TYPE_MOTIONMANAGE:
				{
					MotionParam* ps = NULL;
					if (p->GetParamSize())
						ps = (MotionParam*)p->GetParam(0);
					if (!ps)
						break;
					if (ps->nDir)
					{
						CString strAry[] = { _T("绝对位置"), _T("相对距离"), _T("不"), _T("") };
						szNo.Format(_T("%s移动%s(%s等待)"), p->GetSubTypeName(ps->bType), strAry[(ps->nDir >> 1) & 0x01], strAry[(ps->bWaitDone & 0x01) + 2]);
					}
					else
						szNo.Format(_T("%s停止移动"), p->GetSubTypeName(ps->bType));
				}
				break;
				case TYPE_MARKMANAGE:
				{
					//调整高度
		//			m_lstTask.SetRowHeight(nIndex, 60);
					MarkParam* ps = NULL;
					if (p->GetParamSize())
						ps = (MarkParam*)p->GetParam(0);
					if (!ps)
						break;
					CString strAry[] = { _T("红光"), _T("激光") };
					if (ps->sFilepath.nID == 0)
						szNo.Format(_T("%s加工文件:%s"), strAry[ps->bType & 0x01], ps->sFilepath.resultName);
					else
						szNo.Format(_T("%s加工文件索引%d:%s"), strAry[ps->bType & 0x01], ps->sFilepath.nID, ps->sFilepath.resultVal.strVal);
				}
				break;
				case TYPE_LIGHTMANAGE:
				{
					LightData* ps = NULL;
					if (p->GetParamSize())
						ps = (LightData*)p->GetParam(0);
					if (!ps)
					{
						szNo = _T("光源无动作");
						break;
					}
					CString strAry[] = { _T("打开"), _T("关闭"), _T("设置"), _T("读取") };
					int a,b,c,d;
					a = ps->nDevID;
					b = ps->bAction;
					c = ps->nChn;
					d = ps->nValue;
					if (a)
						theApp.GetExchangeData(theApp.m_ExchangeData[a - 1], a);
					if (b>3)
						theApp.GetExchangeData(theApp.m_ExchangeData[b - 4], b);
					if (c>7)
						theApp.GetExchangeData(theApp.m_ExchangeData[c - 8], c);
					if (d>255)
						theApp.GetExchangeData(theApp.m_ExchangeData[d - 256], d);
					szNo.Format(_T("(%d个操作:[控制器%d%s通道%d，数值%d]..."), p->GetParamSize(), a+1, strAry[b & 0x03], c+1, d);
				}
				break;
				}
			}
			m_lstTask.SetItemTextFmt(nIndex, 2, szNo);//
			m_lstTask.SetItemFormat(nIndex, 2, SS_LEFT /*| DT_CENTER*/ | DT_WORDBREAK | DT_EXPANDTABS);

// 			pbtnCell = (CGridCellButton*)m_lstTask.GetCell(nIndex, 3);
// 			szNo = _T("设置");
// 			pbtnCell->SetText(szNo);
		}
		m_lstTask.ExpandLastColumn();
		m_lstTask.Invalidate();
	}
	else
	{
		nNum = m_lstTask.GetNonFixedRowsCount();
		for (nIndex = 1; nIndex < nNum + 1; nIndex++)
		{
			//调整高度
			CVisionFncParam* p = theApp.m_taskEdit.GetFncAt(nIndex - 1);
			if(!p)
				break;
			VisionTaskNode &vtn = p->m_TaskNode;
			vtn.uHeight=m_lstTask.GetRowHeight(nIndex);
			//szNo=m_lstTask.GetItemText(nIndex, 2 );//
			//_tcsncpy_s(vtn.stepInfo, _countof(vtn.stepInfo), szNo, _TRUNCATE);
		}
	}
}

LRESULT CVisionTaskDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	UINT nIndex = wParam;
	switch (nIndex)
	{
	case 0:
		if (theApp.GetUserType() && !theApp.m_bAutoThreadAlive)
		{
			GetDlgItem(IDC_BUTTON_APPLY)->ShowWindow(SW_SHOW);
			m_lstTask.SetRowResize(TRUE);
			m_lstTask.SetEditable(TRUE);
		}
		else{
			GetDlgItem(IDC_BUTTON_APPLY)->ShowWindow(SW_HIDE);
			m_lstTask.SetRowResize(FALSE);
			m_lstTask.SetEditable(FALSE);
		}
		break;
	case 3:
		if (lParam)
		{
			if (theApp.m_taskEdit.CheckTaskValidity())
				theApp.m_VisionHandle = theApp.m_taskEdit;
			pFrame->PostMessage(WM_USER_UPDATEUI, 0x0A1, 1);
			break;
		}
		else
		{
			theApp.m_taskEdit = theApp.m_VisionHandle;
		}
	case 4:
		UpdateTaskList();
		break;
	default:
		break;
	}

	return 0;

}

void CVisionTaskDlg::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	BOOL bEnable = theApp.GetUserType();
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	TraceMsg(_T("点击了 行 %d, 列 %d\n：句柄%x,ID%d,消息%d\n"), pItem->iRow, pItem->iColumn, pItem->hdr.hwndFrom, pItem->hdr.idFrom, pItem->hdr.code);
	m_nCurrentLine = pItem->iRow - 1;
}


void CVisionTaskDlg::OnBnClickedButtonApply()
{
	// TODO:  在此添加控件通知处理程序代码
	GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(FALSE);
//	UpdateTaskList(TRUE);
	PostMessage(WM_USER_UPDATEUI, 3, 1);
	SetTimer(1, 500, NULL);
}

void CVisionTaskDlg::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CPoint pt = point;
	BOOL bEnable = theApp.GetUserType() ;
	if (!bEnable)
		return;
	if (pWnd->GetSafeHwnd() == m_lstTask.GetSafeHwnd())
	{
		m_lstTask.ScreenToClient(&pt);
		CCellID cell = m_lstTask.GetCellFromPt(pt);
		m_nCurrentLine = cell.row - 1;
		TraceMsg(_T("右击了 行 %d\n"), m_nCurrentLine);
		CMenu menu;
		menu.LoadMenuW(IDR_MENU_TASKEDIT);

		CMenu *pPopup = menu.GetSubMenu(0);
		ASSERT(pPopup != NULL);
		pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, point.x, point.y, this);
	}
}

void CVisionTaskDlg::OnPopNew(UINT idCtl)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	CString szNo;
	CVisionFncParam* pCreate = NULL;
	BYTE uSubType=0;
	switch (idCtl)
	{
	case ID_TASK_TEMPLATE:
		pCreate = new CTemplateFncParam;
		theApp.m_nCurVisionTool = 1;
		break;
	case ID_TASK_CIRCLE:
		uSubType = 2;
	case ID_TASK_LINE:
		pCreate = new CEdgeFncParam;
		theApp.m_nCurVisionTool = idCtl-ID_TASK_LINE+2;
		break;
	case ID_TASK_FILTER:
		pCreate = new CFiltersFncParam;
		theApp.m_nCurVisionTool = 4;
		break;
	case ID_TASK_THRESHOLD:
		pCreate = new CThresholdFncParam;
		theApp.m_nCurVisionTool = 7;
		break;
	case ID_TASK_BMORPH:
		uSubType = 1;
		pCreate = new CMorphFncParam;
		theApp.m_nCurVisionTool = 6;
		break;
	case ID_TASK_GMORPH:
		pCreate = new CMorphFncParam;
		theApp.m_nCurVisionTool = 5;
		break;
	case ID_TASK_OBJFILTER:
		pCreate = new CObjFiltersFncParam;
		theApp.m_nCurVisionTool = 8;
		break;
	case ID_TASK_REFER:
		pCreate = new CCoordFncParam;
		theApp.m_nCurVisionTool = 9;
		break;
	case ID_TASK_EVENT:
		pCreate = new CMsgEventFncParam;
		theApp.m_nCurVisionTool = 10;
		break;
	case ID_TASK_SHAPE:
		pCreate = new CShapeFncParam;
		theApp.m_nCurVisionTool = 11;
		break;
	case ID_TASK_MEASURE:
		pCreate = new CMeasureFncParam;
		theApp.m_nCurVisionTool = 12;
		break;
	case ID_TASK_IMAGE:
		pCreate = new CImageLoaderFncParam;
		theApp.m_nCurVisionTool = 13;
		break;
	case ID_TASK_VARCOPY:
		pCreate = new CVarFncParam;
		theApp.m_nCurVisionTool = 14;
		break;
	case ID_TASK_COMPARE:
		pCreate = new CVarFncParam;
		theApp.m_nCurVisionTool = 14;
		uSubType = 1;
		break;
	case ID_TASK_OPERATION:
		pCreate = new CVarFncParam;
		theApp.m_nCurVisionTool = 14;
		uSubType = 2;
		break;
	case ID_TASK_FLOW:
		pCreate = new CFlowJumpFncParam;
		theApp.m_nCurVisionTool = 15;
		break;
	case ID_TASK_DRAW:
		pCreate = new CDrawLabelFncParam;
		theApp.m_nCurVisionTool = 16;
		break;
	case ID_TASK_CODEREADER:
		pCreate = new CCodeReaderFncParam;
		theApp.m_nCurVisionTool = 17;
		break;
	case ID_TASK_MOVE:
		pCreate = new CMotionFncParam;
		theApp.m_nCurVisionTool = 18;
		break;
	case ID_TASK_MARKMULTI:
	case ID_TASK_MARK:
		pCreate = new CMarkFncParam;
		theApp.m_nCurVisionTool = 19;
		break;
	case ID_TASK_BLOB:
		pCreate = new CObjAnalysisFncParam;
		theApp.m_nCurVisionTool = 20;
		break;
	case ID_TASK_LIGHT:
		pCreate = new CLightFncParam;
		theApp.m_nCurVisionTool = 21;
		break;
	case ID_TASK_RELEASE:
		pCreate = new CEndFlagFncParam;
		theApp.m_nCurVisionTool = 22;
		break;
	default:
		break;
	}
	if (pCreate == NULL)
		return;
	pCreate->m_TaskNode.uSubType = uSubType;
	pCreate->AddParam();
	theApp.m_pCurrentFnc = pCreate;
	if (m_nCurrentLine < 0)
	{
		theApp.m_taskEdit.Add(pCreate);
		m_nCurrentLine = theApp.m_taskEdit.GetTaskCount() - 1;
	}
	else 
	{
		theApp.m_taskEdit.Insert(m_nCurrentLine, pCreate);
	}
	::PostMessage(pFrame->m_hWnd, WM_USER_UPDATEUI, 0x10, 0);
	PostMessage( WM_USER_UPDATEUI, 4, 0);
}

void CVisionTaskDlg::OnPopDelete()
{
	CString szNo(_T("确认删除当前步骤？"));
	if (m_nCurrentLine < 0)
	{
		szNo = _T("确认清空全部、所有、一切流程？");
		if (IDYES == AfxMessageBox(szNo, MB_YESNO))
		{
			theApp.m_taskEdit.Remove(-1);
			PostMessage(WM_USER_UPDATEUI, 4, 0);
		}
	}else
	if (IDYES == AfxMessageBox(szNo, MB_YESNO))
	{
		theApp.m_taskEdit.Remove(m_nCurrentLine);
		if (m_nCurrentLine == theApp.m_taskEdit.GetTaskCount())
		{
			m_nCurrentLine = theApp.m_taskEdit.GetTaskCount() - 1;
		}
		else
		{
			szNo.Format(_T("已删除该步骤，1:请检查后续步骤是否有使用该步骤的输出结果\r\n如果有，请修正后续的设置\r\n1:请检查流程跳转、参考坐标系、测量与拟合等步骤是否有涉及步骤序号\r\n如果有，请修正变动后的序号"));
			AfxMessageBox(szNo);
		}
		PostMessage(WM_USER_UPDATEUI, 4, 0);
	}
}

void CVisionTaskDlg::OnPopCopy()
{

}

void CVisionTaskDlg::OnPopPaste()
{

}

void CVisionTaskDlg::OnGridTaskEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CVisionFncParam*pVfp(NULL);
	pVfp = theApp.m_taskEdit.GetFncAt(pItem->iRow - 1);
	if (!pVfp)
		return;
	switch (pItem->iColumn)
	{
	case 2:
	{
		szNo = m_lstTask.GetItemText(pItem->iRow, pItem->iColumn);
		_tcsncpy_s(pVfp->m_TaskNode.stepInfo, _countof(pVfp->m_TaskNode.stepInfo), szNo, _TRUNCATE);
	}
	break;
	case 1:
	{
		szNo = m_lstTask.GetItemText(pItem->iRow, pItem->iColumn);
		_tcsncpy_s(pVfp->m_TaskNode.stepName, _countof(pVfp->m_TaskNode.stepName), szNo, _TRUNCATE);
	}
	break;
	default:
		return;
	}
	*pResult = 0;
}

void CVisionTaskDlg::OnGridTaskEditRowHeight(NMHDR * pNotifyStruct, LRESULT * pResult)
{
	NM_GRIDVIEW* pItem = (NM_GRIDVIEW*)pNotifyStruct;
	CString szNo;
	if (pItem->iRow < 1)
		return;
	// 	Trace(_T("End Edit on row %d, col %d\n"), pItem->iRow, pItem->iColumn);
	CVisionFncParam*pVfp(NULL);
	pVfp = theApp.m_taskEdit.GetFncAt(pItem->iRow - 1);
	if (!pVfp)
		return;
	VisionTaskNode &vtn = pVfp->m_TaskNode;
	vtn.uHeight = m_lstTask.GetRowHeight(pItem->iRow);
	*pResult = 0;
}

void CVisionTaskDlg::OnUpdateTaskDelete(CCmdUI *pCmdUI)
{
	// TODO:  在此添加命令更新用户界面处理程序代码
	pCmdUI->Enable(theApp.GetUserType() == 2);
}

void CVisionTaskDlg::OnUpdateTaskAdd(CCmdUI *pCmdUI)
{
	BOOL bEable(FALSE);
	bEable = theApp.GetUserType() == 2;
	switch (pCmdUI->m_nID)
	{
	case ID_TASK_TEMPLATE:
	case ID_TASK_SHAPE:
	case ID_TASK_LINE:
	case ID_TASK_CIRCLE:
	case ID_TASK_MEASURE:
	case ID_TASK_EVENT:
	case ID_TASK_CODEREADER:
	case ID_TASK_FILTER:
	case ID_TASK_THRESHOLD:
	case ID_TASK_GMORPH:
	case ID_TASK_BMORPH:
	case ID_TASK_OBJFILTER:
	case ID_TASK_BLOB:
	case ID_TASK_REFER:
	case ID_TASK_IMAGE:
	case ID_TASK_VARCOPY:
	case ID_TASK_COMPARE:
	case ID_TASK_OPERATION:
	case ID_TASK_FLOW:
	case ID_TASK_DRAW:
	case ID_TASK_LIGHT:
		break;
	case ID_TASK_RELEASE:
		if(theApp.m_taskEdit.GetTaskEndStep()>=0)
			bEable = FALSE;
		break;
	case ID_TASK_MOVE:
	case ID_TASK_MARK:
		if(theApp.m_nHwReady & 0x010)
			break;
	default:
		bEable = FALSE;
		break;
	}
	pCmdUI->Enable(bEable);
}

void CVisionTaskDlg::OnUpdateTaskSetting(CCmdUI *pCmdUI)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	BOOL bEable(FALSE);
	if (m_nCurrentLine >= 0)
	{
		bEable = theApp.GetUserType();
	}
	pCmdUI->Enable(bEable);
}

void CVisionTaskDlg::OnUpdateTaskDataSetting(CCmdUI *pCmdUI)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	BOOL bEable(FALSE);
	if (m_nCurrentLine >= 0)
	{
		CVisionFncParam* pCurrentFnc = theApp.m_taskEdit.GetFncAt(m_nCurrentLine);

		switch (pCurrentFnc->GetType())
		{
		case TYPE_TEMPLATE:
		case TYPE_EDGE:
		case TYPE_MEASURE:
		case TYPE_COORD:
		case TYPE_OBJFILTER:
		case TYPE_OBJANALYSE:
		case TYPE_MSG:
		case TYPE_SHAPE:
		case TYPE_IMG:
		case TYPE_FLOW:
		case TYPE_DECODER:
		case TYPE_MOTIONMANAGE:
		case TYPE_MARKMANAGE:
		case TYPE_LIGHTMANAGE:
			bEable = theApp.GetUserType() == 2;
			break;
		case TYPE_VARMANAGE:
		case TYPE_DRAWLABEL:
		default:
			break;
		}
	}

	pCmdUI->Enable(bEable);
}

void CVisionTaskDlg::OnViewSetting()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	pFrame->m_pLeftView->OnViewSetting();
}

void CVisionTaskDlg::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	CRect rc;
	CRect ClientRc;
	GetClientRect(ClientRc);
	GetWindowRect(rc);
	if (!::IsWindow(m_hWnd))
		return;
	if (IsWindow(m_lstTask.m_hWnd))
	{
		m_lstTask.GetWindowRect(rc);
		ScreenToClient(rc);
		int x = ClientRc.right - rc.left;
		int y = ClientRc.bottom-60;
		m_lstTask.MoveWindow(0, 0, x, y);
// 		m_lstTask.SetColumnWidth(2, x-140);
 		m_lstTask.ExpandLastColumn();
		CWnd* pwnd = GetDlgItem(IDC_BUTTON_APPLY);
		pwnd->GetWindowRect(rc);
		ScreenToClient(rc);
		x = (ClientRc.right - rc.Width())/2;
		
		pwnd->MoveWindow(x,y+8,rc.Width(),rc.Height());
		m_lstTask.Refresh();
	}
}

void CVisionTaskDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	}
	CFormView::OnTimer(nIDEvent);
}

void CVisionTaskDlg::OnPopViewDataExchange()
{
	CDataExChangeDlg dlg(m_nCurrentLine);
	dlg.DoModal();
}
