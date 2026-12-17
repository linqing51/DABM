#pragma once
#include "Undoable.h"
// DR_Undo ÃüÁîÄ¿±ê

class DR_Undo : public CDocument
{
public:
	DR_Undo();
	virtual ~DR_Undo();
	virtual bool Undo();
	virtual bool Redo();


	virtual int CountUndoCycles();
	virtual int CountRedoCycles();

	virtual void StartUndoCycle();
	virtual void AddUndoable(CUndoable* u);
	virtual void EndUndoCycle();

	/**
	* Must be overwritten by the implementing class and delete
	* the given Undoable (unrecoverable). This method is called
	* for Undoables that are no longer in the undo buffer.
	*/
	virtual void RemoveUndoable(CUndoable* u) = 0;
private:

	void AddUndoCycle(std::shared_ptr<CUndoCycle> const& i);
	//! List of undo list items. every item is something that can be undone.
	std::vector<std::shared_ptr<CUndoCycle>> m_vUndoList;

	/**
	* Index that points to the current position in the undo list.
	* The item it points on will be undone the next time undo is called.
	* The item after will be redone (if there is an item) when redo
	* is called.
	*/
	int m_nUndoPointer = -1;

	/**
	* Current undo cycle.
	*/
	std::shared_ptr<CUndoCycle> m_pCurrentCycle;

};


