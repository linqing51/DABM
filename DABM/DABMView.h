
// DABMView.h : CDABMView 类的接口
//

#pragma once


class CDABMView : public CView
{
protected: // 仅从序列化创建
	CDABMView();
	DECLARE_DYNCREATE(CDABMView)

// 特性
public:
	CDABMDoc* GetDocument() const;

// 操作
public:

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:

// 实现
public:
	virtual ~CDABMView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // DABMView.cpp 中的调试版本
inline CDABMDoc* CDABMView::GetDocument() const
   { return reinterpret_cast<CDABMDoc*>(m_pDocument); }
#endif

