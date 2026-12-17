#pragma once
class CFlags
{
public:
	CFlags(UINT f=0);
	~CFlags();
	/**
	* Flags.
	*/
	enum Flags {
		/** Flag for Undoables. */
		FlagUndone = 1 << 0,
		/** Entity Inability. */
		FlagDisble = 1 << 1,
		/** Entity Visibility. */
		FlagDisVisible = 1 << 2,
		FlagNoLabel = 1 << 3,
		FlagUpdate = 1 << 16,
	};
	UINT GetFlags() const;

	void ResetFlags();

	void SetFlags(UINT f);

	void SetFlag(UINT f,BOOL bOn=1);

	void DelFlag(UINT f);

	void ToggleFlag(UINT f);

	UINT GetFlag(UINT f) const;

protected:
	UINT m_nFlags;

};

