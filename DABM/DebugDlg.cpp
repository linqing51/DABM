// DebugDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "DebugDlg.h"
#include "afxdialogex.h"
#include "MainFrm.h"
#include "SettingCCD.h"
#include "MyMessageBox.h"
// CDebugDlg 对话框

IMPLEMENT_DYNCREATE(CDebugDlg, CFormView)

CDebugDlg::CDebugDlg()
: CFormView(CDebugDlg::IDD)
{

}

CDebugDlg::~CDebugDlg()
{
}

void CDebugDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	for(BYTE i=0;i<6;i++)
		DDX_Control(pDX, IDC_MFCCOLORBUTTON1 + i, m_btnIndictorColor[i]);
}


BEGIN_MESSAGE_MAP(CDebugDlg, CFormView)
	ON_WM_TIMER()
	ON_WM_HSCROLL()
	ON_MESSAGE(WM_USER_UPDATEUI, &CDebugDlg::OnUpdateDlg)
	ON_BN_CLICKED(IDC_BUTTON1, &CDebugDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CDebugDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON4, &CDebugDlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CDebugDlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CDebugDlg::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CDebugDlg::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_CHECK_DEMO, &CDebugDlg::OnBnClickedCheckDemo)
	ON_BN_CLICKED(IDC_CHECK_SAVELOG, &CDebugDlg::OnBnClickedCheckSaveLog)
	ON_BN_CLICKED(IDC_BUTTON_HIK, &CDebugDlg::OnBnClickedButtonHik)
	ON_BN_CLICKED(IDC_CHECK_DEMO2, &CDebugDlg::OnBnClickedCheckDemo2)
	ON_BN_CLICKED(IDC_CHECK_SENSOR, &CDebugDlg::OnBnClickedCheckClean)
	ON_CBN_SELCHANGE(IDC_COMBO1, &CDebugDlg::OnCbnSelchangeCombo1)
	ON_CBN_SELCHANGE(IDC_COMBO2, &CDebugDlg::OnCbnSelchangeCombo2)
	ON_CBN_SELCHANGE(IDC_COMBO3, &CDebugDlg::OnCbnSelchangeCombo3)
	ON_CBN_SELCHANGE(IDC_COMBO4, &CDebugDlg::OnCbnSelchangeCombo4)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_MFCCOLORBUTTON1, IDC_MFCCOLORBUTTON6, &CDebugDlg::OnBnClickedMfccolorbutton)
END_MESSAGE_MAP()


// CDebugDlg 消息处理程序


void CDebugDlg::OnBnClickedButton1()
{
	// TODO:  在此添加控件通知处理程序代码
	GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE);
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
	double fxx(0.0);
	double dValue(0.0);
	CString str;
	CString str_CMD;
	CString cmd_sub;
	CString str_Name;
	CString str_Value;
	GetDlgItemText(IDC_EDIT_CMD, str);
	str.Replace(_T("："),_T(":"));
	str.Replace(_T("？"), _T("?"));
	str.Replace(_T("，"), _T(","));

	if (AfxExtractSubString(str_CMD, str, 0, ':'))//':'
	{
		if (str_CMD.IsEmpty())
			goto End;
		if (str_CMD==_T("配置"))
		{
			if (AfxExtractSubString(str_CMD, str, 1, ':'))//':'
			{
				if (str_CMD.IsEmpty())
					goto End;
				if (str_CMD.Find('?', 1) != -1)
				{
					AfxExtractSubString(str_Name, str_CMD, 0, '?');//'?'
					if (str_Name.IsEmpty())
						goto End;
					if (theApp.m_cParam.Get(str_Name, str_Value))
						theApp.AddedProcessMsg(LOG_DEBUG, str_Name + _T("参数获取成功：") + str_Value);
					else
						theApp.AddedProcessMsg(LOG_DEBUG, str_Name + _T("参数获取失败，暂不支持的参数名"));
				}
				else if (str_CMD.Find('=', 1) != -1)
				{
					AfxExtractSubString(str_Name, str_CMD, 0, 61);//'='
					if (str_Name.IsEmpty())
						goto End;
					if (AfxExtractSubString(str_Value, str_CMD, 1, 61))//'='
					{
						if (str_Value.IsEmpty())
							goto End;
						if (theApp.m_cParam.Set(str_Name, str_Value))
							theApp.AddedProcessMsg(LOG_DEBUG, _T("参数设置成功:") +str_Value );
						else
							theApp.AddedProcessMsg(LOG_DEBUG, str_Name + _T("参数设置失败"));
						theApp.m_bChangeSet=1;
					}
				}
			}
		} 
		else if(str_CMD == _T("调试"))
		{
			if (AfxExtractSubString(str_CMD, str, 1, 58))//':'
			{
				if (str_CMD.IsEmpty())
					goto End;
				if (str_CMD == _T("0"))
				{
					str.Delete(0, 5);
					if (str.IsEmpty())
						goto End;
					str_CMD =str;
					if (theApp.m_mapNetServer[0])
						theApp.m_mapNetServer[0]->SendDevMsg(0, str_CMD, CP_UTF8);
				}
				else if(str_CMD == _T("能量"))
				{
					if (AfxExtractSubString(str_CMD, str, 2,58))//
					{	
						fxx = 1000*STR_DOUBLE(str_CMD);
						if (theApp.m_nTunBallChn ^ 0xff)
						{
							dValue = (theApp.m_cParam.vSprayChanel[theApp.m_nTunBallChn].nTime[0] / 25) * 0.25001* theApp.m_cParam.vSprayChanel[theApp.m_nTunBallChn].nPower[0] *0.0002442;
							if(abs(dValue)<ZERO_FL)
								goto End;
							theApp.m_cParam.fLaserMaxPower = fxx / dValue;
							theApp.m_cParam.vSprayChanel[theApp.m_nTunBallChn].nReserve[0] = fxx;
							for (size_t i = 0,j=theApp.m_nTunBallChn; i < theApp.m_cParam.vSprayChanel.size(); i++)
							{
								if (i == j) continue;
								dValue = (theApp.m_cParam.vSprayChanel[i].nTime[0] / 25) * 0.25001;
								fxx = dValue* theApp.m_cParam.fLaserMaxPower* theApp.m_cParam.vSprayChanel[i].nPower[0] * 0.0002442;
								theApp.m_cParam.vSprayChanel[i].nReserve[0] = fxx;
							}
							::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x08, 0);
						}
					}
				}
				else if (str_CMD == _T("2"))
				{
					CWnd*pWndPrev;
					pWndPrev = CWnd::FindWindow(NULL,_T("运行界面") );
					if (NULL != pWndPrev /*&& !pWndPrev->IsWindowVisible()*/)
					{
						pWndPrev->PostMessage(WM_CLOSE);
						::AfxMessageBox(_T("重复启动"));
					}
					else
					{
						str = _T("C:\\Users\\Public\\Desktop\\VisionMaster 4.1.0.lnk");
						if ((int)ShellExecute(NULL, _T("open"), str, NULL, NULL, SW_SHOWNORMAL) < 32)
						{
							AfxMessageBox(_T("工具未安装或者路径不对!"));
							goto End;
						}

					}

				}
				else if (str_CMD == _T("3"))
				{
					thread x([]() {

						});
					x.detach();
				}
				else if (str_CMD == _T("4"))
				{
					str.Delete(0, 5);
					if (str.IsEmpty())
						goto End;
					float fx(0.0),fy(0.0);
					if (AfxExtractSubString(str_CMD, str, 0, 44))//','
						fx = STR_DOUBLE(str_CMD);
					if (AfxExtractSubString(str_CMD, str, 1, 44))//','
						fy = STR_DOUBLE(str_CMD);
					theApp.ModiyCalibFileProcess(fx,fy);
				}
				else if (str_CMD == _T("5"))
				{
					str.Delete(0, 5);
					if (str.IsEmpty())
						goto End;
					USHORT n=STR_INT(str);
					theApp.OnUpdateSts(0, 2, n %6);
				}
				else if (str_CMD == _T("6"))
				{
					static int j = 0;
					::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x04, 0);


				}
				else if (str_CMD == _T("7"))
				{
					USHORT n = 0;
					n = (rand() % (0xff - 0x03));
					if (theApp.m_mapNetServer[n]->m_NetCmd[0].nId == 11)
					{
						thread x([=](USHORT nSts) {
							theApp.WorkProcess(nSts & 0x01, theApp.START_CMD);
						}, n);
						x.detach();
					}
				}
				else if (str_CMD == _T("压差曲线"))
				{
					if (!theApp.m_bDebugObs)
					{
						::PostMessage(theApp.m_pMainWnd->m_hWnd, WM_USER_UPDATEUI, 0x23, 1);
						theApp.m_nTick = 0;
						SetTimer(2, 200,NULL);
						return;
					}
					else
					{
						theApp.m_bDebugObs = FALSE;
						
					}
				}
				else if (str_CMD == _T("激光器测试"))
				{
					thread x([&]() {
						theApp.LaserTuningProcess();
						});
					x.detach();
				}

			}
		}
		else if (str_CMD == _T("数据")) {
			if (AfxExtractSubString(str_CMD, str, 1, ':'))//':'
			{
				if (str_CMD.IsEmpty())
					goto End;
				if (str_CMD.Find('?', 1) != -1)
				{
					AfxExtractSubString(str_Name, str_CMD, 0, '?');//'?'
					if (str_Name.IsEmpty())
						goto End;
					if (str_Name == _T("空缺"))
					{
						str_Value.Format(_T("总计：空缺%d个，涉及产品%d个，判定NG%d个"), theApp.nlQuantity[0], theApp.nlQuantity[1], theApp.nlQuantity[2]);
						theApp.AddedProcessMsg(LOG_DEBUG, str_Value);
					}
					else
						theApp.AddedProcessMsg(LOG_DEBUG, str_Name + _T("数据获取失败，暂不支持的数据名"));
				}
				else if (str_CMD.Find('=', 1) != -1)
				{
					AfxExtractSubString(str_Name, str_CMD, 0, 61);//'='
					if (str_Name.IsEmpty())
						goto End;
					if (str_Name == _T("空缺"))
					{
						theApp.nlQuantity[0]=0;
						theApp.nlQuantity[1] = 0;
						theApp.nlQuantity[2] = 0;
						theApp.WriteProfileInt(_T("settings"), _T("总空缺数"), 0); //写入
						theApp.WriteProfileInt(_T("settings"), _T("总空缺产品数"), 0); //写入
						theApp.WriteProfileInt(_T("settings"), _T("总空缺NG数"), 0); //写入
						theApp.AddedProcessMsg(LOG_DEBUG, _T("空缺总计已清零"));
					}
					else
						theApp.AddedProcessMsg(LOG_DEBUG, str_Name + _T("-暂不支持的数据名"));

				}
			}
		}
	}
End:
	GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
}


void CDebugDlg::OnBnClickedButton2()
{
	// TODO:  在此添加控件通知处理程序代码
	BOOL bVisiable(FALSE);
	auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
	if (!pWndPrev)
		pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("VisionMaster"));//
	if (pWndPrev)
	{
		if (::IsWindowVisible(pWndPrev))
		{
			::SetWindowPos(pWndPrev, HWND_BOTTOM, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
		}
		else
		{
			::SetWindowPos(pWndPrev, HWND_TOPMOST, 0, 0, 0, 0, SWP_ASYNCWINDOWPOS | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
			bVisiable=TRUE;
			::PostMessage(pWndPrev, WM_SIZE, 0, 0);
		}
	}
	else
	{
		bVisiable = theApp.RunHik(_T(""),1);
		GetDlgItem(IDC_BUTTON2)->EnableWindow(FALSE);
	 	SetTimer(3, 1000, NULL);
	}
	if (bVisiable)
		SetDlgItemText(IDC_BUTTON2, _T("关闭视觉设置"));
	else
		SetDlgItemText(IDC_BUTTON2, _T("展示视觉设置"));
}


void CDebugDlg::OnBnClickedCheckDemo()
{
	// TODO:  在此添加控件通知处理程序代码
	UpdateData();
	theApp.m_cParam.nDemoMode = ((CButton*)GetDlgItem(IDC_CHECK_DEMO))->GetCheck();
	theApp.m_bChangeSet = 1;
}

void CDebugDlg::OnBnClickedCheckSaveImg()
{
}


void CDebugDlg::OnBnClickedCheckSaveLog()
{
	UpdateData();
	theApp.m_cParam.bSaveLog = ((CButton*)GetDlgItem(IDC_CHECK_SAVELOG))->GetCheck();
	theApp.m_bChangeSet = 1;
}

void CDebugDlg::OnBnClickedCheckDebuglive()
{
	// TODO:  在此添加控件通知处理程序代码
}

void CDebugDlg::OnBnClickedButton4()
{
	// TODO:  在此添加控件通知处理程序代码
	theApp.StartReturnHome(3);
}


void CDebugDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	static BYTE n = 0;
	switch (nIDEvent)
	{
	case 1:
		GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 2:
	{
		FILETIME ft = { 0 };
		GetSystemTimeAsFileTime(&ft);
		theApp.m_StartTime.u.HighPart = ft.dwHighDateTime;
		theApp.m_StartTime.u.LowPart = ft.dwLowDateTime;
	}
		theApp.m_bDebugObs = 3;
		GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE);

		KillTimer(nIDEvent);
		break;
	case 3:
		if (++n>9)
		{
			n = 0;
			SetDlgItemText(IDC_BUTTON2, _T("展示视觉设置"));
			GetDlgItem(IDC_BUTTON2)->EnableWindow(TRUE);
			KillTimer(nIDEvent);
		}
		else
		{
			auto pWndPrev = ::FindWindowEx(nullptr, nullptr, NULL, _T("运行界面"));//VisionMaster
			if (pWndPrev)
			{
				n = 0;
				SetDlgItemText(IDC_BUTTON2, _T("关闭视觉设置"));
				GetDlgItem(IDC_BUTTON2)->EnableWindow(TRUE);
				KillTimer(nIDEvent);
			}
		}
		break;
	}
	CFormView::OnTimer(nIDEvent);
}

LRESULT CDebugDlg::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	switch (wParam)
	{
	case 0:
		break;
	case 1:
		((CButton*)GetDlgItem(IDC_CHECK_SENSOR))->SetCheck(theApp.m_cParam.m_PrjCfg.bAutoCleanEx);
		SetDlgItemText(IDC_CHECK_SENSOR, (theApp.m_cParam.m_PrjCfg.bAutoCleanEx != 2) ? _T("自动擦拭喷嘴") : _T("擦拭喷嘴&出光"));
		break;
	}
	return 0;
}

void CDebugDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	CString str;
	CSliderCtrl* pSlider = (CSliderCtrl*)pScrollBar;
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SLIDER_EXPOSE:
		break;
	}

	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDebugDlg::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	int nsts = (theApp.m_cParam.m_BaseCfg.nModeSupport>>4)&0x01;
	((CButton*)GetDlgItem(IDC_CHECK_DEMO))->SetCheck(theApp.m_cParam.nDemoMode);
	((CButton*)GetDlgItem(IDC_CHECK_SAVELOG))->SetCheck(theApp.m_cParam.bSaveLog);
	((CButton*)GetDlgItem(IDC_CHECK_DEMO2))->SetCheck(theApp.m_cParam.m_PrjCfg.bAutoClean);
	((CButton*)GetDlgItem(IDC_CHECK_SENSOR))->SetCheck(theApp.m_cParam.m_PrjCfg.bAutoCleanEx);
	SetDlgItemText(IDC_CHECK_SENSOR, (theApp.m_cParam.m_PrjCfg.bAutoCleanEx != 2) ? _T("自动擦拭喷嘴") : _T("擦拭喷嘴&出光"));
	CString szNo;
	CComboBox* pCombox[4];
	pCombox[0] = (CComboBox*)GetDlgItem(IDC_COMBO1);
	pCombox[0]->ResetContent();
	pCombox[1] = (CComboBox*)GetDlgItem(IDC_COMBO2);
	pCombox[1]->ResetContent();
	pCombox[2] = (CComboBox*)GetDlgItem(IDC_COMBO3);
	pCombox[2]->ResetContent();
	pCombox[3] = (CComboBox*)GetDlgItem(IDC_COMBO4);
	pCombox[3]->ResetContent();
	for (USHORT i = 0; i < 101; i++)
	{
		szNo.Format(_T("%d"), i);
		pCombox[0]->AddString(szNo);
		pCombox[1]->AddString(szNo);
		pCombox[2]->AddString(szNo);
		pCombox[3]->AddString(szNo);
	}
	for (auto& p : theApp.m_cParam.vLightValue)
	{
		if (p.first > 3)continue;
		pCombox[p.first]->SetCurSel(p.second&0xff);
	}
	for (BYTE i = 0; i < 6; i++)
		m_btnIndictorColor[i].SetColor(theApp.m_cParam.cfg_RunColor[i]);
	GetDlgItem(IDC_BUTTON4)->ShowWindow(theApp.m_cParam.nEnableCylinder ?  SW_SHOW : SW_HIDE);
	// TODO:  在此添加专用代码和/或调用基类
	srand((unsigned)time(NULL));
}

void CDebugDlg::OnBnClickedButton5()
{
	BYTE n(0);
	static BYTE nSts = 0x03;
	CString strSz;
	GetDlgItemText(IDC_BUTTON5, strSz);
	if (theApp.m_hHKLightCtrol)
	{
		MV_IO_LIGHT_PARAM stParam;
		memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
		stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
		stParam.nDurationTime = 0; //表示亮灯持续时间
		if (strSz.Find(_T("开"))==-1)
		{
			stParam.nLightState = 1; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
			stParam.nPortNumber = 0x0f;
			stParam.nLightValue = 0; //亮度值 0 -100
			strSz = _T("一键开");
			MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
		}
		else
		{
			for (auto& p : theApp.m_cParam.vLightValue)
			{
				stParam.nPortNumber = 1 << (p.first);
				stParam.nLightValue = p.second & 0xff; //亮度值 0 -100
				stParam.nLightState = (p.second >> 8) ? 1 : 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，							
				MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
			}
			strSz = _T("一键关");
		}
		SetDlgItemText(IDC_BUTTON5, strSz);
	}
	else	if (theApp.m_LightCtrol.IsConect())
	{
		if (nSts != 0x03) {
			theApp.AddedProcessMsg(LOG_WARN, _T("请勿频繁操作"));
			return;
		}
		if (strSz.Find(_T("开")) == -1)
		{
			nSts = 1;
			strSz = _T("一键开");
		}
		else
		{
			nSts = 0;

			strSz = _T("一键关");
		}
		thread x([&]() {
			BYTE nn(0);
			for (auto& p : theApp.m_cParam.vLightValue)
			{
				nn = p.second * 2.55;
				theApp.m_LightCtrol.Command(nSts, p.first, nn);
				Sleep(150);
			}
			nSts = 0x03;
			});
		x.detach();
		SetDlgItemText(IDC_BUTTON5, strSz);
	}
	else
	{
		theApp.AddedProcessMsg(LOG_WARN,_T("尚未成功连接光源控制"));
	}
}

void CDebugDlg::OnBnClickedButton6()
{
	if(theApp.m_nCurrentRunMode)
		return;
	if (theApp.m_bIsHikLoading)
	{
		CMyMessageBox dlg(_T("视觉方案尚未加载完成，请稍后..."), _T("重要提示"), MB_OK, 5);
		dlg.DoModal();
		return ;
	}
	theApp.StartSlaveThread(theApp.SLAVE_CAM_CALI,0);
}

void CDebugDlg::OnBnClickedButton7()
{
	if (!(theApp.m_nIsHomeEnd & 0x01) || theApp.m_bAutoThreadAlive)
		return;
	int nWp = 3;
	if (theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO] > (theApp.m_cParam.m_PrjCfg.dMidX[1] + 10))
		nWp = 1;
	else if (theApp.m_GgMotion.m_dAxisCurPos[X2_AXIS_NO] < (theApp.m_cParam.m_PrjCfg.dMidX[1] - 10))
		nWp = 0;
	else
	{
		theApp.AddedProcessMsg(LOG_INFO, _T("请将X2轴移动到指定工位区域"));
		return;
	}
	theApp.StartSlaveThread(theApp.SLAVE_TASK_TEST, (nWp << 8) | (theApp.CLEAN_PROCESSING_START + 1));

	theApp.AddedProcessMsg(LOG_DEBUG, _T("手动操作：执行擦拭喷嘴流程"));
}

void CDebugDlg::OnBnClickedButton8()
{
	UINT nResult(0);
}

void CDebugDlg::OnBnClickedButton9()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
}

void CDebugDlg::OnBnClickedButton10()
{
	UINT nResult(0);
}

void CDebugDlg::OnBnClickedButton11()
{
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();
}

void CDebugDlg::OnBnClickedButton12()
{
	UINT nResult(0);
}

void CDebugDlg::OnBnClickedButton13()
{
	// TODO:  在此添加控件通知处理程序代码
}

void CDebugDlg::OnBnClickedButton14()
{
	// TODO:  在此添加控件通知处理程序代码
}

void CDebugDlg::OnBnClickedButton15()
{
	// TODO:  在此添加控件通知处理程序代码
}

void CDebugDlg::OnBnClickedButtonCcdsetting()
{
	// TODO:  在此添加控件通知处理程序代码
	CSettingCCD dlg;
	dlg.DoModal();
}

void CDebugDlg::OnCbnSelchangeComboPos()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();

}

void CDebugDlg::OnCbnSelchangeComboStyle()
{
	// TODO: 在此添加控件通知处理程序代码
	CMainFrame* pFrame = (CMainFrame*)AfxGetMainWnd();

}


void CDebugDlg::OnEnChangeMfceditbrowse1()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CFormView::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。
	CString str;

	// TODO:  在此添加控件通知处理程序代码
}


void CDebugDlg::OnBnClickedButtonHik()
{
	// TODO: 在此添加控件通知处理程序代码
	OnBnClickedButtonCcdsetting();
}


void CDebugDlg::OnBnClickedCheckDemo2()
{
	// TODO: 在此添加控件通知处理程序代码

}


void CDebugDlg::OnCbnSelchangeCombo1()
{
	// TODO: 在此添加控件通知处理程序代码
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO1);
	BYTE n=pCombox->GetCurSel();
	auto&p = theApp.m_cParam.vLightValue.begin();
	if (n<101 && p != theApp.m_cParam.vLightValue.end())
	{
		p->second = n| (p->second & 0xf00);
		if (theApp.m_hHKLightCtrol)
		{
			MV_IO_LIGHT_PARAM stParam;
			memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
			stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
			stParam.nDurationTime = 0; //表示亮灯持续时间
			stParam.nLightState = 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
			stParam.nPortNumber = 1 << (p->first);
			stParam.nLightValue = n; //亮度值 0 -100
			MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);

		}
		else
		{
			n = n * 2.55;
			theApp.m_LightCtrol.Command(2, p->first, n);
		}
	}
}

void CDebugDlg::OnCbnSelchangeCombo2()
{
	// TODO: 在此添加控件通知处理程序代码
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO2);
	BYTE n = pCombox->GetCurSel();
	auto p = theApp.m_cParam.vLightValue.begin();
	if (n < 101 && p != theApp.m_cParam.vLightValue.end() && ++p != theApp.m_cParam.vLightValue.end())
	{
		p->second = n | (p->second&0xf00);
		if (theApp.m_hHKLightCtrol) {
			MV_IO_LIGHT_PARAM stParam;
			memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
			stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
			stParam.nDurationTime = 0; //表示亮灯持续时间
			stParam.nLightState = 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
			stParam.nPortNumber = 1 << (p->first);
			stParam.nLightValue = n; //亮度值 0 -100
			MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
		}
		else
		{
			n = n * 2.55;
			theApp.m_LightCtrol.Command(2, p->first, n);
		}
	}

}

void CDebugDlg::OnCbnSelchangeCombo3()
{
	// TODO: 在此添加控件通知处理程序代码
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO3);
	BYTE n = pCombox->GetCurSel();
	auto& p = theApp.m_cParam.vLightValue;
	if (n < 101 )
	{
		p[2] = n | (p[2] & 0xf00);
		if (theApp.m_hHKLightCtrol)
		{
			MV_IO_LIGHT_PARAM stParam;
			memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
			stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
			stParam.nDurationTime = 0; //表示亮灯持续时间
			stParam.nLightState = 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
			stParam.nPortNumber = 4;
			stParam.nLightValue = n; //亮度值 0 -100
			MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
		}
		else
		{
			n = n * 2.55;
			theApp.m_LightCtrol.Command(2, 2, n);
		}

	}
}

void CDebugDlg::OnCbnSelchangeCombo4()
{
	// TODO: 在此添加控件通知处理程序代码
	CString szNo;
	CComboBox* pCombox;
	pCombox = (CComboBox*)GetDlgItem(IDC_COMBO4);
	BYTE n = pCombox->GetCurSel();
	auto& p = theApp.m_cParam.vLightValue;
	if (n < 101 )
	{
		p[3] = n | (p[3] & 0xf00);
		if (theApp.m_hHKLightCtrol) {
			MV_IO_LIGHT_PARAM stParam;
			memset(&stParam, 0, sizeof(MV_IO_LIGHT_PARAM));
			stParam.nLightEdge = 1; //1表示上升沿  2表示下降沿
			stParam.nDurationTime = 0; //表示亮灯持续时间
			stParam.nLightState = 2; //1表示触发后亮(常灭) 2表示触发后灭(常亮)，
			stParam.nPortNumber = 8;
			stParam.nLightValue = n; //亮度值 0 -100
			MV_IO_SetLightParam(theApp.m_hHKLightCtrol, &stParam);
		}
		else
		{
			n = n * 2.55;
			theApp.m_LightCtrol.Command(2, 3, n);
		}

	}
}

void CDebugDlg::OnBnClickedMfccolorbutton(UINT idCtl)
{
	// TODO: 在此添加控件通知处理程序代码
	BYTE i = idCtl - IDC_MFCCOLORBUTTON1;
	if (i > 5)
		return;
	COLORREF color = m_btnIndictorColor[i].GetColor();
	if (color == -1)
	{
		switch (i)
		{
		case 0:
			color = (DarkGray);
			break;
		case 1:
			color = (AliceBlue);
			break;
		case 2:
			color = (YellowGreen);
			break;
		case 3:
			color = (SpringGreen);
			break;
		case 4:
			color = (OrangeRed);
			break;
		case 5:
			color = (DeepPink);
			break;
		}
		m_btnIndictorColor[i].SetColor(color);
	}
	theApp.m_cParam.cfg_RunColor[i] = color;
}

void CDebugDlg::OnBnClickedCheckClean()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData();
	int nMode = ((CButton*)GetDlgItem(IDC_CHECK_SENSOR))->GetCheck();
	if (!theApp.m_cParam.m_PrjCfg.bAutoCleanEx)
	{
		if (abs(theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[0][0] * theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[0][1] * theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[1][0] * theApp.m_cParam.m_PrjCfg.Pos_Data.dNozzlePolish[1][1]) < 1)
		{
			CMyMessageBox dlg(_T("稍后请设置喷嘴擦拭位置..."), _T("重要提示"), MB_OK, 5);
			dlg.DoModal();
		}
	}
	theApp.m_cParam.m_PrjCfg.bAutoCleanEx = nMode;
	SetDlgItemText(IDC_CHECK_SENSOR, (theApp.m_cParam.m_PrjCfg.bAutoCleanEx != 2) ? _T("自动擦拭喷嘴") : _T("擦拭喷嘴&出光"));
	theApp.m_bChangeSet = 1;
	CString str;
	str.Format(_T("自擦拭模式:%d"), theApp.m_cParam.m_PrjCfg.bAutoCleanEx);
	theApp.AddedProcessMsg(LOG_DEBUG, str);

}
