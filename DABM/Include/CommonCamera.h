// CommonCamera.h: interface for the CCommonCamera class.
//

#pragma once
#include "afxmt.h"

typedef struct CAMERA_IMAGE_DATA{

	int  nDevId;
	int  nByteCount;
	long width;
	long height;
	unsigned char *m_image;
}CamImageData,*pCamImageData;

typedef struct _CAMERA_DEVICE_INFO_
{
	UINT				nType;
	UINT				nDeviceNumber;            ///< [OUT] \~chinese 设备序列号           \~english Device Serial Number
	CString				strUserDefinedName;
	CString				strSerialNumber;
	CString				strManufacturerName;
}CAMERA_DEVICE_INFO;
typedef std::vector<CAMERA_DEVICE_INFO> CameraList;


enum CAMERA_TYPE{
	UNKNOW,
	GIGE,
	USB3,
};
enum ACQ_TYPE{
	ACQ_DEFAULT,//Continuous
	ACQ_TRIGGER,
	ACQ_CALLBACK = 0x10,
	ACQ_PASSIVE = 0x20,
};

class CCommonCamera
{
public:
	CameraList			m_stDevList;
	void(*ShowErrorMsg)(CString, int);
	CString				ErrMsg;
	CString				CfgFilePath;
	long int			m_lErrorID;				//错误信息
	HWND				m_hView;
	CWinThread*			m_pImageThread;
	CCriticalSection	m_Critical;
	BOOL				m_bLiveImage;
	BOOL				m_bImageThreadLive;
	BOOL				m_bCameraReady;
	BOOL				m_bDirectShow;
	int					m_nDeviceID;
	UINT				m_nRate;

public:
	CCommonCamera();
	virtual	~CCommonCamera();
	static UINT ImageThread(LPVOID lpParam);
	static HBITMAP CreateBitmap(int nWidth, int nHeight, BYTE *pBit = NULL, BYTE nBitCount = 8);

	virtual BOOL		EnumDevices() = 0;
	virtual BOOL		Camera_Connect(UINT nIndex) = 0;
	virtual BOOL		Camera_Connect(CString szCam) = 0;
	virtual BOOL		Camera_Close(UINT nIndex) = 0;
	virtual BOOL		Camera_SnapShot(UINT nIndex) = 0;
	virtual BOOL		Camera_SnapShot(UINT nIndex, ImagePtr &image) = 0;
	virtual BOOL		Camera_Live(UINT nIndex, BOOL bLive = TRUE) = 0;
	virtual BOOL		Camera_EnumerateAttributes(UINT nIndex) = 0;
	virtual BOOL		Camera_GetAttributes(UINT nIndex, UINT nCount, CString& str) = 0;
	virtual BOOL		Camera_SetAttributes(UINT nIndex, UINT nCount, CString str) = 0;
	virtual CSize		Camera_GetSize(UINT nIndex) = 0;
	virtual int			Camera_GetExposure(UINT nIndex) = 0;
	virtual BOOL		Camera_SetExposure(UINT nIndex, UINT nExposure) = 0;
	virtual int			Camera_GetGain(UINT nIndex) = 0;
	virtual BOOL		Camera_SetGain(int nGain) = 0;
	virtual BOOL		Camera_SetFrameRate(FLOAT fRate) = 0;
	virtual BOOL		Camera_Flip(int nDirect)=0;
	virtual BOOL ReConnectCamera() =0;
	virtual BOOL StartImageMonitor(UINT nIndex, BOOL bShow, HWND hWnd) = 0;
	virtual BOOL StopImageThread(UINT nIndex) = 0;
	virtual void GetFrameData(UINT nIndex, BYTE *pBits) = 0;
};