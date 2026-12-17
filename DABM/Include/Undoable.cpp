#include "stdafx.h"
#include "Undoable.h"


CUndoable::CUndoable()
{
}


CUndoable::~CUndoable()
{
	if (m_pCycle)
		m_pCycle->RemoveUndoable(this);

}

void CUndoable::SetUndoCycle(CUndoCycle * cycle)
{
	m_pCycle = cycle;
}

void CUndoable::ChangeUndoState()
{
	ToggleFlag(FlagUndone);
	UndoStateChanged(IsUndone());
}

void CUndoable::SetUndoState(bool undone)
{
	if (undone) {
		SetFlag(FlagUndone);
	}
	else {
		DelFlag(FlagUndone);
	}
	UndoStateChanged(IsUndone());
}

bool CUndoable::IsUndone() const
{
	return GetFlag(FlagUndone)!=0;
}
