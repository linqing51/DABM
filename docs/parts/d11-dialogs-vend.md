# 辅助对话框与第三方库盘点
> **勘误指针(2026-12-18)**:§4 链接清单已收口(INDEX §4-U3)——sqlite3/AdvDXFReader/fmt_U/GenICam 全部未链接,Lib、Lib\x64 不在库搜索路径(隐式搜索属环境巧合);modbus(_d).lib 登记为**死链项**;ObjPropertyDlg 行号读"(75d83ed 前)"。


说明：A 节按“类名 / 入口消息与控件 / 关键行为与定时 / 权限与安全 / 存疑”盘点六个辅助对话框；B 节按 `库/组件 | 用途 | 版本 | 是否编译进 exe` 逐行盘点 vendored 代码与静态库。证据一律为 `文件:行号`（DABM 相对 `DABM\`，Include 相对 `DABM\Include\`）。

## A. 辅助对话框

### CDebugDlg（DebugDlg.cpp，833 行；基类 CFormView 而非对话框）
- 类名/资源：`CDebugDlg : CFormView`（DebugDlg.cpp:33 消息映射头），是调参/调试主面板。
- 入口消息：`ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)`（:36）刷新；`ON_WM_TIMER`（:34）、`ON_WM_HSCROLL`（:35）滑条调参；按钮 IDC_BUTTON1/2/4/5/6/7、IDC_BUTTON_HIK、复选 IDC_CHECK_DEMO / IDC_CHECK_SAVELOG / IDC_CHECK_DEMO2 / IDC_CHECK_SENSOR（:37-47）。
- 控件：`DDX_Control(pDX, IDC_MFCCOLORBUTTON1 + i, m_btnIndictorColor[i])`（:29）——颜色指示按钮按数组下标连续 ID 绑定。
- 关键行为与定时：`SetTimer(2, 200, NULL)`（:225）调试采样节拍；`SetTimer(3, 1000, NULL)` + 禁用 IDC_BUTTON2（:312-313）长任务看门狗；`OnTimer`（:354）中 `GetDlgItem(IDC_BUTTON1)->EnableWindow(TRUE); KillTimer(nIDEvent)`（:361-362）恢复按钮；`OnUpdateDlg`（:400）为 UI 刷新回调；`OnHScroll`（:414）滑条写参。
- 参数读写：全部经 `theApp.m_cParam.Get/Set(str_Name, str_Value)`（:91,:105）——即 XML 字符串键值；功率标定公式 `dValue=(vSprayChanel[chn].nTime[0]/25)*0.25001`、`fLaserMaxPower=fxx/dValue`、`nReserve[0]=fxx`（:136-146）。
- 模式开关直写成员：`m_cParam.nDemoMode = IDC_CHECK_DEMO 的 GetCheck()`（:326）、`m_cParam.bSaveLog = IDC_CHECK_SAVELOG`（:338）。
- 权限与安全：进入即 `GetDlgItem(IDC_BUTTON1)->EnableWindow(FALSE)`（:62），任务结束再 ENABLE（:285,:361）——防止调试动作重入；未见 `GetUserType()` 权限判定。
- 存疑：`OnBnClickedButton8..15`（:568-603）存在但未在消息映射中出现（:33-53 无对应 ON_BN_CLICKED），疑为遗留空实现。

### CObjPropertyDlg（ObjPropertyDlg.cpp，235 行）
- 类名/资源：`CObjPropertyDlg : CDialogEx`，唯一控件 `DDX_Control(pDX, IDC_MFCPROPERTYGRID1, m_crlPG)`（:29）——MFC 属性网格编辑选中对象（绘图对象属性）。
- 入口消息：消息映射只有 2 行（:33,:35），无 ON_ 项；改用消息中转：`LRESULT OnPropertyChanged(WPARAM, LPARAM)`（:90）应接 `WM_USER_*` 属性变更通知（映射未在 .cpp 内，疑在头文件/父窗口转发；未见证据）。
- 关键行为：`OnInitDialog`（:41）填充属性网格；`OnOK`（:75）/`OnCancel`（:83）写回或丢弃。
- 权限与安全：`// m_crlPG.EnableWindow(theApp.GetUserType());`（:69）权限只读控制被注释掉——当前属性网格对任何登录级别可编辑。
- 存疑：`OnPropertyChanged` 的注册点未见证据。

### CProcessingDlg（ProcessingDlg.cpp，188 行）
- 类名/资源：`CProcessingDlg : CDialogEx`；控件 `IDC_STATIC_TIPS→m_lStatus`、`IDC_STATIC_AM→m_picGif`（:28-29）——文本提示 + GIF 动画（等待遮罩对话框）。
- 入口消息：`ON_MESSAGE(WM_USER_PROCESS_MESSAGE, OnProcessing)`（:37）、`ON_BN_CLICKED(IDCANCEL, OnBnClickedButtonStop)`（:36）、`ON_WM_CLOSE`(34)/`ON_WM_TIMER`(35)/`ON_WM_SIZE`(38)。
- 关键行为与定时：`SetTimer(2, 200, NULL)`（:78）动画帧节拍，`OnTimer`（:84）切换 GIF；`AddMsg(CString Info)`（:112）追加进度文本；`OnProcessing`（:145）按 wParam/lParam 更新阶段；`OnPaint`（:118）自绘动画矩形（`GetDlgItem(IDC_STATIC_AM)->GetClientRect` :128）；`OnSize`（:164）随窗口重定位停止按钮（:180-185）。
- 权限与安全：IDCANCEL 即“停止”按钮（:36）——用户可中途请求停止；`OnClose`（:45）拦截关闭。
- 存疑：未见停止动作的后端实现（仅消息处理），需结合 `SetStop`（见 d01/d04 域）。

### CErrorInfoDlg（ErrorInfoDlg.cpp，118 行）
- 类名/资源：`CErrorInfoDlg : CDialogEx`；控件 `IDC_STATIC_ERRORLIST→m_lErrorList`、`IDC_EDIT_ERRORLIST→m_lErrorListBox`、`IDC_STATIC_TITLE→m_lTitle`（:28-30）。
- 入口消息：`ON_MESSAGE(WM_USER_SHOWERRORINFO, OnErrorInfo)`（:36）、`ON_BN_CLICKED(IDOK, OnBnClickedOk)`（:35）。
- 关键行为：静态成员 `CStringList CErrorInfoDlg::m_cListErr`（:18）——全局错误累积表；`AddedErrorMsg(CString Info)`（:76）压入并返回 `UINT`（计数/ID）；`OnErrorInfo`（:58）响应显示请求；`ShowErrorInfo()`（:84）渲染列表；`OnInitDialog`（:100）。
- 权限与安全：非模态集中报错，供 `SetBallAlarm`/`GetErrorCodeText` 等复用（见 d01、d04）。
- 存疑：`m_cListErr` 为静态共享，跨线程调用未见锁。

### CNameEditDlg（NameEditDlg.cpp，63 行）
- 类名/资源：`CNameEditDlg : CDialogEx`，构造 `CNameEditDlg(CString old)`（:14）预填旧名。
- 入口消息：`ON_BN_CLICKED(IDOK)`（:32）、`ON_BN_CLICKED(IDCANCEL)`（:33）；数据交换 `DDX_Text(pDX, IDC_EDIT_NAME, m_strName)`（:27）。
- 关键行为：`OnBnClickedOk`（:40）校验后接受；包含 `IsValidFileName.h`（:6）——用工程内文件名合法性校验器（IsValidFileName.obj 存在）。
- 权限与安全：名称合法性校验是主要保护（:40-58 区段调用校验器）。
- 存疑：未见重复名/保留名判定证据。

### CMyMessageBox（MyMessageBox.cpp，约 190 行）
- 类名/资源：`CMyMessageBox : CDialogEx`，资源 `IDD_DIALOG_MESSAGEBOX`；构造签名 `CMyMessageBox(LPCWSTR lpText, LPCWSTR lpCaption, UINT uType, BOOL bAutoClsoe, CWnd* pParent)`（形参拼写 `bAutoClsoe`）；控件 `IDC_STATIC_TIPS→m_lStatus`（DDX_Control）。
- 入口消息：`ON_WM_SHOWWINDOW`、`ON_BN_CLICKED(IDOK/IDCANCEL/IDABORT)`、`ON_WM_TIMER`。
- 关键行为：`DoModal()` 覆写为 `CDialogEx::DoModal(); return m_nReturn;`——返回自定义按钮码；`OnInitDialog` 按 `m_nMode`（MB_* 常量）重贴中文按钮文本：`MB_ABORTRETRYIGNORE`→“重试/忽略”、`MB_YESNOCANCEL`→“是/否”、`MB_YESNO`→“是/否”、`MB_RETRYCANCEL`→“重试”、`MB_CANCELTRYCONTINUE`→“继续/重试”，并把第三按钮 IDABORT 移位显示；提示文本 `SetFontSize(23)`、`SetTextColor(0x0000ff)`（蓝色）、`FlashText(TRUE)`（闪烁）。
- 定时：`if (m_nAutoClose) SetTimer(1,1000,NULL);` 每秒 `m_nAutoClose--` 并把标题改为 `标题 + "---%d 秒后自动关闭"`，归零 `PostMessage(WM_CLOSE)` + `KillTimer`。
- 权限与安全：构造 `theApp.EnableUpdate(0)`、析构 `theApp.EnableUpdate(1)`、`OnShowWindow(bShow)` 时再 `EnableUpdate(1)`——弹窗期间暂停主 UI 刷新线程（见 d01 的 EnableUpdate 机制）。
- 存疑：`m_nAutoClose` 既是“是否自动关闭”标志又是秒数计数（同一变量复用）。

## B. vendored 库 / 组件盘点

判定口径：编译进 exe = 出现在 `DABM.vcxproj` 的 `<ClCompile Include=...>` 列表（源码编译）或由 `AdditionalDependencies` / `#pragma comment(lib,...)` 链入静态库；两者皆无则标“未编译/仅存源码”。

| 库/组件 | 用途 | 版本 | 是否编译进 exe |
|---|---|---|---|
| 固高 GTS 运动卡 | 运动控制全链路 | 未见版本宏（头文件无版本号；见 gts.h） | 是：`gts.lib`（GgMotion.h:8 pragma；vcxproj:105,133,163,193）；`Lib\x64\gts.lib` |
| libmodbus | PLC Modbus-TCP/RTU 通信 | `LIBMODBUS_VERSION_STRING "3.1.6"`（modbus-version.h:36） | 是：`modbus_d.lib`（Debug，vcxproj:105,133）、`modbus.lib`（Release，:163,193）；`Include\PLCModbus.h:2 #include "modbus.h"` |
| HPSocket | TCP 客户端/服务端网络库 | `HP_VERSION_MAJOR 5 / MINOR 8 / REVISE 5 / BUILD 4`（HPTypeDef.h:27-30） | 是：`HPSocket_U.lib`（Release :193）、`HPSocket_UD.lib`（Debug :133）；NetBGClient.cpp / NetBGServer.cpp 已编译（vcxproj:427,443） |
| 海康 MvCameraControl（MVS 相机 SDK） | 工业相机采集 | 未见版本宏（SDK 头无版本号） | 是（链接）：`MyCamera.h:12 #pragma comment(lib,"MvCameraControl.lib")`；`Lib\Camera\win64\MvCameraControl.lib`；LibraryPath 注入 `$(ProjectDir)Lib\Camera\win64`（vcxproj:84,92）；源码 CommonCamera.cpp 编译（:399） |
| GenICam（Basler/Basler-style P1 组件） | 相机通用协议栈（GenApi/GenCP/log4cpp/XmlParser） | `GENICAM_VERSION_MAJOR 3 / MINOR 0`（GenICam\_GenICamVersion.h:2-3） | 否（仅静态库存在）：`Lib\Camera\GenICam\win64\*.lib` 存在，但未在 `AdditionalDependencies`/pragma 中出现——由 MvCameraControl 间接依赖，未见直接链入证据 |
| MvIOInterfaceBox（海康 IO 控件盒） | 相机侧 IO 触发/控制 | 未见版本宏 | 是：`DABM.cpp:21 #pragma comment(lib,"MvIOInterfaceBox.lib")`；`DABM.h:26 #include "MvIOInterfaceBox.h"`；`Lib\x64\MvIOInterfaceBox.lib` |
| bit7z（7-Zip C++ 封装） | 工程包/资源 7z 解压打包 | 未见版本宏（头注释仅 GPL 说明，bit7z\include\bit7zlibrary.hpp:2） | 是：`DABM.cpp:15-17` 包含 `bitextractor.hpp/bitexception.hpp`，`DABM.cpp:24,26` pragma `bit7z64_d.lib`（_DEBUG）/`bit7z64.lib`；`LibraryPath` 含 `Include\bit7z\lib`（vcxproj:84,92） |
| 7za.dll / 7z 运行时 | 解压备用路径（Res.bin→temp.7z） | 未见版本 | 是（运行时资源）：`IDR_DLL_7ZA`、`IDR_GIF_HOME7Z`（见 DABM.rc / d01 域 Init_Check 7214-7232） |
| pugixml | 配置文件.xml / .mdata 解析写回 | 未见版本宏（`pugixml.hpp` 内 `PUGIXML_VERSION` 未在 Include 命中——实际位于 `DABM\pugixml.hpp`） | 是：`DABM\pugixml.cpp` 编译（vcxproj:449），`MachineParam.h:7 #include "pugixml.hpp"`；obj `pugixml.obj` 存在 |
| jsoncpp | JSON 解析（预留/未用） | `JSONCPP_VERSION_STRING "1.8.0"`（Include\json\json.h:90） | 否：`Include\jsoncpp.cpp` 存在但**不在** vcxproj ClCompile 列表，也无 `jsoncpp.obj`；未见工程源码 include `json/json.h` |
| moodycamel concurrentqueue / readerwriterqueue | 无锁队列（观察数据、图像缓冲 m_ObsData 等） | 未见版本宏（header-only） | 是（header-only，无 .obj 属正常）：`stdafx.h:58 #include "readerwriterqueue.h"`；`DABM\concurrentqueue.h`、`DABM\blockingconcurrentqueue.h`、`Include\atomicops.h` 在树 |
| fmt（HikVision 提供） | 字符串格式化（多被 HPSocket/MVS 依赖） | 未见版本宏 | 未直接链入：`Lib\fmt_U.lib`、`Lib\fmt_UD.lib` 存在，但无 `AdditionalDependencies`/pragma 引用——未见直接链入证据 |
| sqlite3 | 数据存储（README 声称） | 未见版本宏 | 未链入：`Lib\x64\sqlite3.lib` 存在，但全仓无 `#include <sqlite3.h>`、无 `sqlite3_*` 调用、不在链接列表——仅备库 |
| AdvDXFReader | DXF 图纸导入 | 未见版本宏 | 未链入：`Lib\AdvDXFReader.lib`、`Include\AdvDXFReader.h` 存在，但无源码引用、不在链接列表——仅备库 |
| Logger（.NET 风格 C++ 日志） | 日志输出（Logger.h 定义 `_LOGHELPERLIBNAME_`） | 未见版本宏 | 是（部分）：`stdafx.h:50 #include "Logger.h"`、`Include\Logger.h:27 #pragma comment(lib, _LOGHELPERLIBNAME_)`；`Lib\x64\Logger.lib` 存在；但 `stdafx.h:49 // #include "LogHelper.h"` 被注释、`Include\LogHelper.cpp` 不在 ClCompile 列表 |
| ChartCtrl（CChartCtrl 图表套件） | 调参/统计图表（TunDlg、IOStatusDlg、MsgOutPutDlg 等） | 未见版本宏（源码无版本注释命中） | 是：`ChartCtrl\Chart*.cpp` 共 24 个文件编译（vcxproj:354-376），`AdditionalIncludeDirectories=ChartCtrl`（:100,124,156,184），obj 齐全（ChartCtrl/ChartAxis/ChartSerie/…）；`TunDlg.h:3 #include "ChartCtrl.h"` |
| GridCtrl（Chris Maunder 网格控件） | 可编辑表格（EventsManage 变量表、IOStatus 等） | 未见版本宏 | 是：`Include\GridCtrl_src\{GridCtrl,GridCell,GridCellBase,GridDropTarget,InPlaceEdit,TitleTip}.cpp`（vcxproj:401-406）；obj 对应存在 |
| NewCellTypes（GridCtrl 扩展单元格） | 按钮/复选/下拉/日期/数值/URL 单元格 | 同上，无版本宏 | 是：`Include\NewCellTypes\{GridCellButton,GridCellCheck,GridCellCombo,GridCellDateTime,GridCellNumeric,GridURLCell}.cpp`（vcxproj:410-415）；obj 对应存在 |
| CLabel（自定义标签控件） | 闪烁/变色提示文本（ProcessingDlg、MyMessageBox、ErrorInfoDlg 的 m_lStatus） | 未见版本宏 | 是：`Include\Label.cpp` 编译（vcxproj:407），obj `Label.obj` |
| BCMenu / CButtonST / ShadeButtonST | 位图菜单与自绘按钮 | 无版本注释 | 否：`Include\BCMenu.cpp`、`Include\BtnST.cpp`、`Include\ShadeButtonST.cpp` 不在 ClCompile 列表，无对应 obj；仅 `Include\MyButton.cpp` 编译（vcxproj:421）替代 |
| PictureEx（CStaticEx 图片控件） | GIF/动画显示（IDC_STATIC_AM） | 未见版本宏 | 是：`PictureEx.cpp` 编译（vcxproj:444），obj `PictureEx.obj` |
| 撤销框架（DR_Undo / Undoable / UndoCycle / MyUndo / UndoData） | 编辑操作 undo/redo | 未见版本宏 | 是：`Include\DR_Undo.cpp`、`Include\Undoable.cpp`、`Include\UndoCycle.cpp`（vcxproj:386-388）+ `MyUndo.cpp`、`UndoData.cpp`（:426,474） |
| CSerialPort | 串口封装（光源控制器 SerialDevCtrol 依赖） | 未见版本宏 | 是：`Include\SerialPort.cpp`（vcxproj:416），`SerialDevCtrol.h:3 #include "SerialPort.h"` |
| AdvCan / AdvCANIO | 研华 CAN 卡 | 未见版本宏 | 未见证据：仅 `Include\AdvCan.h`、`AdvCANIO.h`，无对应 .cpp/obj，也无链接项；CAN 走 `CMyCan`（gts 卡内置 CAN） |
| NI Machine Vision | 相机示例 C 源 | 未见版本宏 | 否：`Include\NIMachineVision.c`、`nimachinevision.h` 不在 ClCompile 列表——仅存源码 |
| DrawCommon / Flags / Common / ConvertPixel / StopWatch / TraceMsg / MiddleSplitter / ListCtrlEx / CHeaderCtrlEx / ColorListCtrl / TreeCtrlEX / TrackerEx / TabViewEx / AdjustableDialogEx | 通用 UI 与工具组件 | 未见版本宏 | 是：均在 ClCompile 列表（vcxproj:349,377,379,380,385,400,408,409,417,428,466,471,472,449 等） |
| Halcon | README 声称的视觉库 | — | 未见证据：全仓无 `Halcon` 头/lib 链接项（实际视觉走海康 MVS / VisionMaster 外部进程）——与 README 描述不一致 |

### 链接与包含路径事实
- `LibraryPath` 追加 `$(ProjectDir)Lib\Camera\win64;$(ProjectDir)Include\bit7z\lib`（vcxproj:84,92）；`AdditionalIncludeDirectories` 追加 `ChartCtrl`（:100,124,156,184）。
- 四套配置的 `AdditionalDependencies`：`:105` `gts.lib;modbus_d.lib`；`:133` 追加 `HPSocket_UD.lib`；`:163` `gts.lib;modbus.lib`；`:193` 追加 `HPSocket_U.lib`——即 HPSocket 仅在部分配置链入。
- 目标名带 `_Hik` 后缀，与 `m_szExeName/_Hik.exe` 匹配逻辑一致（见 d01 域 InitInstance）。
- obj 目录实测：`DABM\x64\Release`、`DABM\DABM\x64\Release`、`DABM\DABM\x64\Debug` 各 118 个 obj（同一源码集），其中 vendored 源码产出的 obj 与上表“是”项一致；无 jsoncpp/BCMenu/BtnST/NIMachineVision obj。

### 存疑汇总
1. `sqlite3.lib`、`AdvDXFReader.lib`、`fmt_U.lib`、GenICam 系列 lib、`Include\jsoncpp.cpp`、`Include\NIMachineVision.c`、BCMenu/BtnST/ShadeButtonST、AdvCan 头文件：均在仓库内但无编译/链接证据，属“备库/死码”，README 的“DXF 导入、sqlite3”能力描述与源码不符。
2. `CObjPropertyDlg` 的属性网格权限门被注释（ObjPropertyDlg.cpp:69），编辑权限失控风险。
3. `CDebugDlg::OnBnClickedButton8..15`（DebugDlg.cpp:568-603）无消息映射绑定，疑遗留。
4. `CErrorInfoDlg::m_cListErr` 为静态共享列表（ErrorInfoDlg.cpp:18），多线程写入未见同步。
5. `CMyMessageBox` 用同一变量 `m_nAutoClose` 同时表示“启用自动关闭”和“剩余秒数”，语义重载。
