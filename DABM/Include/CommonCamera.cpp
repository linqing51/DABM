// CommonCamera.cpp: implementation of the CCommonCamera class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "CommonCamera.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CCommonCamera::CCommonCamera()
{
	m_nDeviceID=0;
	m_nRate = 0;
	m_lErrorID = 0;				//´íÎóÐÅÏ¢
	m_hView = NULL;
	m_pImageThread = NULL;
	m_bLiveImage = 0;
	m_bImageThreadLive = 0;
	m_bCameraReady = 0;
	m_bDirectShow = 0;
	ShowErrorMsg = NULL;
}
CCommonCamera::~CCommonCamera()
{

}
// HWND CCommonCamera::m_hView = NULL;

UINT CCommonCamera::ImageThread(LPVOID lpParam)
{
	LuckyBag* pOperateOrder = (LuckyBag*)lpParam;
	UINT CameraID = *(pOperateOrder->nIndex);
	CCommonCamera *pCamera = (CCommonCamera*)pOperateOrder->pOwner;
	SAFE_DELETE(pOperateOrder->nIndex);
	SAFE_DELETE(pOperateOrder);

	pCamera->m_bImageThreadLive = TRUE;
	while(pCamera->m_bLiveImage)
	{
		if (!pCamera->Camera_SnapShot(CameraID))
			break;
		if(pCamera->m_hView != NULL)
			::PostMessage(pCamera->m_hView, WM_USER_SHOWIMAGE, (WPARAM)pCamera, (LPARAM)pCamera->m_nDeviceID << 16);
		Sleep(pCamera->m_nRate);
	}
	pCamera->m_bImageThreadLive = FALSE;
	return 0;
}

HBITMAP CCommonCamera::CreateBitmap(int nWidth, int nHeight, BYTE *pBit /*= NULL*/, BYTE nBitCount)
{
	BYTE *info = new BYTE[sizeof(BITMAPINFOHEADER) + 1024];
	ZeroMemory(info, sizeof(BITMAPINFOHEADER) + 1024);
	BITMAPINFO *bmi = (BITMAPINFO *)info;
	BYTE *pBits = NULL;
	HBITMAP hBitmap = NULL;

	bmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi->bmiHeader.biBitCount = nBitCount;
	bmi->bmiHeader.biPlanes = 1;
	bmi->bmiHeader.biWidth = nWidth;
	bmi->bmiHeader.biHeight = nHeight;
	bmi->bmiHeader.biCompression = BI_RGB;

	RGBQUAD* palette = bmi->bmiColors;
	for (int i = 0; i < 256; i++)
	{
		palette[i].rgbBlue = palette[i].rgbGreen = palette[i].rgbRed = (BYTE)i;
		palette[i].rgbReserved = 0;
	}

	hBitmap = CreateDIBSection(NULL, bmi, DIB_RGB_COLORS, reinterpret_cast<void **>(&pBits), NULL, 0);
	int DataSizePerLine = (nWidth* nBitCount + 31) / 32 * 4;
	if (pBit != NULL)
	{
		memcpy(pBits , pBit , nHeight * DataSizePerLine);
		/*for (int i = 0; i < nHeight; ++i)
		{
			memcpy(pBits + DataSizePerLine*i, pBit + DataSizePerLine*i, DataSizePerLine);
		}*/
	}
	else
		ZeroMemory(pBits, nHeight * DataSizePerLine);
	delete[] info;
	return hBitmap;
}
