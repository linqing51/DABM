#pragma once
#include "HalconCpp.h"

typedef void(*Ptr)(void*);

void GetRectVertex(HalconCpp::HTuple hv_rowCenter, HalconCpp::HTuple hv_columnCenter, HalconCpp::HTuple hv_phi, HalconCpp::HTuple hv_length1,
	HalconCpp::HTuple hv_length2, HalconCpp::HTuple *hv_row, HalconCpp::HTuple *hv_column);

void GetRectVertex(double drowCenter, double dcolumnCenter, double dphi, double dlength1,
	double dlength2, double *pdPoint);
BOOL CreateTemplate(BYTE nType, HalconCpp::HTuple& ModelID, HalconCpp::HImage& Template, double AngleStart, double AngleExtent, int &xld_x,int &xld_y,double ScaleMin=0, double ScaleMax=0,int Contrast=0, int MinContrast=0, BYTE bPolarity=0,USHORT nMinDiameter=50);
