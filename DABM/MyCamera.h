/************************************************************************/
/* 以C++接口为基础，对常用函数进行二次封装，方便用户使用                */
/************************************************************************/

#ifndef _MY_CAMERA_H_
#define _MY_CAMERA_H_

#include "Camera/MvCameraControl.h"
#include "CommonCamera.h"
#include <mutex>

#pragma comment(lib, "MvCameraControl.lib")

/// \~chinese 图像结构体，输出图像指针地址及图像信息    \~english Image Struct, output the pointer of Image and the information of the specific image
typedef struct _MY_FRAME_OUT_
{
	BYTE**      pBufAddr;           ///< [OUT] \~chinese 图像指针的地址             \~english  pointer of image
	MV_FRAME_OUT_INFO_EX    stFrameInfo;    ///< [OUT] \~chinese 图像信息                 \~english information of the specific image
}MY_FRAME_OUT;

class CMyCamera
{
	void*					m_hDevHandle;
	IDisPlayer*				m_pDisplayHandle;
	HWND					m_hwndDisplay;
	HWND					m_pHandleWnd;
	HANDLE					m_hgrabThreadEvent[2];//
	BYTE					m_nDropFrameMaxLimit;
	BYTE					m_nPixelSize;
	BYTE					m_bWriteLog;
	BYTE					m_nEnableShow;
	BYTE					m_bCameraLive;
	BYTE					m_bStartRecord;
	BYTE					m_nAcqStrategy;//0;
	BYTE                     m_nDeviceVendor;//
	USHORT					m_nBufferCount;
	float					m_fDisplayFpsLimit;

	int						m_nDeviceID;//硬件序号
	int						m_nCameraID;//连接序号
	UINT			m_nInterval=50;

	UINT					m_nAcqMode;//
	MV_CC_DEVICE_INFO		m_stDevInfo;
	MY_FRAME_OUT			m_stImageInfo;
	MV_CC_RECORD_PARAM		m_stRecordPar;

	std::shared_ptr<std::mutex> m_mutexCam;

	static MV_CC_DEVICE_INFO_LIST m_stDevList;
	void(__stdcall* fnImageCallBack)(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser);
	void(__stdcall* fnExceptionCallBack)(UINT nMsgType, void* pUser);
public:
    CMyCamera();
    ~CMyCamera();
    enum VENDOR_TYPE{  HIK,BASLER,UNDEFINE  };

	void(*fnShowMessage)(CString, int, UINT);
	static int				EnumDevices(CameraList& stDevList);
	static CString			GetErrorCodeText(int error);
	static void __stdcall	ReconnectDevice(UINT nMsgType, void* pUser);
	// ch:判断设备是否可达 | en:Is the device accessible
	static bool IsDeviceAccessible(MV_CC_DEVICE_INFO* pstDevInfo, UINT nAccessMode);
	static UINT ImageThread(LPVOID lpParam);

	void	FillImageInfo(BYTE * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo);
	MV_FRAME_OUT_INFO_EX		GetImageInfo() { return m_stImageInfo.stFrameInfo; };
	UINT		GetFrameCounter() { return m_stImageInfo.stFrameInfo.nFrameCounter; };
	int		GetImageBuffer(BYTE * &pData, int &nWidth, int &nHeight, int &nBitCount);
	HBITMAP CreateBitmap(int nWidth, int nHeight, int nBitCount, BYTE *pBit = NULL);
	BOOL	ConvertImage(int nWidth, int nHeight, int nBitCount, BYTE * pData, CImage& dst);
	int		SaveImage(MV_SAVE_IMG_TO_FILE_PARAM &pstParam);
	//显示并记录异常信息
	void		DisplayCameraError(int error, CString info = _T(""));
	// ch:打开设备 | en:Open Device
	int     Camera_ReConnect();

	virtual void	SetLogStatus(BYTE bsts){ m_bWriteLog = bsts; };
	virtual bool	IsLogStatus(){ return m_bWriteLog ? true : false; };
	virtual void		SetHandleWnd(HWND pWndParent);
	virtual void		SetDisplayHandle(IDisPlayer* pWnd){ m_pDisplayHandle = pWnd; };
	virtual IDisPlayer*		GetDisplayHandle(){ return m_pDisplayHandle; };
	virtual void		EnableDirectDisplay(BOOL bEnable);
	virtual void		PostUpdateDisplay(USHORT nSts = 0);
	virtual	float		GetDisplayLimitFPS() { return m_fDisplayFpsLimit; };
	virtual void		SetDisplayFPSLimit(float fFps = 20){ if (fFps>0.1) m_fDisplayFpsLimit = 1000.0 / fFps; };
	UINT		GetAcquisitionInterval() { return m_nInterval; };
	void		SetAcquisitionInterval(UINT nInterval) { m_nInterval= nInterval; };
	virtual BOOL		StartImageMonitor(BOOL bStart, BYTE nMode = 0);
	virtual BOOL		IsImageMonitor(){ return m_bCameraLive; };

	virtual int			Camera_Open(UINT nIndex);
	virtual int			Camera_Open(CString szCam);
	virtual CAMERA_TYPE	Camera_GetType();
	virtual CString		Camera_GetName();
	virtual int			GetDevID(){ return m_nDeviceID; };
	virtual int			GetConectID(){ return m_nCameraID; };
	virtual void		SetConectID(int nId){  m_nCameraID=nId; };
	virtual BYTE		Camera_ReadPixelSize();
	virtual BYTE		GetPixelSize(){ return m_nPixelSize; };
	virtual bool		Camera_GetImage(MY_FRAME_OUT&stImageInfo, USHORT novertime = 50);
	virtual bool	IsOpen(){ return m_bOpenDevice ? true : false; };
	virtual bool	IsStartGrabbing(){ return m_bStartGrabbing ? true : false; };
	// ch:关闭设备 | en:Close Device
	virtual int     Camera_Close();
	virtual int		Camera_SetAcqStrategy(USHORT);
	virtual int		GetAcqSMode() { return m_nAcqMode; };
	virtual BOOL	Camera_Live(BOOL bLive = TRUE, USHORT bMode = ACQ_DEFAULT);
	// ch:探测网络最佳包大小(只对GigE相机有效) | en:Detection network optimal package size(It only works for the GigE camera)
	virtual int     Camera_GetOptimalPacketSize();
	// ch:开启抓图 | en:Start Grabbing
	virtual int     Camera_StartGrabbing();
    // ch:停止抓图 | en:Stop Grabbing
	virtual int     Camera_StopGrabbing();
    // ch:主动获取一帧图像数据 | en:Get one frame initiatively
	virtual int     Camera_GetOneFrameTimeout(unsigned char* pData, UINT nDataSize, MV_FRAME_OUT_INFO_EX* pFrameInfo, int nMsec);
    // ch:设置显示窗口句柄 | en:Set Display Window Handle

	virtual void    Camera_SetDirectDisplayWnd(void* hWnd);
	virtual void*    GetDirectDisplayWnd(){ return m_hwndDisplay; };
	virtual UINT	GrabThreadFuncInternal(BYTE nMode);
	virtual CSize		Camera_GetSize(UINT nIndex);
	virtual int Camera_SetAutoExposure(BYTE nMode);
	virtual int Camera_GetAutoExposure();
	virtual int Camera_SetExposureTime(UINT nexp);
	virtual int Camera_GetExposureTime(UINT& nexp);               // ch:设置曝光时间 | en:Set Exposure Time
	virtual int Camera_SetGain(UINT nexp);
	virtual int Camera_GetGain(UINT& nexp);               // ch:设置Gain
	virtual BOOL Camera_SetTriggerMode(BOOL bOn);                // ch:设置触发模式 | en:Set Trigger Mode
	virtual int Camera_GetExposureMode();
	virtual int Camera_GetTriggerMode();
	virtual BOOL Camera_SetTriggerLevel(BOOL bFallingEdge);                // ch:设置触发极性 
	virtual int Camera_GetTriggerLevel();
	virtual BOOL Camera_SetTriggerSource(int src);                // ch:设置触发源 | en:Set Trigger Mode
	virtual int Camera_GetTriggerSource();
	virtual int Camera_SetTriggerSoftware();
	virtual int Camera_SetMirror(BYTE nexp, BYTE nMask = 3);
	virtual int Camera_GetMirror(BYTE& nexp, BYTE nMask = 3);               // ch:设置曝光时间 | en:Set Exposure Time
	virtual BOOL		Camera_SetFrameRate(FLOAT fRate);
	virtual float		Camera_GetFrameRate();
	virtual BOOL		Camera_StartRecord(BOOL bLive = TRUE);
	virtual BOOL		IsRecord(){ return m_bStartRecord; };
	virtual BOOL		Camera_AddedRecord(MV_CC_INPUT_FRAME_INFO* image);
	virtual BOOL		Camera_SetRecordPath(CString strpath);
	virtual BOOL		Camera_SetRecordRate(float fFrameRate);
	virtual int		Camera_SetHeartBeatTime(USHORT heartBeatTime);
	// ch:注册图像数据回调 | en:Register Image Data CallBack
	void     Camera_RegisterImageCallBack(void(__stdcall* cbOutput)(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser));
	// ch:注册消息异常回调 | en:Register Message Exception CallBack
	void     Camera_RegisterExceptionCallBack(void(__stdcall* cbException)(UINT nMsgType, void* pUser));
	// ch:设置图像数据回调 
	int     SetImageCallBack(void(__stdcall* cbOutput)(unsigned char * pData, MV_FRAME_OUT_INFO_EX* pFrameInfo, void* pUser),
		void* pUser);
	// ch:设置消息异常回调
	int     SetExceptionCallBack(void(__stdcall* cbException)(UINT nMsgType, void* pUser), void* pUser);
	// ch:设置消息事件回调
	int     SetEventCallBack(CString strEventName, void(__stdcall *cbEvent)(MV_EVENT_OUT_INFO *pEventInfo, void *pUser), void* pUser);

	int SetImgFormat(MvGvspPixelType nType);
	int GetImgFormat(MvGvspPixelType& nType);
	int ConvertPixelType(MV_CC_PIXEL_CONVERT_PARAM* stConvertParam);
	// ch:窗口显示图片
	BOOL     DisplayImage(MV_DISPLAY_FRAME_INFO* pDisplayInfo);
	// 获取统计参数
	int     GetAllMatchInfo( OUT UINT *nLostFrame, OUT UINT *nFrameCount);
	// ch:设置SDK内部图像缓存节点个数 | en:Set the number of the internal image cache nodes in SDK
	int		SetImageNodeNum(UINT nNum);
	// ch:主动获取一帧图像数据 | en:Get one frame initiatively
	int		Camera_GetImageBuffer(MV_FRAME_OUT* pFrame, int nMsec);
	// ch:释放图像缓存 | en:Free image buffer
	int		Camera_FreeImageBuffer(MV_FRAME_OUT* pFrame);
	// ch:清除全部图像缓存 | en:Clear image buffer
	int		Camera_ClearImageBuffer();
	int     Camera_ReadMemory(void *pBuffer, int64_t nAddress, int64_t nLength);
	int     Camera_WriteMemory(void *pBuffer, int64_t nAddress, int64_t nLength);

protected:
	// ch:打开设备 | en:Open Device
	int	OpenDevice(MV_CC_DEVICE_INFO* pstDeviceInfo);
	// ch:销毁设备 | en:Destroy device
	void DestroyHandle();
	void	ReleaseDevice();
	// ch:生产图片文件内存数据 
	int CreateImageFileData(MV_SAVE_IMAGE_PARAM_EX* pstParam);
	// ch:获取Int型参数，如 Width和Height，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
	// en:Get Int type parameters, such as Width and Height, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     GetIntValue(IN const char* strKey, OUT UINT *pnValue);
	int     SetIntValue(IN const char* strKey, IN UINT nValue);

	// ch:获取Float型参数，如 ExposureTime和Gain，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
	// en:Get Float type parameters, such as ExposureTime and Gain, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     GetFloatValue(IN const char* strKey, OUT float *pfValue);
	int     SetFloatValue(IN const char* strKey, IN float fValue);

	// ch:获取Enum型参数，如 PixelFormat，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
	// en:Get Enum type parameters, such as PixelFormat, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     GetEnumValue(IN const char* strKey, OUT MVCC_ENUMVALUE *stValue);
	int     SetEnumValue(IN const char* strKey, IN UINT nValue);
	int     SetEnumValue(IN const char* strKey, IN const char * strValue);

	// ch:获取Bool型参数，如 ReverseX，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
	// en:Get Bool type parameters, such as ReverseX, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     GetBoolValue(IN const char* strKey, OUT bool *pbValue);
	int     SetBoolValue(IN const char* strKey, IN bool bValue);

	// ch:获取String型参数，如 DeviceUserID，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件UserSetSave
	// en:Get String type parameters, such as DeviceUserID, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     GetStringValue(IN const char* strKey, IN OUT char* strValue, IN UINT nSize);
	int     SetStringValue(IN const char* strKey, IN const char * strValue);

	// ch:执行一次Command型命令，如 UserSetSave，详细内容参考SDK安装目录下的 MvCameraNode.xlsx 文件
	// en:Execute Command once, such as UserSetSave, for details please refer to MvCameraNode.xlsx file under SDK installation directory
	int     CommandExecute(IN const char* strKey);


private:
	BOOL  m_bOpenDevice;                        // ch:是否打开设备 | en:Whether to open device
	BOOL  m_bStartGrabbing;                     // ch:是否开始抓图 | en:Whether to start grabbing

	unsigned char*  m_pBufForDriver;            // 用于从驱动获取图像的缓存
	UINT    m_nBufSizeForDriver;
/**/
public:
    unsigned char*  m_pBufForSaveImage;         // 用于保存图像的缓存
    UINT    m_nBufSizeForSaveImage;
	HANDLE					m_hGetImageEvent;
	float					m_fDisplayFps;

/**/
};

#endif
