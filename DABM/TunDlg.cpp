// Maindlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "TunDlg.h"
#include "MainFrm.h"

// CTuningDlg

IMPLEMENT_DYNCREATE(CTuningDlg, CFormView)

CTuningDlg::CTuningDlg()
: CFormView(CTuningDlg::IDD)
{
	m_pMySeries = NULL;
	m_count = 0;
	m_myLabelProvider[0].m_strHead = _T("最小:");
	m_myLabelProvider[1].m_strHead = _T("最大:");

	m_myLabelProvider[2].m_strHead = _T("开始送球:");
	m_myLabelProvider[3].m_strHead = _T("供球检查:");
	m_myLabelProvider[4].m_strHead = _T("供球检查结束:");
	m_myLabelProvider[5].m_strHead = _T("出光:");
	m_myLabelProvider[6].m_strHead = _T("检测堵球:");
	m_myLabelProvider[7].m_strHead = _T("检测堵球结束:");
	m_myLabelProvider[8].m_strHead = _T("完成:");
	for (auto& l: m_myLabelProvider)
	{
		l.m_strX = _T("ms ");
//		l.m_strY = _T("Pa");
	}
	m_pCrossHair = NULL;
}

CTuningDlg::~CTuningDlg()
{
}

void CTuningDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHARTCTRL, m_ChartCtrl);
	DDX_Control(pDX, IDC_COMBO_TIME, m_cbTime);
}

BEGIN_MESSAGE_MAP(CTuningDlg, CFormView)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_START, &CTuningDlg::OnBnClickedButtonStart)
	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CTuningDlg::OnBnClickedButtonStop)
	ON_CBN_SELCHANGE(IDC_COMBO_TIME, &CTuningDlg::OnCbnSelchangeComboTime)
END_MESSAGE_MAP()


// CTuningDlg 诊断

#ifdef _DEBUG
void CTuningDlg::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CTuningDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CTuningDlg 消息处理程序


void CTuningDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	static map<CString, MyLabel> _ttickMap;
	switch (nIDEvent)
	{
	case 1:
		KillTimer(2);
		PostMessage(WM_USER_UPDATEUI, 3, 0);
		if (theApp.m_bAutoThreadAlive)
			break;
		KillTimer(nIDEvent);
		break;
	case 2:
		KillTimer(1);
		if(theApp.m_bDebugObs|| theApp.m_DebugObsData.size_approx())
			PostMessage(WM_USER_UPDATEUI, 4, 0);
		break;
	case 3:
		break;
	default:
		break;
	}
	CFormView::OnTimer(nIDEvent);
}

void CTuningDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	CStatic* pStatic = NULL;
	
	m_ChartCtrl.SetBackColor(0xFFFAF0);
	CChartStandardAxis* pBottomAxis =
		m_ChartCtrl.CreateStandardAxis(CChartCtrl::BottomAxis);
	pBottomAxis->SetAutomatic(true);
	CChartStandardAxis* pLeftAxis =
		m_ChartCtrl.CreateStandardAxis(CChartCtrl::LeftAxis);
//	pLeftAxis->SetMinMax(0, 900);
	pLeftAxis->SetAutomatic(true);
	srand((unsigned int)time(NULL));
	m_pMySeries = m_ChartCtrl.CreateLineSerie();
	m_pMySeries->SetName(_T("时间-压差曲线"));
	m_pMySeries->SetColor(0x0000ff);
	m_pCrossHair = m_ChartCtrl.CreateCrossHairCursor();
	m_pCrossHair->SetLabelVisisble(true);
	m_pCrossHair->m_strX = _T("ms, ");
	m_cbTime.SetCurSel(3);
	m_ChartCtrl.SetPanEnabled(true);
	m_ChartCtrl.SetZoomEnabled(true);
	//	m_pCrossHair->m_strY = _T("");
	PostMessage(WM_USER_UPDATEUI, 0, 0);
	PostMessage(WM_USER_UPDATEUI, 2, 1);
}

void CTuningDlg::OnBnClickedButtonStart()
{
	// TODO:  在此添加控件通知处理程序代码
	CString sz;
	if (theApp.m_nCurrentRunMode)
	{
		sz.Format(_T("非空闲状态下，禁止此操作...！"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	PostMessage(WM_USER_UPDATEUI, 4, 1);
#ifndef _DEBUG
	if (theApp.m_nSemiBallRun^ CMainApp::STANDBY)
	{
		sz.Format(_T("任务进行中...请稍后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
	if (!theApp.IsCamSafe())
	{
		sz.Format(_T("喷嘴在相机上方区域...请移开后再试"));
		theApp.AddedProcessMsg(LOG_WARN, sz);
		return;
	}
#endif
	if(theApp.StartSlaveThread(theApp.SLAVE_DEBUG, 0))
		PostMessage(WM_USER_UPDATEUI, 2, 1);
}

void CTuningDlg::OnBnClickedButtonStop()
{
	// TODO: 在此添加控件通知处理程序代码
	CMFCTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCTabCtrl, GetParent());
	ASSERT_VALID(pTabWnd);
	KillTimer(2);
	if (3 == theApp.m_bDebugObs)
		theApp.m_bDebugObs = FALSE;
	if (::SendMessage(pTabWnd->GetParent()->GetSafeHwnd(), WM_USER_CLOSEWND, pTabWnd->GetTabFromHwnd(GetSafeHwnd()), 0))
		CScrollView::OnClose();
}

LRESULT CTuningDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	BOOL	bEnable = theApp.GetUserType() && !theApp.m_nCurrentRunMode;
	UINT nIndex = wParam;
	switch (nIndex)
	{
	case 0:
		GetDlgItem(IDC_BUTTON_START)->EnableWindow(!theApp.m_nCurrentRunMode);
		break;
	case 1:
		if (lParam)
			SetTimer(1, 250, NULL);
		else
			KillTimer(1);
		break;
	case 2:
		if (lParam)
			SetTimer(2, 250, NULL);
		else
			KillTimer(2);
		break;
	case 3:
		UpDateTable_ab();
		break;
	case 4:
		UpDateTable(lParam);
		break;
	case 5:
		break;
	case 6:
		break;
	default:
		break;
	}
	return 0;
}

void CTuningDlg::LeftMoveArray(double* ptr, size_t length, double data)
{
	for (size_t i = 1; i < length; ++i)
	{
		ptr[i - 1] = ptr[i];
	}
	ptr[length - 1] = data;
}

void CTuningDlg::UpDateTable_ab()
{
	static vector<double>			_DisX;
	static vector<double>			_DisY;
	static map<CString, MyLabel> _ttickMap;
	{
		std::unique_lock<std::mutex> _lock(theApp.m_mutex[1], std::try_to_lock);
		if (!_lock)
			return;
		_ttickMap = theApp.g_ttickMap;
		_DisX = theApp.m_DisX;
		_DisY = theApp.m_DisY;
	}
	m_pMySeries->ClearSerie();
	m_count = _DisY.size();
	m_pMySeries->AddPoints(_DisX.data(), _DisY.data(), m_count);
	if (m_count > 2)
	{
		std::vector<USHORT> vMax, vMin;
		double dMin, dMax;
		m_pMySeries->GetSerieYMinMaxPoint(vMin, vMax);
		for (USHORT i : vMin)
			m_pMySeries->CreateBalloonLabel(i, m_myLabelProvider)->SetLineColor(0x888508);
		for (USHORT i : vMax)
			m_pMySeries->CreateBalloonLabel(i, &m_myLabelProvider[1])->SetLineColor(0x888508);
		for (auto&e : _ttickMap)
		{
			if (e.second.nOrder&&e.second.nOrder <= m_count)
				m_pMySeries->CreateBalloonLabel(e.second.nOrder - 1, &m_myLabelProvider[e.second.nMark + 2])->SetLineColor(0x888508);
		}
		m_pMySeries->GetSerieXMinMax(dMin, dMax);
		m_ChartCtrl.GetBottomAxis()->SetMinMax(-50, dMax + 50);
		m_pMySeries->GetSerieYMinMax(dMin, dMax);
		m_ChartCtrl.GetLeftAxis()->SetMinMax(dMin*0.95, dMax * 1.1);
	}
}

void CTuningDlg::UpDateTable(BYTE nSts)
{
	static vector<POINT> _ttickMap;
	static vector<double>			_DisX;
	static vector<double>			_DisY;
	MyLabel ml;
	m_pMySeries->ClearSerie();
	switch (nSts)
	{
	default:
	case 0:
		break;
	case 1:
		_DisX.clear();
		_DisY.clear();
		_ttickMap.clear();
		while (theApp.m_DebugObsData.pop()) {};
		m_count = 0;
		return;
		break;
	case 2:
		break;
	}
	ULONGLONG dCur = ::GetTickCount64();
	int unuse(0);
	m_count = _DisY.size();
	while (theApp.m_DebugObsData.try_dequeue(ml))
	{
//		TraceMsg(_T("数据缓冲：%llu\n"), theApp.m_DebugObsData.size_approx());
		if (m_count)
		{
			if (ml.x - long(_DisX.back()+0.0001) <=0)
				unuse= m_count;
			else if ((ml.x-10- long(_DisX.at(unuse)+0.0001)>(4000/*m_Maxcount*5*/)))
				unuse++;
		}
		_DisX.push_back(ml.x);
		_DisY.push_back(ml.y);
		if (ml.nMark)
			_ttickMap.push_back({ m_count,ml.nMark });
		m_count = _DisY.size();
		ULONGLONG dCur2 = ::GetTickCount64() - dCur;
		if ((dCur2) > 100)//防止耗时卡顿
		{
#ifdef _DEBUG
			g_Logger.debug(TIME_LOC, _T("已调出数据%d:耗时%d毫秒"), m_count, dCur2);
#endif		
			break;
		}
	}
	if (unuse)
	{
		_DisX.assign(_DisX.begin() + unuse, _DisX.end());
		_DisY.assign(_DisY.begin() + unuse, _DisY.end());
		m_count-= unuse;
		for (auto it = _ttickMap.begin(); it != _ttickMap.end(); )
		{
			if (it->x < unuse)
			{
				it=_ttickMap.erase(it);
				continue;
			}
			it->x -= unuse;
			it++;
		}
	}
	m_pMySeries->SetPoints(_DisX.data(), _DisY.data(), m_count);
	if (m_count > 1)
	{
		double dMin, dMax;
		/*
				std::vector<USHORT> vMax, vMin;
				m_pMySeries->GetSerieYMinMaxPoint(vMin, vMax);
				for (USHORT i : vMin)
					m_pMySeries->CreateBalloonLabel(i, m_myLabelProvider)->SetLineColor(0x888508);
				for (USHORT i : vMax)
					m_pMySeries->CreateBalloonLabel(i, &m_myLabelProvider[1])->SetLineColor(0x888508);
		*/
		for (auto&e : _ttickMap)
		{
			if (e.y && (e.x < m_count) && (e.y < 8))
				m_pMySeries->CreateBalloonLabel(e.x, &m_myLabelProvider[e.y + 1])->SetLineColor(0x888508);
		}
		m_pMySeries->GetSerieXMinMax(dMin, dMax);
		if (dMax > m_Maxcount*5.0)
			dMin = dMax - m_Maxcount*5.0;
		m_ChartCtrl.GetBottomAxis()->SetMinMax(dMin, dMax + 50);
		m_pMySeries->GetSerieYMinMax(dMin, dMax);
		m_ChartCtrl.GetLeftAxis()->SetMinMax(dMin*0.95, dMax * 1.1);
	}
#ifdef _DEBUG
	ULONGLONG dCur2 = ::GetTickCount64() - dCur;
	g_Logger.debug(TIME_LOC, _T("刷新耗时%d毫秒"), dCur2);
#endif
}


void CTuningDlg::OnCbnSelchangeComboTime()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_cbTime.GetWindowText(str);
	m_Maxcount = STR_INT(str)*0.2;

}
