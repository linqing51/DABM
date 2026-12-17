/***************************************************************************************************
* 
* 版权信息：版权所有 (c) 2018, 杭州海康机器人技术有限公司, 保留所有权利
* 
* 文件名称：MvInterfaceBoxDefine.h
* 摘    要：IO接口盒常见定义头文件
*
* 当前版本：1.0.0.0
* 作    者：杨伟杰
* 日    期：2018-08-07
* 备    注：新建
***************************************************************************************************/
#ifndef MV_IO_INTERFACE_BOX_DEFINE_H__
#define MV_IO_INTERFACE_BOX_DEFINE_H__

#ifndef IN
#define IN
#endif

#ifndef OUT
#define OUT
#endif

#define  MV_SERIAL_BUF_LEN      1024       //串口buffer长度

#define  MV_SERIAL_RECVBUF_MAXLEN      (1024*1024)       //一次性接收串口数据的最大值

typedef enum MVCL_CTRL_TYPE__
{
    CTRL_INPUT_LEVEL          = 0x00,         // 获取输入口高低电平信息
    CTRL_RESET_PARAM          = 0x01,         // 恢复默认参数值
    CTRL_VERSION_INFO         = 0x02,         // 获取版本信息
    CTRL_PATTERN_SET_INFO     = 0x03,         // 获取模式信息
    CTRL_INPUT_SET_INFO       = 0x04,         // 获取IO输入口设置信息
    CTRL_OUTPUT_SET_INFO      = 0x05,         // 获取IO输出口设置信息
    CTRL_LIGHT_SET_INFO       = 0x06,         // 获取光源设置信息
    CTRL_FILTER_SET_INFO      = 0x07,         // 获取滤波设置信息
}MVCL_CTRL_TYPE;


/*************************************************************************
 *常见宏定义
 *************************************************************************/
const static unsigned int MV_IO_MAX_COM_NAME_LENGTH         = 64;    // 最大的串口名称长度
const static unsigned int MV_IO_MAX_PROC_STATE_LEN          = 64;    // 最大的升级进度状态长度

/*************************************************************************
 * 枚举定义
 *************************************************************************/

// 关闭串口默认超时时间
#define CLOSE_SERIAL_DEFAULT_TIMEOUT                                         3000

/** @enum MV_IO_PATTERN_OUT
 *  @brief 输出模式选择
 */
typedef enum MV_IO_PATTERN_OUT__
{
    MV_IO_PATTERN_PWM           = 0x05,         // PWM
    MV_IO_PATTERN_SINGLE        = 0x06,         // SINGLE
} MV_IO_PATTERN_OUT;

/** @enum MV_IO_PORT_NUMBER
 *  @brief Port口定义
 *  输入和输出的7个Port口均用这7个宏定义表示
 *  若要同时控制两个Port口输出，可以将其或运算（例如: MV_IO_PORT_1 | MV_IO_PORT_2）
 */
typedef enum MV_IO_PORT_NUMBER__        /*****/
{
    MV_IO_PORT_1                = 0x1,           // 端口1
    MV_IO_PORT_2                = 0x2,           // 端口2
    MV_IO_PORT_3                = 0x4,           // 端口3
    MV_IO_PORT_4                = 0x8,           // 端口4
    MV_IO_PORT_5                = 0x10,          // 端口5
    MV_IO_PORT_6                = 0x20,          // 端口6
    MV_IO_PORT_7                = 0x40,          // 端口7
    MV_IO_PORT_8                = 0x80,          // 端口8
} MV_IO_PORT_NUMBER;

/** @enum MV_IO_EDGE_TYPE
 *  @brief 沿定义,用户表示输入信号的触发
 */
typedef enum MV_IO_EDGE_TYPE__
{
    MV_IO_EDGE_UNKNOW           = 0x00,         // 
    MV_IO_EDGE_RISING           = 0x01,         // 上升沿
    MV_IO_EDGE_FALLING          = 0x02,         // 下降沿
} MV_IO_EDGE_TYPE;

/** @enum MV_IO_ENABLE_TYPE
 *  @brief 使能类型定义，用于控制串口模式情况下的触发
 */
typedef enum MV_IO_ENABLE_TYPE__
{
    MV_IO_ENABLE_START          = 0x00,         // 使能开始
    MV_IO_ENABLE_END            = 0x01,         // 使能结束
} MV_IO_ENABLE_TYPE;

/** @enum MV_IO_LIGHTSTATE
 *  @brief 光源常亮常灭
 */
typedef enum MV_IO_LIGHTSTATE__
{
    MV_IO_LIGHTSTATE_ON         = 0x0001,       // 触发后常亮
    MV_IO_LIGHTSTATE_OFF        = 0x0002,       // 触发后常灭
} MV_IO_LIGHTSTATE;

typedef enum MVCL_MSG_TYPE__
{
    MSG_TYPE_UNKNOW     = 0x00,
    MSG_TYPE_EDGING     = 0x01,
    MSG_TYPE_NORMAL     = 0x02,
}MVCL_MSG_TYPE;

/*************************************************************************
 * 结构体定义
 *************************************************************************/

/** @struct MV_IO_SERIAL
 *  @brief 串口参数
 */
typedef struct MV_IO_SERIAL__
{
    char strComName[MV_IO_MAX_COM_NAME_LENGTH];         // 串口名称, 建议"Com7"
    unsigned int                nReserved[8];           // 保留字段
} MV_IO_SERIAL;

/** @struct MV_IO_LIGHT_PARAM
 *  @brief 亮度参数设置
 */
typedef struct MV_IO_LIGHT_PARAM__
{
    unsigned char               nPortNumber;            // 亮度端口，若多个端口同时使用可以执行或运算(例如MV_VC_PORT_1 | MV_VC_PORT_2)
    unsigned short              nLightValue;            // 光源亮度值(0-4095之间)
    unsigned short              nLightState;            // 触发后常亮还是常灭
    unsigned short              nLightEdge;             // 上升沿触发还是下降沿触发
    unsigned int                nDurationTime;
    unsigned int                nReserved[3];           // 保留字段
} MV_IO_LIGHT_PARAM;

/** @struct MV_IO_ASSOCIATE_PARAM
 *  @brief 输入关联输出端口参数设置
 */
typedef struct MV_IO_ASSOCIATEPORT_PARAM__
{
    unsigned short              nInPortNum;             // 被关联的输入端口，参考MV_IO_PORT_NUMBER
    unsigned short              nOutPortNum;            // 关联的输出端口，(PORT_1)代表关联1号口，(PORT_1 | PORT_2)代表关联1号和2号口，(以此类推)
    unsigned int                nReserved[4];           // 保留字段
} MV_IO_ASSOCIATEPORT_PARAM;


/** @struct MV_IO_OUTPUT_ENABLE
 *  @brief 设置输出使能
 */
typedef struct MV_IO_OUTPUT_ENABLE__
{
    unsigned char               nPortNumber;            // 使能端口，若多个端口同时使能可以执行或运算，参考MV_IO_PORT_NUMBER
    unsigned char               nType;                  // MV_IO_ENABLE_START 表示使能开始，MV_IO_ENABLE_END表示使能结束
    unsigned int                nReserved[4];           // 保留字段
} MV_IO_OUTPUT_ENABLE;

/** @struct MV_IO_INPUT_LEVEL
 *  @brief 输入电平
 */
typedef struct MV_IO_INPUT_LEVEL__
{
    unsigned char   nPortNumber;    // 高一位置0；低七位代表显示哪一位I/O，如0001使能1号口，0011代表使能1号和2号口，1001代表使能1号和4号口，以此类推；若无IO信息置0；
                                    // 参考MV_IO_PORT_NUMBER
    unsigned char   nLevel0;        // 1号口电平信息
    unsigned char   nLevel1;        // 2号口电平信息
    unsigned char   nLevel2;        // 3号口电平信息
    unsigned char   nLevel3;        // 4号口电平信息
    unsigned char   nLevel4;        // 5号口电平信息
    unsigned char   nLevel5;        // 6号口电平信息
    unsigned char   nLevel6;        // 7号口电平信息
    unsigned char   nLevel7;        // 8号口电平信息
    unsigned int    nReserved[8];   // 保留字节
}MV_IO_INPUT_LEVEL;

/** @struct MV_IO_INPUT_EDGE
 *  @brief 检测输入沿信息类型的结构体
 */
typedef struct MV_IO_INPUT_EDGE_TYPE__
{
    unsigned char   nPortNumber;     //端口号，低七位代表显示哪一位I/O，如0001使能1号口，0011代表使能1号和2号口，1001代表使能1号和4号口，以此类推；
                                     //参考MV_IO_PORT_NUMBER
    unsigned short  nTriggerTimes;   //对应端口触发次数
    enum MV_IO_EDGE_TYPE enEdgeType; //沿类型
    unsigned int    nReserved[8];    //保留字节
}MV_IO_INPUT_EDGE_TYPE;

/** @struct MV_IO_VERSION
 *  @brief SDK版本号
 */
typedef struct MV_IO_VERSION__
{
    unsigned int    nMainVersion;   // 主版本号
    unsigned int    nSubVersion;    // 次版本号
    unsigned int    nModifyVersion; // 修订版本号
    unsigned int    nYear;          // 年
    unsigned int    nMonth;         // 月
    unsigned int    nDay;           // 日
    unsigned int    nReserved[8];   // 保留字节
}MV_IO_VERSION;

/** @struct MV_IO_SET_INPUT
 *  @brief 输入端口设置
 */
typedef struct MV_IO_SET_INPUT__
{
    unsigned int    nPort;             // 输入端口，参考MV_IO_PORT_NUMBER
    unsigned int    nEnable;           // 使能状态，1表示开启，0表示关闭，(开启该使能可以接收输入沿信息，反之则不接收)
    unsigned int    nEdge;             // 触发沿
    unsigned int    nDelayTime;        // 触发延迟
    unsigned int    nGlitch;           // 去抖时间
    unsigned int    nReserved[8];      // 保留字节
}MV_IO_SET_INPUT;

/** @struct MV_IO_SET_OUTPUT
 *  @brief 输出端口设置
 */
typedef struct MV_IO_SET_OUTPUT__
{
    unsigned int nPort;             // 输出端口，参考MV_IO_PORT_NUMBER
    unsigned int nType;             // 输出模式(包含单脉冲模式和PWM模式)
    unsigned int nPulseWidth;       // 脉冲宽度
    unsigned int nPulsePeriod;      // 脉冲周期
    unsigned int nDurationTime;     // 脉冲持续时间
    unsigned int nValidLevel;       // 有效电平，1表示高电平，0表示低电平
    unsigned int nReserved[8];      // 保留字节
}MV_IO_SET_OUTPUT;

/** @struct MV_IO_LOCAL_UPGRADE
 *  @brief 固件升级状态
 */
typedef struct MV_IO_LOCAL_UPGRADE__
{
    unsigned int nProcPercent;                          // 升级进度
    char chProcState[MV_IO_MAX_PROC_STATE_LEN];         // 升级状态

    unsigned int nReserved[8];      // 保留字节
}MV_IO_LOCAL_UPGRADE;


typedef void (__stdcall* DetectFunType)(void *, MV_IO_INPUT_EDGE_TYPE*, void*);

typedef struct MV_SERIAL_DEVICE_
{
    void*           pMvSerial;
    DetectFunType   pCallbackFun;
    void*           hCallBackThreadHandle;
    unsigned int    bCallbackRunning;
    void*           hSerialRecvThreadHandle;
    unsigned int    bSerialRecvRunning;
    char            nReserved[32];
}MV_SERIAL_DEVICE;


typedef struct MV_SERIAL_DATA_
{
    unsigned int  bUsed;
    MVCL_MSG_TYPE nType; 
    unsigned int  nRecvLen; 
    double        fRecvTime;
    char*         pSerialRecvBuf;
    char*         pInitRecvBuf;
}MV_SERIAL_DATA;


#endif

