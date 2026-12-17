// LogHelper.cpp : implementation file
//
#include "stdafx.h"
#include "LogHelper.h"
#include <mutex>

#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale>

CString CLogHelper::m_strCurCsvName = _T("生产数据.csv");
CString CLogHelper::m_strCsvPath = _T("");
CString CLogHelper::m_strCsvHead = _T("");
BOOL CLogHelper::m_bIsCsvExisted = FALSE;
UINT CLogHelper::m_nTotal = 0;


CLogHelper::CLogHelper(void)
{
}

CLogHelper::~CLogHelper(void)
{
}


void CLogHelper::WriteLog(LPCTSTR lpszLog)
{
	// 获取日志文件路径
	static std::mutex  i_mutex;
	CString strLogFilePath = _T("");
	std::lock_guard<std::mutex> _lock(i_mutex);

	strLogFilePath = SetCurrentName();
	// 判断日志文件是否存在，不存在则创建
	wchar_t* pwchLogFilePath = strLogFilePath.AllocSysString();
	errno_t err = 0;
	if ((err = _taccess_s(pwchLogFilePath, 0)) != 0)
	{
		CStdioFile file;

		if (file.Open(strLogFilePath, CStdioFile::modeCreate))
		{
			m_nTotal = 0;
			file.Close();
		}
	}
	// 向日志文件写入日志
	CStdioFile file;
	if (file.Open((LPCTSTR)strLogFilePath, CStdioFile::modeReadWrite | CStdioFile::shareDenyNone))
	{
		setlocale(LC_CTYPE, "chs"); // 设定区域
		char* old_locale = _strdup(setlocale(LC_CTYPE, NULL));
		CString strMsg;
		UINT num = 0;
		if (file.ReadString(strMsg))//读一行
		{
			strMsg.Delete(0, 3);
			num = _tstoi(strMsg);
		}
		m_nTotal = num ? num - 1 : 0;
		file.SeekToBegin();
		strMsg.Format(_T("总计：%10d\n"), ++m_nTotal);
		file.WriteString(strMsg);
		file.SeekToEnd();
		strMsg = MakeLogMsg(lpszLog);
		file.WriteString(strMsg);
		setlocale(LC_CTYPE, old_locale);
		free(old_locale); // 还原区域设定
		file.Close();
	}
}

void CLogHelper::WriteLogEx(LPCTSTR lpszLog)
{
	CString strMsg;
	strMsg = MakeLogMsg(lpszLog);
}

CString CLogHelper::MakeLogMsg(LPCTSTR lpszLog)
{
	SYSTEMTIME st = { 0 };
	GetLocalTime(&st); FILETIME SystemTimeAsFileTime;
	CString strMsg;
	strMsg.Format(_T("[%d-%02d-%02d %02d:%02d:%02d.%03d]"),st.wYear,st.wMonth,st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
	strMsg = strMsg + lpszLog + _T("\n");
	return strMsg;
}

CString CLogHelper::MakeFilePath(CString strCurrentName)
{
	// 获取当前进程路径
	CTime time = CTime::GetCurrentTime();
	TCHAR szFilePath[MAX_PATH];
	memset(szFilePath, 0, MAX_PATH);
	::GetModuleFileName(NULL, szFilePath, MAX_PATH);

	(_tcsrchr(szFilePath, _T('\\')))[1] = 0;// 删除文件名，只获得路径字符串
	CString strFilePath = szFilePath;
	strFilePath = strFilePath + _T("日志\\") + time.Format(_T("%m月%d日\\"));
	CreateLocalDataStoragePath(strFilePath);
	strFilePath += strCurrentName;
	return strFilePath;
}

void CLogHelper::SetInitTotal(UINT nCurrent)
{
	m_nTotal = nCurrent;
}

CString CLogHelper::SetCurrentName(CString strCurrentName)
{
	CString strLogFilePath;
	if (strCurrentName.IsEmpty())
	{
		CTime time = CTime::GetCurrentTime();
		strLogFilePath = MakeFilePath(time.Format(_T("%H时运行日志.log")));
	}else
		strLogFilePath = MakeFilePath(strCurrentName);
	return strLogFilePath;
}

void CLogHelper::SetCurCsvName(CString strCurrentName)
{
	if (strCurrentName.IsEmpty())
	{
		CTime time = CTime::GetCurrentTime();
		CString strMsg = time.Format(_T("%H时调试数据.Csv"));
		strCurrentName = strMsg;
	}
	if (strCurrentName.CompareNoCase(m_strCurCsvName))
	{
		m_strCurCsvName = strCurrentName;
		m_strCsvPath = MakeFilePath(strCurrentName);
	}
	CFileFind filefind;
	m_bIsCsvExisted = filefind.FindFile(m_strCsvPath);
	filefind.Close();
}

void CLogHelper::WriteCsv(LPCTSTR lpszCsv)
{
	CStdioFile file;
	if (m_strCsvPath.IsEmpty())
		SetCurCsvName();
	if (file.Open((LPCTSTR)m_strCsvPath, CStdioFile::modeNoTruncate | CStdioFile::modeReadWrite | CStdioFile::CFile::shareDenyNone | CStdioFile::modeCreate))
	{
		setlocale(LC_CTYPE, "chs"); // 设定区域
		char* old_locale = _strdup(setlocale(LC_CTYPE, NULL));
		CString strMsg;
		file.SeekToEnd();
		if (!m_bIsCsvExisted)
		{
			file.WriteString(m_strCsvHead);
		}
		file.WriteString(lpszCsv);
		setlocale(LC_CTYPE, old_locale);
		free(old_locale); // 还原区域设定
		file.Close();
	}

}

void CLogHelper::SetCsvHead(CString strCurrentName /*= _T("")*/)
{
	m_strCsvHead = strCurrentName;
}


BOOL CLogHelper::CreateLocalDataStoragePath(CString strDir)
{
	BOOL bSuccess(FALSE);
	//remove ending / if exists
	if (strDir.Right(1) == "\\")
		strDir = strDir.Left(strDir.GetLength() - 1);
	// base case . . .if directory exists
	if (GetFileAttributes(strDir) != INVALID_FILE_ATTRIBUTES)
		return TRUE;
	// recursive call, one less directory
	int nFound = strDir.ReverseFind('\\');
	if (CreateLocalDataStoragePath(strDir.Left(nFound)))
	{// actual work
		if (CreateDirectory(strDir, NULL))
			return TRUE;
	}
	return bSuccess;

}
