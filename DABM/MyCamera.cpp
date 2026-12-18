#include "stdafx.h"
#include "MyCamera.h"
#include "StopWatch.h"

MV_CC_DEVICE_INFO_LIST CMyCamera::m_stDevList;

CMyCamera::CMyCamera()
{
	ZeroMemory(&m_stDevInfo, sizeof(m_stDevInfo));
	ZeroMemory(&m_stImageInfo, sizeof(m_stImageInfo));
	ZeroMemory(&m_stRecordPar, sizeof(m_stRecordPar));
	m_hgrabThreadEvent[0]= CreateEventW(NULL, TRUE, FALSE, NULL);
	m_hgrabThreadEvent[1] = CreateEventW(NULL, TRUE, TRUE, NULL);
	m_hGetImageEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_bStartRecord = FALSE;
	m_bWriteLog = TRUE;
	m_nEnableShow = FALSE;
	m_bOpenDevice = FALSE;                        // ch:是否打开设备 | en:Whether to open device
	m_bStartGrabbing = FALSE;                     // ch:是否开始抓图 | en:Whether to start grabbing
	m_bCameraLive = FALSE;

	fnShowMessage = NULL;
	fnImageCallBack = NULL;
	fnExceptionCallBack = ReconnectDevice;
	m_pBufForSaveImage = NULL;
	m_pBufForDriver = NULL;
	m_stImageInfo.pBufAddr = &m_pBufForDriver;
	m_hDevHandle = NULL;
	m_pDisplayHandle = NULL;
	m_hwndDisplay = NULL;
	m_pHandleWnd = NULL;
	m_nAcqMode = ACQ_DEFAULT;
	m_nAcqStrategy = MV_GrabStrategy_OneByOne;
	m_nBufSizeForDriver = 0;
	m_nBufSizeForSaveImage = 0;
	m_nDropFrameMaxLimit = 2;
	m_nBufferCount = 0;
	m_fDisplayFpsLimit = 100.0;
	m_stRecordPar.fFrameRate = 20;
	m_stRecordPar.nBitRate = 1300;
	m_stRecordPar.enRecordFmtType = MV_FormatType_AVI;
	Camera_SetRecordPath(_T("./Recording.avi"));
	m_nDeviceVendor = UNDEFINE;
	m_nDeviceID = -1;
	m_nCameraID = -1;
	m_nPixelSize = 8;
	m_mutexCam = std::make_shared<std::mutex>();
	m_fDisplayFps = 0;
}

CMyCamera::~CMyCamera()
{
	fnShowMessage = NULL;
	ReleaseDevice();
	CloseHandle(m_hgrabThreadEvent[0]);
	CloseHandle(m_hgrabThreadEvent[1]);
	CloseHandle(m_hGetImageEvent);
	SAFE_DELETEARRAY(m_pBufForDriver);
	SAFE_DELETEARRAY(m_pBufForSaveImage);
}

int CMyCamera::EnumDevices(CameraList& stDevList)
{
	int nRet = MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &m_stDevList);
    if (MV_OK != nRet)
    {
		g_Logger.info(TIME_LOC, _T("枚举相机设备") + GetErrorCodeText(nRet));
        return FALSE;
    }
	stDevList.resize(m_stDevList.nDeviceNum);
	for (UINT i = 0; i < m_stDevList.nDeviceNum;i++)
	{
		stDevList.at(i).nType = m_stDevList.pDeviceInfo[i]->nTLayerType;
		stDevList.at(i).nDeviceNumber = i + 1;
		switch (stDevList.at(i).nType)
		{
		case MV_GIGE_DEVICE:
			stDevList.at(i).strUserDefinedName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chUserDefinedName);
			stDevList.at(i).strSerialNumber.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chSerialNumber);
			stDevList.at(i).strManufacturerName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chManufacturerName);
			break;
		case MV_USB_DEVICE:
			stDevList.at(i).strUserDefinedName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stUsb3VInfo.chUserDefinedName);
			stDevList.at(i).strSerialNumber.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stUsb3VInfo.chSerialNumber);
			stDevList.at(i).strManufacturerName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chManufacturerName);
			break;
		case MV_CAMERALINK_DEVICE:
			stDevList.at(i).strUserDefinedName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stCamLInfo.chFamilyName);
			stDevList.at(i).strSerialNumber.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stCamLInfo.chSerialNumber);
			stDevList.at(i).strManufacturerName.Format(_T("%S"), m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chManufacturerName);
			break;
		default:
			stDevList.at(i).strUserDefinedName = _T("未知类型相机");
			stDevList.at(i).strSerialNumber = _T("");
			stDevList.at(i).strManufacturerName = _T("");
			break;
		}
	}
    return TRUE;
}

// ch:打开设备 | en:Open Device
int	CMyCamera::OpenDevice(MV_CC_DEVICE_INFO* pstDeviceInfo)
{
	CString str(_T("打开"));
	if (NULL == pstDeviceInfo&&NULL == m_hDevHandle)
	{
		DisplayCameraError(MV_E_PARAMETER, str);
		return FALSE;
	}

	int nRet = MV_OK;
	if (m_hDevHandle == NULL)
	{
		str.Format(_T("打开%06X%06X"), pstDeviceInfo->nMacAddrHigh, pstDeviceInfo->nMacAddrLow);
		nRet = MV_CC_CreateHandle(&m_hDevHandle, pstDeviceInfo);
		if (MV_OK != nRet)
		{
			m_bOpenDevice = FALSE;
			DisplayCameraError(nRet, str);
			return FALSE;
		}
	}

	nRet = MV_CC_OpenDevice(m_hDevHandle);
	if (MV_OK != nRet)
	{
		m_bOpenDevice = FALSE;
		MV_CC_DestroyHandle(m_hDevHandle);
		m_hDevHandle = NULL;
		DisplayCameraError(nRet, str);
		return FALSE;
	}
	if (pstDeviceInfo&&pstDeviceInfo != &m_stDevInfo)
		memcpy(&m_stDevInfo, pstDeviceInfo, sizeof(MV_CC_DEVICE_INFO));
	m_bOpenDevice = TRUE;

	int nValue(0);
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("PixelFormat", &nEnumValue))
	{
		if ((nEnumValue.nCurValue&MV_GVSP_PIX_COLOR) != 0 && nEnumValue.nCurValue != PixelType_Gvsp_BGR8_Packed)
		{
			for (size_t i = 0; i < nEnumValue.nSupportedNum; i++)
			{
				if ((nEnumValue.nSupportValue[i]^PixelType_Gvsp_BGR8_Packed) == 0)
				{
					SetImgFormat(PixelType_Gvsp_BGR8_Packed);
					break;
				}
				if ((nEnumValue.nCurValue != PixelType_Gvsp_RGB8_Packed)&&((nEnumValue.nSupportValue[i]^PixelType_Gvsp_RGB8_Packed) == 0))
				{
					SetImgFormat(PixelType_Gvsp_RGB8_Packed);
				}
			}
		}
		else if ((nEnumValue.nCurValue&(MV_GVSP_PIX_MONO | MV_PIXEL_BIT_COUNT(8))) != 0 && nEnumValue.nCurValue != (PixelType_Gvsp_Mono8)) {
			SetImgFormat(PixelType_Gvsp_Mono8);
		}

	}
/*
	SetEnumValue("FrameSpecInfoSelector", 0);
	SetBoolValue("FrameSpecInfo", true);
	SetEnumValue("FrameSpecInfoSelector", 6);
	SetBoolValue("FrameSpecInfo", true);
	SetEnumValue("FrameSpecInfoSelector", 7);
	SetBoolValue("FrameSpecInfo", true);
*/
	CStringA strname;
	switch (m_stDevInfo.nTLayerType)
	{
	case MV_GIGE_DEVICE:
	// ch:探测网络最佳包大小(只对GigE相机有效) | en:Detection network optimal package size(It only works for the GigE camera)
		nValue=Camera_GetOptimalPacketSize();
		if (nValue > 0)
			SetIntValue("GevSCPSPacketSize", nValue);
		Camera_SetHeartBeatTime(3000);
		strname = pstDeviceInfo->SpecialInfo.stGigEInfo.chManufacturerName;
		break;
	case MV_USB_DEVICE:
		strname = pstDeviceInfo->SpecialInfo.stUsb3VInfo.chManufacturerName;
		break;
	case MV_CAMERALINK_DEVICE:
		strname = pstDeviceInfo->SpecialInfo.stCamLInfo.chManufacturerName;
		break;
	default:
		strname = _T("");
		break;
	}
	if (strname.Find("Hik",0)!=-1)
		m_nDeviceVendor = HIK;
	else if (strname.Find("Basler", 0) != -1)
		m_nDeviceVendor = BASLER;
	Camera_SetRecordRate(Camera_GetFrameRate());
	//SetBoolValue("ChunkModeActive", true);
	//SetEnumValue("ChunkSelector", "Timestamp");
	//SetBoolValue("ChunkEnable", true);
	//SetEnumValue("ChunkSelector", "Framecounter");
	//SetBoolValue("ChunkEnable", true);
	if (m_nDeviceVendor == HIK)
	{
		if (0)
		{
			SetEnumValue("ChunkSelector", 3);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 4);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 6);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 7);
			SetBoolValue("ChunkEnable", true);

		}
	}
	else if (m_nDeviceVendor == BASLER)
	{
		if (0)
		{
			SetEnumValue("ChunkSelector", 9);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 11);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 22);
			SetBoolValue("ChunkEnable", true);
			SetEnumValue("ChunkSelector", 19);
			SetBoolValue("ChunkEnable", true);
		}
	}


	SetExceptionCallBack(fnExceptionCallBack, this);
	return TRUE;
}

int CMyCamera::Camera_Open(UINT nIndex)
{
	m_nDeviceID = nIndex;
	if (nIndex<m_stDevList.nDeviceNum)
		return OpenDevice(m_stDevList.pDeviceInfo[nIndex]);
	DisplayCameraError(-1, _T("欲打开的相机序号超出实际可用范围"));
	return FALSE;
}

int CMyCamera::Camera_Open(CString szCam)
{
	CString str;
	for (UINT i = 0; i < m_stDevList.nDeviceNum; i++)
	{ 
		switch (m_stDevList.pDeviceInfo[i]->nTLayerType)
		{
		case MV_GIGE_DEVICE:
			str= CA2W(LPCSTR(m_stDevList.pDeviceInfo[i]->SpecialInfo.stGigEInfo.chUserDefinedName));
		break;
		case MV_USB_DEVICE:
			str = CA2W(LPCSTR(m_stDevList.pDeviceInfo[i]->SpecialInfo.stUsb3VInfo.chUserDefinedName));
			break;
		case MV_CAMERALINK_DEVICE:
			str = CA2W(LPCSTR(m_stDevList.pDeviceInfo[i]->SpecialInfo.stCamLInfo.chFamilyName));
			break;
		default:
			continue;
			break;
		}
		if (szCam == str)
		{
			m_nDeviceID = i;
			return OpenDevice(m_stDevList.pDeviceInfo[i]);
		}
	}
	DisplayCameraError(-1, _T("欲打开的相机名称不存在，或不支持"));
	return FALSE;
}

// ch:关闭设备 | en:Close Device
int	CMyCamera::Camera_Close()
{
	int nRet = MV_OK;

	if (NULL == m_hDevHandle || !m_bOpenDevice)
		return TRUE;
	m_bOpenDevice = FALSE;
	nRet = MV_CC_CloseDevice(m_hDevHandle);
	DisplayCameraError(-1, _T("关闭相机"));
	return !nRet;
}

void CMyCamera::DestroyHandle()
{
	if (NULL != m_hDevHandle)
	{
		MV_CC_DestroyHandle(m_hDevHandle);
		m_hDevHandle = NULL;
	}
}

BOOL CMyCamera::Camera_Live(BOOL bLive /*= TRUE*/, USHORT bMode /*= 0*/)
{
	BOOL bSuccess(FALSE);
	if (MV_CC_IsDeviceConnected(m_hDevHandle)){
		if (bLive){
			if (m_nAcqMode ^ bMode)
			{
				Camera_StopGrabbing();
				m_nAcqMode = bMode;
			}
			if (Camera_SetTriggerMode(bMode & 0x01))
				bSuccess = Camera_StartGrabbing();
			if (bSuccess && (0 == (m_nAcqMode&(ACQ_PASSIVE|ACQ_CALLBACK))))
				bSuccess = StartImageMonitor(TRUE, 0);

		}
		else
			bSuccess=Camera_StopGrabbing();
	}
	else if (bLive)
		DisplayCameraError(-1,_T("相机未连接"));
	return bSuccess;
}

// ch:开启抓图 | en:Start Grabbing
int	CMyCamera::Camera_StartGrabbing()
{
	int nRet = MV_OK;
	if (IsOpen())
	{
		UINT nPayloadSize(0);
		m_nPixelSize=Camera_ReadPixelSize();
		GetIntValue("PayloadSize", &nPayloadSize);
		std::unique_lock<std::mutex> _lock( *m_mutexCam);
		if (m_nBufSizeForDriver < nPayloadSize)
		{
			SAFE_DELETEARRAY(m_pBufForDriver);
			m_nBufSizeForDriver = nPayloadSize;
			m_pBufForDriver = new unsigned char[m_nBufSizeForDriver];
		}
		_lock.unlock();
		if (m_nAcqMode&ACQ_CALLBACK)
			SetImageCallBack(fnImageCallBack, this);
		nRet = MV_CC_StartGrabbing(m_hDevHandle);
		if (nRet == MV_OK)
		{
			m_bStartGrabbing = 1;
			return TRUE;
		}
	}
	else
		nRet = MV_E_CALLORDER;
	DisplayCameraError(nRet, _T("启动采集"));
	return FALSE;
}

// ch:停止抓图 | en:Stop Grabbing
int	CMyCamera::Camera_StopGrabbing()
{
	int nRet = MV_OK;
	if (NULL == m_hDevHandle || !IsOpen()||!m_bStartGrabbing)
	{
		m_bStartGrabbing = 0;
		return TRUE;
	}
	nRet = MV_CC_StopGrabbing(m_hDevHandle);
	if (nRet == MV_OK)
	{
		m_bStartGrabbing = 0;
		return TRUE;
	}
	DisplayCameraError(nRet, _T("停止采集"));
	return nRet;
}

int	CMyCamera::Camera_GetOneFrameTimeout(unsigned char* pData, UINT nDataSize, MV_FRAME_OUT_INFO_EX* pFrameInfo, int nMsec)
{
	if (NULL == pData||nDataSize==0)
	{
		DisplayCameraError(MV_E_PARAMETER, _T("获取一帧图像"));
		return FALSE;
	}

	int nRet = MV_OK;

	nRet = MV_CC_GetOneFrameTimeout(m_hDevHandle, pData, nDataSize, pFrameInfo, nMsec);
	if (MV_OK != nRet)
	{
		DisplayCameraError(nRet, _T("MV_CC_获取一帧图像"));
		return FALSE;
	}

	if ((pFrameInfo->enPixelType&MV_GVSP_PIX_COLOR) && (pFrameInfo->enPixelType != PixelType_Gvsp_BGR8_Packed))
	{
		//像素格式转换输入输出参数            
		MV_CC_PIXEL_CONVERT_PARAM stParam;
		ZeroMemory(&stParam, sizeof(MV_CC_PIXEL_CONVERT_PARAM));

		//源数据                 
		stParam.pSrcData = pData;              //原始图像数据
		stParam.nSrcDataLen = pFrameInfo->nFrameLen;         //原始图像数据长度
		stParam.enSrcPixelType = pFrameInfo->enPixelType;       //原始图像数据的像素格式
		stParam.nWidth = pFrameInfo->nWidth;            //图像宽
		stParam.nHeight = pFrameInfo->nHeight;           //图像高     

		//目标数据
		stParam.enDstPixelType = PixelType_Gvsp_BGR8_Packed;     //需要保存的像素格式类型，转换成格式
		stParam.nDstBufferSize = nDataSize;             //存储节点的大小
		stParam.pDstBuffer = pData;                   //输出数据缓冲区，存放转换之后的数据           

		nRet = MV_CC_ConvertPixelType(m_hDevHandle, &stParam);
		if (nRet == MV_OK)
		{
			pFrameInfo->enPixelType = PixelType_Gvsp_BGR8_Packed;
			pFrameInfo->nFrameLen = stParam.nDstLen;
		}
		DisplayCameraError(nRet, _T("转换彩色像素格式"));
	}
	return !nRet;
}

// ch:设置显示窗口句柄 | en:Set Display Window Handle
void CMyCamera::Camera_SetDirectDisplayWnd(void* hWnd)
{
	m_hwndDisplay = (HWND)hWnd;
}

BOOL CMyCamera::DisplayImage(MV_DISPLAY_FRAME_INFO* pDisplayInfo)
{
	int nRet = MV_E_PARAMETER;
	if (m_hDevHandle&&pDisplayInfo)
		nRet = MV_CC_DisplayOneFrame(m_hDevHandle, pDisplayInfo);
	DisplayCameraError(nRet, _T("显示图像"));
	return !nRet;
}

int	CMyCamera::CreateImageFileData(MV_SAVE_IMAGE_PARAM_EX* pstParam)
{
	int nRet = MV_E_PARAMETER;
	if (m_hDevHandle&&pstParam)
		nRet = MV_CC_SaveImageEx2(m_hDevHandle, pstParam);
	DisplayCameraError(nRet, _T("生产图片文件内存数据"));
	return !nRet;
}

int CMyCamera::SaveImage(MV_SAVE_IMG_TO_FILE_PARAM &pstParam)
{
	int nRet = MV_E_PARAMETER;
	if (m_hDevHandle)
		nRet = MV_CC_SaveImageToFile(m_hDevHandle, &pstParam);
	DisplayCameraError(nRet, _T("保存图片文件"));
	return !nRet;

}

// ch:注册图像数据回调 | en:Register Image Data CallBack
int CMyCamera::SetImageCallBack(void(__stdcall* cbOutput)(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo,
	void* pUser), void* pUser)
{
	int nRet = MV_E_HANDLE;
	if (IsOpen())
		nRet = MV_CC_RegisterImageCallBackEx(m_hDevHandle, cbOutput, pUser);
	DisplayCameraError(nRet, _T("注册图像采集回调"));
	return !nRet;
}

// ch:注册消息异常回调 | en:Register Message Exception CallBack
int	CMyCamera::SetExceptionCallBack(void(__stdcall* cbException)(UINT nMsgType, void* pUser), void* pUser)
{
	int nRet = MV_E_HANDLE;
	if (IsOpen())
		nRet = MV_CC_RegisterExceptionCallBack(m_hDevHandle, cbException, pUser);
	DisplayCameraError(nRet, _T("注册异常回调"));
	return !nRet;
}

// ch:注册图像数据回调 | en:Register Image Data CallBack
void CMyCamera::Camera_RegisterImageCallBack(void(__stdcall* cbOutput)(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser))
{
	fnImageCallBack = cbOutput;
}

// ch:注册消息异常回调 | en:Register Message Exception CallBack
void	CMyCamera::Camera_RegisterExceptionCallBack(void(__stdcall* cbException)(UINT nMsgType, void* pUser))
{
	fnExceptionCallBack = cbException;
}
int CMyCamera::SetEventCallBack(CString strEventName, void(__stdcall*cbEvent)(MV_EVENT_OUT_INFO *pEventInfo, void *pUser), void * pUser)
{
	int nRet = MV_E_HANDLE;
	if (IsOpen())
		nRet = MV_CC_RegisterEventCallBackEx(m_hDevHandle, CW2A(strEventName), cbEvent, pUser);
	DisplayCameraError(nRet, _T("注册事件回调"));
	return !nRet;
}

int CMyCamera::Camera_SetAutoExposure(BYTE nMode)
{
	if (!SetEnumValue("ExposureAuto", MV_CAM_EXPOSURE_AUTO_MODE(nMode)))
	{
		DisplayCameraError(-1, _T("设置自动曝光模式失败"));
		return FALSE;
	}
	return TRUE;
}

int CMyCamera::Camera_GetAutoExposure()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("ExposureAuto", &nEnumValue))
		return  nEnumValue.nCurValue;
	return -1;
}

int CMyCamera::Camera_SetExposureTime(UINT nexp)
{
	// ch:调节这两个曝光模式，才能让曝光时间生效
	// en:Adjust these two exposure mode to allow exposure time effective
	int nRet = Camera_GetAutoExposure();
	if (nRet>>1)
		nRet = SetEnumValue("ExposureAuto", MV_EXPOSURE_AUTO_MODE_OFF);
	nRet = Camera_GetExposureMode();
	if (nRet >> 1)
		nRet = SetEnumValue("ExposureMode",m_nDeviceVendor^BASLER? MV_EXPOSURE_MODE_TIMED : MV_EXPOSURE_MODE_TIMED+1);
	float f = nexp;
	nRet = SetFloatValue(m_nDeviceVendor ^ BASLER ? "ExposureTime" : "ExposureTimeAbs", f);
	if (!nRet)
		DisplayCameraError(-1, _T("设置固定曝光时间失败"));
	return nRet;
}

int CMyCamera::Camera_GetExposureTime(UINT &nexp)
{
	float  fFloatValue = 0.0;
	int nRet = GetFloatValue(m_nDeviceVendor^BASLER ? "ExposureTime" : "ExposureTimeAbs", &fFloatValue);
	if (nRet)
		nexp = fFloatValue;
	else
		DisplayCameraError(-1, _T("获取曝光时间失败"));
	return nRet;
}

int CMyCamera::Camera_SetGain(UINT nexp)
{
	int nRet = SetEnumValue("GainAuto", MV_GAIN_MODE_OFF);
	float f = nexp;
	if (nRet)
		nRet = SetFloatValue("Gain", f);
	if (!nRet)
		DisplayCameraError(-1, _T("设置固定增益失败"));
	return nRet;
}

int CMyCamera::Camera_GetGain(UINT &nexp)
{
	float  fFloatValue = 0.0;
	int nRet = GetFloatValue("Gain", &fFloatValue);
	if (nRet)
		nexp = fFloatValue;
	else
		DisplayCameraError(-1, _T("获取增益失败"));
	return nRet;
}

// ch:获取Int型参数，如 Width和Height，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Get Int type parameters, such as Width and Height, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int	CMyCamera::GetIntValue(IN const char* strKey, OUT UINT *pnValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey &&pnValue)
	{
		MVCC_INTVALUE_EX stParam;
		memset(&stParam, 0, sizeof(MVCC_INTVALUE));
		nRet = MV_CC_GetIntValueEx(m_hDevHandle, strKey, &stParam);
		if (MV_OK == nRet)
			*pnValue = stParam.nCurValue;
	}
	DisplayCameraError(nRet, _T("获取属性值(整型)"));
	return !nRet;
}

// ch:设置Int型参数，如 Width和Height，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Set Int type parameters, such as Width and Height, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int	CMyCamera::SetIntValue(IN const char* strKey, IN UINT nValue)
{
	int nRet = MV_E_PARAMETER;
	if (NULL != strKey)
		nRet = MV_CC_SetIntValue(m_hDevHandle, strKey, nValue);
	DisplayCameraError(nRet, _T("设置属性值(整型)"));
	return !nRet;
}


// ch:获取Float型参数，如 ExposureTime和Gain，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Get Float type parameters, such as ExposureTime and Gain, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int	CMyCamera::GetFloatValue(IN const char* strKey, OUT float *pfValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey &&pfValue)
	{
		MVCC_FLOATVALUE stParam;
		memset(&stParam, 0, sizeof(MVCC_FLOATVALUE));
		nRet = MV_CC_GetFloatValue(m_hDevHandle, strKey, &stParam);
		if (MV_OK == nRet)
			*pfValue = stParam.fCurValue;
	}
	DisplayCameraError(nRet, _T("获取属性值(浮点)"));
	return !nRet;
}


// ch:设置Float型参数，如 ExposureTime和Gain，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Set Float type parameters, such as ExposureTime and Gain, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int	CMyCamera::SetFloatValue(IN const char* strKey, IN float fValue)
{
	int nRet = MV_E_PARAMETER;
	if (NULL != strKey)
		nRet = MV_CC_SetFloatValue(m_hDevHandle, strKey, fValue);
	DisplayCameraError(nRet, _T("设置属性值(浮点)"));
	return !nRet;
}

// ch:获取Enum型参数，如 PixelFormat，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Get Enum type parameters, such as PixelFormat, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int	CMyCamera::GetEnumValue(IN const char* strKey, OUT MVCC_ENUMVALUE *stValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey &&stValue)
		nRet =MV_CC_GetEnumValue(m_hDevHandle, strKey, stValue);
	DisplayCameraError(nRet, _T("获取属性值(枚举)"));
	return !nRet;
}

// ch:设置Enum型参数，如 PixelFormat，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Set Enum type parameters, such as PixelFormat, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::SetEnumValue(IN const char* strKey, IN UINT nValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey)
		nRet = MV_CC_SetEnumValue(m_hDevHandle, strKey, nValue);
	DisplayCameraError(nRet, _T("设置属性值(枚举数值)"));
	return !nRet;
}

int CMyCamera::SetEnumValue(IN const char * strKey, IN const char * strValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey)
		nRet = MV_CC_SetEnumValueByString(m_hDevHandle, strKey, strValue);
	DisplayCameraError(nRet, _T("设置属性值(枚举字符)"));
	return !nRet;
}


// ch:获取Bool型参数，如 ReverseX，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Get Bool type parameters, such as ReverseX, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::GetBoolValue(IN const char* strKey, OUT bool *pbValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey &&pbValue)
		nRet = MV_CC_GetBoolValue(m_hDevHandle, strKey, pbValue);
	DisplayCameraError(nRet, _T("获取属性值(开关)"));
	return !nRet;
}


// ch:设置Bool型参数，如 ReverseX，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Set Bool type parameters, such as ReverseX, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::SetBoolValue(IN const char* strKey, IN bool bValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey)
		nRet = MV_CC_SetBoolValue(m_hDevHandle, strKey, bValue);
	DisplayCameraError(nRet, _T("设置属性值(开关)"));
	return !nRet;
}


// ch:获取String型参数，如 DeviceUserID，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件UserSetSave
// en:Get String type parameters, such as DeviceUserID, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::GetStringValue(IN const char* strKey, IN OUT char* strValue, IN UINT nSize)
{
	int nRet = MV_E_PARAMETER;
	if (strKey &&strValue)
	{
		MVCC_STRINGVALUE stParam;
		memset(&stParam, 0, sizeof(MVCC_STRINGVALUE));
		nRet = MV_CC_GetStringValue(m_hDevHandle, strKey, &stParam);
		if (MV_OK == nRet)
			strcpy_s(strValue, nSize, stParam.chCurValue);
	}
	DisplayCameraError(nRet, _T("获取属性值(字符串)"));
	return !nRet;
}


// ch:设置String型参数，如 DeviceUserID，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件UserSetSave
// en:Set String type parameters, such as DeviceUserID, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::SetStringValue(IN const char* strKey, IN const char* strValue)
{
	int nRet = MV_E_PARAMETER;
	if (strKey&&strValue)
		nRet = MV_CC_SetStringValue(m_hDevHandle, strKey, strValue);
	DisplayCameraError(nRet, _T("设置属性值(字符串)"));
	return !nRet;
}


// ch:执行一次Command型命令，如 UserSetSave，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
// en:Execute Command once, such as UserSetSave, for details please refer to MvCameraNode.xlsx file under SDK installation directory
int CMyCamera::CommandExecute(IN const char* strKey)
{
	int nRet = MV_E_PARAMETER;
	if (strKey)
		nRet = MV_CC_SetCommandValue(m_hDevHandle, strKey);
	DisplayCameraError(nRet, _T("执行Command型命令"));
	return !nRet;
}

int CMyCamera::Camera_ReadMemory(void *pBuffer, int64_t nAddress, int64_t nLength)
{
	int nRet = MV_E_PARAMETER;
	nRet = MV_CC_ReadMemory(m_hDevHandle, pBuffer, nAddress, nLength);
	DisplayCameraError(nRet, _T("执行读内存"));
	return !nRet;
}

int CMyCamera::Camera_WriteMemory(void *pBuffer, int64_t nAddress, int64_t nLength)
{
	int nRet = MV_E_PARAMETER;

	nRet = MV_CC_WriteMemory(m_hDevHandle, pBuffer,  nAddress,  nLength);
	DisplayCameraError(nRet, _T("执行写内存"));
	return !nRet;
}

int CMyCamera::Camera_GetOptimalPacketSize()
{
	return MV_CC_GetOptimalPacketSize(m_hDevHandle);
}

int CMyCamera::GetAllMatchInfo(OUT UINT *nLostFrame, OUT UINT *nFrameCount)
{
	int nRet = MV_E_SUPPORT;
	MV_ALL_MATCH_INFO struMatchInfo = { 0 };
	if (MV_GIGE_DEVICE == m_stDevInfo.nTLayerType)
	{
		MV_MATCH_INFO_NET_DETECT stMatchInfoNetDetect;
		struMatchInfo.pInfo = &stMatchInfoNetDetect;

		struMatchInfo.nType = MV_MATCH_TYPE_NET_DETECT; // ch:网络流量和丢包信息 | en:Net flow and lsot packet information
		memset(struMatchInfo.pInfo, 0, sizeof(MV_MATCH_INFO_NET_DETECT));
		struMatchInfo.nInfoSize = sizeof(MV_MATCH_INFO_NET_DETECT);

		nRet = MV_CC_GetAllMatchInfo(m_hDevHandle, &struMatchInfo);
		if (MV_OK == nRet)
		{
			MV_MATCH_INFO_NET_DETECT *pInfo = (MV_MATCH_INFO_NET_DETECT*)struMatchInfo.pInfo;
			*nFrameCount = pInfo->nNetRecvFrameCount;
			*nLostFrame = stMatchInfoNetDetect.nLostFrameCount;
		}

	}
	else if (MV_USB_DEVICE == m_stDevInfo.nTLayerType)
	{
		MV_MATCH_INFO_USB_DETECT stMatchInfoNetDetect;
		struMatchInfo.pInfo = &stMatchInfoNetDetect;

		struMatchInfo.nType = MV_MATCH_TYPE_USB_DETECT; // ch:host接收到来自U3V设备的字节总数 
		memset(struMatchInfo.pInfo, 0, sizeof(MV_MATCH_INFO_USB_DETECT));
		struMatchInfo.nInfoSize = sizeof(MV_MATCH_INFO_USB_DETECT);

		nRet = MV_CC_GetAllMatchInfo(m_hDevHandle, &struMatchInfo);
		if (MV_OK == nRet)
		{
			MV_MATCH_INFO_USB_DETECT *pInfo = (MV_MATCH_INFO_USB_DETECT*)struMatchInfo.pInfo;
			*nFrameCount = pInfo->nReceivedFrameCount;
			*nLostFrame = pInfo->nErrorFrameCount;
		}

	}
	DisplayCameraError(nRet, _T("获取传输信息"));
	return !nRet;
}

int CMyCamera::SetImgFormat(MvGvspPixelType nType)
{
	return SetEnumValue("PixelFormat", nType);
}

int CMyCamera::GetImgFormat(MvGvspPixelType& nType)
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("PixelFormat", &nEnumValue))
		nType = (MvGvspPixelType)nEnumValue.nCurValue;
	else
		return FALSE;
	return TRUE;
}

BOOL CMyCamera::Camera_SetTriggerSource(int src)
{
	MV_CAM_TRIGGER_SOURCE s;
	return SetEnumValue("TriggerSource", src);
}

int CMyCamera::Camera_GetTriggerSource()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("TriggerSource", &nEnumValue))
		return  nEnumValue.nCurValue;
	return -1;
}

BOOL CMyCamera::Camera_SetTriggerLevel(BOOL bFallingEdge)
{
	return SetEnumValue("TriggerActivation", bFallingEdge);
}

int CMyCamera::Camera_GetTriggerLevel()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("TriggerActivation", &nEnumValue))
		return  nEnumValue.nCurValue;
	return -1;
}

BOOL CMyCamera::Camera_SetTriggerMode(BOOL bOn)
{
	return SetEnumValue("TriggerMode", bOn&0x01);
}

int CMyCamera::Camera_GetExposureMode()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("ExposureMode", &nEnumValue))
		return  nEnumValue.nCurValue;
	return -1;
}

int CMyCamera::Camera_GetTriggerMode()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	if (GetEnumValue("TriggerMode", &nEnumValue))
		return  nEnumValue.nCurValue; 
	return -1;
}

int CMyCamera::Camera_SetTriggerSoftware()
{
	int nRet=	MV_CC_SetCommandValue(m_hDevHandle, "TriggerSoftware");
	DisplayCameraError(nRet, _T("执行软触发"));
	return !nRet;
}

int CMyCamera::Camera_SetMirror(BYTE nexp, BYTE nMask)
{
	int nRet(TRUE);
	if (nMask & 0x01)
		nRet = SetBoolValue("ReverseX", (nexp & 0x01) > 0);
	if (nRet&&nMask & 0x02)
	{
		if (m_bStartGrabbing)
			MV_CC_StopGrabbing(m_hDevHandle);
		nRet = SetBoolValue("ReverseY", (nexp & 0x02) > 0);
		if (m_bStartGrabbing)
			MV_CC_StartGrabbing(m_hDevHandle);

	}
	return nRet;
}

int CMyCamera::Camera_GetMirror(BYTE& nexp, BYTE nMask)
{
	CString strFeature;
	MVCC_ENUMVALUE nEnumValue = { 0 };
	bool nx(FALSE);
	bool ny(FALSE);
	int nRet(TRUE);
	if (nMask & 0x01)
		nRet = GetBoolValue("ReverseX", &nx);
	if (nRet&&nMask & 0x02)
		nRet = GetBoolValue("ReverseY", &ny);
	if (nRet)
	{
		if (nx)
			nexp = 1;
		else
			nexp = 0;
		if (ny)
			nexp |= 0x02;
		else
			nexp &= 0x01;
	}
	return nRet;
}

CSize CMyCamera::Camera_GetSize(UINT nIndex)
{
	CSize sz;
	UINT nValue(0);
	if (GetIntValue("Width", &nValue))
		sz.cx = nValue;
	if (GetIntValue("Height", &nValue))
		sz.cy = nValue;
	return sz;
}

BOOL CMyCamera::Camera_SetFrameRate(FLOAT fRate)
{
	int nRet(TRUE);
	if (fRate> ZERO_FL)
	{
		nRet = SetBoolValue("AcquisitionFrameRateEnable", TRUE);
		nRet = SetFloatValue(m_nDeviceVendor^BASLER ? "AcquisitionFrameRate" : "AcquisitionFrameRateAbs", fRate);
	}else
		nRet = SetBoolValue("AcquisitionFrameRateEnable", FALSE);
	return nRet;
}

float CMyCamera::Camera_GetFrameRate()
{
	float stFloatValue(0.0);
	if(!GetFloatValue(m_nDeviceVendor^BASLER ? "ResultingFrameRate" :"ResultingFrameRateAbs", &stFloatValue))
		DisplayCameraError(-1, _T("获取采集帧率失败"));
	return stFloatValue;
}

BOOL CMyCamera::Camera_StartRecord(BOOL bLive /*= TRUE*/)
{
	int nRet;
	if (bLive)
	{
		if (m_bStartRecord)
			Camera_StartRecord(FALSE);
		UINT nValue(0);
		if (GetIntValue("Width", &nValue))
			m_stRecordPar.nWidth = nValue;
		if (GetIntValue("Height", &nValue))
			m_stRecordPar.nHeight = nValue;
		GetImgFormat(m_stRecordPar.enPixelType);
		nRet = MV_CC_StartRecord(m_hDevHandle, &m_stRecordPar);
		if (nRet == MV_OK)
			m_bStartRecord = TRUE;
	} 
	else
	{
		nRet = MV_CC_StopRecord(m_hDevHandle);
		m_bStartRecord = FALSE;
	}
	DisplayCameraError(nRet, _T("设置录制"));
	return !nRet;
}

BOOL CMyCamera::Camera_AddedRecord(MV_CC_INPUT_FRAME_INFO* image)
{
	int nRet(MV_E_PARAMETER);
	if (image)
		nRet = MV_CC_InputOneFrame(m_hDevHandle, image);
	DisplayCameraError(nRet, _T("添加录制帧"));
	return !nRet;
}

BOOL CMyCamera::Camera_SetRecordPath(CString strpath)
{
	BYTE bRestart(m_bStartRecord);
	if (m_bStartRecord && (0 == Camera_StartRecord(FALSE)))
		return FALSE;
	static char path[512] = {0};
	CT2A szUtf8(strpath, CP_UTF8);
	strcpy_s(path, 512, szUtf8);
	path[511] = 0;
	m_stRecordPar.strFilePath = path;
	if (bRestart && (0 == Camera_StartRecord(TRUE)))
		return FALSE;
	return TRUE;
}

BOOL CMyCamera::Camera_SetRecordRate(float fFrameRate)
{
	BYTE bRestart(m_bStartRecord);
	if (m_bStartRecord && (0 == Camera_StartRecord(FALSE)))
		return FALSE;
	if (fFrameRate < 0.0625)
		fFrameRate = 0.0625;
	m_stRecordPar.fFrameRate = fFrameRate;
	if (bRestart && (0 == Camera_StartRecord(TRUE)))
		return FALSE;
	return TRUE;
}

int CMyCamera::Camera_SetHeartBeatTime(USHORT heartBeatTime)
{
	//心跳时间最小为500
	int nRet;
	if (heartBeatTime<500)
		heartBeatTime=500;
	nRet = MV_CC_SetIntValue(m_hDevHandle, "GevHeartbeatTimeout", heartBeatTime);
	DisplayCameraError(nRet, _T("设置心跳检测时间"));
	return !nRet;
}

int CMyCamera::SetImageNodeNum(UINT nNum)
{
	int nRet;
	if (nNum == 0)
		nNum = 1;
	m_nBufferCount = nNum;
	nRet = MV_CC_SetImageNodeNum(m_hDevHandle, nNum);
	DisplayCameraError(nRet, _T("设置内部图像缓存数"));
	return !nRet;
}

int CMyCamera::GetImageBuffer(BYTE * &pData, int &nWidth, int &nHeight, int &nBitCount)
{
	std::unique_lock<std::mutex> _lock(*m_mutexCam ,std::try_to_lock );
	if (!_lock)
		return FALSE;
	nWidth = m_stImageInfo.stFrameInfo.nWidth;
	nHeight = m_stImageInfo.stFrameInfo.nHeight;
	nBitCount = m_nPixelSize;

	if (pData == NULL)
		pData = new unsigned char[m_nBufSizeForDriver];
	memcpy(pData, m_pBufForDriver, m_nBufSizeForDriver);
	return 1;
}

int CMyCamera::Camera_GetImageBuffer(MV_FRAME_OUT* pFrame, int nMsec)
{
	int nRet;
	nRet = MV_CC_GetImageBuffer(m_hDevHandle, pFrame,nMsec);
	DisplayCameraError(nRet, _T("获取内部图像缓存"));
	return !nRet;
}

int CMyCamera::Camera_FreeImageBuffer(MV_FRAME_OUT* pFrame)
{
	int nRet;
	nRet = MV_CC_FreeImageBuffer(m_hDevHandle, pFrame);
	DisplayCameraError(nRet, _T("释放内部图像缓存"));
	return !nRet;
}

int CMyCamera::Camera_ClearImageBuffer()
{
	int nRet;
	nRet = MV_CC_ClearImageBuffer(m_hDevHandle);
	DisplayCameraError(nRet, _T("清除全部内部图像缓存"));
	return !nRet;
}

int CMyCamera::Camera_SetAcqStrategy(USHORT nBuffer)
{
	int nRet = MV_OK;
	switch (nBuffer)
	{
	case 0://下一帧
		if (MV_USB_DEVICE != m_stDevInfo.nTLayerType)
		{
			if (m_nAcqStrategy != MV_GrabStrategy_UpcomingImage)
			{
				nRet = MV_CC_SetGrabStrategy(m_hDevHandle, MV_GrabStrategy_UpcomingImage);
				if (nRet == MV_OK)
					m_nAcqStrategy = MV_GrabStrategy_UpcomingImage;
			}
			break;
		}
		nBuffer = 1;
	default:
		if (nBuffer > m_nBufferCount)
			SetImageNodeNum(nBuffer);
		if (m_nAcqStrategy != MV_GrabStrategy_LatestImages)
		{
			nRet = MV_CC_SetGrabStrategy(m_hDevHandle, MV_GrabStrategy_LatestImages);
			if (nRet == MV_OK)
				m_nAcqStrategy = MV_GrabStrategy_LatestImages;
		}
		if (nRet == MV_OK)
			nRet = MV_CC_SetOutputQueueSize(m_hDevHandle, nBuffer);
		break;
	}
	DisplayCameraError(nRet, _T("设置采集策略"));
	return !nRet;
}

void CMyCamera::ReleaseDevice()
{
	StartImageMonitor(FALSE);
	Camera_StopGrabbing();
	if (m_bStartRecord)
		Camera_StartRecord(FALSE);
	Camera_Close();
	DestroyHandle();
}

int CMyCamera::ConvertPixelType(MV_CC_PIXEL_CONVERT_PARAM* stConvertParam)
{
	int nRet = MV_OK;
	// Convert pixel format 
	nRet = MV_CC_ConvertPixelType(m_hDevHandle, stConvertParam);
	DisplayCameraError(nRet, _T("转换像素"));
	return !nRet;
}

HBITMAP CMyCamera::CreateBitmap(int nWidth, int nHeight, int nBitCount, BYTE * pBit)
{
	BYTE *info = new BYTE[sizeof(BITMAPINFOHEADER) + 1024];
	ZeroMemory(info, sizeof(BITMAPINFOHEADER) + 1024);
	BITMAPINFO *bmi = (BITMAPINFO *)info;
	BYTE *pBits = NULL;
	HBITMAP hBitmap = NULL;
	if (nBitCount==0)
		nBitCount = m_nPixelSize;
	bmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi->bmiHeader.biBitCount = nBitCount;
	bmi->bmiHeader.biPlanes = 1;
	bmi->bmiHeader.biWidth = nWidth;
	bmi->bmiHeader.biHeight = nHeight;
	bmi->bmiHeader.biCompression = BI_RGB;

	RGBQUAD* palette = bmi->bmiColors;
	for (int i = 0; i < 256; i++)
	{
		palette[i].rgbBlue = palette[i].rgbGreen = palette[i].rgbRed = (BYTE)i;
		palette[i].rgbReserved = 0;
	}

	hBitmap = CreateDIBSection(NULL, bmi, DIB_RGB_COLORS, reinterpret_cast<void **>(&pBits), NULL, 0);
	int DataSizePerLine = (nWidth* nBitCount + 31) / 32 * 4;
	if (pBit != NULL)
	{
	//	memcpy(pBits, pBit, nHeight * DataSizePerLine);
		for (int i = 0; i < nHeight; ++i)
		{
			memcpy(pBits + DataSizePerLine*i, pBit + DataSizePerLine*(nHeight-i-1), DataSizePerLine);
		}
	}
	else
		ZeroMemory(pBits, nHeight * DataSizePerLine);
	delete[] info;
	return hBitmap;
}

BOOL CMyCamera::ConvertImage(int nWidth, int nHeight, int nBitCount, unsigned char * pData, CImage& dst)
{
	int nSuccess(0);
	//销毁原有图像  
	if (!dst.IsNull())
		dst.Destroy();
	if (pData == NULL)
		return nSuccess;
	//源图像参数  
	BYTE *srcPtr(NULL);
	//创建新图像  
	int srcHeight=nHeight;
	if (nBitCount == 0)
		nBitCount = m_nPixelSize;

	dst.Create(nWidth, -srcHeight, nBitCount, nBitCount == 32);
	//加载调色板/*  */
	if (dst.IsIndexed())//需要调色板
	{
		RGBQUAD* palette=new RGBQUAD[256];
		ZeroMemory(palette,256*sizeof(RGBQUAD));
		dst.GetColorTable(0,256,palette);
		for (int i = 0; i < 256; i++)
		{
			palette[i].rgbBlue = palette[i].rgbGreen = palette[i].rgbRed = (BYTE)i;
			palette[i].rgbReserved = 0;
		}

		dst.SetColorTable(0, 256, palette);//复制调色板程序  
		delete[] palette;
	}
	//目标图像参数  
	BYTE *destPtr = (BYTE*)dst.GetBits();
	int destPitch = dst.GetPitch();
	int DataSizePerLine = (nWidth* nBitCount + 31) / 32 * 4;

	//复制图像数据
	for (int i = 0; i < nHeight; ++i)
		memcpy(destPtr + destPitch*i, pData + DataSizePerLine*(i), DataSizePerLine);
	return TRUE;
}

bool CMyCamera::IsDeviceAccessible(MV_CC_DEVICE_INFO* pstDevInfo, UINT nAccessMode)
{
	return MV_CC_IsDeviceAccessible(pstDevInfo, nAccessMode);
}

void CMyCamera::DisplayCameraError(int error, CString info /*= _T("")*/)
{
	if (error == 0)
		return;
	CString errorMsg;
	if (error == -1)
		errorMsg = info;
	else
		errorMsg.Format(_T("%s相机%s错误码=0x%X:"), info, Camera_GetName(), error);
	errorMsg += GetErrorCodeText(error);

	if (fnShowMessage)
		fnShowMessage(errorMsg, TRUE,5);
	if (m_bWriteLog)
		g_Logger.error(TIME_LOC, _T("Camera:")+errorMsg);
}

CString CMyCamera::GetErrorCodeText(int error)
{
	CString errorMsg(_T(""));
	switch (error)
	{
	case -1: break;
	case MV_OK: break;
	case MV_E_HANDLE:           errorMsg = _T("错误或句柄不可用 ");                                         break;
	case MV_E_SUPPORT:          errorMsg = _T("不支持的功能 ");                                          break;
	case MV_E_BUFOVER:          errorMsg = _T("缓冲区已满 ");                                                   break;
	case MV_E_CALLORDER:        errorMsg = _T("功能调用顺序错误 ");										break;
	case MV_E_PARAMETER:        errorMsg = _T("不正确的参数 ");                                             break;
	case MV_E_RESOURCE:         errorMsg = _T("应用资源失败 ");											break;
	case MV_E_NODATA:           errorMsg = _T("没有数据 ");                                                         break;
	case MV_E_PRECONDITION:     errorMsg = _T("前提条件错误或运行环境已更改 ");								break;
	case MV_E_VERSION:          errorMsg = _T("版本不匹配 ");                                              break;
	case MV_E_NOENOUGH_BUF:     errorMsg = _T("内存不足 ");												break;
	case MV_E_ABNORMAL_IMAGE:   errorMsg = _T("图像异常，可能因丢包而导致图像不完整 ");						break;
	case MV_E_NOOUTBUF:			errorMsg = _T("没有可输出的缓存 ");										break;
	case MV_E_LOAD_LIBRARY:		errorMsg = _T("动态导入DLL失败 ");										break;
	case MV_E_UNKNOW:           errorMsg = _T("未知错误 ");                                                   break;
		//GenICam
	case MV_E_GC_GENERIC:       errorMsg = _T("一般错误 ");                                                   break;
	case MV_E_GC_ARGUMENT:        errorMsg = _T("参数非法 ");											break;
	case MV_E_GC_RANGE:			errorMsg = _T("值超出范围 ");												break;
	case MV_E_GC_PROPERTY:        errorMsg = _T("属性错误 ");											break;
	case MV_E_GC_RUNTIME:        errorMsg = _T("运行环境有问题 ");										break;
	case MV_E_GC_ACCESS:        errorMsg = _T("节点访问条件错误 ");										break;
	case MV_E_GC_TIMEOUT:        errorMsg = _T("超时 ");												break;
	case MV_E_GC_DYNAMICCAST:        errorMsg = _T("转换异常 ");										break;
	case MV_E_GC_UNKNOW:        errorMsg = _T("GenICam未知错误 ");										break;
		//GigE_STATUS
	case MV_E_NOT_IMPLEMENTED:	errorMsg = _T("命令不被设备支持 ");                                                   break;
	case MV_E_INVALID_ADDRESS:	errorMsg = _T("访问的目标地址不存在 ");                                                   break;
	case MV_E_WRITE_PROTECT:	errorMsg = _T("目标地址不可写 ");                                                   break;
	case MV_E_ACCESS_DENIED:	errorMsg = _T("设备无访问权限 ");                                                   break;
	case MV_E_IP_CONFLICT:		errorMsg = _T("设备IP冲突 ");                                                   break;
	case MV_E_PACKET:			errorMsg = _T("网络包数据错误 ");                                                   break;
	case MV_E_BUSY:             errorMsg = _T("设备正忙，或网络断开连接 ");									break;
	case MV_E_NETER:            errorMsg = _T("网络错误 ");                                                   break;
		//	USB_STATUS
	case MV_E_USB_READ:			errorMsg = _T("读usb出错 ");                                                   break;
	case MV_E_USB_WRITE:		errorMsg = _T("写usb出错 ");                                                   break;
	case MV_E_USB_DEVICE:		errorMsg = _T("设备异常 ");                                                   break;
	case MV_E_USB_GENICAM:		errorMsg = _T("GenICam相关错误 ");                                                   break;
	case MV_E_USB_BANDWIDTH:			errorMsg = _T("带宽不足 ");                                                   break;
	case MV_E_USB_DRIVER:             errorMsg = _T("驱动不匹配或者未装驱动 ");									break;
	case MV_E_USB_UNKNOW:            errorMsg = _T("USB未知的错误 ");                                                   break;
	default:					errorMsg = _T("其他的错误 ");                                                   break;

	}
	return errorMsg;
}

void __stdcall CMyCamera::ReconnectDevice(UINT nMsgType, void* pUser)
{
	CMyCamera* pCam = (CMyCamera*)pUser;
	if (nMsgType == MV_EXCEPTION_DEV_DISCONNECT&&pUser)
	{
		if (pCam->m_bOpenDevice)
			return;
		BOOL bConnected = FALSE;
		int novertime = 4;
		pCam->Camera_Close();
		while (novertime)
		{
			int nRet = MV_OK;
			nRet = pCam->Camera_ReConnect();
			if (MV_OK == nRet)
			{
				bConnected = TRUE;
				break;
			}
			else
			{
				Sleep(500);
				novertime--;
			}
		}

		if (bConnected && pCam->IsStartGrabbing())
		{
			novertime=pCam->Camera_StartGrabbing();
		}
		if (novertime<1)
		{
			CString str(_T(""));
			switch (pCam->m_stDevInfo.nTLayerType)
			{
			case MV_GIGE_DEVICE:
				str.Format(_T("%S"), pCam->m_stDevInfo.SpecialInfo.stGigEInfo.chUserDefinedName);
				break;
			case MV_USB_DEVICE:
				str.Format(_T("%S"), pCam->m_stDevInfo.SpecialInfo.stUsb3VInfo.chUserDefinedName);
				break;
			default:
				break;
			}
			str+=_T("相机重连失败");
			pCam->DisplayCameraError(0,str);
		}
	}
}

int CMyCamera::Camera_ReConnect()
{
	return OpenDevice(&m_stDevInfo);
}

CAMERA_TYPE CMyCamera::Camera_GetType()
{
	switch (m_stDevInfo.nTLayerType)
	{
	case MV_GIGE_DEVICE:
		return GIGE;
		break;
	case MV_USB_DEVICE:
		return USB3;
		break;
	default:
		break;
	}
	return UNKNOW;
}

CString CMyCamera::Camera_GetName()
{
	CString str(_T(""));
	switch (m_stDevInfo.nTLayerType)
	{
	case MV_GIGE_DEVICE:
		str = CA2W(LPCSTR(m_stDevInfo.SpecialInfo.stGigEInfo.chUserDefinedName));
		break;
	case MV_USB_DEVICE:
		str = CA2W(LPCSTR(m_stDevInfo.SpecialInfo.stUsb3VInfo.chUserDefinedName));
		break;
	case MV_CAMERALINK_DEVICE:
		str = CA2W(LPCSTR(m_stDevInfo.SpecialInfo.stCamLInfo.chFamilyName));
		break;
	default:
		break;
	}
	return str;
}

BYTE CMyCamera::Camera_ReadPixelSize()
{
	MVCC_ENUMVALUE nEnumValue = { 0 };
	GetEnumValue("PixelSize", &nEnumValue);
	return nEnumValue.nCurValue;
}

bool CMyCamera::Camera_GetImage(MY_FRAME_OUT&stImageInfo, USHORT novertime/*=50*/)
{
	int bSuccess(FALSE);
	if (stImageInfo.pBufAddr==NULL)
		return FALSE;
	if (m_bCameraLive)
	{
		std::lock_guard<std::mutex> _lock( *m_mutexCam );
		if (m_nBufSizeForDriver > stImageInfo.stFrameInfo.nFrameLen)
		{
			SAFE_DELETEARRAY(*(stImageInfo.pBufAddr));
			stImageInfo.stFrameInfo.nFrameLen= m_nBufSizeForDriver;
			*(stImageInfo.pBufAddr) = new BYTE[m_nBufSizeForDriver];
		}
		memcpy(stImageInfo.pBufAddr, m_pBufForDriver, m_nBufSizeForDriver);
		return true;
	}
	std::lock_guard<std::mutex> _lock( *m_mutexCam );
	bSuccess = Camera_GetOneFrameTimeout(*(stImageInfo.pBufAddr), stImageInfo.stFrameInfo.nFrameLen, &stImageInfo.stFrameInfo, novertime);
	return bSuccess;
}

void CMyCamera::FillImageInfo(BYTE * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo)
{
	std::lock_guard<std::mutex> _lock( *m_mutexCam );
	m_stImageInfo.stFrameInfo = *pFrameInfo;
	if ((pFrameInfo->enPixelType&MV_GVSP_PIX_COLOR) && (pFrameInfo->enPixelType != PixelType_Gvsp_BGR8_Packed))
	{
		UINT nConvertDataSize = (pFrameInfo->nWidth*pFrameInfo->nHeight * 3 + 3) & ~3;
		if (m_nBufSizeForDriver < nConvertDataSize)
		{
			SAFE_DELETEARRAY(m_pBufForDriver);
			m_nBufSizeForDriver = nConvertDataSize;
			m_pBufForDriver = new BYTE[m_nBufSizeForDriver+200];
		}
		//像素格式转换输入输出参数            
		MV_CC_PIXEL_CONVERT_PARAM stParam;
		ZeroMemory(&stParam, sizeof(MV_CC_PIXEL_CONVERT_PARAM));

		//源数据                 
		stParam.pSrcData = pData;              //原始图像数据
		stParam.nSrcDataLen = pFrameInfo->nFrameLen;         //原始图像数据长度
		stParam.enSrcPixelType = pFrameInfo->enPixelType;       //原始图像数据的像素格式
		stParam.nWidth = pFrameInfo->nWidth;            //图像宽
		stParam.nHeight = pFrameInfo->nHeight;           //图像高     

		//目标数据
		stParam.enDstPixelType = PixelType_Gvsp_BGR8_Packed;     //需要保存的像素格式类型，转换成MONO8格式
		stParam.nDstBufferSize = m_nBufSizeForDriver;             //存储节点的大小
		stParam.pDstBuffer = m_pBufForDriver;                   //输出数据缓冲区，存放转换之后的数据           

		if (ConvertPixelType(&stParam))
		{
			m_stImageInfo.stFrameInfo.enPixelType = PixelType_Gvsp_BGR8_Packed;
			m_stImageInfo.stFrameInfo.nFrameLen = stParam.nDstLen;
		}
	}
	else{
		if (m_nBufSizeForDriver < pFrameInfo->nFrameLen)
		{
			SAFE_DELETEARRAY(m_pBufForDriver);
			m_nBufSizeForDriver = pFrameInfo->nFrameLen;
			m_pBufForDriver = new unsigned char[m_nBufSizeForDriver];
		}
		memcpy(m_pBufForDriver, pData, pFrameInfo->nFrameLen);
	}
}

BOOL CMyCamera::StartImageMonitor(BOOL bStart, BYTE nMode)
{
	if (bStart &&!m_bCameraLive && MV_CC_IsDeviceConnected(m_hDevHandle)){
		pLuckyBag pOperateOrder = new LuckyBag;
		pOperateOrder->pOwner = this;
		pOperateOrder->nIndex = new int;
		*pOperateOrder->nIndex = nMode;
		ResetEvent(m_hgrabThreadEvent[0]);
		ResetEvent(m_hgrabThreadEvent[1]);
		CWinThread* grabThread = AfxBeginThread(ImageThread, pOperateOrder);
		if (!grabThread)
		{
			SAFE_DELETE(pOperateOrder->nIndex);
			SAFE_DELETE(pOperateOrder);
			SetEvent(m_hgrabThreadEvent[1]);
			return FALSE;
		}
		return TRUE;
	}
	if ((!bStart) && m_bCameraLive){
		EnableDirectDisplay(FALSE);
		SetEvent(m_hgrabThreadEvent[0]);
		BYTE i = 20;
		do{
			Sleep(10);
			i--;
		} while (i&&m_bCameraLive);
	}
	return TRUE;
}

UINT CMyCamera::ImageThread(LPVOID lpParam)
{
	LuckyBag* pOperateOrder = (LuckyBag*)lpParam;
	UINT nMode = *(pOperateOrder->nIndex);
	CMyCamera* pCam = (CMyCamera*)pOperateOrder->pOwner;
	SAFE_DELETE(pOperateOrder->nIndex);
	SAFE_DELETE(pOperateOrder);
	
	TRACE1("\nImageMonitor ThreadID=%d\n", GetCurrentThreadId());
// 	pCam->Camera_Live(TRUE);
	pCam->GrabThreadFuncInternal(nMode);
	TRACE1("\nnImageMonitor ThreadID=%d done\n", GetCurrentThreadId());
	return 0;
}

UINT CMyCamera::GrabThreadFuncInternal(BYTE nMode)
{
	BOOL bSuccess(FALSE);
	m_bCameraLive = TRUE;
	MV_DISPLAY_FRAME_INFO stDisplayInfo = { 0 };
	MV_FRAME_OUT		stImageInfo = { 0 };

	double displayFPS = 0.0;
	float fRate;
	CStopWatch		_StopWatch;
	_StopWatch.Start();
	while (WAIT_TIMEOUT == ::WaitForSingleObject(m_hgrabThreadEvent[0], m_nInterval))
	{
		if (!IsStartGrabbing())
			continue;
		fRate = Camera_GetFrameRate() + 1;
		m_nInterval = 1000 / fRate;

		if (nMode)
		{
			std::lock_guard<std::mutex> _lock( *m_mutexCam );
			bSuccess = Camera_GetOneFrameTimeout(m_pBufForDriver, m_nBufSizeForDriver, &stImageInfo.stFrameInfo, 1000);
			stImageInfo.pBufAddr = m_pBufForDriver;
			m_stImageInfo.stFrameInfo=stImageInfo.stFrameInfo;
		}
		else
		{
			stImageInfo.pBufAddr = NULL;
			bSuccess = Camera_GetImageBuffer(&stImageInfo, 1000);
			if (stImageInfo.pBufAddr)
			{
				FillImageInfo(stImageInfo.pBufAddr, &stImageInfo.stFrameInfo);
				Camera_FreeImageBuffer(&stImageInfo);
			}
			stImageInfo.pBufAddr= m_pBufForDriver;
			stImageInfo.stFrameInfo= m_stImageInfo.stFrameInfo ;
		}
		if (bSuccess)
		{
			PulseEvent(m_hGetImageEvent);
			if (m_bStartRecord)
			{
				MV_CC_INPUT_FRAME_INFO stInputFrameInfo = { 0 };
				stInputFrameInfo.pData = stImageInfo.pBufAddr;
				stInputFrameInfo.nDataLen = stImageInfo.stFrameInfo.nFrameLen;
				Camera_AddedRecord(&stInputFrameInfo);
			}
			displayFPS += _StopWatch.GetTimeSpan()*0.001;
			//限制显示帧率(时间)
			if ((displayFPS > m_fDisplayFpsLimit) || (displayFPS + 0.5 * m_fDisplayFps) > m_fDisplayFpsLimit)
			{
				m_fDisplayFps = displayFPS;
				displayFPS = 0.0;
				if (m_nEnableShow)
				{
					stDisplayInfo.hWnd = m_hwndDisplay;
					stDisplayInfo.pData = stImageInfo.pBufAddr;
					stDisplayInfo.nDataLen = stImageInfo.stFrameInfo.nFrameLen;
					stDisplayInfo.nWidth = stImageInfo.stFrameInfo.nWidth;
					stDisplayInfo.nHeight = stImageInfo.stFrameInfo.nHeight;
					stDisplayInfo.enPixelType = stImageInfo.stFrameInfo.enPixelType;
					DisplayImage(&stDisplayInfo);
				}
				PostUpdateDisplay(0);
			}
		}
		else
		{
			if (Camera_GetTriggerMode()==1 || MV_CC_IsDeviceConnected(m_hDevHandle))
				continue;
			break;
		}
	}
	m_bCameraLive = FALSE;
	SetEvent(m_hgrabThreadEvent[1]);
	PostUpdateDisplay(3);
	return 0;
}

void CMyCamera::SetHandleWnd(HWND pWndParent)
{
	m_pHandleWnd = pWndParent;
}

void CMyCamera::EnableDirectDisplay(BOOL bEnable)
{
	m_nEnableShow = bEnable;
}

void CMyCamera::PostUpdateDisplay(USHORT nSts /*= 0*/)
{
	if (m_pHandleWnd )
	{
// 		HWND hWnd = m_pHandleWnd->GetSafeHwnd();
// 		if (::IsWindow(hWnd))
		LONG_PTR lp = (m_nCameraID << 16) | nSts;
		::PostMessage(m_pHandleWnd, WM_USER_SHOWIMAGE, (WPARAM)this, lp);
	}
}
