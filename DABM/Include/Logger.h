// 下列 ifdef 块是创建使从 DLL 导出更简单的
// 宏的标准方法。此 DLL 中的所有文件都是用命令行上定义的 LOGHELPER_EXPORTS
// 符号编译的。在使用此 DLL 的
// 任何其他项目上不应定义此符号。这样，源文件中包含此文件的任何其他项目都会将
// LOGHELPER_API 函数视为是从 DLL 导入的，而此 DLL 则将用此宏定义的
// 符号视为是被导出的。
#pragma once
#include <atomic>

#ifdef _UNICODE
#ifndef tstring
#define tstring std::wstring
#endif
#else
#ifndef tstring
#define tstring std::string
#endif
#endif

#define _LOGHELPERLIBNAME_		"Logger.lib"

#ifdef LOGHELPER_EXPORTS
#define LOGHELPER_API __declspec(dllexport)
#else
#define LOGHELPER_API __declspec(dllimport)
#pragma message("Automatic link to " _LOGHELPERLIBNAME_)
#pragma comment(lib, _LOGHELPERLIBNAME_)
struct MyMessageData //运算符重载<
{
	ULONG64 tt;//时间戳
	tstring msg;//消息
	MyMessageData(tstring _s, ULONG64 _t = 0) {
		tt = _t; msg = _s;
	}
	bool operator<(const MyMessageData& m) const
	{
		return tt > m.tt; //大顶堆
	}
};
#define  MSGBUF_SIZE 1024
#define  MSGBUF_SAFESIZE (MSGBUF_SIZE-2)

struct MyMessageData_V2 //
{
	TCHAR msg[MSGBUF_SIZE] = { 0 };
};

#endif

template <typename T>
class _Singleton {
public:
	static T& Instance();
	static const T* InstancePtr();
	virtual void Release()=0;

	_Singleton(const _Singleton&) = delete;
	_Singleton& operator=(const _Singleton&) = delete;
protected:
	_Singleton() = default;
};

template <typename T>
const T* _Singleton<T>::InstancePtr()
{
	return &(Instance());
}

template <typename T>
T& _Singleton<T>::Instance() {
	static const std::unique_ptr<T> instance( new T(), std::default_delete<T>());
	return *instance;
}
class MymessageQueue;
enum LOGTYPE {
	LOG_INFO = 0,
	LOG_WARN = 1,
	LOG_ERROR = 2,
	LOG_DEBUG = 3,
	LOG_TRACE = 4,
};
enum PREFIX_TYPE {
	TIME_NONE = 0,
	TIME_SYS = 1,
	TIME_LOC = 2,
};

// 此类是从 Logger.dll 导出的
class LOGHELPER_API CLogger : public _Singleton<CLogger> {
	friend class _Singleton<CLogger>;
	std::atomic<ULONG64> nCount = 0;
protected:
	MymessageQueue* Qmessags;

	tstring parse(LPSYSTEMTIME lpSystemTime, __in LPCTSTR lpszLogTypeFlag, __in_opt const TCHAR *fmt, va_list args);
	tstring parse(LPFILETIME lpSystemTime, __in LPCTSTR lpszLogTypeFlag, __in_opt const TCHAR *fmt, va_list args);
	CLogger(void);
public:
	~CLogger();
	// TODO:  在此添加您的方法。
	void Release() override;

	void WriteLog(LOGTYPE nType, PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	void info(PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	void error(PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	void debug(PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	void warning(PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	void trace(PREFIX_TYPE nPrefix, __in_opt const TCHAR *fmt, ...);
	size_t getCount() ;
	size_t getMissWriteCount();
	std::queue<tstring>  get();
	void EnableWrite(BOOL bOn);
	void SetLogRootDirFixed(BOOL bOn, LPCTSTR szLogDir);
	void ChangeLogRootDir(LPCTSTR szLogDir);
	void ChangeLogName(LPCTSTR szLogName);
	void SetCurCsvName(LPCTSTR strCurrentName = _T(""));
	void SetCsvHead(LPCTSTR strCurrentName = _T(""));
	void WriteCsv(LPCTSTR lpszLog);
	void SetBufferSize(BOOL nSize);
	void SetMinWriteDura(USHORT nDelay);

};

BOOL LOGHELPER_API CreateLocalDataStoragePath(LPCTSTR lpstrDir);
