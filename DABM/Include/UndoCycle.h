#pragma once
#include <memory>
#include <set>

class CUndoable;

class CUndoCycle
{
public:
	CUndoCycle();
	~CUndoCycle();
	/**
	* Adds an Undoable to this Undo Cycle. Every Cycle can contain one or
	* more Undoables.
	*/
	void AddUndoable(CUndoable* u);

	/**
	* Removes an undoable from the list.
	*/
	void RemoveUndoable(CUndoable* u);

	//! change undo state of all undoable in the current cycle
	void ChangeUndoState();


	friend class DR_Undo;

	std::set<CUndoable*> const& GetUndoables() const;

private:
	//! Undo type:
	std::set<CUndoable*> m_pUndoables;
};

