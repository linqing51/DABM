#pragma once

#ifdef _DEBUG

#if (defined UNICODE) || (defined _UNICODE)
#define TraceMsg TraceMsgW
#else
#define TraceMsg TraceMsgA
#endif

#else
#define TraceMsg //

#endif

// ASCII码形式的打印信息函数
void TraceMsgA(const char *lpFormat, ...);

// UNICODE码形式的打印信息函数
void TraceMsgW(const wchar_t *lpFormat, ...);
