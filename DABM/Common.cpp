#include "stdafx.h"
#include "Common.h"


CCommon::CCommon()
{
}


CCommon::~CCommon()
{
}

double CCommon::randf(double min, double max)
{
	int minInteger = (int)(min * 10000);
	int maxInteger = (int)(max * 10000);
	int randInteger = rand()*rand();
	int diffInteger = maxInteger - minInteger;
	int resultInteger = randInteger % diffInteger + minInteger;
	return resultInteger* 0.0001;
}

COLORREF CCommon::GetColorBisector(USHORT nGroup, USHORT nIndex, BYTE bComplementary)
{
	static std::map<USHORT, COLORREF> mapColor;
	static std::vector<USHORT> vCircle;
	if (nGroup % 3)
		nGroup += 3 - (nGroup % 3);
	if (!nGroup)
		nGroup = mapColor.size();
	nGroup %= 1531;
	if (3 > nGroup)
		nGroup = 3;
	nIndex %= nGroup;
	if (mapColor.size() ^ nGroup)
	{
		USHORT nIn;
		int nid = 0;
		mapColor.clear();
		vCircle.assign(nGroup, 0);
		float dx = 6.0 / nGroup;
		for (nIn = 0; nIn < nGroup;)
		{
			for (BYTE i = 0; i < 3; i++)
			{
				float dang = nid*dx;
				float tr, tg, tb;
				tr = tg = tb = 1;
				if (0 <= dang && dang < 1) { tr = 1; tg = dang; tb = 0; }
				else if (1 <= dang && dang < 2) { tr = 2 - dang; tg = 1; tb = 0; }
				else if (2 <= dang && dang < 3) { tr = 0; tg = 1; tb = dang - 2; }
				else if (3 <= dang && dang < 4) { tr = 0; tg = 4 - dang; tb = 1; }
				else if (4 <= dang && dang < 5) { tr = dang - 4; tg = 0;  tb = 1; }
				else if (5 <= dang && dang < 6) { tr = 1; tg = 0;  tb = 6 - dang; }
				mapColor[nIn] = RGB(tr * 255, tg * 255, tb * 255);
				nIn++;
				if (vCircle.at(nid))
				{
					CString str;
					str.Format(_T("出错了--位置：%d重复了\r\n"), nid);
					TraceMsg(str);
				}
				vCircle.at(nid) = nIn;
				if (i < 2)
				{
					nid += (nGroup / 3);
					nid %= nGroup;
				}
				else
				{
					nid += (nGroup / 2);
					nid %= nGroup;
				}
			}
			if (nIn < nGroup)
			{
				for (USHORT i = 0; vCircle.at(nid) && (i < nGroup); i++)
				{
					nid++;
					nid %= nGroup;
				}
			}
		}
	}
	if (bComplementary)
		return mapColor[nIndex];
	return mapColor[vCircle.at(nIndex) - 1];
}

CString CCommon::GetAppVersion(LPCTSTR szFileName)
{
	CString m_csProductVersion(_T(""));
	TCHAR szFilePath[MAX_PATH];
	if (szFileName == NULL)
	{
		memset(szFilePath, 0, MAX_PATH);
		::GetModuleFileName(NULL, szFilePath, MAX_PATH);
		szFileName = szFilePath;
	}

	/* 获得版本信息大小 */
	DWORD dwHandle, InfoSize;
	InfoSize = ::GetFileVersionInfoSize(szFileName, &dwHandle); //获取版本信息总体的大小

	if (InfoSize == 0)
	{
		m_csProductVersion.Format(_T("None VerSion Supprot%x"),GetLastError());
		AfxMessageBox(m_csProductVersion);
		return m_csProductVersion;
	}

	char *InfoBuf = new char[InfoSize];
	::GetFileVersionInfo(szFileName, 0, InfoSize, InfoBuf); //获得生成文件使用的代码页及文件版本

	unsigned int  cbTranslate = 0;

	/* 该结构用于获得版本信息的语言信息 */
	struct LANGANDCODEPAGE
	{
		WORD wLanguage;
		WORD wCodePage;
	} *lpTranslate;

	::VerQueryValue(InfoBuf, TEXT("\\VarFileInfo\\Translation"), (LPVOID*)&lpTranslate, &cbTranslate);

	for (UINT i = 0; i < (cbTranslate / sizeof(struct LANGANDCODEPAGE)); i++)
	{
		TCHAR  SubBlock[200];
		wsprintf(SubBlock,
			TEXT("\\StringFileInfo\\%04x%04x\\FileVersion"),
			lpTranslate[i].wLanguage,
			lpTranslate[i].wCodePage);
		void *lpBuffer = NULL;
		unsigned int dwBytes = 0;
		VerQueryValue(InfoBuf,
			SubBlock,
			&lpBuffer,
			&dwBytes);
		CString strTemp = (LPCTSTR)lpBuffer;
		m_csProductVersion += strTemp;
	}

	delete[] InfoBuf;
	return m_csProductVersion;
}

BOOL CCommon::KillProcessByName(LPCTSTR szFileName)
{
	PROCESSENTRY32 pe;
	HANDLE hProcesses;
	pe.dwSize = sizeof(PROCESSENTRY32);
	CString strFileName(szFileName);
	strFileName.MakeLower();

	// 创建进程快照
	hProcesses = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcesses == INVALID_HANDLE_VALUE)
		return FALSE;
	// 获取第一个进程实例
	BOOL isExist = ::Process32First(hProcesses, &pe);
	CString strName;
	while (isExist)
	{
		strName = pe.szExeFile;
		strName.MakeLower();
		if (-1 != strFileName.Find(strName))
		{
			HANDLE hProcessexe = ::OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);	//获取进程句柄
			::TerminateProcess(hProcessexe, 0); //结束进程
			CloseHandle(hProcessexe);
		}
		// 遍历下一个进程实例
		isExist = ::Process32Next(hProcesses, &pe);
	}

	CloseHandle(hProcesses);

	return TRUE;
}

BOOL CCommon::FindProcessByName(LPCTSTR szFileName, PROCESSENTRY32& pe)
{
	// 采用进程快照枚举进程的方法查找指定名称进程
	HANDLE hProcesses;
	pe.dwSize = sizeof(PROCESSENTRY32);
	CString strFileName(szFileName);
	strFileName.MakeLower();

	// 创建进程快照
	hProcesses = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcesses == INVALID_HANDLE_VALUE)
		return FALSE;
	// 获取第一个进程实例
	BOOL isExist = ::Process32First(hProcesses, &pe);
	BOOL isRunning = FALSE;
	CString strName;
	while (isExist)
	{
		strName = pe.szExeFile;
		strName.MakeLower();
		if (-1 != strFileName.Find(strName))
		{
			isRunning = TRUE;
			break;
		}
		// 遍历下一个进程实例
		isExist = ::Process32Next(hProcesses, &pe);
	}

	CloseHandle(hProcesses);

	return isRunning;
}
/************************************************************************/
/* 函数说明：释放资源中某类型的文件
/* 参    数：新文件名、资源ID、资源类型
/* 返 回 值：成功返回TRUE，否则返回FALSE
/************************************************************************/
BOOL  CCommon::ReleaseRes(CString strFileName, WORD wResID, CString strFileType)
{
	// 资源大小  
	DWORD   dwWrite = 0;
	// 查找资源文件中、加载资源到内存、得到资源大小  
	HRSRC   hrsc = FindResource(NULL, MAKEINTRESOURCE(wResID), strFileType);
	if (!hrsc)
		return FALSE;
	HGLOBAL hG = LoadResource(NULL, hrsc);
	if (!hG)
		return FALSE;
	DWORD   dwSize = SizeofResource(NULL, hrsc);
	if (!dwSize)
		return FALSE;

	// 创建文件  
	HANDLE  hFile = CreateFileW(strFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL,
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}


	// 写入文件  
	WriteFile(hFile, hG, dwSize, &dwWrite, NULL);
	CloseHandle(hFile);
	return TRUE;
}
//0x5fe6ec85e7de30da
float CCommon::SqrtByCarmack(float number)
{
	int i;
	float x2, y;
	const float threehalfs = 1.5F;

	x2 = number * 0.5F;
	y = number;
	i = *(int *)&y;
	i = 0x5f375a86 - (i >> 1);
	y = *(float *)&i;
	y = y * (threehalfs - (x2 * y * y));
	y = y * (threehalfs - (x2 * y * y));
	y = y * (threehalfs - (x2 * y * y));
	return number*y;
}

CRect CCommon::GetPolyOutRect(vector<POINT>& vContour)
{
	CRect rc(0,0,0,0);
	
	for (auto& pt:vContour)
	{
		if (rc.left > pt.x)
			rc.left = pt.x;
		if (rc.right < pt.x)
			rc.right = pt.x;
		if (rc.top > pt.y)
			rc.top = pt.y;
		if (rc.bottom < pt.y)
			rc.bottom = pt.y;
	}
	return rc;
}

BOOL CCommon::ImageCopy(CImage &destImage, const CImage &srcImage)
{
	int i;//循环变量  
	if (srcImage.IsNull())
		return FALSE;
	//源图像参数  
	BYTE* srcPtr = (BYTE*)srcImage.GetBits();
	int srcBitsCount = srcImage.GetBPP();
	int srcWidth = srcImage.GetWidth();
	int srcHeight = srcImage.GetHeight();
	int srcPitch = srcImage.GetPitch();
	//销毁原有图像  
	if (!destImage.IsNull())
	{
		destImage.Destroy();
	}
	//创建新图像  
	if (srcBitsCount == 32)   //支持alpha通道  
	{
		destImage.Create(srcWidth, -srcHeight, srcBitsCount, 1);
	}
	else
	{
		destImage.Create(srcWidth, -srcHeight, srcBitsCount, 0);
	}
	//加载调色板  
	if (srcBitsCount <= 8 && srcImage.IsIndexed())//需要调色板  
	{
		RGBQUAD pal[256] = {0};
		int nColors = srcImage.GetMaxColorTableEntries();
		if (nColors > 0)
		{
			srcImage.GetColorTable(0, nColors, pal);
			destImage.SetColorTable(0, nColors, pal);//复制调色板程序  
		}
	}
	//目标图像参数  
	BYTE *destPtr = (BYTE*)destImage.GetBits();
	int destPitch = destImage.GetPitch();
	//复制图像数据  
	for (i = 0; i < srcHeight; i++)
	{
		memcpy(destPtr + i*destPitch, srcPtr + i*srcPitch, abs(srcPitch));
	}

	return TRUE;
}

int   CCommon::FindCommPort(CComboBox   *pComboBox, BYTE nIndex)
{
	HDEVINFO   hDevInfo;
	SP_DEVINFO_DATA   DeviceInfoData;
	DWORD   i;
	int j(0);
	int nResult(-1);
	hDevInfo = SetupDiGetClassDevs((LPGUID)& GUID_DEVCLASS_PORTS, 0, 0, DIGCF_PRESENT);

	if (hDevInfo == INVALID_HANDLE_VALUE)
	{
		//   Insert   error   handling   here. 
		return   nResult;
	}

	pComboBox->ResetContent();
	//   Enumerate   through   all   devices   in   Set. 

	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i,
		&DeviceInfoData); i++)
	{
		DWORD   DataT;
		//LPTSTR   buffer   =   NULL; 
		TCHAR   buffer[2048] = _T("hello");
		DWORD   buffersize = sizeof(buffer);
		while (!SetupDiGetDeviceRegistryProperty(
			hDevInfo,
			&DeviceInfoData,
			SPDRP_FRIENDLYNAME,
			&DataT,
			(PBYTE)buffer,
			buffersize,
			&buffersize))
		{
			break;
		}
		CString str = buffer;
		if (!str.IsEmpty()) {
			int m = str.ReverseFind('(');
			if (m < 0)
				continue;
			str = str.Right(str.GetLength() - m);
			m = str.Find(_T("COM"));
			if (m < 0)
				continue;
			str = str.Right(str.GetLength() - m - 3);
			str = str.Mid(0, str.Find(_T(")")));
			pComboBox->AddString(str);
			++j;
			if (nIndex == _tstoi(str))
				nResult = j;
		}
	}
	if (GetLastError() != NO_ERROR   && GetLastError() != ERROR_NO_MORE_ITEMS)
	{
		return   nResult;
	}
	//     Cleanup 
	SetupDiDestroyDeviceInfoList(hDevInfo);

	if (pComboBox->GetCount() > 0)
	{
		pComboBox->SetCurSel(nResult > 0 ? nResult - 1 : 0);

		nResult = nResult > 0 ? nResult : 0;
	}
	return nResult;
}

BOOL CCommon::RecreateComboBox(CComboBox* pCombo, LPVOID lpParam/*=0*/)
{
	if (pCombo == NULL)
		return FALSE;
	if (pCombo->GetSafeHwnd() == NULL)
		return FALSE;

	CWnd* pParent = pCombo->GetParent();
	if (pParent == NULL)
		return FALSE;

	// get current attributes  
	DWORD dwStyle = pCombo->GetStyle();
	DWORD dwStyleEx = pCombo->GetExStyle();
	CRect rc;
	pCombo->GetDroppedControlRect(&rc);
	pParent->ScreenToClient(&rc);    // map to client co-ords  
	UINT nID = pCombo->GetDlgCtrlID();
	CFont* pFont = pCombo->GetFont();
	CWnd* pWndAfter = pCombo->GetNextWindow(GW_HWNDPREV);

	// get the currently selected text (and whether it is a valid list selection)  
	CString sCurText;
	int nCurSel = pCombo->GetCurSel();
	BOOL bItemSelValid = nCurSel != -1;
	if (bItemSelValid)
		pCombo->GetLBText(nCurSel, sCurText);
	else
		pCombo->GetWindowText(sCurText);

	// copy the combo box items into a temp combobox (not sorted)  
	// along with each item's data  
	CComboBox comboNew;
	if (!comboNew.CreateEx(dwStyleEx, _T("COMBOBOX"), _T(""),
		dwStyle, rc, pParent, nID, lpParam))
		return FALSE;
	comboNew.SetFont(pFont);
	int nNumItems = pCombo->GetCount();
	for (int n = 0; n < nNumItems; n++)
	{
		CString sText;
		pCombo->GetLBText(n, sText);
		int nNewIndex = comboNew.AddString(sText);
		comboNew.SetItemData(nNewIndex, pCombo->GetItemData(n));
	}
	// re-set selected text  
	if (bItemSelValid)
		comboNew.SetCurSel(comboNew.FindStringExact(-1, sCurText));
	else
		comboNew.SetWindowText(sCurText);

	// destroy the existing window, then attach the new one  
	pCombo->DestroyWindow();
	HWND hwnd = comboNew.Detach();
	pCombo->Attach(hwnd);

	// position correctly in z-order  
	pCombo->SetWindowPos(pWndAfter == NULL ?
		&CWnd::wndBottom :
		pWndAfter, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

	return TRUE;
}