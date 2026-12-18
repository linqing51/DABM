#include "stdafx.h"
#include "JLLightCtroller.h"


CJLLightCtroller::CJLLightCtroller(BYTE bHead)
{
	m_buffSend.Realloc(8, true);
	m_buffSend.Get(0)= bHead;//'$'
	m_hEvent[0] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_hEvent[1] = CreateEventW(NULL, FALSE, FALSE, NULL);
	m_nValue = 0;
}


CJLLightCtroller::~CJLLightCtroller()
{
}
// 
// BOOL CJLLightCtroller::CommInit(HWND pPortOwner, UINT portnr, UINT baud, UINT parity, UINT databits, UINT stopbits)
// {
// 	CString str_connect;
// 	str_connect.Format(_T("%d,%d,%d,%d,%d"), portnr, baud, parity, databits, stopbits);
// 
// 	return Init(pPortOwner,str_connect);
// }

BOOL CJLLightCtroller::Command(BYTE nAction, BYTE nChn, BYTE &nValue, BYTE bWait)
{
	if (!IsConect(0))
		return 0;
	if (nAction<4)
	{
		m_buffSend.Get(1) = 0x31+nAction;
		if (nChn < 6)
		{
			m_buffSend.Get(2) = nChn + 0x31;
			m_buffSend.Get(3) = 0x30;
			m_buffSend.Get(4) = nValue >> 4;
			m_buffSend.Get(5) = nValue &0x0f;
			if (m_buffSend.Get(4) < 10)
			{
				m_buffSend.Get(4) += 0x30;
			}
			else
				m_buffSend.Get(4) += 0x37;
			if (m_buffSend.Get(5) < 10)
			{
				m_buffSend.Get(5) += 0x30;
			}
			else
				m_buffSend.Get(5) += 0x37;

			CheckOut();
			ResetEvent(m_hEvent[0]);
			ResetEvent(m_hEvent[1]);
			if (!bWait)
				return Send(0, m_buffSend, 8);
			if (Send(0, m_buffSend, 8))
			{
				DWORD dEvent = ::WaitForMultipleObjects(2, m_hEvent, FALSE, 1000);
				switch (dEvent)
				{
				case WAIT_OBJECT_0://Ê§°Ü
					break;
				case WAIT_OBJECT_0 + 1://³É¹¦
					if (nAction == 3)
						nValue = m_nValue;
					return 1;
					break;
				case WAIT_TIMEOUT:
				default:
					break;
				}

			}
		}
	}
	return 0;
}


void CJLLightCtroller::CheckOut()
{
	BYTE nCheckOut = 0;
	BYTE nCheckOutHL[2];
	if (m_buffSend.Size() < 6)
		return;
	for (BYTE i=0;i<6;i++)
	{
		nCheckOut ^= m_buffSend.Get(i);
	}
	nCheckOutHL[0] = nCheckOut >> 4;
	nCheckOutHL[1] = nCheckOut &0x0f;
	if (nCheckOutHL[0] < 10)
	{
		nCheckOutHL[0] += 0x30;
	}
	else
		nCheckOutHL[0] += 0x37;
	if (nCheckOutHL[1] < 10)
	{
		nCheckOutHL[1] += 0x30;
	}
	else
		nCheckOutHL[1] += 0x37;
	if (m_buffSend.Size() < 7)
	{
		m_buffSend.Cat(nCheckOutHL,2);
	}
	else if(m_buffSend.Size() < 8)
	{
		m_buffSend.Get(6)= nCheckOutHL[0];
		m_buffSend.Cat(&nCheckOutHL[1]);
	}
	else {
		m_buffSend.Get(6) = nCheckOutHL[0];
		m_buffSend.Get(7) = nCheckOutHL[1];
	}
}
