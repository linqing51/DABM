#pragma once
#include "Flags.h"

struct COrderData
{
	int nBefore;
	int nAfter;
};

enum ActionType {
	ActionUnknown,    /**< Unknown Action */
	ActionDele,
	ActionAdd,
	ActionChange,
	ActionSort,
};

class CUndoData :public CObject, public CFlags
{
	DECLARE_DYNAMIC(CUndoData)
public:
	CUndoData();
	~CUndoData();
	virtual void Remove() = 0;
	virtual bool AddCheckPoint(ActionType, COrderData, CUndoData*) = 0;
	virtual bool IsUndoable();
	virtual void SetUndoable(BOOL bOn);
};

class CUndoActionData
{
public:
	CUndoActionData(ActionType, COrderData, CUndoData*);
	~CUndoActionData();
	static std::shared_ptr<CUndoActionData> CreateData(ActionType, COrderData, CUndoData*);
	ActionType	GetType();
	int			GetIndex();//Ä¬ÈÏµÈÓÚbefore
	int			GetBeforeIndex();
	int			GetAfterIndex();
	CUndoData*		&GetData();
private:
	ActionType	m_ActionType;
	COrderData			m_nNode;
	CUndoData*		m_pActionData;
};

