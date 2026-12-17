// CMachineParam.cpp: implementation of the CProjectParam class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MachineParam.h"
#include <shellapi.h>
#include "Common.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

static BOOL FlushFilePath(const CString& filePath)
{
	HANDLE hFile = ::CreateFileW(filePath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;
	BOOL ok = ::FlushFileBuffers(hFile);
	::CloseHandle(hFile);
	return ok;
}

// 确保目录存在，如果不存在则创建 / Ensure directory exists, create if missing
static BOOL EnsureDirectoryExists(const CString& dirPath)
{
	if (dirPath.IsEmpty()) return FALSE;
	if (::CreateDirectoryW(dirPath, nullptr))
		return TRUE;
	DWORD gle = ::GetLastError();
	return (gle == ERROR_ALREADY_EXISTS);
}

// 同步文件复制（复制后尽力刷新） / Synchronous file copy with flush attempt
static BOOL CopyFileSync(const CString& srcPath, const CString& dstPath)
{
	if (!::CopyFileW(srcPath, dstPath, FALSE))
		return FALSE;
	FlushFilePath(dstPath); // Best-effort flush
	return TRUE;
}

// 递归复制目录内容 / Recursively copy directory contents
static BOOL CopyDirectoryRecursive(const CString& srcDir, const CString& dstDir)
{
	if (srcDir.IsEmpty() || dstDir.IsEmpty()) return FALSE;

	CString src = srcDir; if (src.Right(1) != _T("\\")) src += _T("\\");
	CString dst = dstDir; if (dst.Right(1) != _T("\\")) dst += _T("\\");

	if (!EnsureDirectoryExists(dst))
		return FALSE;

	WIN32_FIND_DATAW ffd{};
	HANDLE hFind = ::FindFirstFileW(src + L"*.*", &ffd);
	if (hFind == INVALID_HANDLE_VALUE)
		return FALSE; // 源目录不可枚举 / Source directory not enumerable

	BOOL result = TRUE;
	do {
		if (wcscmp(ffd.cFileName, L".") == 0 || wcscmp(ffd.cFileName, L"..") == 0)
			continue;

		CString srcItem = src + ffd.cFileName;
		CString dstItem = dst + ffd.cFileName;

		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (!EnsureDirectoryExists(dstItem)) { result = FALSE; break; }
			if (!CopyDirectoryRecursive(srcItem, dstItem)) { result = FALSE; break; }
		}
		else
		{
			if (!CopyFileSync(srcItem, dstItem)) { result = FALSE; break; }
		}
	} while (::FindNextFileW(hFind, &ffd));

	::FindClose(hFind);
	return result;
}

// 同步递归删除目录 / Synchronous recursive directory deletion
static BOOL DeleteDirectoryRecursive(const CString& dirPath)
{
	if (dirPath.IsEmpty()) return FALSE;

	CString dir = dirPath;
	if (dir.Right(1) != _T("\\")) dir += _T("\\");

	WIN32_FIND_DATAW ffd{};
	HANDLE hFind = ::FindFirstFileW(dir + L"*.*", &ffd);
	if (hFind == INVALID_HANDLE_VALUE)
	{
		// 不存在则视为成功；不可访问则失败/ If not exist, treat as success; if inaccessible, fail
		DWORD attr = ::GetFileAttributesW(dirPath);
		if (attr == INVALID_FILE_ATTRIBUTES && ::GetLastError() == ERROR_FILE_NOT_FOUND)
			return TRUE;
		return FALSE;
	}

	BOOL result = TRUE;
	do {
		if (wcscmp(ffd.cFileName, L".") == 0 || wcscmp(ffd.cFileName, L"..") == 0) continue;
		CString itemPath = dir + ffd.cFileName;
		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (!DeleteDirectoryRecursive(itemPath)) { result = FALSE; break; }
		}
		else
		{
			::SetFileAttributesW(itemPath, FILE_ATTRIBUTE_NORMAL);
			if (!::DeleteFileW(itemPath)) { result = FALSE; break; }
		}
	} while (::FindNextFileW(hFind, &ffd));
	::FindClose(hFind);

	::SetFileAttributesW(dirPath, FILE_ATTRIBUTE_NORMAL);
	if (!::RemoveDirectoryW(dirPath))
		result = FALSE;

	return result;
}
// 原子XML保存辅助函数：先写临时文件，验证后原子替换 / Atomic XML save helper: write temp file, validate then atomic replace
BOOL CMachineParam::SaveDocumentAtomic(const pugi::xml_document& doc, const CString& finalPath,
	const TCHAR* indent = _T("\t"),
	unsigned int flags = pugi::format_indent | pugi::format_no_empty_element_tags)
{
	// 生成临时和备份文件路径 / Generate temp and backup paths
	CString tempPath = finalPath + _T(".tmp");
	CString backupPath = m_szCurrentFolder + _T("xml.bk");

	// 1) 保存到临时文件 / Save to temporary file first
	if (!doc.save_file(tempPath, indent, flags))
	{
		::DeleteFileW(tempPath); // 清理失败文件 / Clean up on failure
		return FALSE;
	}

	// 2) 刷新临时文件到磁盘 / Flush temporary file to disk
	FlushFilePath(tempPath);

	// 3) 通过重新解析验证文件有效性 / Validate by reloading the file
	pugi::xml_document testDoc;
	pugi::xml_parse_result testResult = testDoc.load_file(tempPath, pugi::parse_default | pugi::parse_declaration | pugi::parse_comments, pugi::encoding_auto);
	if (testResult.status != pugi::status_ok)
	{
		::DeleteFileW(tempPath);
		return FALSE;
	}

	// 4) 备份原文件（若存在）/ Backup original file if exists
	if (::GetFileAttributesW(finalPath) != INVALID_FILE_ATTRIBUTES)
	{
		::DeleteFileW(backupPath);
		if (!::MoveFileW(finalPath, backupPath))
		{
			::DeleteFileW(tempPath);
			return FALSE;
		}
	}

	// 5) 原子替换：将临时文件重命名为最终文件 / Atomic replace via rename
	if (!::MoveFileW(tempPath, finalPath))
	{
		// 恢复备份并清理 / Restore backup if rename fails
		if (::GetFileAttributesW(backupPath) != INVALID_FILE_ATTRIBUTES)
		{
			::MoveFileW(backupPath, finalPath);
		}
		::DeleteFileW(tempPath);
		return FALSE;
	}

	// 6) 刷新最终文件并删除备份 / Flush final file and remove backup
	FlushFilePath(finalPath);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMachineParam::CMachineParam()
{
	GetCurrentPath();
	int i(0);

	nEnableSafetyDev = 0;
	nDemoMode = 0;
	for (i = 0; i < 4; ++i)
	{
		HOME_VEL[i] = 20;
		HOME_ACC[i] = 200;
		if (i < 2)
		{
			Run_VEL[i] = 20;
			Run_ACC[i] = 100;
			dSoftLimit[0][i] = i * 500 - 250;
			dSoftLimit[1][i] = dSoftLimit[0][i];
			dSoftLimit[2][i] = dSoftLimit[0][i];
			dSoftLimit[3][i] = dSoftLimit[0][i];
			dSoftLimit[4][i] = i * 100 - 50;
			dSoftLimit[5][i] = dSoftLimit[4][i];
		}
	}
	In_ExtStart[0] = 2;
	In_ExtStart[1] = 3;
	Ou_ZBreaker[0] = 0;
	Ou_ZBreaker[1] = 1;
	Run_VEL[2] = 5;
	Run_ACC[2] = 50;
	SingleAx_VEL[1] = 255;
	SingleAx_ACC[1] = 2550;
	SingleAx_VEL[2] = 255;
	SingleAx_ACC[2] = 2550;
	nValLow = 6500;
	nPPU = 1000;
	rPPU = 1000;
	nFilesKeepDays = 0;
	nCrossSize = 50;
	nlQuantity[0] = 0;
	nlQuantity[1] = 0;
	nVersion = 0;
	nDefaultFontSize = 0;
	DefaultProjectName = _T("默认方案");
	nPrjNum = 0;
	nModifyRecord = 1;
	nCleanTime = 50;
	fCleanRang[0] = 15;
	fCleanRang[1] = 15;
	nPlatformAutoRzero = 0;
	nCrdWaitDone = 5;
	nVisionFailedDropOutMode = 0;
	GetCurrentPath();
	DefaultProjectFolder = m_szCurrentFolder + _T("默认方案\\");
	CreatePrjFolders(_T("默认方案"));
	m_szCurrentSol=DefaultProjectFolder + DefaultProjectName + _T(".sol");
// 	m_cListPrjName.RemoveAll();
	FindPrjFolders();
	InitializePrjParam();
	InitializeCaliParam();
	CString name_str = _T("cam0");
	m_UseCamera[name_str].nExposure = 5500;
	m_UseCamera[name_str].nMirror = 0;
	m_UseCamera[name_str].nFps = 60;
	m_UseCamera[name_str].nCameraID = 0xff;
	m_UseCamera[name_str].nIndex = 0xff;
	m_UseCamera[name_str].bAutoExp = 0;

	vLightValue[0] = 10;
	vLightValue[1] = 10;

	fLaserMaxPower = 300.f;
	fLaserMaxVolt = 10.f;
	fLaserMaxCurrent = 10.f;
	mapInputName.InsertAt(0, _T("未定义"), 16);
	mapOutputName.InsertAt(0, _T("未定义"), 16);

	mapInputName.SetAt(0, _T("安全连锁"));
	mapInputName.SetAt(1, _T("安全光幕"));
	mapInputName.SetAt(2, _T("氮气阀"));
	mapInputName.SetAt(3, _T("红色按键"));
	mapInputName.SetAt(4, _T("绿色按键1"));
	mapInputName.SetAt(5, _T("激光器故障"));
	mapInputName.SetAt(6, _T("激光器就绪"));
	mapInputName.SetAt(7, _T("绿色按键2"));
	mapInputName.SetAt(8, _T("未定义"));
	mapInputName.SetAt(9, _T("未定义"));
	mapInputName.SetAt(10, _T("未定义"));
	mapInputName.SetAt(11, _T("未定义"));
	mapInputName.SetAt(12, _T("未定义"));
	mapInputName.SetAt(13, _T("未定义"));
	mapInputName.SetAt(14, _T("未定义"));
	mapInputName.SetAt(15, _T("未定义"));
	
	mapOutputName.SetAt(0, _T("Z1轴刹车"));
	mapOutputName.SetAt(1, _T("Z2轴刹车"));
	mapOutputName.SetAt(2, _T("氮气电磁阀"));
	mapOutputName.SetAt(3, _T("灯塔红色"));
	vEnableUseIO[3] = mapOutputName[3];
	mapOutputName.SetAt(4, _T("灯塔黄色"));
	vEnableUseIO[4] = mapOutputName[4];
	mapOutputName.SetAt(5, _T("灯塔绿色"));
	vEnableUseIO[5] = mapOutputName[5];
	mapOutputName.SetAt(6, _T("灯塔蜂鸣"));
	vEnableUseIO[6] = mapOutputName[6];
	mapOutputName.SetAt(7, _T("激光器红光"));
	mapOutputName.SetAt(8, _T("激光器急停"));
	mapOutputName.SetAt(9, _T("激光器使能"));
	mapOutputName.SetAt(10, _T("激光器出光"));
	mapOutputName.SetAt(11, _T("激光器复位"));
	mapOutputName.SetAt(12, _T("未定义"));
	mapOutputName.SetAt(13, _T("未定义"));
	mapOutputName.SetAt(14, _T("未定义"));
	mapOutputName.SetAt(15, _T("未定义"));
	vEnableUseIO[15] = mapOutputName[15];
}

CMachineParam::~CMachineParam()
{
	vMark.clear();
	ZeroMemory(&m_PrjCfg, sizeof(m_PrjCfg));

}

void CMachineParam::InitializePrjParam()
{
	UINT i(0);
	ZeroMemory(&m_BaseCfg, sizeof(AppCfg));
	ZeroMemory(&m_PrjCfg, sizeof(m_PrjCfg));
	ZeroMemory(&In_Cylinder, sizeof(In_Cylinder));
	ZeroMemory(&Ou_Cylinder, sizeof(Ou_Cylinder));
	ZeroMemory(&In_SafetyBackGate, sizeof(In_SafetyBackGate));
	//X_Y_Axis	
	m_BaseCfg.nModeSupport = 0xff0f;
	m_PrjCfg.Magic[0] = 12345678;
	m_PrjCfg.Magic[1] = 87654321;
	m_PrjCfg.bFixedPosMode = 1;
	m_PrjCfg.uGridCol = 4;
	m_PrjCfg.szGridCell.cx = 10;
	m_PrjCfg.szGridCell.cy = 5;
	m_PrjCfg.nSupplyN2 = 500;

	SprayBallDataPackage sdp;
	ZeroMemory(&sdp, sizeof(SprayBallDataPackage));
	sdp.nPressureVolt = 1500;
	sdp.nPressure[0] = 1000;
	sdp.nPressure[1] = 2000;
	vSprayChanel.assign(MAX_SPRAYPARAM,sdp);
	Obj_Cfg Cfg;
	ZeroMemory(&Cfg,sizeof(BASE_OBJ_CFG));
	Cfg.nType = 2;
	Cfg.nPenWidth = 0;
	Cfg.color = DarkRed;
	_tcsncpy_s(Cfg.name, _countof(Cfg.name), _T("喷嘴仰视图"), _TRUNCATE);
	Cfg.obj.rect = { 320,240,450,350 };
	Cfg.SetFlag(CFlags::FlagUpdate);
	vMark.insert(pair<UINT, Obj_Cfg>(0, Cfg));
	Cfg.nType = 9;
	Cfg.obj.rotatedRect.rc_center.x = 640;
	Cfg.obj.rotatedRect.rc_center.y = 480;
	Cfg.obj.rotatedRect.rc_size.cx = 200;
	Cfg.obj.rotatedRect.rc_size.cy = 100;
	Cfg.SetFlag(CFlags::FlagNoLabel);
	_tcsncpy_s(Cfg.name, _countof(Cfg.name), _T("图像中心"), _TRUNCATE);
	vMark.insert(pair<UINT, Obj_Cfg>(0x0100, Cfg));
	cfg_RunColor[0] = DarkGray;
	cfg_RunColor[1] = AliceBlue;
	cfg_RunColor[2] = YellowGreen;
	cfg_RunColor[3] = (SpringGreen);
	cfg_RunColor[4] = (OrangeRed);
	cfg_RunColor[5] = (DeepPink);
}

void CMachineParam::InitializeCaliParam()
{
	vClibration.vActionPoint.resize(9);
	auto&c = vClibration.vActionPoint;
	c[0].EndPoint[0] = -1.5;//1
	c[0].EndPoint[1] = -1.5;

	c[1].EndPoint[0] = 1.5;//2
	c[1].EndPoint[1] = 0;

	c[2].EndPoint[0] = 1.5;//3
	c[2].EndPoint[1] = 0;

	c[3].EndPoint[0] = 0;//4
	c[3].EndPoint[1] = 1.5;

	c[4].EndPoint[0] = -1.50;//5
	c[4].EndPoint[1] = 0;

	c[5].EndPoint[0] = -1.5;//6
	c[5].EndPoint[1] = 0;

	c[6].EndPoint[0] = 0;//7
	c[6].EndPoint[1] = 1.5;

	c[7].EndPoint[0] = 1.5;//8
	c[7].EndPoint[1] = 0;

	c[8].EndPoint[0] = 1.5;//9
	c[8].EndPoint[1] = 0;
}

BOOL CMachineParam::IsFileExisted(LPCWSTR lpszFileName)
{
	BOOL bFinded = FALSE;
	CFileFind filefind;
	bFinded = filefind.FindFile(lpszFileName);
	filefind.Close();
	return bFinded;
}

BOOL CMachineParam::IsFileExisted(LPCSTR lpszFileName)
{
	BOOL bFinded = FALSE;
	CFileFind filefind;
	CString str ;
	str = lpszFileName;
	bFinded = filefind.FindFile(str);
	filefind.Close();
	return bFinded;
}

BOOL CMachineParam::GetCurrentPath(void)
{
	TCHAR path_buffer[_MAX_PATH];
	TCHAR drive[_MAX_DRIVE];
	TCHAR dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME];
	TCHAR ext[_MAX_EXT];
	if (GetModuleFileName(NULL, path_buffer, _MAX_PATH) == 0)
		return FALSE;
	_tsplitpath_s(path_buffer, drive, dir, fname, ext);
	m_szCurrentFolder.Format(_T("%s%s"), drive, dir);
	return TRUE;
}

BOOL CMachineParam::CreateLocalDataStoragePath(CString strDir)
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

BOOL CMachineParam::LoadParameter(BOOL bLoadSave)
{
	BOOL bSuccess(FALSE);
	CString	pFileName = m_szCurrentFolder + _T("配置文件.xml");//
	CString str;
	LoadCfgData(bLoadSave);
	LoadCleanData(bLoadSave);

	//读取基本配置参数
	bSuccess = LoadXmlParameter(pFileName, bLoadSave);
	return bSuccess;
}

BOOL CMachineParam::CreatePrjFolders(LPCTSTR lpPrjName)
{
	CString FolderPathName;
	FolderPathName.Format(_T("%s%s\\"), m_szCurrentFolder, lpPrjName);
// 	CreateLocalDataStoragePath(FolderPathName + _T("NG"));
// 	CreateLocalDataStoragePath(FolderPathName + _T("记录"));
	if (CreateLocalDataStoragePath(FolderPathName + _T("Images/")))
		CreateLocalDataStoragePath(FolderPathName + _T("Templates/"));
	else
		return FALSE;
	return TRUE;

}

void CMachineParam::FindPrjFolders()
{
	CFileFind tempFind;
	CString strTmp;
	BOOL bFound;
	CStringList Num_list;
	bFound = tempFind.FindFile(m_szCurrentFolder + _T("*.*")); // 
	while (bFound)
	{
		bFound = tempFind.FindNextFile();
		//到下一个文件
		if (tempFind.IsDots()) continue;
		if (tempFind.IsSystem()) continue;
		if (tempFind.IsDirectory())
		{
			CString Foldername = tempFind.GetFileName();
			Foldername.MakeUpper();
			strTmp.Format(_T("%s%s\\*.prj"), m_szCurrentFolder, Foldername);
			if (IsFileExisted(strTmp))
			{
				if (m_cListPrjName.IsEmpty()||m_cListPrjName.Find(Foldername) == NULL){
					m_cListPrjName.AddTail(Foldername);
				}
			}
		}
	}
	tempFind.Close();
	return;
}

BOOL CMachineParam::CreateNewPrj(LPCTSTR lpPrjName)
{
	BOOL bSuccess(FALSE);
	if (m_cListPrjName.Find(CString(lpPrjName)) == NULL)
	{
		if (!CreatePrjFolders(lpPrjName))
			return FALSE;
		m_cListPrjName.AddTail(CString(lpPrjName));
		bSuccess = LoadPrjData(lpPrjName, FALSE);
	}
	return bSuccess;

}

BOOL CMachineParam::PrjFilesOP(CString lpPrjName, CString lpNewPrjName, BYTE nMode)
{
	CString opName;
	BOOL ok = FALSE;
	
	switch (nMode)
	{
	case 0://执行文件夹复制操作;
		opName = _T("执行文件夹复制操作");
		ok = CopyDirectoryRecursive(lpPrjName, lpNewPrjName);
		break;
	case 4://执行文件复制操作;
		opName = _T("执行文件复制操作");
		ok = CopyFileSync(lpPrjName, lpNewPrjName);
		break;
	case 1://重命名
		opName = _T("执行文件重命名操作");
		ok = ::MoveFileExW(lpPrjName, lpNewPrjName, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED | MOVEFILE_WRITE_THROUGH);

		break;
	case 2://此标志使删除文件备份到Windows回收站 
	{
		opName = _T("执行文件/目录删除操作");
		DWORD attr = ::GetFileAttributesW(lpPrjName);
		if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY))
		{
			// 递归删除目录 / Recursive directory deletion
			ok = DeleteDirectoryRecursive(lpPrjName);
		}
		else
		{
			::SetFileAttributesW(lpPrjName, FILE_ATTRIBUTE_NORMAL);
			ok = ::DeleteFileW(lpPrjName);
			if (!ok && ::GetLastError() == ERROR_FILE_NOT_FOUND)
				ok = TRUE; // 目标不存在视为成功/ Treat missing as success
		}
		break;
	}
	case 3:
		opName = _T("执行文件移动操作");
		ok = ::MoveFileExW(lpPrjName, lpNewPrjName, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
		break;
	default:
		return FALSE;
	}
	if (!ok)
	{
		DWORD gle = ::GetLastError();
		CString msg;
		msg.Format(_T("%s出错，错误码%lu"), (LPCTSTR)opName, gle);
		AfxMessageBox(msg);
		return FALSE;
	}
	return TRUE;
}

BOOL CMachineParam::PrjMng(LPCTSTR lpPrjName, LPCTSTR lpNewPrjName, BOOL nMode)
{
	BOOL bSuccess(FALSE);
	CString FolderPathOld;
	CString FolderPathNew;
	CString PathNew;
	POSITION pos = m_cListPrjName.Find(CString(lpPrjName));
	FolderPathOld.Format(_T("%s%s\\"), m_szCurrentFolder, lpPrjName);

	if (nMode == 2)
	{
		if (pos != NULL&&PrjFilesOP(FolderPathOld, _T(""), 2))
		{
			m_cListPrjName.RemoveAt(pos);
			bSuccess = TRUE;
		}
		return bSuccess;
	}
	FolderPathNew.Format(_T("%s%s\\"), m_szCurrentFolder, lpNewPrjName);

	if (pos != NULL && m_cListPrjName.Find(CString(lpNewPrjName)) == NULL)
	{
		if (PrjFilesOP(FolderPathOld, FolderPathNew, nMode))
		{
			FolderPathOld.Format(_T("%s%s.mdata"), FolderPathNew, lpPrjName);
			PathNew.Format(_T("%s%s.mdata"), FolderPathNew, lpNewPrjName);
			if (PrjFilesOP(FolderPathOld, PathNew, 1))
			{
				FolderPathOld.Format(_T("%s%s.prj"), FolderPathNew, lpPrjName);
				PathNew.Format(_T("%s%s.prj"), FolderPathNew, lpNewPrjName);
				if (PrjFilesOP(FolderPathOld, PathNew, 1))
				{
					FolderPathOld.Format(_T("%s%s.sol"), FolderPathNew, lpPrjName);
					PathNew.Format(_T("%s%s.sol"), FolderPathNew, lpNewPrjName);
					if (IsFileExisted(FolderPathOld))
					{
						if (PrjFilesOP(FolderPathOld, PathNew, 1))
							bSuccess = TRUE;
						else
							AfxMessageBox(_T("失败：重命名sol"));
					}
					else
						AfxMessageBox(_T("失败：没有视觉方案文件.sol"));
				}
				else
					AfxMessageBox(_T("失败：重命名prj"));
			}
			else
				AfxMessageBox(_T("失败：重命名mdata"));
		}else
			AfxMessageBox(_T("失败：复制到新文件夹")+ FolderPathNew);

		if (bSuccess)
		{
			if (nMode)
			{
				m_cListPrjName.RemoveAt(pos);
				FolderPathOld = lpPrjName;
				if (FolderPathOld == DefaultProjectName)
				{
					DefaultProjectName = lpNewPrjName;
					DefaultProjectFolder = m_szCurrentFolder + DefaultProjectName + _T("/");
				}
			}
			m_cListPrjName.AddTail(CString(lpNewPrjName));
		}
	}
	return bSuccess;
}

BOOL CMachineParam::LoadPrjData(LPCTSTR lpszFileName, BOOL bIn_Out /*= TRUE*/)
{
	UINT i(0),j(0);
	UINT num(0);
	CFile file;
	CFileException fileEx;
	CString str;
	CString FilePathName;
	BOOL berrorfile(FALSE);
	if (lpszFileName == NULL)
		lpszFileName = DefaultProjectName;

	str.Format(_T("%s%s\\"), m_szCurrentFolder, lpszFileName);
	CreateLocalDataStoragePath(str);
	FilePathName.Format(_T("%s%s.prj"), str, lpszFileName);
	if (bIn_Out)//
	{
		BOOL bExisted = IsFileExisted(FilePathName);
		if (!bExisted)
			return LoadPrjData(lpszFileName,FALSE);

		if (!file.Open(FilePathName, CFile::modeRead, &fileEx))
			return FALSE;
		file.Read(reinterpret_cast<TCHAR*>(&m_PrjCfg), sizeof(m_PrjCfg));
		if (!m_PrjCfg.uGridCol)
			m_PrjCfg.uGridCol = 4;
		if (m_PrjCfg.szGridCell.cx<1)
			m_PrjCfg.szGridCell.cx = 10;

		if (m_PrjCfg.szGridCell.cy<1)
			m_PrjCfg.szGridCell.cy = 5;
		for (auto& f:m_PrjCfg.fClimbHeight)
		{
			if (f < ZERO_FL)
				f = abs(f);
		}
		if (!m_PrjCfg.bFixedN2Mode)
			m_PrjCfg.nSupplyN2 = nSupplyN2;
		file.Read(&num, sizeof(num));
		if (num)
		{
			vSprayChanel.resize(num);
			switch (m_PrjCfg.nVersion)
			{
			case 1:
			case 2:
			case 3:
			case 4:
				file.Read(vSprayChanel.data(), num * sizeof(SprayBallDataPackage));
				break;
			default:
				for (auto&s: vSprayChanel)
				{
					file.Read(&s, sizeof(SprayBallDataPackage_V1));
					s.nPressureExt = s.nPressure[1];
				}
				break;
			}
		}
		else	
			berrorfile = 2;
		if (num<MAX_SPRAYPARAM)
			vSprayChanel.resize(MAX_SPRAYPARAM);
		num = 0;
		file.Read(&num, sizeof(num));
		Obj_Cfg ob;
		for (i = 0; i < num; i++)
		{
			file.Read(&ob, sizeof(BASE_OBJ_CFG));
			j = 0;
			file.Read(&j, sizeof(j));
			ob.vContour.resize(j);
			file.Read(ob.vContour.data(), j * sizeof(POINT));
			j = 0;
			file.Read(&j, sizeof(j));
			vMark[j] =ob;
		}
		for (i = 0; i < 2; i++)
		{
			//任务点
			vTaskPoint[i].nCount = 0;
			file.Read(&vTaskPoint[i].nCount, sizeof(num));
			vTaskPoint[i].vTaskList.resize(vTaskPoint[i].nCount);
			for (auto&v: vTaskPoint[i].vTaskList)
			{
				file.Read(&v, sizeof(_TaskNode));
				if (v.nRunSts)
					v.nRunSts = 1;
				//动作
				file.Read(&v.cAction.nCount, sizeof(j));
				file.Read(&v.cAction.nOverTime, sizeof(j));
				v.cAction.vAction.resize(v.cAction.nCount);
				for (auto&va : v.cAction.vAction)
				{
					file.Read(&va, sizeof(_ProcessAction_NODE));
					j = 0;
					file.Read(&j, sizeof(j));
					va.vActionPoint.resize(j);
					file.Read(va.vActionPoint.data(), j*sizeof(TrackPoint));
					if (m_PrjCfg.nVersion > 2)
					{
						j = 0;
						file.Read(&j, sizeof(j));
						va.vExtParam.resize(j);
						file.Read(va.vExtParam.data(), j * sizeof(int));
					}
				}
				if (m_PrjCfg.nVersion > 1)
				{
					//前置动作
					file.Read(&v.cPreAction.nCount, sizeof(j));
					file.Read(&v.cPreAction.nOverTime, sizeof(j));
					v.cPreAction.vAction.resize(v.cPreAction.nCount);
					for (auto& va : v.cPreAction.vAction)
					{
						file.Read(&va, sizeof(_ProcessAction_NODE));
						j = 0;
						file.Read(&j, sizeof(j));
						va.vActionPoint.resize(j);
						file.Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
						if (m_PrjCfg.nVersion > 2)
						{
							j = 0;
							file.Read(&j, sizeof(j));
							va.vExtParam.resize(j);
							file.Read(va.vExtParam.data(), j * sizeof(int));
						}

					}
				}
			}
		}
		num = 0;
		//工艺包
		file.Read(&num, sizeof(num));
		ProcessPackage pp;
		for (i = 0; i < num; i++)
		{
			file.Read(&pp, sizeof(ProcessPackage_BASE));
			file.Read(&pp.cAction.nOverTime, sizeof(j));
			j = 0;
			file.Read(&j, sizeof(j));
			pp.cAction.vAction.resize(j);
			for (auto&va : pp.cAction.vAction)
			{
				file.Read(&va, sizeof(_ProcessAction_NODE));
				j = 0;
				file.Read(&j, sizeof(j));
				va.vActionPoint.resize(j);
				file.Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
				if (m_PrjCfg.nVersion > 2)
				{
					j = 0;
					file.Read(&j, sizeof(j));
					va.vExtParam.resize(j);
					file.Read(va.vExtParam.data(), j * sizeof(int));
				}
			}
			j = 0;
			file.Read(&j, sizeof(j));
			UserPP[j] = pp;
		}
		num = 0;
		//附加清洗工艺
		file.Read(&num, sizeof(num));
		if (num)
		{
			vCleanAction.resize(num);
			file.Read(vCleanAction.data(), num * sizeof(_CLEANACTION_NODE));
		}
		file.Close();
		if (DefaultProjectName != lpszFileName)
		{
			DefaultProjectName = lpszFileName;
		}
		DefaultProjectFolder = str;
		m_szCurrentSol = DefaultProjectFolder + DefaultProjectName + _T(".sol");
	}
	else
	{
		CString tempPathName = m_szCurrentFolder + _T("TempPrj.prj");
		if (!file.Open(tempPathName, CFile::modeCreate | CFile::modeWrite | CFile::osWriteThrough, &fileEx))
			return FALSE;
		m_PrjCfg.nVersion = 3;
		file.Write(reinterpret_cast<TCHAR*>(&m_PrjCfg), sizeof(m_PrjCfg));
	
		num = vSprayChanel.size();
		file.Write(&num, sizeof(num));
		if (num)
			file.Write(vSprayChanel.data(), num * sizeof(SprayBallDataPackage));

		//图层
		num = vMark.size();
		file.Write(&num, sizeof(num));
		for (auto& c : vMark)
		{
			file.Write(&(c.second), sizeof(BASE_OBJ_CFG));
			j = c.second.vContour.size();
			file.Write(&j, sizeof(j));
			file.Write(c.second.vContour.data(),j* sizeof(POINT));
			file.Write(&c.first, sizeof(num));
		}
		//任务点
		for (i = 0; i < 2; i++)
		{
			num = vTaskPoint[i].vTaskList.size();
			file.Write(&num, sizeof(num));
			for (auto& c : vTaskPoint[i].vTaskList)
			{
				file.Write(&c, sizeof(_TaskNode));
				j = c.cAction.vAction.size();
				file.Write(&j, sizeof(j));
				file.Write(&c.cAction.nOverTime, sizeof(j));
				for (auto&va : c.cAction.vAction)
				{
					file.Write(&va, sizeof(_ProcessAction_NODE));
					j = va.vActionPoint.size();
					file.Write(&j, sizeof(j));
					file.Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
					j = va.vExtParam.size();
					file.Write(&j, sizeof(j));
					file.Write(va.vExtParam.data(), j * sizeof(int));
				}
				j = c.cPreAction.vAction.size();
				file.Write(&j, sizeof(j));
				file.Write(&c.cPreAction.nOverTime, sizeof(j));
				for (auto& va : c.cPreAction.vAction)
				{
					file.Write(&va, sizeof(_ProcessAction_NODE));
					j = va.vActionPoint.size();
					file.Write(&j, sizeof(j));
					file.Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
					j = va.vExtParam.size();
					file.Write(&j, sizeof(j));
					file.Write(va.vExtParam.data(), j * sizeof(int));
				}
			}
		}
		//工艺包
		num = UserPP.size();
		file.Write(&num, sizeof(num));
		for (auto& pp : UserPP)
		{
			file.Write(&pp.second, sizeof(ProcessPackage_BASE));
			file.Write(&pp.second.cAction.nOverTime, sizeof(j));
			j = pp.second.cAction.vAction.size();
			file.Write(&j, sizeof(j));
			for (auto&va : pp.second.cAction.vAction)
			{
				file.Write(&va, sizeof(_ProcessAction_NODE));
				j=va.vActionPoint.size();
				file.Write(&j, sizeof(j));
				file.Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
				j = va.vExtParam.size();
				file.Write(&j, sizeof(j));
				file.Write(va.vExtParam.data(), j * sizeof(int));
			}
			file.Write(&pp.first, sizeof(j));
		}
		//附加清洗工艺
		num = vCleanAction.size();
		if(num)
			file.Write(vCleanAction.data(), num * sizeof(_CLEANACTION_NODE));
		file.Flush();

		file.Close();
		if (IsFileExisted(FilePathName))
			PrjFilesOP(FilePathName, str + _T("prj.bk"), 1);
		PrjFilesOP(tempPathName, FilePathName, 3);
		DefaultProjectName = lpszFileName;
		DefaultProjectFolder = str;
		m_szCurrentSol = DefaultProjectFolder + DefaultProjectName + _T(".sol");
	}
	if (berrorfile)
		AfxMessageBox(_T("数据有误或未被有效解析，请检查数据或文件"));

	return TRUE;
}

BOOL CMachineParam::LoadCfgData(BOOL bIn_Out /*= TRUE*/)
{
	UINT i(0), j(0);
	UINT num(0);
	CFile file;
	CFileException fileEx;
	CString str;
	CString FilePathName;
	BOOL berrorfile(FALSE);

	FilePathName=m_szCurrentFolder + _T("DABM.dat");
	if (bIn_Out)//
	{
		if (!file.Open(FilePathName, CFile::modeRead, &fileEx))
			return FALSE;
		AppCfg cfg;
		file.Read(reinterpret_cast<TCHAR*>(&cfg), sizeof(AppCfg));
		file.Close();
		if (!cfg.nModeSupport)
			berrorfile = TRUE;
		else
			m_BaseCfg = cfg;
	}
	else
	{
		CString tempPathName = m_szCurrentFolder + _T("TempCfg.dat");
		if (!file.Open(tempPathName, CFile::modeCreate | CFile::modeWrite|CFile::osWriteThrough, &fileEx))
			return FALSE;
		file.Write(reinterpret_cast<TCHAR*>(&m_BaseCfg), sizeof(AppCfg));
		file.Flush();
		file.Close();
		if(IsFileExisted(FilePathName))
			PrjFilesOP(FilePathName, m_szCurrentFolder + _T("dat.bk"), 1);
		PrjFilesOP(tempPathName, FilePathName, 3);
	}
	if (berrorfile)
		AfxMessageBox(_T("DABM.dat数据有误或未被有效解析，请检查数据或文件是否被损坏！"));

	return TRUE;
}

BOOL CMachineParam::FixedParamSave()
{
	CFile file;
	CFileException fileEx;
	CString FilePathName;
	FilePathName = m_szCurrentFolder + _T("DABM.dat");
	if (!file.Open(FilePathName, CFile::modeWrite, &fileEx))
		return FALSE;
	file.Seek(offsetof(AppCfg, nDurability), CFile::begin);
	file.Write(reinterpret_cast<TCHAR*>(&m_BaseCfg.nDurability), sizeof(UINT));
	file.Close();
	return TRUE;
}

BOOL CMachineParam::InitializeContext()
{
	BOOL bSuccess(FALSE);
	CString	pFileName = m_szCurrentFolder + _T("配置文件.xml");//
	CString str;
	BOOL bExisted = IsFileExisted(pFileName);
	if (!bExisted)
	{
		LoadParameter(1);
	}
	pFileName = m_szCurrentFolder + _T("Clean.dat");
	if (!IsFileExisted(pFileName))
	{
		LoadCleanData(0);
	}
	//读取基本配置参数
	bSuccess = LoadParameter( bExisted);
	if (!bSuccess)
	{
		if (bExisted && (IDNO == ::MessageBox(0, _T("配置文件.xml或者方案的prj文件读取异常，是否重新生成默认？\n如有备份请选择否，并关闭软件去手动恢复"), _T("重要提示"), MB_YESNO)))
			return bSuccess;
		LoadParameter(0);
	}
	FindPrjFolders();
	return bSuccess;
}

int CMachineParam::ChangePrj(UINT nTarget)
{
	int bChanged(FALSE);
	if (nTarget^nPrjNum)
	{
		bChanged = -1;
		for (int i = 0; i < m_cListPrjName.GetCount(); i++)
		{
			CString sz = m_cListPrjName.GetAt(m_cListPrjName.FindIndex(i));
			CString sz_Num = sz.Left(2);
			if (nTarget == STR_INT(sz_Num))
			{
				if (LoadPrjData(sz))
					bChanged = 1;
				break;
			}
		}
	}
	return bChanged;
}

BOOL CMachineParam::AutoSaveParam()
{
	pugi::xml_document doc;//创建一个DOC指针
	pugi::xml_node root;
	pugi::xml_node BaseInit;
	pugi::xml_node Run_Status;
	pugi::xml_node xNode;
	CString	strFileName = m_szCurrentFolder + _T("配置文件.xml");//
	pugi::xml_parse_result result = doc.load_file(strFileName, pugi::parse_default
		| pugi::parse_declaration
		| pugi::parse_comments
		// 		|pugi::parse_ws_pcdata
		, pugi::encoding_auto);
	if (result.status != pugi::status_ok)
		return FALSE;
	root=doc.child(_T("DABM"));
	if (!root)
	{
		root = doc.append_child(_T("DABM"));
		BaseInit = root.append_child(_T("基础设置"));
		Run_Status = root.append_child(_T("状态信息"));
	}
	else{
		BaseInit = root.child(_T("基础设置"));
		Run_Status = root.child(_T("状态信息"));
	}

	if (BaseInit)
	{
		BaseInit.attribute(_T("版本")).set_value(nVersion);
		BaseInit.child(_T("运行配置")).child(_T("默认方案")).text().set(DefaultProjectName);
		BaseInit.child(_T("运行配置")).child(_T("默认方案文件夹")).text().set(DefaultProjectFolder);
	}
	if (Run_Status)
	{
		Run_Status.child(_T("来料计数")).text().set(nlQuantity[0]);
		Run_Status.child(_T("加工计数")).text().set(nlQuantity[1]);
	}
	return doc.save_file(strFileName, _T("\t"), pugi::format_indent | pugi::format_no_empty_element_tags);
}

void CMachineParam::AutoDeleteRecordFiles(CString strFolderName)
{
	CFileFind tempFind;
	CString strTmp;
	BOOL bFound;
	if (!nFilesKeepDays)
		return;
	COleDateTimeSpan nDays(nFilesKeepDays, 0, 0, 0);
	COleDateTime t(COleDateTime::GetCurrentTime());
	COleDateTime n(t - nDays);
	COleDateTime tfind;
	CStringList Num_list;
	CString strText;

	bFound = tempFind.FindFile(strFolderName + _T("\\*.*")); // 
	while (bFound)
	{
		bFound = tempFind.FindNextFile();
		//到下一个文件
		if (tempFind.IsDots()) continue;
		if (tempFind.IsSystem()) continue;
		if (tempFind.IsDirectory())
		{
			CTime ct;
			tempFind.GetCreationTime(ct);
			tfind = ct.GetTime();
			if (n < tfind)
				continue;
			Num_list.AddTail(tempFind.GetFilePath());
		}
	}
	tempFind.Close();
	POSITION pos = Num_list.GetHeadPosition();
	for (int i = 0; (pos != NULL) && (i < Num_list.GetCount()); i++)
	{
		strText = Num_list.GetNext(pos);
		if (strText.IsEmpty() == false)
		{
			strTmp.Format(_T("/C rmdir /s /q %s"), strText);
			ShellExecute(NULL, _T("open"), _T("cmd.exe"), strTmp, NULL, SW_HIDE);
		}
	}
}

BOOL CMachineParam::LoadXmlParameter(CString strFileName, BOOL bLoadSave)
{
	pugi::xml_document doc;
	pugi::xml_node root;
	pugi::xml_node BaseInit;
	pugi::xml_node Run_Status;
	pugi::xml_node xNode;
	pugi::xml_attribute attr;
	int i(0);
	USHORT j(0);
	CString str;
	const CString	IOString[2][16] = {
		_T("绿色按键左"), _T("红色按键"),_T("氮气阀"), _T("安全光幕报警"), _T("门1开关"), _T("门2开关"), _T("门3开关"), _T("门4开关"), _T("安全连锁"), _T("激光报警"),  _T("激光就绪"), _T("绿色按键右"), _T("ReserveI12"), _T("ReserveI13"), _T("ReserveI14"), _T("ReserveI15"),
		//OUT
		 _T("Z1轴刹车"),_T("设备开门"), _T("设备关门"),_T("灯塔红色"), _T("灯塔黄色"), _T("灯塔绿色"), _T("灯塔蜂鸣"),_T("氮气阀"),_T("空气阀"), _T("激光使能"), _T("门刹车"),_T("激光红光"), _T("激光急停"),_T("激光发射"),_T("激光复位"),   _T("Z2轴刹车"),
	};
	if (strFileName.IsEmpty())
		strFileName = m_szCurrentFolder + _T("配置文件.xml");//
	//xml_parse_result result = doc.load_file(_T(strXmlFile), pugi::parse_default, pugi::encoding_utf8);
	pugi::xml_parse_result result = doc.load_file(strFileName, pugi::parse_default | pugi::parse_declaration
		| pugi::parse_comments
		, pugi::encoding_auto);

	if (bLoadSave)//Load//
	{
		if (result.status != pugi::status_ok)
		{
			str.Format(_T("打开%s文件失败：%d"), strFileName, result.status);
			AfxMessageBox(str);
			return FALSE;
		}
		root=doc.child(_T("DABM"));
		if (root)
		{
			BaseInit = root.child(_T("基础设置"));
			Run_Status = root.child(_T("状态信息"));
		}
		if (BaseInit)
		{
			attr = BaseInit.attribute(_T("版本"));
			nVersion = attr.as_uint();
			switch (nVersion)
			{
			default:
			case 1:
				break;
			}

			xNode = BaseInit.child(_T("通讯配置"));
			m_UseCommDev.clear();
			for (pugi::xml_node com_node : xNode)
			{
				attr = com_node.first_attribute();

				str = attr.name();
				if (str == _T("名称"))
				{
					str = attr.value();
				}
				else
					continue;
				for (attr = attr.next_attribute(); attr; attr = attr.next_attribute())
				{
					CString str_attr = attr.name();
					if (str_attr == _T("设备ID"))
					{
						m_UseCommDev[str].nID = attr.as_uint();
						continue;
					}
					if (str_attr == _T("类型"))
					{
						m_UseCommDev[str].nType = attr.as_uint();
						continue;
					}
					if (str_attr == _T("IP地址"))
					{
						m_UseCommDev[str].strAddres = attr.as_string();
						continue;
					}
					if (str_attr == _T("端口号"))
					{
						m_UseCommDev[str].nPortnr = attr.as_uint(1);
						continue;
					}
					if (str_attr == _T("起始头"))
					{
						m_UseCommDev[str].HeadChar = attr.as_uint(35);
						continue;
					}
					if (str_attr == _T("串口波特率"))
					{
						m_UseCommDev[str].nBaud = attr.as_uint(9600);
						continue;
					}
					if (str_attr == _T("串口奇偶校验"))
					{
						m_UseCommDev[str].nParity = attr.as_uint(78);
						continue;
					}
					if (str_attr == _T("串口数据位长"))
					{
						m_UseCommDev[str].nDatabits = attr.as_uint(8);
						continue;
					}
					if (str_attr == _T("串口停止位长"))
					{
						m_UseCommDev[str].nStopbits = attr.as_uint(1);
						continue;
					}
					if (str_attr == _T("串口数据校验起始位"))
					{
						m_UseCommDev[str].nCheckOut = attr.as_uint();
						continue;
					}
					if (str_attr == _T("数据校验类型"))
					{
						m_UseCommDev[str].nCheckOutType = attr.as_uint();
						continue;
					}
					if (str_attr == _T("握手类型"))
					{
						m_UseCommDev[str].nHandShakeType = attr.as_uint();
						continue;
					}
					if (str_attr == _T("结束符"))
					{
						m_UseCommDev[str].strEnd = attr.as_string();
						continue;
					}
				}
			}

			xNode = BaseInit.child(_T("IO配置"));
			mapInputName.RemoveAll();
			mapInputName.InsertAt(0, _T("未定义"), 16);
			mapOutputName.RemoveAll();
			mapOutputName.InsertAt(0, _T("未定义"), 16);

			str = _T("输入");
			In_SafetyInterLock= xNode.child(str).child(IOString[0][8]).text().as_int(16);
			if (In_SafetyInterLock < 16)
				mapInputName.SetAt(In_SafetyInterLock, IOString[0][8]);

			In_SafetyAlarm = xNode.child(str).child(IOString[0][3]).text().as_int(16);
			if (In_SafetyAlarm < 16)
				mapInputName.SetAt(In_SafetyAlarm, IOString[0][3]);

			for ( i = 0; i < 4; i++)
			{
				In_SafetyBackGate[i] = xNode.child(str).child(IOString[0][4+i]).text().as_int(4+i);
				if (In_SafetyBackGate[i] < 16)
					mapInputName.SetAt(In_SafetyBackGate[i], IOString[0][4+i]);
			}


			In_N2 = xNode.child(str).child(IOString[0][2]).text().as_int(0);
			if (In_N2 < 16)
				mapInputName.SetAt(In_N2, IOString[0][2]);

			In_LaserReady = xNode.child(str).child(IOString[0][10]).text().as_int(16);
			In_LaserAlarm = xNode.child(str).child(IOString[0][9]).text().as_int(16);
/*
			In_GateLimitP = xNode.child(str).child(IOString[0][5]).text().as_int(4);
			if (In_GateLimitP < 16)
				mapInputName.SetAt(In_GateLimitP, IOString[0][5]);

			In_GateLimitN = xNode.child(str).child(IOString[0][6]).text().as_int(5);
			if (In_GateLimitN < 16)
				mapInputName.SetAt(In_GateLimitN, IOString[0][6]);
*/

			In_ExtStop = xNode.child(str).child(IOString[0][1]).text().as_int(1);
			if (In_ExtStop < 16)
				mapInputName.SetAt(In_ExtStop, IOString[0][1]);

			In_ExtStart[0] = xNode.child(str).child(IOString[0][0]).text().as_int(2);
			if (In_ExtStart[0] < 16)
				mapInputName.SetAt(In_ExtStart[0], IOString[0][0]);
			In_ExtStart[1] = xNode.child(str).child(IOString[0][11]).text().as_int(3);
			if (In_ExtStart[1] < 16)
				mapInputName.SetAt(In_ExtStart[1], IOString[0][11]);
			In_Cylinder[0][0] = xNode.child(str).child(_T("左旋转气缸状态正")).text().as_int(4);
			if (In_Cylinder[0][0] < 16)
				mapInputName.SetAt(In_Cylinder[0][0], _T("左旋正"));
			In_Cylinder[0][1] = xNode.child(str).child(_T("左旋转气缸状态反")).text().as_int(5);
			if (In_Cylinder[0][1] < 16)
				mapInputName.SetAt(In_Cylinder[0][1], _T("左旋反"));
			In_Cylinder[1][0] = xNode.child(str).child(_T("右旋转气缸状态正")).text().as_int(6);
			if (In_Cylinder[1][0] < 16)
				mapInputName.SetAt(In_Cylinder[1][0], _T("右旋正"));
			In_Cylinder[1][1] = xNode.child(str).child(_T("右旋转气缸状态反")).text().as_int(7);
			if (In_Cylinder[1][1] < 16)
				mapInputName.SetAt(In_Cylinder[1][1], _T("右旋反"));
			In_ClampCylinder[0][0] = xNode.child(str).child(_T("左治具感应状态")).text().as_int(8);
			if (In_ClampCylinder[0][0] < 16)
				mapInputName.SetAt(In_ClampCylinder[0][0], _T("左感应"));
			In_ClampCylinder[0][1] = xNode.child(str).child(_T("左治具夹持状态")).text().as_int(9);
			if (In_ClampCylinder[0][1] < 16)
				mapInputName.SetAt(In_ClampCylinder[0][1], _T("左夹持"));
			In_ClampCylinder[1][0] = xNode.child(str).child(_T("右治具感应状态")).text().as_int(10);
			if (In_ClampCylinder[1][0] < 16)
				mapInputName.SetAt(In_ClampCylinder[1][0], _T("右感应"));
			In_ClampCylinder[1][1] = xNode.child(str).child(_T("右治具夹持状态")).text().as_int(11);
			if (In_ClampCylinder[1][1] < 16)
				mapInputName.SetAt(In_ClampCylinder[1][1], _T("右夹持"));
			In_Home[0] = xNode.child(str).child(_T("左旋转回零")).text().as_int(13);
			if (In_Home[0] < 16)
				mapInputName.SetAt(In_Home[0], _T("左回零"));
			In_Home[1] = xNode.child(str).child(_T("右旋转回零")).text().as_int(12);
			if (In_Home[1] < 16)
				mapInputName.SetAt(In_Home[1], _T("右回零"));

			In_AD_N2 = xNode.child(str).child(_T("N2反馈模拟口")).text().as_int(2);
			In_AD_N2Diff = xNode.child(str).child(_T("N2压差模拟口")).text().as_int(1);
			In_AD_LaserReady = xNode.child(str).child(_T("激光就绪模拟口")).text().as_int(7);
			In_AD_LaserAlarm = xNode.child(str).child(_T("激光报警模拟口")).text().as_int(8);

			if (In_AD_N2 > 8)
				In_AD_N2 = 8;
			else if (!In_AD_N2)
				In_AD_N2 = 1;
			if (In_AD_N2Diff > 8)
				In_AD_N2Diff = 8;
			else if (!In_AD_N2Diff)
				In_AD_N2Diff = 1;
			if (In_AD_LaserReady > 8)
				In_AD_LaserReady = 8;
			else if (!In_AD_LaserReady)
				In_AD_LaserReady = 1;
			if (In_AD_LaserAlarm > 8)
				In_AD_LaserAlarm = 8;
			else if (!In_AD_LaserAlarm)
				In_AD_LaserAlarm = 1;
			str = _T("输出");
			Ou_ZBreaker[0] = xNode.child(str).child(IOString[1][0]).text().as_int(0);
			if (Ou_ZBreaker[0] < 16)
				mapOutputName.SetAt(Ou_ZBreaker[0], IOString[1][0]);
			Ou_ZBreaker[1] = xNode.child(str).child(IOString[1][15]).text().as_int(1);
			if (Ou_ZBreaker[1] < 16)
				mapOutputName.SetAt(Ou_ZBreaker[1], IOString[1][15]);

/*
			Ou_GateBreaker = xNode.child(str).child(IOString[1][10]).text().as_int(1);
			if (Ou_GateBreaker < 16)
				mapOutputName.SetAt(Ou_GateBreaker, IOString[1][10]);

			Ou_OpenGate = xNode.child(str).child(IOString[1][1]).text().as_int(2);
			if (Ou_OpenGate < 16)
				mapOutputName.SetAt(Ou_OpenGate, IOString[1][1]);

			Ou_CloseGate = xNode.child(str).child(IOString[1][2]).text().as_int(3);
			if (Ou_CloseGate < 16)
				mapOutputName.SetAt(Ou_CloseGate, IOString[1][2]);
*/

			Ou_TowerRed = xNode.child(str).child(IOString[1][3]).text().as_int(16);
			if (Ou_TowerRed < 16)
				mapOutputName.SetAt(Ou_TowerRed, IOString[1][3]);

			Ou_TowerYellow = xNode.child(str).child(IOString[1][4]).text().as_int(16);
			if (Ou_TowerYellow < 16)
				mapOutputName.SetAt(Ou_TowerYellow, IOString[1][4]);

			Ou_TowerGreen = xNode.child(str).child(IOString[1][5]).text().as_int(16);
			if (Ou_TowerGreen < 16)
				mapOutputName.SetAt(Ou_TowerGreen, IOString[1][5]);

			Ou_TowerAlarm = xNode.child(str).child(IOString[1][6]).text().as_int(16);
			if (Ou_TowerAlarm < 16)
				mapOutputName.SetAt(Ou_TowerAlarm, IOString[1][6]);

			Ou_Emv_N2 = xNode.child(str).child(IOString[1][7]).text().as_int(2);
			if (Ou_Emv_N2 < 16)
				mapOutputName.SetAt(Ou_Emv_N2, IOString[1][7]);

/*
			Ou_Emv_Air = xNode.child(str).child(IOString[1][8]).text().as_int(9);
			if (Ou_Emv_Air < 16)
				mapOutputName.SetAt(Ou_Emv_Air, IOString[1][8]);

*/
			Ou_LaserRed = xNode.child(str).child(IOString[1][11]).text().as_int(3);
			if (Ou_LaserRed < 16)
				mapOutputName.SetAt(Ou_LaserRed, IOString[1][11]);

			Ou_LaserEnable = xNode.child(str).child(IOString[1][9]).text().as_int(16);
			if (Ou_LaserEnable < 16)
				mapOutputName.SetAt(Ou_LaserEnable, IOString[1][9]);

			Ou_LaserEmg = xNode.child(str).child(IOString[1][12]).text().as_int(16);
			if (Ou_LaserEmg < 16)
				mapOutputName.SetAt(Ou_LaserEmg, IOString[1][12]);

			Ou_LaserOn = xNode.child(str).child(IOString[1][13]).text().as_int(4);
			if (Ou_LaserOn < 16)
				mapOutputName.SetAt(Ou_LaserOn, IOString[1][13]);

			Ou_LaserReset = xNode.child(str).child(IOString[1][14]).text().as_int(16);
			if (Ou_LaserReset < 16)
				mapOutputName.SetAt(Ou_LaserReset, IOString[1][14]);

			Ou_DA_Laser = xNode.child(str).child(_T("激光模拟口")).text().as_int(0);
			if (Ou_DA_Laser > 3)
				Ou_DA_Laser = 3;
			Ou_DA_N2 = xNode.child(str).child(_T("N2供气模拟口")).text().as_int(1);

			Ou_Home[0] = xNode.child(str).child(_T("输出左旋转回零")).text().as_int(11);
			if (Ou_Home[0] < 16)
				mapOutputName.SetAt(Ou_Home[0], _T("左回零"));
			Ou_Home[1] = xNode.child(str).child(_T("输出右旋转回零")).text().as_int(12);
			if (Ou_Home[1] < 16)
				mapOutputName.SetAt(Ou_Home[1], _T("右回零"));

			Ou_Cylinder[0][0] = xNode.child(str).child(_T("输出左旋转气缸正")).text().as_int(5);
			if (Ou_Cylinder[0][0] < 16)
				mapOutputName.SetAt(Ou_Cylinder[0][0], _T("左旋正"));
			Ou_Cylinder[0][1] = xNode.child(str).child(_T("输出左旋转气缸反")).text().as_int(6);
			if (Ou_Cylinder[0][1] < 16)
				mapOutputName.SetAt(Ou_Cylinder[0][1], _T("左旋反"));
			Ou_Cylinder[1][0] = xNode.child(str).child(_T("输出右旋转气缸正")).text().as_int(7);
			if (Ou_Cylinder[1][0] < 16)
				mapOutputName.SetAt(Ou_Cylinder[1][0], _T("右旋正"));
			Ou_Cylinder[1][1] = xNode.child(str).child(_T("输出右旋转气缸反")).text().as_int(8);
			if (Ou_Cylinder[1][1] < 16)
				mapOutputName.SetAt(Ou_Cylinder[1][1], _T("右旋反"));

			Ou_ClampCylinder[0][0] = xNode.child(str).child(_T("输出左夹持气缸松")).text().as_int(16);
			if (Ou_ClampCylinder[0][0] < 16)
				mapOutputName.SetAt(Ou_ClampCylinder[0][0], _T("左夹松"));
			Ou_ClampCylinder[0][1] = xNode.child(str).child(_T("输出左夹持气缸紧")).text().as_int(10);
			if (Ou_ClampCylinder[0][1] < 16)
				mapOutputName.SetAt(Ou_ClampCylinder[0][1], _T("左夹紧"));
			Ou_ClampCylinder[1][0] = xNode.child(str).child(_T("输出右夹持气缸松")).text().as_int(16);
			if (Ou_ClampCylinder[1][0] < 16)
				mapOutputName.SetAt(Ou_ClampCylinder[1][0], _T("右夹松"));
			Ou_ClampCylinder[1][1] = xNode.child(str).child(_T("输出右夹持气缸紧")).text().as_int(12);
			if (Ou_ClampCylinder[1][1] < 16)
				mapOutputName.SetAt(Ou_ClampCylinder[1][1], _T("右夹紧"));

			xNode = BaseInit.child(_T("运行配置"));
			nFlipHomeOverTime = xNode.child(_T("翻转回零超时")).text().as_uint(50);
			nEnableCylinder = xNode.child(_T("翻转气缸")).text().as_uint(0);
			uCylinderTime=xNode.child(_T("气缸动作超时")).text().as_uint(1000);
			nLaserType = xNode.child(_T("激光器类型")).text().as_uint(2);
			nAutoHome = xNode.child(_T("定时回零")).text().as_uint(360);
			nAutoCleanTimes = xNode.child(_T("定期清洗")).text().as_uint(7500);
			nDrvDelayTime = xNode.child(_T("轴使能延时")).text().as_uint(500);
			nStagesHomeMode = xNode.child(_T("平台回零模式")).text().as_uint(0);
			nTaskOverTime = xNode.child(_T("任务默认超时时间")).text().as_uint(30000);
			nKqMode = xNode.child(_T("空缺策略")).text().as_uint(6);
			nKqSkip = xNode.child(_T("空缺保留量")).text().as_uint(2);
			nStopMode = xNode.child(_T("加工异常进度状态")).text().as_uint(1);
			bSaveEnable = xNode.child(_T("提示保存")).text().as_uint(1);
			nShowGlobalData = xNode.child(_T("显示全局系统数据")).text().as_uint(0);
			nDbOffset = xNode.child(_T("双偏移")).text().as_uint(0);
			nAutoCloseBox = xNode.child(_T("提示框自动关闭")).text().as_uint(0);
			nModifyRecord = xNode.child(_T("修改留存深度")).text().as_uint(1);
			nFilesKeepDays = xNode.child(_T("定期清除记录")).text().as_uint(7);
			DefaultProjectName = xNode.child(_T("默认方案")).text().as_string(_T("默认方案"));
			DefaultProjectFolder = m_szCurrentFolder + DefaultProjectName + _T("/");
			nCrossSize = xNode.child(_T("十字叉长")).text().as_uint(10);
			nDefaultFontSize = xNode.child(_T("图像字体默认大小")).text().as_uint(0);
			bSaveLog = xNode.child(_T("保存运行日志")).text().as_uint(1);
			nBuzzerTime = xNode.child(_T("蜂鸣时长")).text().as_uint(0);
			bRedlight = xNode.child(_T("红光可控")).text().as_uint(0);
			nImgMoveMode = xNode.child(_T("允许图像平台联动控制")).text().as_uint(0);
			nDisksolderMode = xNode.child(_T("送球模式")).text().as_uint(1);
			nDiskHomeMode = xNode.child(_T("碟片回零模式")).text().as_uint(1);
			nEmptyBall = xNode.child(_T("无球阈值")).text().as_uint(2);
			if (!nEmptyBall)
				nEmptyBall = 1;
			nSupplyN2 = xNode.child(_T("供气阀值")).text().as_uint(500);
			nSupplyN2Low = xNode.child(_T("供气低压阈值")).text().as_uint(500);
			nValLow = xNode.child(_T("模拟量低压阈值")).text().as_uint(6554);
			nCheckSensor = xNode.child(_T("转球对射检测")).text().as_uint(0);
			nFallOverTime = xNode.child(_T("落球超时")).text().as_uint(500);
			nFallMinTime = xNode.child(_T("落球最低延时")).text().as_uint(50);
			nTimelimit = xNode.child(_T("出光时长限制")).text().as_uint(5000);
			nLaserOnDelay = xNode.child(_T("出光延时")).text().as_uint(5);
			nLaserOnDelay2 = xNode.child(_T("激光升压延时")).text().as_uint(50);
			nOutMinTime = xNode.child(_T("喷球最低延时")).text().as_uint(5);
			nDoneDelay = xNode.child(_T("喘息间隔")).text().as_uint(0);
			nTestDelay = xNode.child(_T("试打间隔")).text().as_uint(0);
			if (nVersion < 22042900)
			{
				nTestDelay = nDoneDelay;
				nDoneDelay = 0;
			}
			nSnapDelay = xNode.child(_T("拍照前延时")).text().as_uint(250);
			nSnapAfterDelay = xNode.child(_T("拍照后延时")).text().as_uint(250);
			nActVision = xNode.child(_T("动作支持触发视觉")).text().as_uint(0);
			nEnableMulitVision = xNode.child(_T("支持多重视觉")).text().as_uint(0);
			nTestBall = xNode.child(_T("测试球量")).text().as_uint(50);
			nCleanPower = xNode.child(_T("清洗能量")).text().as_uint(500);
			nCleanTime = xNode.child(_T("清洗时长ms")).text().as_uint(50);
			nEnableSafetyDev = xNode.child(_T("启用安全设施")).text().as_uint();
			uGateDelayTime = xNode.child(_T("门动作时间ms")).text().as_uint(10000);
			if (uGateDelayTime < 10000)uGateDelayTime = 10000;
			nFollowLaser = xNode.child(_T("激光器追光模式")).text().as_uint(0);
			fLaserMaxPower = xNode.child(_T("激光器额定功率")).text().as_float(40);
			fLaserMaxVolt = xNode.child(_T("激光器控制电压Max")).text().as_float(10);
			if (fLaserMaxVolt < ZERO_FL)
				fLaserMaxVolt = 1;
			fLaserMaxCurrent = xNode.child(_T("激光器反馈电流Max")).text().as_float(10);
			if (fLaserMaxCurrent < ZERO_FL)
				fLaserMaxCurrent = 1;
			nMaxDurability = xNode.child(_T("喷嘴满耐久度")).text().as_uint(500000);
			nEnableHikLight = xNode.child(_T("启用海康光源控制")).text().as_uint(1);
			if (nEnableHikLight) {
				CString name_str = _T("海康光源控制器");
				m_UseCommDev[name_str].nPortnr = 3;
				m_UseCommDev[name_str].nType = 0;
			}
			nPlatformAutoRzero = xNode.child(_T("平台自动回零")).text().as_uint(0);
			nCrdWaitDone = xNode.child(_T("等待运动完成")).text().as_uint(5);
			nCrdWaitDone = nCrdWaitDone > 5 ? nCrdWaitDone : 5;
			nCrdWaitDone = nCrdWaitDone > 30 ? 30 : nCrdWaitDone;

			nVisionFailedDropOutMode = xNode.child(_T("识别失败退料开启模式")).text().as_uint(0);

			xNode = BaseInit.child(_T("可控IO"));
			if(xNode) vEnableUseIO.clear();
			for (pugi::xml_node CA_node : xNode)
			{
				i=CA_node.text().as_uint();
				if (i<mapOutputName.GetSize())
					vEnableUseIO[i] = mapOutputName.GetAt(i);
			}
			xNode = BaseInit.child(_T("平台配置"));
			nHomeDir = xNode.attribute(_T("平台回零方向")).as_uint(0);
			nAxDirType = xNode.attribute(_T("平台坐标方向")).as_uint(0);
			nPPU = xNode.attribute(_T("平台脉冲分辨率")).as_uint(1000);
			rPPU = xNode.attribute(_T("旋转脉冲分辨率")).as_uint(1000);
			fPosError = xNode.attribute(_T("脉冲到位误差")).as_double(10);
			fTolerance = xNode.attribute(_T("安全位容差")).as_double(0.1);
			Run_VEL[0] = xNode.attribute(_T("空跑速度")).as_double(100);
			Run_VEL[1] = xNode.attribute(_T("加工速度")).as_double(100);
			Run_VEL[2] = xNode.attribute(_T("旋转速度")).as_double(5);
			Run_ACC[0] = xNode.attribute(_T("空跑加速度")).as_double(1000);
			Run_ACC[1] = xNode.attribute(_T("加工加速度")).as_double(1000);
			Run_ACC[2] = xNode.attribute(_T("旋转加速度")).as_double(20);
			for (i = 0; i < 3; ++i)
			{
				str.Format(_T("Home_Vel_%c"), 88 + i);
				HOME_VEL[i] = xNode.child(str).text().as_float();
				str.Format(_T("Home_Acc_%c"), 88 + i);
				HOME_ACC[i] = xNode.child(str).text().as_float();
			}
			str.Format(_T("Home_Vel_R"));
			HOME_VEL[3] = xNode.child(str).text().as_float();
			str.Format(_T("Home_Acc_R"));
			HOME_ACC[3] = xNode.child(str).text().as_float();
			
			for (i = 0; i < 3; ++i)
			{
				str.Format(_T("单轴_%c_速度"), 88 + i);
				SingleAx_VEL[i] = xNode.child(str).text().as_float(255);
				str.Format(_T("单轴_%c_加速度"), 88 + i);
				SingleAx_ACC[i] = xNode.child(str).text().as_float(2500);
			}

			for (i = 0; i < 6; ++i)
			{
				str.Format(_T("轴%d负软限位"), 1 + i);
				dSoftLimit[i][0] = xNode.child(str).text().as_float(-50);
				str.Format(_T("轴%d正软限位"), 1 + i);
				dSoftLimit[i][1] = xNode.child(str).text().as_float(500);
			}

			str.Format(_T("Z轴_安全位容差_上"));
			dTolerance_zUp = xNode.child(str).text().as_double(0.15);
			str.Format(_T("Z轴_安全位容差_下"));
			dTolerance_zAbs = xNode.child(str).text().as_double(0.12);

			str.Format(_T("视觉偏移Dx阀值"));
			dVisionOffsetX = xNode.child(str).text().as_double(0);
			str.Format(_T("视觉偏移Dy阀值"));
			dVisionOffsetY = xNode.child(str).text().as_double(0);
			str.Format(_T("视觉偏移Dr阀值"));
			dVisionAngle = xNode.child(str).text().as_double(0);

			xNode = BaseInit.child(_T("相机配置"));
			nCameraViewStyle = xNode.attribute(_T("多相机视图风格")).as_uint(1);
			fupxu = xNode.attribute(_T("默认x像素精度")).as_float(1);
			fupyu = xNode.attribute(_T("默认y像素精度")).as_float(1);
			fAngle = xNode.attribute(_T("默认座标系偏角")).as_float(0);
			m_UseCamera.clear();
			for (pugi::xml_node cam_node : xNode)
			{
				attr = cam_node.first_attribute();
				
				str = attr.name();
				if (str==_T("名称"))
				{
					str = attr.value();
				}else
					continue;
				m_UseCamera[str].nIndex = 0xff;
				m_UseCamera[str].nCameraID = 0xff;
				std::vector<double>			CalibMat;
				CalibMat.reserve(6);
				for (attr = attr.next_attribute(); attr; attr = attr.next_attribute())
				{
					CString str_attr = attr.name();
					if (str_attr == _T("自动曝光"))
					{
						m_UseCamera[str].bAutoExp = attr.as_uint();
						continue;
					}
					if (str_attr == _T("固定曝光"))
					{
						m_UseCamera[str].nExposure = attr.as_uint();
						continue;
					}
					if (str_attr == _T("相机帧率"))
					{
						m_UseCamera[str].nFps = attr.as_uint();
						continue;
					}
					if (str_attr == _T("图像翻转"))
					{
						m_UseCamera[str].nMirror = attr.as_uint();
						continue;
					}
					if (str_attr == _T("采集模式标识"))
					{
						m_UseCamera[str].bAcqMode = attr.as_uint(0x10);
						continue;
					}
					if (str_attr == _T("相机缓存帧数"))
					{
						m_UseCamera[str].nBufferCounter = attr.as_uint();
						continue;
					}
					if (str_attr == _T("像素x精度"))
					{
						m_UseCamera[str].upxu = attr.as_float(1);
						continue;
					}
					if (str_attr == _T("像素y精度"))
					{
						m_UseCamera[str].upyu = attr.as_float(1);
						continue;
					}
					if (str_attr == _T("座标系偏角"))
					{
						m_UseCamera[str].fAngle = attr.as_float(0);
						continue;
					}
					if (str_attr == _T("相机默认标识"))
					{
						m_UseCamera[str].nCameraID = attr.as_uint(0xff);
						continue;
					}
					if (str_attr.Left(2)==_T("CM"))
					{
						CalibMat.push_back(attr.as_float(0));
						continue;
					}
				}
				m_UseCamera[str].CalibMatrix = CalibMat;
			}
			if (m_UseCamera.size()==0)
			{
				CString name_str = _T("cam0");
				m_UseCamera[name_str].bAcqMode = 0x10;
				m_UseCamera[name_str].nBufferCounter = 5;
				m_UseCamera[name_str].nExposure = 5500;
				m_UseCamera[name_str].nMirror = 0;
				m_UseCamera[name_str].nCameraID = 0xff;
				m_UseCamera[name_str].nIndex = 0xff;
				m_UseCamera[name_str].bAutoExp = 0;
				m_UseCamera[name_str].nFps = 0;
				m_UseCamera[name_str].upxu = 1;
				m_UseCamera[name_str].upyu = 1;
				m_UseCamera[name_str].fAngle = 0;
				name_str = _T("Remo_Cam");
				m_UseCamera[name_str].nCameraID = 0x10;
				m_UseCamera[name_str].nIndex = 0xff;
				m_UseCamera[name_str].upxu = 1;
				m_UseCamera[name_str].upyu = 1;
				m_UseCamera[name_str].fAngle = 0;
			}
			xNode = BaseInit.child(_T("九点标定配置"));
			for (pugi::xml_node CA_node : xNode)
			{
				str = CA_node.name();
				if (str.Left(1) != _T("点"))
					continue;
				str.Delete(0, 1);
				j = STR_INT(str)-1;
				TrackPoint lcp;
				ZeroMemory(&lcp, sizeof(lcp));
				lcp.EndPoint[0] = CA_node.attribute(_T("偏移X")).as_float(0);
				lcp.EndPoint[1] = CA_node.attribute(_T("偏移Y")).as_float(0);

				if (j < vClibration.vActionPoint.size())
					vClibration.vActionPoint.at(j) = lcp;
				else
					vClibration.vActionPoint.push_back(lcp);
			}
			xNode = BaseInit.child(_T("光源配置"));
			vLightValue.clear();
			for (pugi::xml_node CA_node : xNode)
			{
				str = CA_node.name();
				if (str.Left(2) != _T("光源"))
					continue;
				str.Delete(0, 2);
				j = STR_INT(str);
				i = CA_node.text().as_int(100);
				
				vLightValue[j - 1] = CA_node.attribute(_T("初始灭")).as_bool() ? (0x100 | i) : i;
			}
			if (vLightValue.size() == 0)
			{
				vLightValue[0] = 10;
				vLightValue[1] = 11;
			}
			xNode = BaseInit.child(_T("指示器颜色配置"));
			i = 0;
			for (pugi::xml_node CA_node : xNode)
			{
				str = CA_node.name();
				cfg_RunColor[i++]=CA_node.text().as_int(0);
				if(i>5)
					break;
			}
		}
		else
		{
			AfxMessageBox(_T("获取基础设置失败!"));
			return FALSE;
		}
		if (Run_Status)
		{
			nlQuantity[0] = Run_Status.child(_T("来料计数")).text().as_uint();
			nlQuantity[1] = Run_Status.child(_T("加工计数")).text().as_uint();
			nDemoMode = Run_Status.child(_T("演示模式")).text().as_uint();
			xNode = Run_Status.child(_T("图像窗口显示模式"));
			for (pugi::xml_node UI_node : xNode)
			{
				str = UI_node.name();
				if (str.Left(2) != _T("窗口"))
					continue;
				ImgViewZoom lcp;
				lcp.nZoomType = UI_node.attribute(_T("缩放类型")).as_uint(1);
				lcp.fZoom = UI_node.attribute(_T("缩放比例")).as_float(1);
				lcp.fZoomlimit[1] = UI_node.attribute(_T("缩放上限")).as_float(5);
				lcp.fZoomlimit[0] = UI_node.attribute(_T("缩放下限")).as_float(0.1);
				lcp.offset.cx = UI_node.attribute(_T("偏移X")).as_int(0);
				lcp.offset.cy = UI_node.attribute(_T("偏移Y")).as_int(0);

				if (j < vImgViewZoom.size())
				{
					vImgViewZoom.at(j) = lcp;
				}
				else
					vImgViewZoom.push_back(lcp);
				j++;
			}
			if (vImgViewZoom.size()==0)
			{
				ImgViewZoom lcp = {0};
				vImgViewZoom.assign(2,lcp);
			}
		}
	}
	else{//Save
		pugi::xml_node Record_Node = doc.child(_T("配置修改历史"));
		if (result.status != pugi::status_ok)
		{
			pugi::xml_node xdec = doc.prepend_child(pugi::node_declaration);
			xdec.append_attribute(_T("version")).set_value(_T("1.0"));
			xdec.append_attribute(_T("encoding")).set_value(_T("utf-8"));
			Record_Node = doc.append_child(_T("配置修改历史"));
			Record_Node.append_child(pugi::node_comment).set_value(_T("以下数据不影响程序运行\n\t仅记录本配置文件的保存历史供调试者回溯\n\t记录次数取决于参数：修改留存深度"));
		}
		else{
			if (!Record_Node)
			{
				Record_Node = doc.append_child(_T("配置修改历史"));
				Record_Node.append_child(pugi::node_comment).set_value(_T("以下数据不影响程序运行\n\t仅记录本配置文件的保存历史供调试者回溯\n\t记录次数取决于参数：修改留存深度"));
			}
			if (nModifyRecord)
			{
				USHORT nindex = 2;
				for (pugi::xml_node &old : Record_Node.children(_T("DABM")))
				{
					if (nindex > nModifyRecord)
					{
						old.set_name(_T("old"));
					}
					nindex++;
				}
				while (Record_Node.remove_child(_T("old")));
				xNode = Record_Node.insert_move_after(doc.child(_T("DABM")), Record_Node.first_child());
				CTime time = CTime::GetCurrentTime();
				xNode.append_attribute(_T("保存时间")).set_value(time.Format(_T("%Y%m%d_%H-%M-%S")));
			}
			else
				while (doc.remove_child(_T("DABM")));
		}
		root = doc.insert_child_before(_T("DABM"),Record_Node);
		BaseInit = root.append_child(_T("基础设置"));
		Run_Status = root.append_child(_T("状态信息"));

		BaseInit.append_attribute(_T("版本")).set_value(nVersion);
		xNode = BaseInit.append_child(_T("通讯配置"));
		if (m_UseCommDev.size() == 0)
		{
			m_UseCommDev[_T("服务器FOR视觉")].nPortnr = 9527;
			m_UseCommDev[_T("服务器FOR视觉")].nType = 2;
			m_UseCommDev[_T("服务器FOR视觉")].strEnd = _T("");
			m_UseCommDev[_T("服务器FOR视觉")].strAddres =_T("127.0.0.1") ;
			CString name_str;
			name_str = _T("海康光源控制器");
			m_UseCommDev[name_str].nPortnr = 3;
			m_UseCommDev[name_str].nType = 0;

		}
		xNode.append_child(pugi::node_comment).set_value(_T("设备类型-0：串口；1:pack网口服务端2:常规网口服务端；3:pack网口客户端;4:常规网口客户端"));
		for (auto c : m_UseCommDev)
		{
			pugi::xml_node cam_node = xNode.append_child(_T("设备"));
			cam_node.append_attribute(_T("名称")).set_value(c.first);
			cam_node.append_attribute(_T("设备ID")).set_value(c.second.nID);
			cam_node.append_attribute(_T("类型")).set_value(c.second.nType);
			cam_node.append_attribute(_T("端口号")).set_value(c.second.nPortnr);
			cam_node.append_attribute(_T("结束符")).set_value(c.second.strEnd);
			cam_node.append_attribute(_T("数据校验类型")).set_value(c.second.nCheckOutType);
			cam_node.append_attribute(_T("握手类型")).set_value(c.second.nHandShakeType);
			cam_node.append_attribute(_T("起始头")).set_value(c.second.HeadChar);
			if (c.second.nType == 0)
			{
				cam_node.append_attribute(_T("串口波特率")).set_value(c.second.nBaud);
				cam_node.append_attribute(_T("串口奇偶校验")).set_value(c.second.nParity);
				cam_node.append_attribute(_T("串口数据位长")).set_value(c.second.nDatabits);
				cam_node.append_attribute(_T("串口停止位长")).set_value(c.second.nStopbits);
				cam_node.append_attribute(_T("串口数据校验起始位")).set_value(c.second.nCheckOut);
			} 
			else
			{
				cam_node.append_attribute(_T("IP地址")).set_value(c.second.strAddres);
			}
		}
		xNode = BaseInit.append_child(_T("IO配置"));
		str = _T("输入");
		xNode.append_child(str).append_child(IOString[0][0]).text().set(In_ExtStart[0]);
		xNode.child(str).append_child(IOString[0][11]).text().set(In_ExtStart[1]);
		xNode.child(str).append_child(IOString[0][1]).text().set(In_ExtStop);
		xNode.child(str).append_child(IOString[0][2]).text().set(In_N2);
		xNode.child(str).append_child(IOString[0][3]).text().set(In_SafetyAlarm);
		for ( i = 0; i < 4; i++)
 			xNode.child(str).append_child(IOString[0][4+i]).text().set(In_SafetyBackGate[i]);

		xNode.child(str).append_child(IOString[0][8]).text().set(In_SafetyInterLock);
		xNode.child(str).append_child(IOString[0][9]).text().set(In_LaserAlarm);
		xNode.child(str).append_child(IOString[0][10]).text().set(In_LaserReady);
		xNode.child(str).append_child(_T("左旋转气缸状态正")).text().set(In_Cylinder[0][0]);
		xNode.child(str).append_child(_T("左旋转气缸状态反")).text().set(In_Cylinder[0][1]);
		xNode.child(str).append_child(_T("右旋转气缸状态正")).text().set(In_Cylinder[1][0]);
		xNode.child(str).append_child(_T("右旋转气缸状态反")).text().set(In_Cylinder[1][1]);
		xNode.child(str).append_child(_T("左治具感应状态")).text().set(In_ClampCylinder[0][0]);
		xNode.child(str).append_child(_T("左治具夹持状态")).text().set(In_ClampCylinder[0][1]);
		xNode.child(str).append_child(_T("右治具感应状态")).text().set(In_ClampCylinder[1][0]);
		xNode.child(str).append_child(_T("右治具夹持状态")).text().set(In_ClampCylinder[1][1]);
		xNode.child(str).append_child(_T("左旋转回零")).text().set(In_Home[0]);
		xNode.child(str).append_child(_T("右旋转回零")).text().set(In_Home[1]);

		xNode.child(str).append_child(_T("N2反馈模拟口")).text().set(In_AD_N2);
		xNode.child(str).append_child(_T("N2压差模拟口")).text().set(In_AD_N2Diff);
		xNode.child(str).append_child(_T("激光报警模拟口")).text().set(In_AD_LaserAlarm);
		xNode.child(str).append_child(_T("激光就绪模拟口")).text().set(In_AD_LaserReady);

		str = _T("输出");
		xNode.append_child(str).append_child(IOString[1][0]).text().set(Ou_ZBreaker[0]);
		xNode.child(str).append_child(IOString[1][15]).text().set(Ou_ZBreaker[1]);
// 		xNode.child(str).append_child(IOString[1][1]).text().set(Ou_OpenGate);
// 		xNode.child(str).append_child(IOString[1][2]).text().set(Ou_CloseGate);
		xNode.child(str).append_child(IOString[1][3]).text().set(Ou_TowerRed);
		xNode.child(str).append_child(IOString[1][4]).text().set(Ou_TowerYellow);
		xNode.child(str).append_child(IOString[1][5]).text().set(Ou_TowerGreen);
		xNode.child(str).append_child(IOString[1][6]).text().set(Ou_TowerAlarm);

		xNode.child(str).append_child(IOString[1][7]).text().set(Ou_Emv_N2);
// 		xNode.child(str).append_child(IOString[1][8]).text().set(Ou_Emv_Air);
		xNode.child(str).append_child(IOString[1][9]).text().set(Ou_LaserEnable);
// 		xNode.child(str).append_child(IOString[1][10]).text().set(Ou_GateBreaker);
		xNode.child(str).append_child(IOString[1][11]).text().set(Ou_LaserRed);
		xNode.child(str).append_child(IOString[1][12]).text().set(Ou_LaserEmg);
		xNode.child(str).append_child(IOString[1][13]).text().set(Ou_LaserOn);
		xNode.child(str).append_child(IOString[1][14]).text().set(Ou_LaserReset);
		xNode.child(str).append_child(_T("输出左旋转回零")).text().set(Ou_Home[0]);
		xNode.child(str).append_child(_T("输出右旋转回零")).text().set(Ou_Home[1]);
		xNode.child(str).append_child(_T("输出左旋转气缸正")).text().set(Ou_Cylinder[0][0]);
		xNode.child(str).append_child(_T("输出左旋转气缸反")).text().set(Ou_Cylinder[0][1]);
		xNode.child(str).append_child(_T("输出右旋转气缸正")).text().set(Ou_Cylinder[1][0]);
		xNode.child(str).append_child(_T("输出右旋转气缸反")).text().set(Ou_Cylinder[1][1]);

		xNode.child(str).append_child(_T("输出左夹持气缸松")).text().set(Ou_ClampCylinder[0][0]);
		xNode.child(str).append_child(_T("输出左夹持气缸紧")).text().set(Ou_ClampCylinder[0][1]);
		xNode.child(str).append_child(_T("输出右夹持气缸松")).text().set(Ou_ClampCylinder[1][0]);
		xNode.child(str).append_child(_T("输出右夹持气缸紧")).text().set(Ou_ClampCylinder[1][1]);

		xNode.child(str).append_child(_T("N2供气模拟口")).text().set(Ou_DA_N2);
		xNode.child(str).append_child(_T("激光模拟口")).text().set(Ou_DA_Laser);



		xNode = BaseInit.append_child(_T("运行配置"));
		xNode.append_child(_T("翻转回零超时")).text().set(nFlipHomeOverTime);
		xNode.append_child(_T("翻转气缸")).text().set(nEnableCylinder);
		xNode.append_child(_T("定时回零")).text().set(nAutoHome);
		xNode.append_child(_T("定期清洗")).text().set(nAutoCleanTimes);
		xNode.append_child(_T("气缸动作超时")).text().set(uCylinderTime);
		xNode.append_child(_T("激光器类型")).text().set(nLaserType);
		xNode.append_child(_T("任务默认超时时间")).text().set(nTaskOverTime);
		xNode.append_child(pugi::node_comment).set_value(_T("0:不启用;1~15:N个空缺判定为NG跳过;"));
		xNode.append_child(_T("空缺策略")).text().set(nKqMode);
		xNode.append_child(_T("空缺保留量")).text().set(nKqSkip);
		xNode.append_child(pugi::node_comment).set_value(_T("0:当前任务点;1:下一任务点;"));
		xNode.append_child(_T("加工异常进度状态")).text().set(nStopMode);
		xNode.append_child(pugi::node_comment).set_value(_T("0:不保存至文件;1:提示保存;2:始终保存至文件"));
		xNode.append_child(_T("提示保存")).text().set(bSaveEnable);
		xNode.append_child(pugi::node_comment).set_value(_T("记录配置文件的修改次数"));
		xNode.append_child(_T("修改留存深度")).text().set(nModifyRecord);
		xNode.append_child(pugi::node_comment).set_value(_T("0:不清理日志文件;1~n:保留N天的文件"));
		xNode.append_child(_T("定期清除记录")).text().set(nFilesKeepDays);
		xNode.append_child(_T("默认方案")).text().set(DefaultProjectName);
		xNode.append_child(pugi::node_comment).set_value(_T("仅供参考，修改无效"));
		xNode.append_child(_T("默认方案文件夹")).text().set(DefaultProjectFolder);
		xNode.append_child(_T("保存运行日志")).text().set(bSaveLog);
		xNode.append_child(_T("图像字体默认大小")).text().set(nDefaultFontSize);
		xNode.append_child(_T("蜂鸣时长")).text().set(nBuzzerTime);
		xNode.append_child(_T("红光可控")).text().set(bRedlight);
		xNode.append_child(_T("允许图像平台联动控制")).text().set(nImgMoveMode);
		xNode.append_child(_T("显示全局系统数据")).text().set(nShowGlobalData);
		xNode.append_child(_T("双偏移")).text().set(nDbOffset);

		xNode.append_child(pugi::node_comment).set_value(_T("0:ORG&&Z;1:LMT&&Z;2:LMT;3:ORG"));
		xNode.append_child(_T("平台回零模式")).text().set(nStagesHomeMode);
		xNode.append_child(_T("轴使能延时")).text().set(nDrvDelayTime);
		xNode.append_child(_T("启用安全设施")).text().set(nEnableSafetyDev);
		xNode.append_child(_T("门动作时间ms")).text().set(uGateDelayTime);
		xNode.append_child(_T("激光器追光模式")).text().set(nFollowLaser);
		xNode.append_child(_T("激光器额定功率")).text().set(fLaserMaxPower);
		xNode.append_child(_T("激光器控制电压Max")).text().set(fLaserMaxVolt);
		xNode.append_child(_T("激光器反馈电流Max")).text().set(fLaserMaxCurrent);
		xNode.append_child(_T("清洗时长ms")).text().set(nCleanTime);
		xNode.append_child(_T("清洗能量")).text().set(nCleanPower);
		xNode.append_child(_T("无球阈值")).text().set(nEmptyBall);

		xNode.append_child(pugi::node_comment).set_value(_T("0:触发时送球；1:完成后立即送球"));
		xNode.append_child(_T("送球模式")).text().set(nDisksolderMode);
		xNode.append_child(_T("碟片回零模式")).text().set(nDiskHomeMode);
		xNode.append_child(_T("供气阀值")).text().set(nSupplyN2);
		xNode.append_child(_T("供气低压阈值")).text().set(nSupplyN2Low);
		xNode.append_child(_T("模拟量低压阈值")).text().set(nValLow);
		xNode.append_child(_T("转球对射检测")).text().set(nCheckSensor);
		xNode.append_child(_T("落球超时")).text().set(nFallOverTime);
		xNode.append_child(_T("落球最低延时")).text().set(nFallMinTime);
		xNode.append_child(_T("出光时长限制")).text().set(nTimelimit);
		xNode.append_child(_T("出光延时")).text().set(nLaserOnDelay);
		xNode.append_child(_T("喷球最低延时")).text().set(nOutMinTime);
		xNode.append_child(_T("激光升压延时")).text().set(nLaserOnDelay2);
		xNode.append_child(pugi::node_comment).set_value(_T("下次送球与前次最小间隔时长"));
		xNode.append_child(_T("喘息间隔")).text().set(nDoneDelay);
		xNode.append_child(_T("试打间隔")).text().set(nTestDelay);
		xNode.append_child(_T("测试球量")).text().set(nTestBall);
		xNode.append_child(_T("拍照前延时")).text().set(nSnapDelay);
		xNode.append_child(_T("拍照后延时")).text().set(nSnapAfterDelay);
		xNode.append_child(_T("动作支持触发视觉")).text().set(nActVision);
		xNode.append_child(_T("支持多重视觉")).text().set(nEnableMulitVision);
		xNode.append_child(_T("喷嘴满耐久度")).text().set(nMaxDurability);
		xNode.append_child(_T("启用海康光源控制")).text().set(nEnableHikLight);
		xNode.append_child(_T("平台自动回零")).text().set(nPlatformAutoRzero);
		xNode.append_child(_T("等待运动完成")).text().set(nCrdWaitDone);
		xNode.append_child(_T("识别失败退料开启模式")).text().set(nVisionFailedDropOutMode);

		xNode = BaseInit.append_child(_T("可控IO"));
		for (auto&c:vEnableUseIO)
			xNode.append_child(_T("输出")).text().set(c.first);

		xNode = BaseInit.append_child(_T("平台配置"));
		xNode.append_attribute(_T("平台回零方向")).set_value(nHomeDir);
		xNode.append_attribute(_T("平台坐标方向")).set_value(nAxDirType);
		xNode.append_attribute(_T("平台脉冲分辨率")).set_value(nPPU);
		xNode.append_attribute(_T("旋转脉冲分辨率")).set_value(rPPU);
		xNode.append_attribute(_T("脉冲到位误差")).set_value(fPosError);
		xNode.append_attribute(_T("安全位容差")).set_value(fTolerance);
		xNode.append_attribute(_T("空跑速度")).set_value(Run_VEL[0]);
		xNode.append_attribute(_T("加工速度")).set_value(Run_VEL[1]);
		xNode.append_attribute(_T("空跑加速度")).set_value(Run_ACC[0]);
		xNode.append_attribute(_T("加工加速度")).set_value(Run_ACC[1]);
		xNode.append_attribute(_T("旋转速度")).set_value(Run_VEL[2]);
		xNode.append_attribute(_T("旋转加速度")).set_value(Run_ACC[2]);
		for (i = 0; i < 3; ++i)
		{
			str.Format(_T("Home_Vel_%c"), 88 + i);
			xNode.append_child(str).text().set(HOME_VEL[i]);
			str.Format(_T("Home_Acc_%c"), 88 + i);
			xNode.append_child(str).text().set(HOME_ACC[i]);
		}
		str.Format(_T("Home_Vel_R"));
		xNode.append_child(str).text().set(HOME_VEL[3]);
		str.Format(_T("Home_Acc_R"));
		xNode.append_child(str).text().set(HOME_ACC[3]);

		for (i = 0; i < 3; ++i)
		{
			str.Format(_T("单轴_%c_速度"), 88 + i);
			xNode.append_child(str).text().set(SingleAx_VEL[i]);
			str.Format(_T("单轴_%c_加速度"), 88 + i);
			xNode.append_child(str).text().set(SingleAx_ACC[i]);
		}

		for ( i = 0; i < 6; i++)
		{
			str.Format(_T("轴%d负软限位"), 1 + i);
			xNode.append_child(str).text().set(dSoftLimit[i][0]);
			str.Format(_T("轴%d正软限位"), 1 + i);
			xNode.append_child(str).text().set(dSoftLimit[i][1]);
		}
		str.Format(_T("Z轴_安全位容差_上"));
		xNode.append_child(str).text().set(dTolerance_zUp);
		str.Format(_T("Z轴_安全位容差_下"));
		xNode.append_child(str).text().set(dTolerance_zAbs);

		str.Format(_T("视觉偏移Dx阀值"));
		xNode.append_child(str).text().set(dVisionOffsetX);
		str.Format(_T("视觉偏移Dy阀值"));
		xNode.append_child(str).text().set(dVisionOffsetY);
		str.Format(_T("视觉偏移Dr阀值"));
		xNode.append_child(str).text().set(dVisionAngle);

		xNode = BaseInit.append_child(_T("相机配置"));
		xNode.append_attribute(_T("多相机视图风格")).set_value(nCameraViewStyle);
		xNode.append_attribute(_T("风格说明")).set_value(_T("0:单画面;1:并列多画面;2:大小环绕1;3:大小环绕2;4:大小环绕3"));
		xNode.append_attribute(_T("默认x像素精度")).set_value(fupxu);
		xNode.append_attribute(_T("默认y像素精度")).set_value(fupyu);
		xNode.append_attribute(_T("默认座标系偏角")).set_value(fAngle);
		xNode.append_child(pugi::node_comment).set_value(_T("每个相机参数必须以相机名称开始，后续参数无顺序要求\n\t"));
		for (auto c : m_UseCamera)
		{
			pugi::xml_node cam_node = xNode.append_child(_T("相机"));
			cam_node.append_attribute(_T("名称")).set_value(c.first);
			cam_node.append_attribute(_T("自动曝光")).set_value(c.second.bAutoExp);
			cam_node.append_attribute(_T("固定曝光")).set_value(c.second.nExposure);
			cam_node.append_attribute(_T("图像翻转")).set_value(c.second.nMirror);
			cam_node.append_attribute(_T("采集模式标识")).set_value(c.second.bAcqMode);
			cam_node.append_attribute(_T("相机缓存帧数")).set_value(c.second.nBufferCounter);
			cam_node.append_attribute(_T("相机帧率")).set_value(c.second.nFps);
			cam_node.append_attribute(_T("像素x精度")).set_value(c.second.upxu);
			cam_node.append_attribute(_T("像素y精度")).set_value(c.second.upyu);
			cam_node.append_attribute(_T("座标系偏角")).set_value(c.second.fAngle);
			if (c.second.nCameraID>>4)
			{
				cam_node.append_attribute(_T("相机默认标识")).set_value(c.second.nCameraID);
			}
			i = 1;
			for (auto&dm:c.second.CalibMatrix)
			{
				str.Format(_T("CM%d"), i++);
				cam_node.append_attribute(str).set_value(dm,6);
			}
		}
		xNode = BaseInit.append_child(_T("九点标定配置"));
		i = 1;
		for (auto& p : vClibration.vActionPoint)
		{
			str.Format(_T("点%d"),i);
			pugi::xml_node ui_node = xNode.append_child(str);
			ui_node.append_attribute(_T("偏移X")).set_value(p.EndPoint[0],4);
			ui_node.append_attribute(_T("偏移Y")).set_value(p.EndPoint[1],4);
			i++;
		}
		xNode = BaseInit.append_child(_T("光源配置"));
		for (auto& p : vLightValue)
		{
			str.Format(_T("光源%d"), p.first + 1);
			xNode.append_child(str).text().set((UINT)p.second&0xff);
			xNode.child(str).append_attribute(_T("初始灭")).set_value((p.second >> 8) ? true : false);
		}
		xNode = BaseInit.append_child(_T("指示器颜色配置"));
		for (auto& p : cfg_RunColor)
		{
			CString str_attr;
			str.Format(_T("颜色%d"), p.first);
			str_attr.Format(_T("0x%06X"), p.second);
			xNode.append_child(str).text().set(str_attr);
		}

		Run_Status.append_child(_T("来料计数")).text().set(nlQuantity[0]);
		Run_Status.append_child(_T("加工计数")).text().set(nlQuantity[1]);
		Run_Status.append_child(_T("演示模式")).text().set(nDemoMode);
		xNode = Run_Status.append_child(_T("图像窗口显示模式"));

		for (auto& p : vImgViewZoom)
		{
			pugi::xml_node ui_node = xNode.append_child(_T("窗口"));
			ui_node.append_attribute(_T("缩放类型")).set_value(p.nZoomType);
			ui_node.append_attribute(_T("缩放比例")).set_value(p.fZoom);
			ui_node.append_attribute(_T("缩放上限")).set_value(p.fZoomlimit[1]);
			ui_node.append_attribute(_T("缩放下限")).set_value(p.fZoomlimit[0]);
			ui_node.append_attribute(_T("偏移X")).set_value(p.offset.cx);
			ui_node.append_attribute(_T("偏移Y")).set_value(p.offset.cy);
		}
		SaveDocumentAtomic(doc,strFileName, _T("\t"), pugi::format_indent | pugi::format_no_empty_element_tags);
	}
	return LoadPrjData(DefaultProjectName,bLoadSave);
}

BOOL CMachineParam::LoadHikXml(CString strFileName, BOOL bLoadSave)
{
	pugi::xml_document doc;
	pugi::xml_node root;
	pugi::xml_node BaseInit;
	pugi::xml_node xNode;
	int i(0);
	USHORT j(0);
	CString str;
	if (strFileName.IsEmpty())
		strFileName = m_szCurrentFolder + _T("标定文件.xml");//
	pugi::xml_parse_result result = doc.load_file(strFileName, pugi::parse_default | pugi::parse_declaration
		| pugi::parse_comments
		, pugi::encoding_auto);
	if (result.status != pugi::status_ok)
	{
		str.Format(_T("打开%s文件失败：%d"), strFileName, result.status);
		AfxMessageBox(str);
		return FALSE;
	}
	root = doc.child(_T("CalibInfo"));
	if (bLoadSave)//Load//
	{
		BaseInit = root.child(_T("CalibInputParam"));
		xNode = BaseInit.find_child_by_attribute(_T("ParamName"), _T("PixelPrecision"));
		if (xNode)
		{
			fupxu = xNode.child(_T("ParamValue")).text().as_float();
			if (fupxu < ZERO_FL)
				fupxu = 1;
			fupyu = fupxu;
		}
		else
		{
			AfxMessageBox(_T("获取像素精度失败!"));
			return FALSE;
		}
		BaseInit = root.child(_T("CalibOutputParam"));
		xNode = BaseInit.child(_T("CalibFloatListParam"));
		if (!xNode)
		{
			AfxMessageBox(_T("获取转换矩阵失败!"));
			return FALSE;
		}
		m_CalibMatrix.clear();
		for (pugi::xml_node cal_node : xNode)
		{
			m_CalibMatrix.push_back(cal_node.text().as_float());
		}
		if (m_CalibMatrix.size()>3)
		{
			double dAngle = atan2(m_CalibMatrix[3], m_CalibMatrix[0]);
			fAngle =ArcRadian(dAngle);
		}
	}
	else
	{
		BaseInit = root.child(_T("CalibOutputParam"));
		xNode = BaseInit.child(_T("CalibFloatListParam"));
		if (!xNode)
		{
			AfxMessageBox(_T("获取转换矩阵失败!"));
			return FALSE;
		}
		for (pugi::xml_node cal_node : xNode)
		{
			if(j==m_CalibMatrix.size())
				break;
			cal_node.text().set(m_CalibMatrix[j++],4);
		}
		doc.save_file(strFileName, _T("\t"), pugi::format_indent | pugi::format_no_empty_element_tags);
	}
	return TRUE;
}

BOOL CMachineParam::LoadCleanData(BOOL bIn_Out)
{
	UINT i(0), j(0);
	UINT num(0);
	CFile file;
	CFileException fileEx;
	CString str;
	CString FilePathName;

	FilePathName = m_szCurrentFolder + _T("Clean.dat");
	if (bIn_Out)//
	{
		if (!file.Open(FilePathName, CFile::modeRead, &fileEx))
			return FALSE;
		file.Read(fCleanRang, sizeof(fCleanRang));
		file.Read(&num, sizeof(num));
		ProcessPackage pp;
		UserCPP.clear();
		for (i = 0; i < num; i++)
		{
			file.Read(&pp, sizeof(ProcessPackage_BASE));
			file.Read(&pp.cAction.nOverTime, sizeof(j));
			j = 0;
			file.Read(&j, sizeof(j));
			pp.cAction.nCount = j;
			pp.cAction.vAction.resize(j);
			for (auto& va : pp.cAction.vAction)
			{
				file.Read(&va, sizeof(_ProcessAction_NODE));
				j = 0;
				file.Read(&j, sizeof(j));
				va.vActionPoint.resize(j);
				file.Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
				j = 0;
				file.Read(&j, sizeof(j));
				va.vExtParam.resize(j);
				file.Read(va.vExtParam.data(), j * sizeof(int));

			}
			UserCPP[i] = pp;
		}
		if (!num)
		{
			ZeroMemory(&pp, sizeof(ProcessPackage_BASE));
			pp.cAction.nCount = 0;
			pp.cAction.nOverTime = nTaskOverTime;
			UserCPP[i] = pp;
		}
		file.Close();
	}
	else
	{
		if (IsFileExisted(FilePathName))
			PrjFilesOP(FilePathName, m_szCurrentFolder + _T("last_Clean.bk"), 1);
		CString tempPathName = m_szCurrentFolder + _T("Clean.bk");
		if (!file.Open(FilePathName, CFile::modeCreate | CFile::modeWrite /* | CFile::osNoBuffer */ | CFile::osWriteThrough, &fileEx))
			return FALSE;
		file.Write(fCleanRang, sizeof(fCleanRang));
		num = UserCPP.size();
		if (!num)
		{
			ProcessPackage pp;
			ZeroMemory(&pp, sizeof(ProcessPackage_BASE));
			pp.cAction.nCount = 0;
			pp.cAction.nOverTime = nTaskOverTime;
			UserCPP[0] = pp;
			num = 1;
		}
		file.Write(&num, sizeof(num));
		for (auto& pp : UserCPP)
		{
			file.Write(&pp.second, sizeof(ProcessPackage_BASE));
			file.Write(&pp.second.cAction.nOverTime, sizeof(j));
			j = pp.second.cAction.vAction.size();
			file.Write(&j, sizeof(j));
			for (auto& va : pp.second.cAction.vAction)
			{
				file.Write(&va, sizeof(_ProcessAction_NODE));
				j = va.vActionPoint.size();
				file.Write(&j, sizeof(j));
				file.Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
				j = va.vExtParam.size();
				file.Write(&j, sizeof(j));
				file.Write(va.vExtParam.data(), j * sizeof(int));
			}
			file.Write(&i, sizeof(j));
			i++;
		}

		file.Flush();
		file.Close();
		PrjFilesOP(FilePathName, tempPathName, 4);
	}

	return TRUE;
}

BOOL CMachineParam::Get(CString str_Name, CString& str_Value)
{
	CString str_temp;
	CString str_content;
	if (str_Name == _T("支持硬件"))
	{
		str_Value.Format(_T("支持硬件:0x%X;"), m_BaseCfg.nModeSupport);
		if (m_BaseCfg.nModeSupport & 0x001)
			str_Value += _T("相机;");

		if (m_BaseCfg.nModeSupport & 0x010)
			str_Value += _T("打标卡;");
	} 
	else if(str_Name == _T("密码"))
		str_Value.Format(_T("技术员:%d;工程师:%d;"), m_PrjCfg.Magic[0], m_PrjCfg.Magic[1]);
	else if (str_Name == _T("转球对射检测"))
	{
		str_Value.Format(_T("转球对射检测=%d"), nCheckSensor);
	}
	else if (str_Name == _T("拍照前延时"))
	{
		str_Value.Format(_T("拍照前延时=%dms"), nSnapDelay);
	}
	else if (str_Name == _T("拍照后延时"))
	{
		str_Value.Format(_T("拍照后延时=%dms"), nSnapAfterDelay);
	}
	else if (str_Name == _T("落球最低延时"))
	{
		str_Value.Format(_T("落球最低延时=%dms"), nFallMinTime);
	}
	else if (str_Name == _T("落球超时"))
	{
		str_Value.Format(_T("落球超时=%dms"), nFallOverTime);
	}
	else if (str_Name == _T("出光延时"))
	{
		str_Value.Format(_T("出光延时=%dms"), nLaserOnDelay);
	}
	else if (str_Name == _T("完成延时"))
	{
		str_Value.Format(_T("完成延时=%dms"), nDoneDelay);
	}
	else if (str_Name == _T("喷嘴满耐久度"))
	{
		str_Value.Format(_T("喷嘴满耐久度=%d次"), nMaxDurability);
	}
	else if (str_Name == _T("旋转速度"))
	{
		str_Value.Format(_T("旋转速度=%.0f次/每秒"), Run_VEL[2]);
	}
	else if (str_Name == _T("旋转加速度"))
	{
		str_Value.Format(_T("旋转加速度=%.0f"), Run_ACC[2]);
	}
	else if (str_Name == _T("试打间隔"))
	{
		str_Value.Format(_T("试打间隔=%dms"), nTestDelay);
	}
	else if (str_Name == _T("喷球最低延时"))
	{
		str_Value.Format(_T("喷球最低延时=%dms"), nOutMinTime);
	}
	else if (str_Name == _T("独立供气压模式"))
	{
		str_Value.Format(_T("独立供气压模式=%d"), m_PrjCfg.bFixedN2Mode);
	}
	else if (str_Name == _T("压差数据记录时长"))
	{
		str_Value.Format(_T("压差数据记录时长=%dms"), nTunRecord * 5);
	}
	else if (str_Name == _T("空缺策略"))
	{
		str_Value.Format(_T("空缺策略=%d"), nKqMode);
	}
	else if (str_Name == _T("空缺保留量"))
	{
		str_Value.Format(_T("空缺保留量=%d"), nKqSkip);
	}
	else if (str_Name == _T("调试模式"))
	{
		str_Value.Format(_T("调试模式=%d"), nDebugMode);
	}
	else
		return FALSE;
	return TRUE;
}

BOOL CMachineParam::Set(CString str_Name, CString& str_Value)
{
	BOOL bSuccess(FALSE);
	CString str_type;
	CString str_content;
	int nValue(0);
	if (str_Name == _T("支持硬件"))
	{
		if (StrToIntEx(str_Value, STIF_SUPPORT_HEX, &nValue))
		{
			m_BaseCfg.nModeSupport = nValue;
			bSuccess = TRUE;
			str_Value.Format(_T("支持硬件=0x%X"), m_BaseCfg.nModeSupport);
		}
	}
	else if (str_Name == _T("支持相机"))
	{
		if (StrToIntEx(str_Value, STIF_SUPPORT_HEX, &nValue))
		{
			if (nValue)
				m_BaseCfg.nModeSupport |= 0x01;
			else
				m_BaseCfg.nModeSupport &= 0xFFFE;
			bSuccess = TRUE;
		}
	}
	else if (str_Name == _T("支持打标卡"))
	{
		if (StrToIntEx(str_Value, STIF_SUPPORT_HEX, &nValue))
		{
			if (nValue)
				m_BaseCfg.nModeSupport |= 1 << 4;
			else
				m_BaseCfg.nModeSupport &= 0xFFEF;
			bSuccess = TRUE;
		}
	}
	else if (str_Name == _T("转球对射检测"))
	{
		nCheckSensor = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("转球对射检测=%d"), nCheckSensor);
	}
	else if (str_Name == _T("拍照前延时"))
	{
		nSnapDelay = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("拍照前延时=%dms"), nSnapDelay);
	}
	else if (str_Name == _T("拍照后延时"))
	{
		nSnapAfterDelay = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("拍照后延时=%dms"), nSnapAfterDelay);
	}
	else if (str_Name == _T("落球最低延时"))
	{
		nFallMinTime = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("落球最低延时=%dms"), nFallMinTime);
	}
	else if (str_Name == _T("喷球最低延时"))
	{
		nOutMinTime = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("喷球最低延时=%dms"), nOutMinTime);
	}
	else if (str_Name == _T("落球超时"))
	{
		nFallOverTime = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("落球超时=%dms"), nFallOverTime);
	}
	else if (str_Name == _T("出光延时"))
	{
		nLaserOnDelay = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("出光延时=%dms"), nLaserOnDelay);
	}
	else if (str_Name == _T("激光升压延时"))
	{
		nLaserOnDelay2 = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("激光升压延时=%dms"), nLaserOnDelay2);
	}
	else if (str_Name == _T("完成延时"))
	{
		nDoneDelay = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("完成延时=%dms"), nDoneDelay);
	}
	else if (str_Name == _T("试打间隔"))
	{
		nTestDelay = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("试打间隔=%dms"), nTestDelay);
	}
	else if (str_Name == _T("压差数据记录时长"))
	{
		nTunRecord = STR_INT(str_Value)*0.2;
		bSuccess = TRUE;
		str_Value.Format(_T("压差数据记录时长=%dms"), nTunRecord*5);
	}
	else if (str_Name == _T("喷嘴满耐久度"))
	{
		nMaxDurability = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("喷嘴满耐久度=%u次"), nMaxDurability);
	}
	else if (str_Name == _T("独立供气压模式"))
	{
		m_PrjCfg.bFixedN2Mode = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("独立供气压模式=%d"), m_PrjCfg.bFixedN2Mode);
	}
	else if (str_Name == _T("空缺策略"))
	{
		nKqMode = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("空缺策略=%d"), nKqMode);
	}
	else if (str_Name == _T("空缺保留量"))
	{
		nKqSkip = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("空缺保留量=%d"), nKqSkip);
	}
	else if (str_Name == _T("旋转速度"))
	{
		Run_VEL[2] = STR_DOUBLE(str_Value);
		if (Run_VEL[2] < 1) {
			Run_VEL[2] = 1;
		}			
		bSuccess = TRUE;
		str_Value.Format(_T("旋转速度=%.1f次/每秒"), Run_VEL[2]);
	}
	else if (str_Name == _T("旋转加速度"))
	{
		Run_ACC[2] = STR_DOUBLE(str_Value);
		if (Run_ACC[2] < Run_VEL[2])
			Run_ACC[2] = Run_VEL[2];
		bSuccess = TRUE;
		str_Value.Format(_T("旋转加速度=%.1f"), Run_ACC[2]);
	}
	else if (str_Name == _T("脉冲到位误差"))
	{
		fPosError = STR_DOUBLE(str_Value);
		if (fPosError < 1)
			fPosError = 1;
		bSuccess = TRUE;
		str_Value.Format(_T("脉冲到位误差=%.0f个脉冲"), fPosError);
	}
	else if (str_Name == _T("安全位容差"))
	{
		fTolerance = STR_DOUBLE(str_Value);
		if (fTolerance < 0.005)
			fTolerance = 0.005;
		bSuccess = TRUE;
		str_Value.Format(_T("安全位容差=%.3f"), fTolerance);
	}
	else if (str_Name == _T("Z轴_安全位容差_上"))
	{
		dTolerance_zUp = STR_DOUBLE(str_Value);
		if (dTolerance_zUp < 0.005)
			dTolerance_zUp = 0.005;
		bSuccess = TRUE;
		str_Value.Format(_T("Z轴_安全位容差_上=%.3f"), dTolerance_zUp);
	}
	else if (str_Name == _T("Z轴_安全位容差_下"))
	{
		dTolerance_zAbs = STR_DOUBLE(str_Value);
		if (dTolerance_zAbs < 0.005)
			dTolerance_zAbs = 0.005;
		bSuccess = TRUE;
		str_Value.Format(_T("Z轴_安全位容差_下=%.3f"), dTolerance_zAbs);
	}
	else if (str_Name == _T("无bond"))
	{
		nSkipBond = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("无bond=%d"), nSkipBond);
	}
	else if (str_Name == _T("额定功率"))
	{
		fLaserMaxPower = STR_DOUBLE(str_Value);
		if (fLaserMaxPower < 1)
			fLaserMaxPower = 1;
		bSuccess = TRUE;
		str_Value.Format(_T("额定功率=%.1fW"), fLaserMaxPower);
	}
	else if (str_Name == _T("调试模式"))
	{
		nDebugMode = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("调试模式=%d"), nDebugMode);
	}
	else if (str_Name == _T("门动作时间"))
	{
		uGateDelayTime = STR_INT(str_Value);
		bSuccess = TRUE;
		str_Value.Format(_T("门动作时间=%dms"), uGateDelayTime);
	}
	else if (str_Name == _T("擦拭台宽X"))
	{
		fCleanRang[0] = abs(STR_DOUBLE(str_Value)) * 0.5;
		bSuccess = TRUE;
		str_Value.Format(_T("擦拭台宽X=%.3f"), fCleanRang[0]);
		}
	else if (str_Name == _T("擦拭台长Y"))
	{
		fCleanRang[1] = abs(STR_DOUBLE(str_Value)) * 0.5;
		bSuccess = TRUE;
		str_Value.Format(_T("擦拭台长Y=%.3f"), fCleanRang[1]);
		}

	return bSuccess;
}

BOOL CMachineParam::ActNodeRW(CFile * pfile, CProcessAction& tp, BYTE ReadorWrite)
{
	UINT i(0), j(0);
	if (!pfile)
		return FALSE;
	//任务点
	if (!ReadorWrite)
	{
		pfile->Read(&tp.nCount, sizeof(UINT));
		pfile->Read(&tp.nOverTime, sizeof(UINT));
		tp.vAction.resize(tp.nCount);
		for (auto&va : tp.vAction)
		{
			pfile->Read(&va, sizeof(_ProcessAction_NODE));
			pfile->Read(&j, sizeof(j));
			va.vActionPoint.resize(j);
			pfile->Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
			if (m_PrjCfg.nVersion > 2)
			{
				j = 0;
				pfile->Read(&j, sizeof(j));
				va.vExtParam.resize(j);
				pfile->Read(va.vExtParam.data(), j * sizeof(int));
			}
		}
	}
	else
	{
		j = tp.vAction.size();
		pfile->Write(&j, sizeof(j));
		pfile->Write(&tp.nOverTime, sizeof(j));
		for (auto&va : tp.vAction)
		{
			pfile->Write(&va, sizeof(_ProcessAction_NODE));
			j = va.vActionPoint.size();
			pfile->Write(&j, sizeof(j));
			pfile->Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
			j = va.vExtParam.size();
			pfile->Write(&j, sizeof(j));
			pfile->Write(va.vExtParam.data(), j * sizeof(int));
		}
	}
	return TRUE;
}

BOOL CMachineParam::TaskNodeRW(CFile * pfile, CTaskPoint& tp, BYTE ReadorWrite)
{
	UINT i(0), j(0);
	if (!pfile)
		return FALSE;
	//任务点
	if (!ReadorWrite)
	{
		pfile->Read(&tp.nCount, sizeof(UINT));
		tp.vTaskList.resize(tp.nCount);
		for (auto&v : tp.vTaskList)
		{
			pfile->Read(&v, sizeof(_TaskNode));
			pfile->Read(&v.cAction.nCount, sizeof(UINT));
			pfile->Read(&v.cAction.nOverTime, sizeof(UINT));
			v.cAction.vAction.resize(v.cAction.nCount);
			for (auto&va : v.cAction.vAction)
			{
				pfile->Read(&va, sizeof(_ProcessAction_NODE));
				pfile->Read(&j, sizeof(j));
				va.vActionPoint.resize(j);
				pfile->Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
				if (m_PrjCfg.nVersion > 2)
				{
					j = 0;
					pfile->Read(&j, sizeof(j));
					va.vExtParam.resize(j);
					pfile->Read(va.vExtParam.data(), j * sizeof(int));
				}
			}
			if (m_PrjCfg.nVersion > 1)
			{
				//前置动作
				pfile->Read(&v.cPreAction.nCount, sizeof(j));
				pfile->Read(&v.cPreAction.nOverTime, sizeof(j));
				v.cPreAction.vAction.resize(v.cPreAction.nCount);
				for (auto& va : v.cPreAction.vAction)
				{
					pfile->Read(&va, sizeof(_ProcessAction_NODE));
					j = 0;
					pfile->Read(&j, sizeof(j));
					va.vActionPoint.resize(j);
					pfile->Read(va.vActionPoint.data(), j * sizeof(TrackPoint));
					if (m_PrjCfg.nVersion > 2)
					{
						j = 0;
						pfile->Read(&j, sizeof(j));
						va.vExtParam.resize(j);
						pfile->Read(va.vExtParam.data(), j * sizeof(int));
					}
				}
			}
		}
	}
	else
	{
		i = tp.vTaskList.size();
		pfile->Write(&i, sizeof(i));
		for (auto& c : tp.vTaskList)
		{
			pfile->Write(&c, sizeof(_TaskNode));
			j = c.cAction.vAction.size();
			pfile->Write(&j, sizeof(j));
			pfile->Write(&c.cAction.nOverTime, sizeof(j));
			for (auto&va : c.cAction.vAction)
			{
				pfile->Write(&va, sizeof(_ProcessAction_NODE));
				j = va.vActionPoint.size();
				pfile->Write(&j, sizeof(j));
				pfile->Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
				j = va.vExtParam.size();
				pfile->Write(&j, sizeof(j));
				pfile->Write(va.vExtParam.data(), j * sizeof(int));
			}
			j = c.cPreAction.vAction.size();
			pfile->Write(&j, sizeof(j));
			pfile->Write(&c.cPreAction.nOverTime, sizeof(j));
			for (auto& va : c.cPreAction.vAction)
			{
				pfile->Write(&va, sizeof(_ProcessAction_NODE));
				j = va.vActionPoint.size();
				pfile->Write(&j, sizeof(j));
				pfile->Write(va.vActionPoint.data(), j * sizeof(TrackPoint));
				j = va.vExtParam.size();
				pfile->Write(&j, sizeof(j));
				pfile->Write(va.vExtParam.data(), j * sizeof(int));
			}
		}
	}
	return TRUE;
}
