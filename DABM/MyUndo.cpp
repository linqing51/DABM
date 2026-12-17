#include "stdafx.h"
#include "MyUndo.h"


////////////////////////////////////////////////////////////////////////////
// CMyUndo

CMyUndo::CMyUndo():m_nUndoPointer(-1)
{
	SetUndoable(TRUE);
}

CMyUndo::~CMyUndo()
{
	TraceMsg(_T("~CMyUndo\r\n"));
//	m_vUndoList.clear();
}

int CMyUndo::CountUndoCycles()
{
	return m_nUndoPointer + 1;
}

int CMyUndo::CountRedoCycles()
{
	return m_vUndoList.size() - 1 - m_nUndoPointer;
}

void CMyUndo::StartUndoCycle()
{
	while (int(m_vUndoList.size()) > (m_nUndoPointer + 1)) {
		m_vUndoList.pop_back();
	}
}

void CMyUndo::ResetUndoCycle()
{
	m_nUndoPointer = -1;
	m_vUndoList.clear();
}

void CMyUndo::AddUndoable(std::shared_ptr<CUndoActionData> const& u)
{
	StartUndoCycle();
	m_vUndoList.insert(m_vUndoList.begin() + (++m_nUndoPointer), u);
	SetModifiedFlag();
}

bool CMyUndo::IsUndoEnable()
{
	return IsUndoable()&&(m_vUndoList.size() > 0) && (0 <= m_nUndoPointer);
}

bool CMyUndo::IsRedoEnable()
{
	return IsUndoable()&&(m_vUndoList.size() > 0) && (m_nUndoPointer + 1) < int(m_vUndoList.size());
}

bool CMyUndo::IsUndoable()
{
	return GetFlag(FlagUndone) == FlagUndone;
}

void CMyUndo::SetUndoable(BOOL bOn)
{
	bOn ? SetFlag(FlagUndone) : DelFlag(FlagUndone);
}
