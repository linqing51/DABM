#pragma once
class CNetBGClient : public CTcpClientListener
{
	ITcpClient* m_Client;
	BYTE             m_ClientType;
	USHORT			 m_usPort;
	UINT             m_nPackHeadFlag;
	UINT				nCurCodePage;
	HANDLE			m_hNetEvent;
	CStringA         m_EndChar;
	CString			 m_strRemoteAddress;

public:
	CNetBGClient();
	~CNetBGClient();
	NetBody		m_NetCmd;
	std::function<void(LPCTSTR, int, UINT)> fnShowMessage;
    std::function<void(BYTE)> fnUpdateNetsts;
//	void(*fnShowMessage)(CString, int, UINT);
	BOOL Init(LPCTSTR lpszRemoteAddress, USHORT usPort,UINT nDevId,BYTE bClientType=0);
	BOOL Close();
	BYTE GetClientState();
	BOOL IsConnect();
	BOOL ReConnect();
	void SetTcpPackHeadFlag(UINT nFlag);
	UINT GetTcpPackHeadFlag() { return m_nPackHeadFlag; };
	void DisConnect();
	void SetEndChar(CString strEnd) {
		m_EndChar = strEnd;
	};
	void SetNotifyHandle(HANDLE evt) { m_hNetEvent = evt; }
	BOOL	SetDevId(UINT nDevId);//自定义消息
	BOOL	SendMsg(CString strMsg, UINT nConvertCodePage = CP_ACP);//自定义消息
	BOOL DealPacket(ITcpClient* pSender, CONNID dwConnID, LPCTSTR lpszMsg);
public:
	virtual EnHandleResult OnSend(ITcpClient* pSender, CONNID dwConnID, const BYTE* pData, int iLength);
	virtual EnHandleResult OnReceive(ITcpClient* pSender, CONNID dwConnID, const BYTE* pData, int iLength);
	virtual EnHandleResult OnReceive(ITcpClient* pSender, CONNID dwConnID, int iLength);
	virtual EnHandleResult OnClose(ITcpClient* pSender, CONNID dwConnID, EnSocketOperation enOperation, int iErrorCode);
	virtual EnHandleResult OnConnect(ITcpClient* pSender, CONNID dwConnID);
};

