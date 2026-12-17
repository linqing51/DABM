#pragma once
#include "SerialDevCtrol.h"

class CJLLightCtroller :
	public CSerialDevCtrol
{
public:
	CJLLightCtroller(BYTE bHead='#');
	~CJLLightCtroller();
	void SetCmdHead(BYTE bHead) { m_buffSend.Get(0) = bHead; };
	BOOL Command(BYTE nAction,BYTE nChn,BYTE &nValue,BYTE bWait=0);
	void CheckOut();
	HANDLE		 m_hEvent[2];//
	BYTE            m_nValue;
};

