#include "stdafx.h"
#include "HalconExt.h"


using namespace HalconCpp;

void GetRectVertex(HTuple hv_rowCenter, HTuple hv_columnCenter, HTuple hv_phi, HTuple hv_length1, HTuple hv_length2, HTuple *hv_row, HTuple *hv_column)
{

	// Local control variables
	HTuple  hv_pi, hv_Tem, hv_la, hv_lb, hv_tem1;
	HTuple  hv_tem2, hv_xLength1, hv_xLength2, hv_yLength1;
	HTuple  hv_yLength2, hv_mColumnUpLeft, hv_nRowUpLeft, hv_mColumnDownLeft;
	HTuple  hv_nRowDownLeft, hv_mColumnUpRight, hv_nRowUpRight;
	HTuple  hv_mColumnDownRight, hv_nRowDownRight;


	//****************************************
	//* 求rectangle2的四个直角点
	//* 0********|*********2
	//* *********|**********
	//* *********|**********
	//* *********|**********
	//* *********|**********
	//* *********|**********
	//* 1********|*********3
	//*注：以与水平方向所成角度较大的边中线为轴线
	//****************************************
	hv_pi = (HTuple(0).TupleAcos()) * 2;
	if (0 != (HTuple(hv_phi >= 0).TupleAnd(hv_phi<(hv_pi / 4))))
	{
		hv_phi = hv_phi - (hv_pi / 2);
		hv_Tem = hv_length1;
		hv_length1 = hv_length2;
		hv_length2 = hv_Tem;
	}
	else if (0 != (HTuple(hv_phi>((-hv_pi) / 4)).TupleAnd(hv_phi<0)))
	{
		hv_phi += hv_pi / 2;
		hv_Tem = hv_length1;
		hv_length1 = hv_length2;
		hv_length2 = hv_Tem;
	}
	//
	hv_la = hv_phi;
	hv_lb = hv_la - (hv_pi / 2);
	TupleTan(hv_la, &hv_tem1);
	TupleTan(hv_lb, &hv_tem2);
	TupleSqrt((hv_length1*hv_length1) / (1 + (hv_tem1*hv_tem1)), &hv_xLength1);
	TupleSqrt((hv_length2*hv_length2) / (1 + (hv_tem2*hv_tem2)), &hv_xLength2);
	TupleSqrt((((hv_tem1*hv_tem1)*hv_length1)*hv_length1) / (1 + (hv_tem1*hv_tem1)),
		&hv_yLength1);
	TupleSqrt((((hv_tem2*hv_tem2)*hv_length2)*hv_length2) / (1 + (hv_tem2*hv_tem2)),
		&hv_yLength2);

	if (0 != (hv_phi >= 0))
	{
		//左上
		hv_mColumnUpLeft = (hv_columnCenter + hv_xLength1) - hv_xLength2;
		hv_nRowUpLeft = (hv_rowCenter - hv_yLength1) - hv_yLength2;
		//左下
		hv_mColumnDownLeft = (hv_columnCenter - hv_xLength1) - hv_xLength2;
		hv_nRowDownLeft = (hv_rowCenter + hv_yLength1) - hv_yLength2;
		//右上
		hv_mColumnUpRight = (hv_columnCenter + hv_xLength1) + hv_xLength2;
		hv_nRowUpRight = (hv_rowCenter - hv_yLength1) + hv_yLength2;
		//右下
		hv_mColumnDownRight = (hv_columnCenter - hv_xLength1) + hv_xLength2;
		hv_nRowDownRight = (hv_rowCenter + hv_yLength1) + hv_yLength2;
	}
	else
	{
		//左上
		hv_mColumnUpLeft = (hv_columnCenter - hv_xLength1) - hv_xLength2;
		hv_nRowUpLeft = (hv_rowCenter - hv_yLength1) + hv_yLength2;
		//disp_cross (3600, nRowUpLeft, mColumnUpLeft, 16, 0)
		//左下
		hv_mColumnDownLeft = (hv_columnCenter + hv_xLength1) - hv_xLength2;
		hv_nRowDownLeft = (hv_rowCenter + hv_yLength1) + hv_yLength2;
		//disp_cross (3600, nRowDownLeft, mColumnDownLeft, 16, 0)
		//右上
		hv_mColumnUpRight = (hv_columnCenter - hv_xLength1) + hv_xLength2;
		hv_nRowUpRight = (hv_rowCenter - hv_yLength1) - hv_yLength2;
		//右下
		hv_mColumnDownRight = (hv_columnCenter + hv_xLength1) + hv_xLength2;
		hv_nRowDownRight = (hv_rowCenter + hv_yLength1) - hv_yLength2;
	}
	(*hv_row) = HTuple();
	(*hv_column) = HTuple();
	(*hv_row)[0] = hv_nRowUpLeft;
	(*hv_column)[0] = hv_mColumnUpLeft;
	(*hv_row)[1] = hv_nRowDownLeft;
	(*hv_column)[1] = hv_mColumnDownLeft;
	(*hv_row)[2] = hv_nRowUpRight;
	(*hv_column)[2] = hv_mColumnUpRight;
	(*hv_row)[3] = hv_nRowDownRight;
	(*hv_column)[3] = hv_mColumnDownRight;
	return;
}

void GetRectVertex(double hv_rowCenter, double hv_columnCenter, double hv_phi, double hv_length1, double hv_length2, double *pdPoint)
{
	HTuple  hv_row, hv_column;
	GetRectVertex(HTuple(hv_rowCenter), HTuple(hv_columnCenter), HTuple(hv_phi), HTuple(hv_length1),
		HTuple (hv_length2), &hv_row, &hv_column);
	for (int i = 0; i < hv_row.Length();i++)
	{
		pdPoint[2 * i] = hv_column[i].D();
		pdPoint[2 * i+ 1] = hv_row[i].D();
	}
}

BOOL CreateTemplate(BYTE nType,HTuple& ModelID, HImage& Template, double AngleStart, double AngleExtent, int &xld_x, int &xld_y, double ScaleMin, double ScaleMax, int Contrast, int MinContrast, BYTE bPolarity, USHORT nMinDiameter)
{
	HTuple con, mincon, hv_UsedThreshold;
	HRegion  ROI_0;
	HXLDCont 	Target_XLDs;
	Hlong x(0), y(0);
	HTuple x1(0), y1(0), x2(0), y2(0);
	con = Contrast;
	mincon = MinContrast;
	if (Contrast <= 0)
		con = "auto";
	if (MinContrast <= 0)
		mincon = "auto";
	AngleStart *= ARADIAN;
	AngleExtent *= ARADIAN;
	switch (nType)
	{
	case 0:
		CreateNccModel(Template, "auto", AngleStart, AngleExtent, "auto", "use_polarity",  &ModelID);
		break;
	case 3:
		Template.GetImageSize(&x,&y);
		 ROI_0=Template.BinaryThreshold("smooth_histo",bPolarity?"light":"dark", &hv_UsedThreshold);
		 ROI_0 = ROI_0.Connection();
		 ROI_0 = ROI_0.SelectShape("max_diameter", "and",nMinDiameter, 99999);
		 if (ROI_0.CountObj() < 1)
			 return 2;
		 ROI_0 = ROI_0.Boundary("inner");
		 ROI_0 = ROI_0.Union1();
		 Target_XLDs = ROI_0.GenContourRegionXld("center");
		 Target_XLDs = Target_XLDs.CropContoursXld(1, 1, y - 2, x - 2, "false");
		 if (Target_XLDs.CountObj() < 1)
			 return 3;
		 if (Target_XLDs.CountObj() > 1)
		 {
			 ROI_0 = Target_XLDs.GenRegionContourXld("margin");
			 ROI_0 = ROI_0.Union1();
			 ROI_0.SmallestRectangle1(&y1, &x1, &y2, &x2);
			 xld_x = ((x1 + x2).I() - x)*0.5;
			 xld_y = ((y1 + y2).I() - y)*0.5;
		 }
		 else
		 {
			 Target_XLDs.SmallestRectangle1Xld(&y1, &x1, &y2, &x2);
			 xld_x = ((x1 + x2).D() - x)*0.5;
			 xld_y = ((y1 + y2).D() - y)*0.5;
		 }
		 CreateScaledShapeModelXld(Target_XLDs, "auto", AngleStart, AngleExtent,
			 "auto", ScaleMin, ScaleMax, "auto", "auto", "ignore_local_polarity", 1, &ModelID);
		 SetShapeModelParam(ModelID, "border_shape_models", "true");
		 break;
	case 1:
		CreateScaledShapeModel(Template, "auto",AngleStart,AngleExtent, "auto",ScaleMin, ScaleMax, "auto", "auto", "use_polarity",con, mincon,&ModelID);
		SetShapeModelParam(ModelID, "border_shape_models", "true");
		break;
	default:
		return 4;
		break;
	}
	if (ModelID.Length() == 0)
		return FALSE;
	return TRUE;
}
