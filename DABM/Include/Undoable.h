#pragma once
#include "Flags.h"
#include "UndoCycle.h"
/**
* Undoable rtti.
*/
enum UndoableType {
	UndoableUnknown,    /**< Unknown undoable */
	UndoableDrawObj,    
	UndoableProperty       
};

class CUndoable :
	public CFlags
{
public:
	CUndoable();
	virtual~CUndoable();
	/**
	* Runtime type identification for undoables.
	* Note that this is voluntarily. The default implementation
	* returns RS2::UndoableUnknown.
	*/
	virtual UndoableType UndoRtti() const {
		return UndoableUnknown;
	}

	void SetUndoCycle(CUndoCycle* cycle);
	void ChangeUndoState();
	void SetUndoState(bool undone);
	bool IsUndone() const;

	/**
	* Can be overwritten by the implementing class to be notified
	* when the undo state changes (the undoable becomes visible / invisible).
	*/
	virtual void UndoStateChanged(bool /*undone*/) = 0;

private:
	CUndoCycle* m_pCycle ;

};

