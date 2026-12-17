// DR_Undo.cpp : 实现文件
//

#include "stdafx.h"
#include "DR_Undo.h"


// DR_Undo

DR_Undo::DR_Undo()
{
}

DR_Undo::~DR_Undo()
{
}

bool DR_Undo::Undo()
{
	if (m_nUndoPointer < 0) return false;

	std::shared_ptr<CUndoCycle> uc = m_vUndoList[m_nUndoPointer--];

	uc->ChangeUndoState();
	return true;
}

bool DR_Undo::Redo()
{
	if (m_nUndoPointer + 1 < int(m_vUndoList.size())) {

		std::shared_ptr<CUndoCycle> uc = m_vUndoList[++m_nUndoPointer];

		uc->ChangeUndoState();
		return true;
	}
	return false;
}

int DR_Undo::CountUndoCycles()
{
	return m_nUndoPointer + 1;
}

int DR_Undo::CountRedoCycles()
{
	return m_vUndoList.size() - 1 - m_nUndoPointer;
}

void DR_Undo::StartUndoCycle()
{
	while (int(m_vUndoList.size()) > m_nUndoPointer + 1) {
		auto& l = m_vUndoList.back();
		//remove the undoable in the current cyle
		for (auto u : l->GetUndoables()){
			// Remove the pointer from _all_ other cycles:
			for (auto& cycle : m_vUndoList)
				if (&cycle != &l)
					cycle->RemoveUndoable(u);

			// Delete the Undoable for good:
			// TODO, why u could be nullptr, issue #
			if (u && u->IsUndone()) {
				RemoveUndoable(u);
			}
		}
		m_vUndoList.pop_back();
	}

	m_pCurrentCycle = std::make_shared<CUndoCycle>();
}

void DR_Undo::AddUndoable(CUndoable* u)
{
	if (nullptr == m_pCurrentCycle) {
		return;
	}
	m_pCurrentCycle->AddUndoable(u);
}

void DR_Undo::EndUndoCycle()
{
	AddUndoCycle(m_pCurrentCycle);
	m_pCurrentCycle = std::make_shared<CUndoCycle>();
}

void DR_Undo::AddUndoCycle(std::shared_ptr<CUndoCycle> const& i)
{
	m_vUndoList.insert(m_vUndoList.begin() + (++m_nUndoPointer), i);
}


// DR_Undo 成员函数
