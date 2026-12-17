
// DABMDoc.h : CDABMDoc 类的接口
//


#pragma once
#include "DrawObj.h"
#include "MyUndo.h"

class CDABMDoc : public CMyUndo
{
	CSize m_size;
	DWORD m_ulVersion;
protected: // 仅从序列化创建
	CDABMDoc();
	DECLARE_DYNCREATE(CDABMDoc)
// 特性
public:

// 操作
public:
	const CSize& GetSize() const { return m_size; }
	DWORD GetDocVersion()const { return m_ulVersion; }

	virtual bool Undo() override;
	virtual bool Redo() override;
	// 重写
public:
	virtual BOOL OnNewDocument();
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName) override;
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName) override;
	virtual void Serialize(CArchive& ar);
	virtual BOOL CanCloseFrame(CFrameWnd* pFrame);
	virtual void OnCloseDocument();
	virtual BOOL SaveModified();

// 实现
public:
	virtual ~CDABMDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()


public:

};
