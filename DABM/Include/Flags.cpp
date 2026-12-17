#include "stdafx.h"
#include "Flags.h"


CFlags::CFlags(UINT f):m_nFlags(f)
{
}


CFlags::~CFlags()
{
}

UINT CFlags::GetFlags() const
{
	return m_nFlags;
}

void CFlags::ResetFlags()
{
	m_nFlags = 0;
}

void CFlags::SetFlags(UINT f)
{
	m_nFlags = f;
}

void CFlags::SetFlag(UINT f, BOOL bOn)
{
	if(bOn)
		m_nFlags |= f;
	else
		m_nFlags &= ~f;
}

void CFlags::DelFlag(UINT f)
{
	m_nFlags &= ~f;
}

void CFlags::ToggleFlag(UINT f)
{
	m_nFlags ^= f;
}

UINT CFlags::GetFlag(UINT f) const
{
	return m_nFlags&f;
}
