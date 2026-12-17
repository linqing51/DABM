#pragma once

class CLogHelper
{
	static UINT m_nTotal;
	static CString m_strCurCsvName;
	static CString m_strCsvPath;
	static CString m_strCsvHead;

	static BOOL m_bIsCsvExisted;

public:
	CLogHelper(void);
	~CLogHelper(void);
	static void SetInitTotal(UINT nCurrent);
	static CString SetCurrentName(CString strCurrentName = _T(""));
	static void WriteLog(LPCTSTR lpszLog);
	static void WriteLogEx(LPCTSTR lpszLog);
	static void SetCurCsvName(CString strCurrentName = _T(""));
	static void SetCsvHead(CString strCurrentName = _T(""));
	static void WriteCsv(LPCTSTR lpszLog);

private:
	static CString MakeFilePath(CString strCurrentName);
	static CString MakeLogMsg(LPCTSTR lpszLog);
	static BOOL CreateLocalDataStoragePath(CString strDir);
};

