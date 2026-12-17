#pragma once
class ICommuniBase
{
public:
	virtual BOOL Init(HWND pPortOwner, CString Connect_str) = 0;
	virtual BOOL Close() = 0;
	virtual BOOL CloseConect(UINT nConnectId) = 0;
	virtual BOOL IsConect(UINT nConnectId) = 0;
	virtual int GetConectID() = 0;
	virtual BOOL Send(UINT nConnectId, CString Data_str) = 0;
	virtual BOOL Send(UINT nConnectId, LPBYTE buffer, int len) = 0;
	std::function<BOOL(void*)> DealPacket;
	std::function<void(LPCTSTR, BOOL, UINT)> ShowMessage;
};

