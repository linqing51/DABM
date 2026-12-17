#pragma once

class CNetBGServer :
	public CTcpServerListener
{
	ITcpServer*	m_Server;
	BYTE             m_ServerType;
	UINT             m_nPackHeadFlag;
	CStringA         m_EndChar;
	UINT nCurCodePage;
	BOOL	SendMsg(CONNID dwConnID, CString strMsg, UINT nConvertCodePage= CP_ACP);//自定义消息
	BOOL DealPacket(ITcpServer* pSender, CONNID dwConnID, LPCTSTR lpszMsg );
public:
	CNetBGServer();
	~CNetBGServer();
	ClientNetData		m_NetCmd;
	std::function<void(LPCTSTR, int, UINT)> fnShowMessage;
	BOOL Init(LPCTSTR lpszAddress, USHORT usPort, BYTE bServerType = 0);
	BOOL Close();
	BYTE GetServerState();
	BOOL IsConnect(CONNID dwConnID);
	BOOL GetConnectNum();
	void SetTcpPackHeadFlag(UINT nFlag);
	UINT GetTcpPackHeadFlag() { return m_nPackHeadFlag; };
	void DisConnect(CONNID dwConnID);
	void SetEndChar(CString strEnd) {
		m_EndChar = strEnd;
	};
	BOOL	SendDevMsg(UINT DevID, CString strMsg, UINT nConvertCodePage= CP_ACP);//自定义消息

	EnHandleResult OnAccept(ITcpServer* pSender, CONNID dwConnID, UINT_PTR soClient) override;
	EnHandleResult OnPrepareListen(ITcpServer* pSender, SOCKET soListen) override;
	EnHandleResult OnReceive(ITcpServer* pSender, CONNID dwConnID, int iLength) override;
	EnHandleResult OnSend(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength) override;
	EnHandleResult OnShutdown(ITcpServer* pSender) override;
	EnHandleResult OnClose(ITcpServer* pSender, CONNID dwConnID, EnSocketOperation enOperation, int iErrorCode) override;
	EnHandleResult OnReceive(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength) override;

};

