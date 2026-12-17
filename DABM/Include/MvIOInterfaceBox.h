/***************************************************************************************************
* 
* 版权信息：版权所有 (c) 2018, 杭州海康机器人技术有限公司, 保留所有权利
* 
* 文件名称：MvIOInterfaceBox.h
* 摘    要：IO接口盒头文件
*
* 当前版本：1.0.0.0
* 作    者：SDK 开发团队
* 日    期：2018-07-30
* 备    注：新建
***************************************************************************************************/
#ifndef MV_IO_INTERFACEBOX_CONTROL_H__
#define MV_IO_INTERFACEBOX_CONTROL_H__
#pragma once

#include "MvIOInterfaceBoxDefine.h"


/**
*  @brief  动态库导入导出定义
*/
#ifndef MV_IO_CONTROL_API

    #ifdef WIN32
        #if defined(MVIOINTERFACEBOXCONTROL_EXPORTS)
            #define MV_IO_CONTROL_API __declspec(dllexport)
        #else
            #define MV_IO_CONTROL_API __declspec(dllimport)
        #endif
    #else
        #ifndef __stdcall
            #define __stdcall
        #endif

        #ifndef MV_IO_CONTROL_API
            #define  MV_IO_CONTROL_API
        #endif
    #endif

#endif

#ifndef IN
    #define IN
#endif

#ifndef OUT
    #define OUT
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** @fn     MV_IO_CreateHandle
 *  @brief  创建句柄
 *  @param  handle         [IN][OUT]     设备句柄      
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int __stdcall MV_IO_CreateHandle(OUT void ** handle);

/** @fn     MV_IO_DestroyHandle
 *  @brief  销毁句柄
 *  @param  handle         [IN]     设备句柄   
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int __stdcall MV_IO_DestroyHandle(IN void * handle);

/** @fn     MV_IO_GetSDKVersion
 *  @brief  获取SDK版本号
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetSDKVersion(OUT MV_IO_VERSION * pstVersion);

/** @fn     MV_IO_Open
 *  @brief  打开串口
 *  @param  handle      [IN]    设备句柄   
 *  @param  pstSerial   [IN]    串口参数，详细请参见MV_IO_SERIAL结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_Open(IN void* handle, IN MV_IO_SERIAL * pstSerial);

/** @fn     MV_IO_Close
 *  @brief  关闭串口
 *  @param  handle         [IN]     设备句柄   
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_Close(IN void* handle);

/** @fn     MV_IO_GetFirmwareVersion
 *  @brief  获取固件版本号
 *  @param  handle             [IN]        设备句柄   
 *  @param  pstVersion         [IN]        固件版本参数，详细请参见MV_IO_VERSION结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetFirmwareVersion(IN void* handle, OUT MV_IO_VERSION * pstVersion);

/** @fn     MV_IO_LocalUpgrade
 *  @brief  固件升级
 *  @param  handle             [IN]        设备句柄   
 *  @param  pstLocalUpgrade    [IN][OUT]   升级参数，详细参见MV_IO_LOCAL_UPGRADE结构体以及相关定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_LocalUpgrade(IN void* handle, IN unsigned char* pData, IN unsigned int nLen, IN OUT MV_IO_LOCAL_UPGRADE * pstLocalUpgrade);

/** @fn     MV_IO_SetOutput
 *  @brief  输出参数设置
 *  @param  handle               [IN]        设备句柄   
 *  @param  pstOutput            [IN]        输出参数设置,详细请参见MV_IO_SET_OUTPUT结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_SetOutput(IN void* handle, IN MV_IO_SET_OUTPUT * pstOutput);

/** @fn     MV_IO_SetOutputEnable
 *  @brief  开启输出使能
 *  @param  handle               [IN]        设备句柄   
 *  @param  pstEnable            [IN]        输出使能参数，详细请参见MV_IO_OUTPUT_ENABLE结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_SetOutputEnable(IN void* handle, IN MV_IO_OUTPUT_ENABLE * pstEnable);

/** @fn     MV_IO_SetInput
 *  @brief  输入参数设置
 *  @param  handle              [IN]         设备句柄   
 *  @param  pstInput            [IN]         输入参数，详细请参见MV_IO_SET_INPUT结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_SetInput(IN void* handle, IN MV_IO_SET_INPUT * pstInput);

/** @fn     MV_IO_GetPortInputParam
 *  @brief  获取输入参数设置
 *  @param  handle              [IN]         设备句柄   
 *  @param  pstInput            [IN]         输入参数，详细请参见MV_IO_SET_INPUT结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetPortInputParam(IN void* handle, IN OUT MV_IO_SET_INPUT * pstInput);


/** @fn     MV_IO_GetPortOutputParam
 *  @brief  获取输出参数设置
 *  @param  handle              [IN]         设备句柄   
 *  @param  pstInput            [IN]         输入参数，详细请参见MV_IO_SET_OUTPUT结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetPortOutputParam(IN void* handle, IN OUT MV_IO_SET_OUTPUT * pstInput);

/** @fn     MV_IO_GetInputLevel
 *  @brief  获取输入电平信息,在沿检测开启时，不能使用该接口获取电平
 *  @param  handle                [IN]        设备句柄   
 *  @param  pstInputLevel         [IN]        输入参数，详细请参见MV_IO_INPUT_LEVEL结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetInputLevel(IN void* handle, OUT MV_IO_INPUT_LEVEL * pstInputLevel);

/** @fn     MV_IO_SetLightParam
 *  @brief  LIGHT(亮度)参数设置
 *  @param  handle                [IN]        设备句柄
 *  @param  pstLightParam         [IN]        灯光参数，详细请参见MV_IO_LIGHT_PARAM结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_SetLightParam(IN void* handle, IN MV_IO_LIGHT_PARAM * pstLightParam);

/** @fn     MV_IO_GetLightParam
 *  @brief  LIGHT(亮度)参数获取
 *  @param  handle                [IN]        设备句柄
 *  @param  pstLightParam         [IN]        灯光参数，详细请参见MV_IO_LIGHT_PARAM结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_GetLightParam(IN void* handle, IN MV_IO_LIGHT_PARAM * pstLightParam);

/** @fn     MV_IO_AssociatedOutPort
 *  @brief  输入关联输出端口，如需开启某一路输入沿检测或者关闭沿检测功能，需要在该接口之后调用
 *  @param  handle                [IN]        设备句柄   
 *  @param  pstAssocParam         [IN]        关联端口参数，详细请参见MV_IO_ASSOCIATE_PARAM结构体以及相关枚举定义
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_AssociatedOutPort(IN void* handle, IN MV_IO_ASSOCIATEPORT_PARAM * pstAssocParam);

/***********************************************************************
 *  @fn         MV_IO_RegisterEdgeDetectionCallBack
 *  @brief      IO盒沿检测回调
 *  @param       handle                 [IN]          设备句柄   
 *  @param       cbOutput               [IN]          回调函数指针 
 *  @param       pInputLevel            [IN]          沿检测参数，详细请参见MV_IO_INPUT_EDGE_TYPE结构体以及相关枚举定义
 *  @param       pUser                  [IN]          用户自定义变量
 *  @return 成功，返回MV_OK；错误，返回错误码
 ***********************************************************************/
MV_IO_CONTROL_API int  __stdcall MV_IO_RegisterEdgeDetectionCallBack(IN void* handle, DetectFunType cbOutput,void* pUser);

/** @fn     MV_IO_ResetParam
 *  @brief  重置参数
 *  @param  handle         [IN]     设备句柄   
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_ResetParam(IN void * handle);

/** @fn     MV_IO_Reboot
 *  @brief  重启设备
 *  @param  handle         [IN]     设备句柄   
 *  @return 成功，返回MV_OK(0);失败，返回错误码
 */
MV_IO_CONTROL_API int  __stdcall MV_IO_Reboot(IN void * handle);
#ifdef __cplusplus
}
#endif 

#endif
