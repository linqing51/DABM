#pragma once
#include <map>
#include <mutex>

class CLightDrawObj :
	public CFlags
{
protected:
	BOOL			m_globalPenWidth;
	std::shared_ptr<std::mutex> _mutex;
	std::map<UINT, Obj_Cfg>			m_mapDrawObj;
public:
	CLightDrawObj();
	~CLightDrawObj();
	virtual void Draw(CDC* pDC);
	virtual int HitTest(CPoint point, int nSize = 0);
	void	SetVisible(BOOL bOn);
	BOOL	GetVisible();
	Obj_Cfg* GetDrawObj(UINT nIndex);
	void SetDrawObj(UINT, Obj_Cfg* cfg);
	void RemoveDrawObj(UINT);//0-all;
	void SetZoom(float fz, CSize nSize, BOOL bReflash = TRUE);
	void SetOffset(CSize nSize);
	UINT GetSize() { return m_mapDrawObj.size(); };
	std::map<UINT, Obj_Cfg> Get() { return m_mapDrawObj; };

};

