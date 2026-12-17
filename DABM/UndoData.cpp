#include "stdafx.h"
#include "UndoData.h"

////////////////////////////////////////////////////////////////////////////
// CUndoData
IMPLEMENT_DYNAMIC(CUndoData, CObject)

CUndoData::CUndoData()
{
	SetFlag(FlagUndone);
}


CUndoData::~CUndoData()
{
}

bool CUndoData::IsUndoable()
{
	return GetFlag(FlagUndone) == FlagUndone;
}

void CUndoData::SetUndoable(BOOL bOn)
{
	bOn?SetFlag(FlagUndone): DelFlag(FlagUndone);
}

////////////////////////////////////////////////////////////////////////////
// CUndoActionData

CUndoActionData::CUndoActionData(ActionType ActType, COrderData nOrder, CUndoData* pData)
{
	m_ActionType = ActType;
	m_nNode = nOrder;
	m_pActionData = pData;
}

CUndoActionData::~CUndoActionData()
{
	if(m_pActionData)
		m_pActionData->Remove();
	TraceMsg(_T("~CUndoActionData\r\n"));
}

std::shared_ptr<CUndoActionData> CUndoActionData::CreateData(ActionType ActType, COrderData nOrder, CUndoData* pData)
{
	return std::make_shared<CUndoActionData>(ActType, nOrder, pData);
}

ActionType CUndoActionData::GetType()
{
	return m_ActionType;
}

int CUndoActionData::GetBeforeIndex()
{
	return m_nNode.nBefore;
}

int CUndoActionData::GetAfterIndex()
{
	return m_nNode.nAfter;
}

CUndoData* &CUndoActionData::GetData()
{
	return m_pActionData;
}

int CUndoActionData::GetIndex()
{
	return m_nNode.nBefore;
}
