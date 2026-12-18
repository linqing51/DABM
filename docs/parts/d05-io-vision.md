# IO 控制盒与视觉算法接口
> **勘误指针(2026-12-18)**:本章 PIFunc/VFunc"运行时延迟加载(开放问题)"**作废**=无任何加载点(INDEX §4-U1);"17 个导出函数"应为"__stdcall 原型 17+普通原型 20+自有 struct 9"(U2);imaq/Halcon"链接在场"改"链接亦不在场"——Halcon 预处理期即被 #ifdef HLIB_MAJOR_NUM 剔除、宏无定义、Halcon.props 未 Import(U4)。


## 职责

- 定义三类外设桥接口：① 海康机器人 **IO 控制盒**（串口，灯光/IO/边沿检测）；② 研华 **CAN 卡**（激光控制器通道）；③ NI-IMAQ 风格 **视觉算法库**（模式匹配/找边/计量）。
- 这一层不含 UI，全部是 C-API 头文件 + 薄封装，供 DABM.cpp / VisionTaskHandle / ReferImgMng / MyCan 直接调用。

## 关键接口

### 1) MvIOInterfaceBox（Include\MvIOInterfaceBox.h，杭州海康机器人 2018，SDK v1.0.0.0/2018-07-30）

- 链接方式：`#pragma comment(lib,"MvIOInterfaceBox.lib")`（DABM.cpp:21）；头文件挂在 DABM.h:26（全局可用）。
- 全 API（MvIOInterfaceBox.h:60-202）：`MV_IO_CreateHandle/DestroyHandle`(:60,67)、`GetSDKVersion`(:73)、`MV_IO_Open(handle,MV_IO_SERIAL*)`(:81，串口)、`Close`(:88)、`GetFirmwareVersion`(:96)、`LocalUpgrade`(:104 固件升级)、`SetOutput`(:112)/`SetOutputEnable`(:120)、`SetInput`(:128)/`GetPortInputParam`(:136)/`GetPortOutputParam`(:145)、`GetInputLevel`(:153)、`SetLightParam/GetLightParam`(:161,169 **光源控制**)、`AssociatedOutPort`(:177 输出联动)、`RegisterEdgeDetectionCallBack`(:188 边沿中断回调)、`ResetParam`(:195)、`Reboot`(:202)。
- 使用分布：DABM.cpp ×17（开盒/灯光/输出编排）、DebugDlg.cpp ×16（IO 点检界面）、MainFrm.cpp ×3。
- 与 CMachineParam 的 In_/Ou_* 字节映射共同构成 IO 语义层（见第 3 章）；`nEnableHikLight`（MachineParam.h:206）切换该盒光源。

### 2) AdvCan / AdvCANIO（Include\AdvCan.h、AdvCANIO.h，Advantech eAutomation 2007 v1.0）

- 驱动式 ioctl 接口（CTL_CODE ADS_TYPE，AdvCan.h:93-103）；`acCanOpen`(:43)/`acCanClose`(:88)/`acEnterResetMode/WorkMode`(:114,155)/`acSetBaud`(:249)/`acSetAcceptanceFilter*`(:441-572)/`acCanWrite/acCanRead`(:616,671 支持 OVERLAPPED)/`acGetStatus`(:724)/`acWaitEvent`(:830)。
- 唯一消费者 `CMyCan`（MyCan.h:4 include；MyCan.cpp:3 include AdvCANIO）→ **激光控制器 CAN 通道**（见第 4 章 CMyCan 行）。

### 3) nimachinevision.h（NI-IMAQ 风格视觉算法，共 17 个导出函数）

- 报告类型：`FindEdgeOptions/FindPatternOptions/FindTransformPattern|Rect|RectsOptions`、`CircularEdgeReport/ObjectReport/StraightEdgeReport/CountObjectsOptions`（:128-137,142-242）。
- 算法面：`imaqClampMax/Min`(:285-286 耙形找边)、`imaqFindTransformPattern`(:291 带旋转缩放的模板)、`imaqLightMeterLine/Point/Rect`(:296-298 光强计量)、`imaqSelectAnnulus/Line/Point/Rect`(:303-306 ROI 构造)、`imaqFindPattern`(:311 返回 PatternMatch*)、`imaqCountObjects`(:316)、`imaqFindCircularEdge/FindConcentricEdge`(:324-325)、配套 Dispose(:317,322-323)。
- 消费者：ReferImgMng.cpp（基准图/模板管理，113-205 多处）、VisionTaskHandle.cpp:271,675,698（任务执行中的匹配/找边）。⚠️ 经编译面双核（vcxproj 118 ClCompile + 118 obj），`ReferImgMng.cpp`、`VisionTaskHandle.cpp`、`NIMachineVision.c` 均**不编译**——本节全部是**遗留算法栈**（见 d12），运行时视觉实际由外部"视觉后台/海康VM"进程完成（RunHik DABM.cpp:7284 + HikViewContainer.cpp + TCP 9527）。
- 所有函数带 `CoordinateTransform2*` 参数 → 与标定文件.xml 的 NPointCalib（第 3/9 章）衔接像素→机械坐标变换。

## 运行时 DLL 对应（x64\Release）

| DLL | 对应接口 | 链接方式 |
|---|---|---|
| MvIOInterfaceBox.dll* | IO 盒 | 静态 import lib（pragma） |
| （内核驱动） | AdvCan | MyCan 打开设备句柄（非 lib） |
| PIFunc.dll / VFunc.dll | 视觉算法实现（imaq* 或其包装） | vcxproj AdditionalDependencies 无此项——推断为**运行时延迟加载/被算法层间接调用**（开放问题） |
| gts.dll | 运动卡 | gts.lib（vcxproj:105,133,163,193） |

## 对外依赖与接口

- 上层入口：DABM.cpp（IO 编排）、VisionTaskHandle（算法调用）、DebugDlg（点检）、ReferImgMng（模板）、MyCan（激光 CAN）。
- 依赖：串口（MV_IO_Open）、Windows ioctl（CAN）。**Halcon 编译进 exe 但无现役调用**（118 编译单元中仅 ConvertPixel.cpp 使用 HObject/GenImage1，而 ConvertPixel.h 无任何 includer；HalconExt.cpp/Tracker.cpp 不编译）——运行时**没有进程内算法栈**：视觉处理整体外包给"视觉后台/海康VM"（RunHik DABM.cpp:7284、HikViewContainer.cpp、TCP 9527）；imaq/PIFunc/VFunc/Halcon 皆为链接在场、调用缺席的遗留。

## 开放问题/风险

- PIFunc.dll/VFunc.dll 的加载点未在源码 grep 到（无 LoadLibrary/pragma）——可能经 `Include\Camera` 或算法 .lib 间接引入；需运行时验证。**编译面复核**：DABM.vcxproj 无 `VisionFncParam.cpp` 的 ClCompile 条目且 118 个 .obj 中无 VisionFncParam.obj——若原实现确实经该文件调 PIFunc/VFunc，则该路径当前**未编译**；已编译的 imaq* 调用方仅 ReferImgMng.cpp 与 VisionTaskHandle.cpp。
- `nimachinevision.h` 无版本号；与 halconcpp 的功能分界（哪些任务用哪栈）需读 VisionTaskHandle 细节（第 6 章交叉）。
- MvIOInterfaceBox 的边沿回调线程安全性未知（RegisterEdgeDetectionCallBack 回调进入 UI?）。
- sqlite3.lib/7za.dll/Logger.dll 的链接方式（推测 delay-load 或其他 props）——第 11 章盘点。
