// PrjFileMng.cpp : 实现文件
//

#include "stdafx.h"
#include "DABM.h"
#include "PrjFileMng.h"
#include "afxdialogex.h"
#include "NameEditDlg.h"
#include "DABMDoc.h"
#include "MyMessageBox.h"

// CPrjFileMng 对话框

IMPLEMENT_DYNAMIC(CPrjFileMng, CDialogEx)

CPrjFileMng::CPrjFileMng(CWnd* pParent /*=NULL*/)
	: CDialogEx(CPrjFileMng::IDD, pParent)
{

}

CPrjFileMng::~CPrjFileMng()
{
}

void CPrjFileMng::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_PRJ, m_listPrj);

}


BEGIN_MESSAGE_MAP(CPrjFileMng, CDialogEx)
	ON_BN_CLICKED(IDOK, &CPrjFileMng::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CPrjFileMng::OnBnClickedButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_SAVE_AS, &CPrjFileMng::OnBnClickedButtonSaveAs)
	ON_BN_CLICKED(IDC_BUTTON_NEW, &CPrjFileMng::OnBnClickedButtonNew)
	ON_BN_CLICKED(IDC_BUTTON_LOAD, &CPrjFileMng::OnBnClickedButtonLoad)
	ON_BN_CLICKED(IDC_BUTTON_RENAME, &CPrjFileMng::OnBnClickedButtonRename)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CPrjFileMng::OnBnClickedButtonDelete)

	ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CPrjFileMng 消息处理程序


void CPrjFileMng::OnBnClickedOk()
{
	// TODO:  在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}


void CPrjFileMng::OnBnClickedButtonSave()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.m_bIsHikLoading)
	{
		AfxMessageBox(_T("当前加载中，不支持操作"));
		return;
	}
	CDABMDoc* pDoc = (CDABMDoc*)((CFrameWnd*)AfxGetMainWnd())->GetActiveDocument();
	pDoc->OnSaveDocument(theApp.m_cParam.DefaultProjectFolder + theApp.m_cParam.DefaultProjectName + _T(".mdata"));
	GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(FALSE);
	theApp.m_cParam.LoadParameter( FALSE);
	theApp.SaveHik();
	SetTimer(1, 500, NULL);
	theApp.m_bChangeSet = 0;
	CString str2;
	str2.Format(_T("手动保存%s成功"), (LPCTSTR)theApp.m_cParam.DefaultProjectName);
	theApp.AddedProcessMsg(LOG_TRACE, str2);
}

void CPrjFileMng::OnBnClickedButtonSaveAs()
{
	// TODO:  在此添加控件通知处理程序代码
	if (theApp.m_bIsHikLoading)
	{
		AfxMessageBox(_T("当前加载中，不支持操作"));
		return;
	}
	CString str=theApp.m_cParam.DefaultProjectName;
	CNameEditDlg dlg(str + _T("_副本"));
	if (IDOK == dlg.DoModal())
	{
		dlg.m_strName.MakeUpper();
		if (!theApp.m_cParam.PrjMng(str, dlg.m_strName))
		{
			AfxMessageBox(_T("创建文件失败"));
			return;
		}
		theApp.m_cParam.DefaultProjectName = dlg.m_strName;
		theApp.m_cParam.DefaultProjectFolder= theApp.m_cParam.m_szCurrentFolder + dlg.m_strName + _T("/");

		CDABMDoc* pDoc = (CDABMDoc*)((CFrameWnd*)AfxGetMainWnd())->GetActiveDocument();
		pDoc->OnSaveDocument(theApp.m_cParam.DefaultProjectFolder + dlg.m_strName + _T(".mdata"));
		GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_SAVE_AS)->EnableWindow(FALSE);
		theApp.m_cParam.LoadParameter( FALSE);
		theApp.SaveHik();
		SetTimer(1, 500, NULL);
		PostMessage(WM_USER_UPDATEUI);
		::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_USER_UPDATEUI, 1, 0);
		::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_USER_UPDATEUI, 0xe3, 0);
		theApp.m_bChangeSet = 0;
		CString str2;
		str2.Format(_T("%s手动另存%s成功"), (LPCTSTR)str, (LPCTSTR)theApp.m_cParam.DefaultProjectName);
		theApp.AddedProcessMsg(LOG_TRACE, str2);
	}
}

//备份或新建文件
void CPrjFileMng::OnBnClickedButtonNew()
{
	// TODO:  在此添加控件通知处理程序代码
	CTime time = CTime::GetCurrentTime();
	CString str;
	m_listPrj.GetText(m_listPrj.GetCurSel(),str);
	
	CNameEditDlg dlg(str+time.Format(_T("_NEW_BK_%Y%m%d%H%M%S")));
	if (IDOK==dlg.DoModal())
	{
		CString str2;
		str2.Format(_T("创建%s"), (LPCTSTR)str);
		dlg.m_strName.MakeUpper();
		if(!theApp.m_cParam.PrjMng(str, dlg.m_strName))
		{
			str2 += _T("失败!");
			AfxMessageBox(str2);
		}
		else
			str2 += _T("成功");
		theApp.AddedProcessMsg(LOG_TRACE, str2);
		PostMessage(WM_USER_UPDATEUI);
	}
}

void CPrjFileMng::OnBnClickedButtonLoad()
{
	// TODO:  在此添加控件通知处理程序代码
	BOOL bUpdate(FALSE);
	CString str;
	m_listPrj.GetText(m_listPrj.GetCurSel(), str);
	if (str != theApp.m_cParam.DefaultProjectName)
		bUpdate = TRUE;
	GetDlgItem(IDC_BUTTON_LOAD)->EnableWindow(FALSE);
	if (theApp.LoadPrj(str))
	{
		if (bUpdate){
			PostMessage(WM_USER_UPDATEUI);
			CMyMessageBox dlg(_T("是否设为默认启动方案？\n选择是将自动执行一次保存配置文件的操作。"), _T("重要提示"), MB_YESNO, theApp.m_cParam.nAutoCloseBox);
			bUpdate = dlg.DoModal();
			CString str2;
			str2.Format(_T("%s手动加载%s成功,%d"),(LPCTSTR)str, (LPCTSTR)theApp.m_cParam.DefaultProjectName, bUpdate);
			theApp.AddedProcessMsg(LOG_TRACE,str2);
			if ( bUpdate== IDYES)
				theApp.m_cParam.LoadParameter(FALSE);
		}
	}
	SetTimer(2, 500, NULL);
	return;
}


void CPrjFileMng::OnBnClickedButtonRename()
{
	// TODO:  在此添加控件通知处理程序代码
	BOOL bUpdate(FALSE);
	CString str;
	if (theApp.m_bIsHikLoading)
	{
		AfxMessageBox(_T("当前加载中，不支持操作"));
		return;
	}
	m_listPrj.GetText(m_listPrj.GetCurSel(),str);
	if (str.Find(_T("默认方案"))!=-1)
	{
		AfxMessageBox(_T("保留方案不允许改名"));
		return;
	}
	if (str == theApp.m_cParam.DefaultProjectName)
		bUpdate = TRUE;
	CNameEditDlg dlg(str);
	if (IDOK == dlg.DoModal())
	{
		dlg.m_strName.MakeUpper();
		if (!theApp.m_cParam.PrjMng(str, dlg.m_strName, 1))
		{
			AfxMessageBox(_T("重命名失败"));
			return;
		}
		if(bUpdate){
			::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_USER_UPDATEUI, 1, 0);
			::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_USER_UPDATEUI, 0xe3, 0);
		}
		CString str2;
		str2.Format(_T("%s重命名%s成功,%d"), (LPCTSTR)str, (LPCTSTR)dlg.m_strName, bUpdate);
		theApp.AddedProcessMsg(LOG_TRACE, str2);
		PostMessage(WM_USER_UPDATEUI);
	}
}

void CPrjFileMng::OnBnClickedButtonDelete()
{
	// TODO:  在此添加控件通知处理程序代码
	CString str;
	m_listPrj.GetText(m_listPrj.GetCurSel(), str);
	if (theApp.m_bIsHikLoading)
	{
		AfxMessageBox(_T("当前加载中，不支持操作"));
		return;
	}
	if (str == theApp.m_cParam.DefaultProjectName || (str.Find(_T("默认方案")) != -1))
	{
		AfxMessageBox(_T("当前和保留方案不允许删除"));
		return;
	}
	if (IDYES == MessageBox(_T("确认删除方案文件？"), _T("提示"), MB_YESNO))	{
		CString str2;
		str2.Format(_T("删除%s"), (LPCTSTR)str);
		if (!theApp.m_cParam.PrjMng(str, NULL, 2))
		{
			str2 += _T("失败");
			AfxMessageBox(str2);
		}
		else
			str2+=_T("成功");
		theApp.AddedProcessMsg(LOG_TRACE, str2);
		PostMessage(WM_USER_UPDATEUI);
	}
}


BOOL CPrjFileMng::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString str;
	// TODO:  在此添加额外的初始化
	PostMessage(WM_USER_UPDATEUI);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常:  OCX 属性页应返回 FALSE
}


void CPrjFileMng::OnTimer(UINT_PTR nIDEvent)
{
	// TODO:  在此添加消息处理程序代码和/或调用默认值
	switch (nIDEvent)
	{
	case 1:
		GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_SAVE_AS)->EnableWindow(TRUE);
		KillTimer(nIDEvent);
		break;
	case 2:
		if (!theApp.m_bIsHikLoading)
		{
			GetDlgItem(IDC_BUTTON_LOAD)->EnableWindow(TRUE);
			KillTimer(nIDEvent);
		}
		break;
	}

	CDialogEx::OnTimer(nIDEvent);
}

LRESULT CPrjFileMng::OnUpdateDlg(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	CString str;
	switch (wParam)
	{
	case 0:
		m_listPrj.ResetContent();
		for (int i = 0; i < theApp.m_cParam.m_cListPrjName.GetCount(); i++)
		{
			str = theApp.m_cParam.m_cListPrjName.GetAt(theApp.m_cParam.m_cListPrjName.FindIndex(i));
			int nItem = m_listPrj.AddString(str);
			if ((nItem != CB_ERR) && (nItem != CB_ERRSPACE) && (str == theApp.m_cParam.DefaultProjectName))
			{
				m_listPrj.SetCurSel(nItem);
			}
		}
		SetDlgItemText(IDC_STATIC_PRJ, theApp.m_cParam.DefaultProjectName);
		break;
	}
	return 0;
}
