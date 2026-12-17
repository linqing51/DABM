#pragma once
#include"UndoData.h"


class CMyUndo : public CDocument, public CFlags
{
public:
	CMyUndo();
	~CMyUndo();
	virtual bool Undo()=0;
	virtual bool Redo()=0;
	virtual bool IsUndoable();
	virtual void SetUndoable(BOOL bOn);

	virtual bool IsUndoEnable();
	virtual bool IsRedoEnable();
	virtual int CountUndoCycles();
	virtual int CountRedoCycles();

	virtual void ResetUndoCycle();
	virtual void AddUndoable(std::shared_ptr<CUndoActionData> const& u);
protected:
	virtual void StartUndoCycle();
	//! List of undo list items. every item is something that can be undone.
	std::vector<std::shared_ptr<CUndoActionData>> m_vUndoList;

	/**
	* Index that points to the current position in the undo list.
	* The item it points on will be undone the next time undo is called.
	* The item after will be redone (if there is an item) when redo
	* is called.
	*/
	int m_nUndoPointer = -1;
};

