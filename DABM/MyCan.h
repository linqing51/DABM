#pragma once
#include "CommuniBase.h"
#include "StopWatch.h"
#include "AdvCan.h"

class CMyCan :
	public ICommuniBase
{
	HANDLE					m_hDevice=0;
	HANDLE					m_hCanRecvEvent;
	int             m_nConnectId= ERRORID;
	CStopWatch       m_Watch;
public:
	CMyCan();
	~CMyCan();
	enum SENDMODE {
		FIXED_INTERVAL = 0, SEND_WAIT, WAIT_SEND, WAIT_FAIL_SEND_WAIT
	};

	BOOL Close() override;
	BOOL CloseConect(UINT nConnectId) override;
	int GetConectID() override;
	BOOL Init(HWND pPortOwner, CString Connect_str) override;
	BOOL IsConect(UINT nConnectId) override;
	BOOL Send(UINT nConnectId, CString Data_str) override;
	BOOL Send(UINT nConnectId, LPBYTE buffer, int len) override;
	BOOL SendAndWait(UINT nConnectId, LPBYTE buffer, int len, USHORT nOvertime = 500);
	BOOL WaitAndSend(UINT nConnectId, LPBYTE buffer, int len, USHORT nOvertime = 500);
	BOOL Init(HWND pPortOwner, UINT  nPortnr,		// portnumber
		UINT  baud,			// baudrate
		UINT  nFilterMode,		// 
		UINT  ReadTimeout=500,		// ms
		UINT  WriteTimeout=10
	);
	BOOL		StartMonitoring(BOOL bStart=1);
	static UINT WINAPIV CommThread(LPVOID pParam);///线程函数
	CCriticalSection	cs;		//同步对象，互斥体
	BOOL				m_bThreadAlive=0;///监视线程运行标志
	HANDLE				m_hShutdownEvent=0;  //stop发生的事件
	HWND				m_pOwner=0;
	UINT m_nMinSendIntervalTime = 50;
	UINT m_nRcvTimeOut = 0;
	UINT m_nRcvNum = 0;
	UINT m_nBOverRun = 0;
	UINT m_nOverRun = 0;
	UINT m_nBusOff = 0;
	UINT m_nPassive = 0;
	UINT m_nSendTimeOut = 0;
	UINT m_nSendNum = 0;
};

