#pragma once
#include "CommuniBase.h"
#include "SerialPort.h"

class CSerialDevCtrol :
	public ICommuniBase
{
protected:
	CSerialPort		m_Comm;
	CBufferPtr          m_buffSend;
public:
	CSerialDevCtrol();
	~CSerialDevCtrol();

	BOOL Close() override;


	BOOL Init(HWND pPortOwner, CString Connect_str) override;
	BOOL Init(HWND pPortOwner, UINT  portnr,		// portnumber
		UINT  baud,			// baudrate
		UINT  parity,		// parity
		UINT  databits,		// databits
		UINT  stopbits		// stopbits
	);
	BOOL Start();

	//************************************
	// Method:    ↓↓↓↓↓↓↓↓↓↓↓↓
	// Returns:   BOOL
	// Purpose: 发送字符串
	// Parameter: UINT nConnectId:忽略，无意义
	// Parameter: CString Connect_str：字符串
	//************************************
	BOOL Send(UINT nConnectId, CString Connect_str) override;


	//************************************
	// Method:    ↓↓↓↓↓↓↓↓↓↓↓↓
	// Returns:   BOOL
	// Purpose: 发送二进制数据
	// Parameter: UINT nConnectId:忽略，无意义
	// Parameter: LPBYTE buffer：二进制数据
	// Parameter: int len：二进制数据长度
	//************************************
	BOOL Send(UINT nConnectId, LPBYTE buffer, int len) override;


	//************************************
	// Method:    ↓↓↓↓↓↓↓↓↓↓↓↓
	// Returns:   BOOL
	// Purpose: CloseConect
	// Parameter: UINT nConnectId:忽略，无意义
	//************************************
	BOOL CloseConect(UINT nConnectId) override;


	//************************************
	// Method:    ↓↓↓↓↓↓↓↓↓↓↓↓
	// Returns:   BOOL
	// Purpose: IsConect
	// Parameter: UINT nConnectId:忽略，无意义
	//************************************
	BOOL IsConect(UINT nConnectId=0) override;


	//************************************
	// Method:    ↓↓↓↓↓↓↓↓↓↓↓↓
	// Returns:   UINT：当前串口号
	// Purpose: 获取当前串口号
	//************************************
	int GetConectID() override;

};

