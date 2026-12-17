#include "stdafx.h"
#include "UndoCycle.h"
#include "Undoable.h"


CUndoCycle::CUndoCycle()
{
}


CUndoCycle::~CUndoCycle()
{
}

void CUndoCycle::AddUndoable(CUndoable* u)
{
	if (u) m_pUndoables.insert(u);
}

void CUndoCycle::RemoveUndoable(CUndoable* u)
{
	if (u) m_pUndoables.erase(u);
}

void CUndoCycle::ChangeUndoState()
{
	for (CUndoable* u : m_pUndoables)
		u->ChangeUndoState();
}

std::set<CUndoable*> const& CUndoCycle::GetUndoables() const
{
	return m_pUndoables;
}
