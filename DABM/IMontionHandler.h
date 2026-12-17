#pragma once
//using namespace std;

class IMontionHandler
{
public:
	IMontionHandler() {};
	~IMontionHandler() {};
public:
	BYTE m_bType;
	CString m_strName;
	UINT		m_ulAxisCount;			//ÖáÊý
	std::function<BOOL()> InitAllAxis;
	std::function<BOOL(int)> AxisHome;
	std::function<BOOL(int, double&)> GetAxisCoor;
	std::function<BOOL(int, double, int)> AxisMoveTo;
	std::function<BOOL(int*, double*, int)> MoveTo;
	std::function<BOOL(int,int&)> IsAxisMoving;
	std::function<BOOL(int)> StopAxisMoving;
	std::function<BOOL(int, double, double, double)>SetAxisSpeedParam;

};

