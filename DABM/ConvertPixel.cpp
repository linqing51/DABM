/***************************************************************************************************
* 
* 版权信息：版权所有 (c) 2016, 杭州海康威视数字技术股份有限公司, 保留所有权利
* 
* 文件名称：ConvertPixel.cpp
* 摘    要：数据格式转换
*
* 当前版本：1.0.0.0
* 作    者：杨伟杰
* 日    期：2017-11-07
* 备    注：新建
***************************************************************************************************/
#include "stdafx.h"
#include "ConvertPixel.h"

#ifdef HLIB_MAJOR_NUM

using namespace HalconCpp;

/************************************************************************
 *  @fn     ConvertMono8ToHalcon()
 *  @brief  Mono8转换为Halcon格式数据
 *  @param  Hobj                   [OUT]          转换后的输出Hobject数据
 *  @param  nHeight                [IN]           图像高度
 *  @param  nWidth                 [IN]           图像宽度
 *  @param  pData                  [IN]           源数据
 *  @return 成功，返回STATUS_OK；错误，返回STATUS_ERROR 
 ************************************************************************/
int ConvertMono8ToHalcon(HalconCpp::HImage& h_img, int nHeight, int nWidth, unsigned char *pData)
{
    if(NULL == pData)
    {
        return MV_E_PARAMETER;
    }
	h_img.GenImage1("byte", nWidth, nHeight, pData);
    return MV_OK;
}

/************************************************************************
 *  @fn     ConvertBayer8ToHalcon()
 *  @brief  Bayer8转换为Halcon格式数据
 *  @param  Hobj                   [OUT]          转换后的输出Hobject数据
 *  @param  nHeight                [IN]           图像高度
 *  @param  nWidth                 [IN]           图像宽度
 *  @param  nPixelType             [IN]           源数据格式
 *  @param  pData                  [IN]           源数据
 *  @return 成功，返回STATUS_OK；错误，返回STATUS_ERROR 
 ************************************************************************/
int ConvertBayer8ToHalcon(HalconCpp::HImage& h_img, int nHeight, int nWidth, MvGvspPixelType nPixelType, unsigned char *pData)
{
    if(NULL == pData)
    {
        return MV_E_PARAMETER;
    }

	h_img.GenImage1("byte", nWidth, nHeight, pData);

    if (nPixelType == PixelType_Gvsp_BayerGR8)
    {
		h_img = h_img.CfaToRgb("bayer_gr", "bilinear");
    }
    else if (nPixelType == PixelType_Gvsp_BayerRG8)
    {
		h_img = h_img.CfaToRgb("bayer_rg", "bilinear");
    }
    else if (nPixelType == PixelType_Gvsp_BayerGB8)
    {
		h_img = h_img.CfaToRgb("bayer_gb", "bilinear");
    }
    else if (nPixelType == PixelType_Gvsp_BayerBG8)
    {
		h_img = h_img.CfaToRgb("bayer_bg", "bilinear");
    }

    return MV_OK;
}

/************************************************************************
 *  @fn     ConvertRGBToHalcon()
 *  @brief  RGB转换为Halcon格式数据
 *  @param  Hobj                   [OUT]          转换后的输出Hobject数据
 *  @param  nHeight                [IN]           图像高度
 *  @param  nWidth                 [IN]           图像宽度
 *  @param  pData                  [IN]           源数据
 *  @param  pDataSeparate          [IN]           存储红绿蓝色源数据的缓冲区
 *  @return 成功，返回STATUS_OK；错误，返回STATUS_ERROR 
 ************************************************************************/
int ConvertRGBToHalcon(HalconCpp::HImage& h_img, int nHeight, int nWidth, unsigned char *pData)
{
    if(NULL == pData)
    {
        return MV_E_PARAMETER;
    }

	h_img.GenImageInterleaved(pData, "rgb", nWidth, nHeight, -1, "byte", 0, 0, 0, 0, -1, 0);

    return MV_OK;
}

/************************************************************************
*  @fn     HalconDisplay(HTuple *hWindow, const HalconCpp::HObject &Hobj, HTuple hImageWidth, HTuple hImageHeight)
*  @brief  Halcon图像显示
*  @param  hWindow               [IN]        - 输入数据缓存
*  @param  Hobj                  [IN]        - Halcon格式数据
*  @param  hImageWidth           [IN]        - 图像宽
*  @param  hImageHeight          [IN]        - 图像高
*  @return 成功，返回STATUS_OK；
************************************************************************/
int HalconDisplay(HTuple *hWindow, const HalconCpp::HImage& h_img, const HalconCpp::HTuple &hImageHeight, const HalconCpp::HTuple &hImageWidth)
{
	if (NULL == hWindow)
	{
		return MV_E_PARAMETER;
	}
	;
	// ch: 显示 || en:display
	HWindow  hWnd(hWindow->H());
	hWnd.SetPart(HTuple(0), HTuple(0), hImageHeight - 1, hImageWidth - 1);
	h_img.DispImage(hWnd);

	return MV_OK;
}
#endif

/************************************************************************
 *  @fn     IsBayer8PixelFormat()
 *  @brief  判断是否是Bayer8格式
 *  @param  enType                [IN]            像素格式
 *  @return 是，返回true；否，返回false 
 ************************************************************************/
bool IsBayer8PixelFormat(MvGvspPixelType enType)
{
    switch(enType)
    {
        case PixelType_Gvsp_BayerGR8:
        case PixelType_Gvsp_BayerRG8:
        case PixelType_Gvsp_BayerGB8:
        case PixelType_Gvsp_BayerBG8:
            return true;
        default:
            return false;
    }
}

/************************************************************************
 *  @fn     IsColorPixelFormat()
 *  @brief  判断是否是彩色格式
 *  @param  enType                [IN]            像素格式
 *  @return 是，返回true；否，返回false 
 ************************************************************************/
bool IsColorPixelFormat(MvGvspPixelType enType)
{
	return enType&MV_GVSP_PIX_COLOR;
    switch(enType)
    {
        case PixelType_Gvsp_RGB8_Packed:
        case PixelType_Gvsp_BGR8_Packed:
        case PixelType_Gvsp_RGBA8_Packed:
        case PixelType_Gvsp_BGRA8_Packed:
        case PixelType_Gvsp_YUV422_Packed:
        case PixelType_Gvsp_YUV422_YUYV_Packed:
        case PixelType_Gvsp_BayerGB10:
        case PixelType_Gvsp_BayerGB10_Packed:
        case PixelType_Gvsp_BayerBG10:
        case PixelType_Gvsp_BayerBG10_Packed:
        case PixelType_Gvsp_BayerRG10:
        case PixelType_Gvsp_BayerRG10_Packed:
        case PixelType_Gvsp_BayerGR10:
        case PixelType_Gvsp_BayerGR10_Packed:
        case PixelType_Gvsp_BayerGB12:
        case PixelType_Gvsp_BayerGB12_Packed:
        case PixelType_Gvsp_BayerBG12:
        case PixelType_Gvsp_BayerBG12_Packed:
        case PixelType_Gvsp_BayerRG12:
        case PixelType_Gvsp_BayerRG12_Packed:
        case PixelType_Gvsp_BayerGR12:
        case PixelType_Gvsp_BayerGR12_Packed:
            return true;
        default:
            return false;
    }
}

/************************************************************************
 *  @fn     IsMonoPixelFormat()
 *  @brief  判断是否是黑白格式
 *  @param  enType                [IN]            像素格式
 *  @return 是，返回true；否，返回false 
 ************************************************************************/
bool IsMonoPixelFormat(MvGvspPixelType enType)
{
	return enType&MV_GVSP_PIX_MONO;
	switch (enType)
    {
        case PixelType_Gvsp_Mono8:
        case PixelType_Gvsp_Mono10:
        case PixelType_Gvsp_Mono10_Packed:
        case PixelType_Gvsp_Mono12:
        case PixelType_Gvsp_Mono12_Packed:
            return true;
        default:
            return false;
    }
}
