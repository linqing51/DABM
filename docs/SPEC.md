# DABM 源码行为规格（SPEC）

> 非官方逆向规格。基于 2025-12-17 本机快照（源码 GBK/936；行号以该编码解码为准）与全新 Release x64 构建产物（vcxproj 118 个 ClCompile + 118 个 .obj 双重核验）。
> 各章由多智能体分工取证，断言一律带 文件:行号；未证实处就地标注「推断/未见证据」。一致性台账与勘误见 [INDEX.md](INDEX.md)；死代码总清单见第 0 章编译面事实。

---

# 产品概要与版本史（逆向推断）

> 本章由 lead 基于 README、`更新日志.txt`（x64\Release\更新日志.txt，2021.03→2025.09）与源码编译清单推断；行号级细节见后续章节。

## 产品定位

- DABM 是**激光锡球焊（植球）/点胶设备**的上位机：单机软件（MFC SDI 文档/视图），编辑"方案→任务点/阵列→工艺包→动作"，驱动固高 GTS 运动平台 + 激光/焊接头 + 海康相机 + Halcon/海康算法完成自动加工。
- 工艺特征（来自更新日志）：锡球焊（"转球/送球/有球气压/喷嘴清洗与擦拭/喷嘴寿命"）、激光点胶（"出光/红光/能量计算/供气压"）、治具翻转（翻转拍照点/翻转加工点）、安全光幕与门感应。
- 双工位（左/右，Y1/Y2）、多 Z（Z1/Z2 + 翻转轴），支持"双偏移"标定补偿装配误差。

## 版本与更新史（要点）

- 版本宏：`MY_VERSION 25091500`（DABM.h），ProductVersion 2.4.0.1（vcxproj）；更新日志最后条目 2025.09.15。
- 2021.03 首发：工艺包、任务点阵列、动作类型（锡球焊/相对运动/相对位移）、能量计算前身、气压调试、人工处理焊接头异常（清洗失败/无球）、任务点跳转=实时位置+全局爬升高度。
- 2022：治具翻转控制与翻转点类型（12.01）；行跳转+换行爬升高度（04.18）；转球对射检测异常模式；喷嘴耐久提示；有球气压参数；左右工位独立焊接头/相机偏移"双偏移"（03.21）；轴使能延时 500ms 仅配置文件（09.05）；视觉失败介入三模式：跳过/等待人工介入(双击特征中心)/退料（05.30）；门感应停止（06.14）；特定产品焊接编织物空缺判定+调试命令（10.07）。
- 2023：保存先备份 .bk（01.09）；上料位/抬起独立速度（01.10）；兼容两种轴安装方向（04.26）；翻转机构定时自动回零（05.06）；回零流程检查翻转台状态（05.10）；光源操作动作+视觉任务点预备动作触发光源（11.22）；自动周期性清洗喷嘴（11.10）。
- 2024：产量计数双击清零（03.11）；到位精度误差/安全位容差参数（01.23）；能量计算（09.02）。
- 2025：安全光幕使能+最大侵入时间 10000ms（调试命令"配置:门动作时间=xxx"，06.20）；基准更新失败不破坏原值（06.16）；自动无条件 Z 回安全高度（05.18）；自动擦拭喷嘴（07.16）；治具产品感应丢料退料（07.14）；断电重启后禁平台动作仅 Z 上抬（08.18）；开放喷嘴寿命设置（09.01）；移动喷嘴检查位前检查 Y 上料位（09.15）。
- 调试命令语法惯例："数据:xxx?" 查询 / "数据:xxx=" 清零 / "配置:xxx=值" 修改——见第 3、10 章。

## 编译与运行时事实（本次构建验证）

- 工具集：Win32 用 v140(VS2015)，x64 用 v143(VS2022)；vcxproj 固定 `WindowsTargetPlatformVersion=10.0.19041.0`（本机无此 SDK 时可用 msbuild /p:WindowsTargetPlatformVersion=10.0.26100.0 覆盖成功）。
- Halcon 经 `Halcon.props` + `HALCONROOT` 环境变量；字符集 Unicode；`.mdata` 为方案文档类型（`默认方案/` 存默认）。
- 运行时目录（x64\Release）：`gts.dll GTS_DABM.cfg`、`HPSocket_U.dll`、`Logger.dll`、`7za.dll`、`PIFunc.dll VFunc.dll`（视觉算法库——**遗留未加载**，见 §12 依赖表/INDEX §4-U1）、`Res.Bin`（资源包）、`配置文件.xml 标定文件.xml DABM.dat *.bk DABM.7z`、`更新日志.txt`。
- **编译单元双重核验**（DABM.vcxproj ClCompile=118 + `DABM\x64\Release\*.obj`=118，2025-12-17 本机全新构建）：源码树 151 个 .c/.cpp 中 **34 个不参与编译**（死代码/遗留）：
  - 视觉栈：`VisionFncParam.cpp`、`VisionTaskHandle.cpp`、`ReferImgMng.cpp`、`Include\NIMachineVision.c`、`Include\Tracker.cpp`、`HalconExt.cpp`（→ 第 12 章）
  - 旧绘图：`DrawMapView/DrawObj/DrawTool/DrawToolDlg/DrawMarker/DrawSetDlg/DrawLabelDlg/ObjPropertyDlg`
  - 旧 UI/工具：`VisionTaskDlg、FlowJumpDlg、LightCtrolDlg、VarManageDlg、DataExChangeDlg、BottomTabbedView、CommuniBase、HeaderCtrlCl、ListCtrlCl`
  - 外设/通信遗留：`Include\PLCModbus.cpp`（exe 无 modbus_* 调用）、`Include\CustomStatusBar.cpp`
  - vendored 未用：`BCMenu、BtnST、ShadeButtonST、CeXDib、BufferPtr、jsoncpp、TrafficListCtrl`（jsoncpp 无任何 Json:: 引用）
  - 半死：`ConvertPixel.cpp`（编译但无人 include 其头）；`ChartCtrl 全家桶`编译且被 TunDlg 使用（产量图表）。
  - 结论：运行时**无进程内视觉算法栈**（Halcon/imaq 均"链接在场、调用缺席"），现役视觉=取像+显示+外部"视觉后台/海康VM"进程（RunHik DABM.cpp:7284、HikViewContainer、TCP 9527）。
- **死代码清理记录（2025-12-18）**：S1=`75d83ed` 删除上列 34 个不参与编译的 .c/.cpp；S2=`6551481` 删除其遗留的 12 个零引用死类头（AdjustableViewEx/BottomTabbedView/DrawLabelDlg/DrawTool/DrawToolDlg/FlowJumpDlg/HalconExt/LightCtrolDlg/VarManageDlg/VisionFncParam/VisionTaskDlg/VisionTaskHandle.h）。**保留**：`CommuniBase.h`（MyCan.h:2、SerialDevCtrol.h:2 仍存活 include）、`DrawObj.h`（DABMDoc.h:7 存活 include）、全部 `Include\*.h`（AdditionalIncludeDirectories 语义风险）。字节门控方法学与全部工件见 `docs/CLEANUP.md`；门控基线为该环境下的 HEAD 全清重建 exe（跨 VS 安装/工具链不具字节可重复性）。

## 模块地图（12 章）

| 章 | 域 | 主要文件 |
|---|---|---|
| 01 | 应用入口/主框架/工作流 | DABM.cpp(7805,WorkProcess 4760-5588) MainFrm DABMDoc/View StartUpDlg mdump |
| 02 | 主控界面 | MainCtrlDlg(2940) HeadDlg *TabbedView MsgOutPutDlg IOStatusDlg CustomStatusBar |
| 03 | 参数与持久化 | MachineParam(2735) ProcessPackageDlg PrjFileMng TunDlg 配置文件.xml（VarManageDlg/DataExChangeDlg=死代码） |
| 04 | 运动控制 | GgMotion(3420) gts.h LookAheadEx MotionDlg HomeSetting/HomeProcess ArcInfo MyCan SerialDevCtrol |
| 05 | IO盒与算法接口 | MvIOInterfaceBox* nimachinevision.h AdvCan/AdvCANIO PIFunc/VFunc.dll |
| 06 | 任务与流程编排 | TaskDlg PPTaskDlg ReBallingDlg FlowJumpDlg ActionDlg ArrayDlg（VisionTaskHandle=遗留不编译→12） |
| 07 | 绘制与图像 | ImageView ImageDisPlayer PictureEx LightDrawObj RotatedRect ConvertPixel DrawCommon（现役）；DrawMapView/DrawObj/DrawTool=死代码 |
| 08 | 相机 | MyCamera(1569) CameraView SettingCCD CommonCamera HikViewContainer Include\Camera\*(海康 MVS SDK) |
| 09 | 视觉参数与标定 | ReferImgMng VisionTaskHandle(1677) TrackerEx VTypeDef 标定文件.xml（VisionFncParam/Tracker=死代码） |
| 10 | 网络与权限 | NetBGClient/Server HPSocket SerialPort LoginDlg EventsManage Common（PLCModbus=死代码） |
| 11 | 辅助对话框与第三方库 | DebugDlg ObjPropertyDlg ProcessingDlg ErrorInfoDlg NameEditDlg MyMessageBox + vendored 盘点 |
| 12 | 遗留视觉执行栈 | VisionTaskHandle/VisionFncParam/NIMachineVision（全部不编译,作 schema/迁移考古用） |

---

# 应用入口与主框架

## 职责

- `CMainApp`（DABM.cpp，7805 行）是全局运行时核心：单实例锁、配置/方案加载、SDI 框架创建、启动对话框编排，并直接持有全部自动化线程（自动/工位/视觉/回零/送球/轮询）。
- 状态机以 Windows 事件对象同步（m_hStopRun/m_hCloseRun/m_hOneCycleStart/m_hSubEvent/m_hCamFree/m_hNozzleFree/m_hSubProcDoneEvent[][]），线程间用 `PostMessage(WM_USER_*)` 回投 UI。

## 关键函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| CMainApp::InitInstance | DABM.cpp:80-197 | 全流程见下"启动序列" |
| CMainApp::ExitInstance | DABM.cpp:199 | `m_GgMotion.CloseDevice()`、清 `m_mapCamera` 等 |
| Init_Check | DABM.cpp:122 调用 | 加载 配置文件.xml/工程列表（实现于别处，见开放问题） |
| StartAuto | DABM.cpp:1648-1710+ | 前置校验（m_nIsHomeEnd bit0 平台/bit1 焊接头、m_bIsHikLoading 视觉方案加载守卫），设坐标系速度=Run_VEL[1]/ACC[1]（封顶4500,:1682），`AfxBeginThread(AutoThread, LuckyBag)`(:1691) |
| SubThread | DABM.cpp:1626,1635 | 工位工作线程包装 → `WorkProcess(nWp)` |
| BallThread | DABM.cpp:1642 | → `AutoBallProcess()` 送球/焊接头状态机（7410 启动） |
| PollingThread | DABM.cpp:7399 | 轮询线程（IO/状态） |
| VisionThread | DABM.cpp:6416 | 视觉任务线程（→ 第 6 章 VisionTaskHandle） |
| HomeThread | DABM.cpp:6546 | 回零流程线程（→ 第 4 章） |
| SlaveThread | DABM.cpp:806 | 从属任务线程（nSlaveTask 数组） |
| WorkProcess(nWp) | DABM.cpp:5095-5165 | 工位主循环：治具气缸归位→半路恢复询问（`CMyMessageBox` 5s超时,:5113）→`while(nResult) DispatchProcess(nWp,m_nSemiRun[nWp])`(:5119-5122)→释放 TAKE_CAM/TAKE_NOZZLE 资源（ZGoPosition 安全高+SetEvent(m_hCamFree/m_hNozzleFree),:5129-5148）→结束事件 |
| WorkProcess(nWp,nStep) | DABM.cpp:4759-5093 | 步骤执行器：case WAIT_BTN_START=`WaitForMultipleObjects(m_hCloseRun,m_hStopRun,m_hOneCycleStart[nWp])`(:4769-4823)+夹持感应(无料 goto ReWAIT,:4807-4813)；case START_CMD=解绑相机/喷嘴 `MhWaitForSafe(TAKE_CAM/TAKE_NOZZLE)`(:4840-4842)+WriteProfileInt 计数落盘(:4848-4851)+`nPlatformAutoRzero` 计数自动回零(:4859-4868)+治具翻回+`GoLoadPosition`(:4883) |
| DropOut | DABM.cpp:5167-5214+ | 退料路径：解绑→中途回上料位→治具归位（视觉失败"退料"模式的实现入口） |
| DispatchProcess | DABM.cpp:3015 | (nWp,nStep) 分发到 WorkProcess 重载/工艺步骤 |
| theCrashDumper.Enable | DABM.cpp:184 | 崩溃转储启用；mdump.cpp:84 `SetUnhandledExceptionFilter`、:130 加载 DBGHELP.DLL（MiniDump 落盘） |

> 线程完整台账（13 线程、创建/停止机制、事件闸门）唯一持有于 `docs/THREADS.md`（INDEX §5）；本表为速查摘录。

## 启动序列（InitInstance 实测）

1. 单实例互斥：`CreateMutexW(m_pszAppName)`，重复启动弹"只允许运行一个程序"（:82-83）。
2. MFC 初始化：CommonControls/OLE/RichEdit2/VisualManagerWindows/LoadStdProfileSettings(:87-120)。
3. `Init_Check()`(:122) 失败即退出——加载 配置文件.xml 与工程列表。
4. INI 计数恢复：注册表 `[settings]` 喷嘴耐久度/自擦拭/总空缺数/总空缺产品数/总空缺NG数/产量（:126-132；对应更新日志"产量计数双击清零"）。
5. CMFC 上下文菜单/键盘/Tooltip 管理器（:135-143）；左右工位位图（:145-146）。
6. SDI：`CSingleDocTemplate(IDR_MAINFRAME, CDABMDoc, CMainFrame, CDABMView)`（:150-158）。
7. 强制打开 `默认方案\<DefaultProjectName>.mdata`（FileOpen；不存在则 FileNew,:161-183）——命令行文件参数被覆盖。
8. 崩溃转储 Enable(:184)；创建 modeless `CStartUpDlg`(:189-194)；`PostMessage(WM_USER_UPDATEUI,0xe0,0)`(:195) 驱动 UI 状态刷新；`m_nCmdShow=SW_HIDE`(:161) 主窗口先隐藏（StartUpDlg 完成后显示——见开放问题）。

## 数据与状态

- 资源占用模型：`enum { TAKE_CAM=0, TAKE_NOZZLE=1 }`（DABM.h:74）；`m_nCurrentWP[TAKE_*]` 记录相机/喷嘴当前归属工位，0x03=空闲；跨工位互斥靠 m_hCamFree/m_hNozzleFree 事件。
- 流程状态：`enum { START_CMD=0, PROCESSING_READY, PROCESSING_START, CLEAN_PROCESSING_START, WAIT_BTN_START }`（DABM.h:86）与 DONE 梯 `START_DONE..RESUME_DONE`(:87)；`m_nSemiRun[nWp]` 每工位当前步。
- 工艺步枚举（DABM.h:89-92）：`BALL_PROCESSING_START, LASER_PROCESSING_START, LASER_CLEAN, BALL_READY, NOZZLE_CHECK, TRY_LASER, TRY_CHECK, DISC_HOME, DISC_ONEMOVE, BALL_TEST, BALL_END` + 各自 `_DONE`——焊接/送球/试光/转碟细粒度步骤。
- 半路恢复：`m_nSemiRun`+询问框（:5109-5118）对应更新日志"从异常恢复加工"。
- UI 通知：WM_USER_UPDATEUI/WM_USER_SHOWSTATUS/WM_USER_IOCHANGE/WM_USER_MOTIONPOS/WM_USER_HOMING/WM_USER_HOMED（散布，第 2/4 章交叉）。

## 对外依赖与接口

- 成员持有：`m_GgMotion`（CGgMotion）、`m_cParam`（CMachineParam）、`m_mapCamera`、`m_pStartupDlg`、事件/线程组——UI 各对话框经 `theApp.*` 直取（全局耦合，见风险）。
- 文档/视图：CDABMDoc（.mdata 读写→MachineParam 的 TaskNodeRW/ActNodeRW）、CMainFrame（菜单/状态栏/工具栏）、CDABMView（画面容器）。

## 开放问题/风险

- `Init_Check` 与 `AutoThread` 主体未精读（Init_Check 定义位置待定位；AutoThread 是全局调度器，预计含双工位协调）。
- 全局 `theApp` 直连 UI：`PostMessage` 与成员读写混合，线程边界不清（数据竞争风险高——工程上以 m_mutex[0..] 局部保护,:5108 附近可见）。
- `m_nCmdShow=SW_HIDE` 后主窗口显示时机在 StartUpDlg 完成逻辑里（StartUpDlg.cpp 未读）。
- mdump 的转储目录与命名策略未验证（mdump.cpp 仅确认 filter 安装）。
- LuckyBag(pOwner,nIndex) 参数包在多线程下的释放责任未审计。

---

# 主控界面

证据根目录 `DABM\` = `D:\GitHub\DABM\DABM\`。行号以 GBK(936) 解码后的源码为准。

## 1. 主界面布局（三分割器嵌套 + 三段 Tab 视图）

`CMainFrame::OnCreateClient`（MainFrm.cpp:81-108）建三层 `CSplitterWndEx`：

- `m_SplitterWnd` 2 行 1 列（:86）；(0,0) = `CHeadDlg`，`SetRowInfo(0, 50, 20)` → 顶部工具条高 **50px**（:87-88）。
- `m_btmSplitterWnd` 1 行 2 列（:91），挂在 (1,0)；(0,0) = `CleftTabbedView`，`SetColumnInfo(0, 400, 320)` → 左栏宽 **400px**、最小 **320px**（:93-94）。
- `m_rightSplitterWnd` 2 行 1 列（:95），挂在右格；(0,0) = `CMidTabbedView`（行高 **640**，:97/:99），(1,0) = `CRightTabbedView`（行高 **150**，:98/:100）。
- 句柄缓存：`m_pHeadDlg`(:102)、`m_pLeftView`(:103)、`m_pMidView`(:104)、`m_pRightView`(:105)；`m_bCreateSpl=TRUE`(:106) 后 `RecalcLayout(FALSE)`(:107)。
- `SetMenu(NULL)`（:72）、`SetTitle(_T("视觉定位修正"))`(:75)、`CenterWindow()`(:76)——**无菜单栏**，全部入口在按钮/右键菜单。
- `OnSize` 内 `return;`（:162）在其重算布局分支之前——运行时分割器尺寸自适应代码已停用（:163-170 为死代码）。
- `OperationMode(UINT)`（:491-512）：0 = 回零（`theApp.StartReturnHome()`，失败则 `PostMessage(WM_USER_HOMED, 0x07, -1)`）；1 = 复位后进入自动（要求 `m_nIsHomeEnd&0x01` 且 `!m_nCurrentRunMode`，先 `SetEStop(FALSE)` 再 `StartAuto(TRUE)`）；2 空。
- `EnableUpdate(short)`（:486-490）→ `m_pMidView->EnableUpdate`（MidTabbedView.cpp:271）。
- `ShowHomeProcessDlg`（:516-530）非模态 `CHomeProcessDlg`（回零进度窗）。
- `OnCreate` 里定时器（MainFrm.cpp:174-225）：`m_nCloseTimerId` 等待自动线程退出否则 `AddedProcessMsg(LOG_WARN,"自动任务尚未退出...")`(:178-187)；id 55 → `StartMotionCardMonitor(this)` 失败记 `LOG_ERROR`(:190-195)；id 66/77 → 轮询 `FindWindowEx(NULL,NULL,NULL,_T("运行界面"))`（海康 VisionMaster 窗口）最多 10 次后把它 `HWND_BOTTOM` + 隐藏(:196-222)。

### 1.1 左栏 `CleftTabbedView`（LeftTabbedView.cpp:91-122）
`CMFCTabCtrl` 风格 `STYLE_3D`（有滚动条时 `STYLE_FLAT_SHARED_HORZ_SCROLL`，:100），`AutoDestroyWindow()`(:108)：
1. `主视图` = `CMainCtrlDlg`(:110)
2. `工艺包` = `CProcessPackageDlg`(:111)
3. `焊接头` = `CMainDlg`(:112)
4. `调试` = `CDebugDlg`(:113)，并 `ShowTab(3, FALSE)` 隐藏(:119)
`EnableSwitch(FALSE)`(:120) 锁死手动切页；`OnUpdateDlg`(:129) 是转发器；`OnCloseTab`(:215-226) 收 `WM_USER_CLOSEWND(wParam=页号)` → `SetActiveView(0)` + `RemoveView`；`CreatSettingView(UINT nType)`(:181-208) 五个 case **全空**（功能未实装）。

### 1.2 中栏 `CMidTabbedView`（MidTabbedView.cpp:96-357）
唯一同时接 4 类消息的视图（:33-36）：`WM_USER_UPDATEUI/CLOSEWND/SHOWIMAGE/ROI`。`OnUpdateDisplay`(:193-216) 把 `WM_USER_SHOWIMAGE` 广播给 `m_vpDisplayWnd` 里所有相机子窗，`lParam==3` 时记 `LOG_WARN "相机%d：停止实时采集"`(:210-211)。`OnUpdateROI`(:218-241) 从 `pContain->pWnd->GetViewTracker()` 取回 ROI，写回 `theApp.m_cParam.vMark[(tab<<16)|(container<<8)|roiIdx]`(:236-237)。其余能力：`SetViewNum`(:244)、`SetImgWndDocked`(:253)、`SetMainCCD`(:262)、`SetCCDViewStyle`(:280)、`EnableImageViewBasicInfo`(:290)、`EnableLMoveFromImageInfo`(:357)。`OnInitialUpdate` 关闭页签拖拽 `EnableTabSwap(FALSE)`(:168)。

### 1.3 右栏 `CRightTabbedView`（RightTabbedView.cpp:90-118）
`AutoDestroyWindow(FALSE)`(:107) + `HideSingleTab()`(:108)；页 1 `消息日志` = `CMsgOutPutDlg`(:109)，页 2 `平台手动` = `CMotionDlg`(:113)；`EnableSwitch(FALSE)`(:117)。`OnUpdateDlg`(:126-156)：`nWnd=wParam>>4`，非 0 → 转发给第 `nWnd-1` 页并带 `wParam&0x0f`(:129-135)；`wParam==0/1` → `ShowTab(wParam,lParam)`(:140-145)；`0x0A` → 广播 `WM_USER_UPDATEUI 0` 给所有页并按 `GetUserType()==2 || (GetUserType() && !m_nCurrentRunMode)` 开关切页(:146-152)。
另有 `BottomTabbedView.cpp:30-31`（同样接 UPDATEUI/CLOSEWND）——**未出现在 OnCreateClient 中**，当前不在布局里。

## 2. 工具栏 / 按钮 → 功能映射

### 2.1 顶部工具条 `CHeadDlg`（HeadDlg.cpp:46-65 消息映射，27-43 DDX）
| 控件 | 处理 | 功能与保护 |
|---|---|---|
| `IDC_MFCBUTTON_USER`(:50) | `OnBnClickedMenubuttonUser`(:88-91) | `theApp.UserLogin()` 登录/权限 |
| `IDC_MFCBUTTON_HOME`(:55) | :169-177 | `pFrame->OperationMode(0)` 回零；`theApp.m_bNeedClose` 时连弹三次“请重启程序后再操作！”并返回(:171-174) |
| `IDC_BUTTON_AUTO`(:52) | :179-195 | **按按钮标题文本判断状态**：含“进入自动”→`StartAuto(TRUE)`，否则 `StartAuto(FALSE)`；点击记 `LOG_DEBUG`(:185) |
| `IDC_BUTTON_STOP`(:53) | :197-203 | `StopAutoRun(FALSE)`；`m_nCurrentRunMode&0x0f` 再 `SetEStop()` |
| `IDC_BUTTON_RESET`(:54) | :205-213 | 禁按钮 → `thread([]{theApp.ResetSts();}).detach()` → `SetTimer(2,1000)` 1 秒后恢复（:393-396） |
| `IDC_BUTTON_VIEWCFG`(:51) | :163-167 | `theApp.OnViewLaserParamDlg()` |
| `IDC_BUTTON_IOVIEW`(:59) | :421-425 | `theApp.OnViewIODlg()`（IO 表） |
| `IDC_BUTTON_HOMESET`(:57) | :427-433 | 模态 `CHomeSettingDlg` |
| `IDC_BUTTON_DATAVIEW`(:60) | :435-441 | 模态 `CEventsManage` |
| `IDC_BUTTON_SAVECFG`(:56) | :216-228 | 非模态 `CPrjFileMng`（工程文件管理）；`GetUserType()==0` 或自动线程存活时禁止 |
| `IDC_CHECK_N2`(:61) | :444-453 | 氮气电磁阀：仅 `Ou_Emv_N2<16` 时 `SetOutput(Ou_Emv_N2+1, check)` |
| `IDC_STATIC2` 双击(:62) | :456-460 | 激光复位脉冲 `SetOutput(Ou_LaserReset+1, TRUE, 10, MC_GPO)`（10ms） |
| `IDC_STATIC3` 单击(:63) | :462-470 | `CMyMessageBox("确定焊接头已经人工处理并准备好了？","重要提示",MB_YESNO,5)`，确认后灭闪烁并 `PostMessage(主框架, WM_USER_UPDATEUI, 0x10, 1)` |
| `IDC_STATIC4` 单击(:64) | :474-482 | 喷嘴寿命复位：`m_BaseCfg.nDurability = nMaxDurability` 并 `WriteProfileInt("settings","喷嘴耐久度",nMaxDurability)` |
- 外观：`OnInitialUpdate`(:93-160) 按 DPI 建“微软雅黑”粗体字体（`dpi*0.0139*16`，:98-105），四个状态 `CLabel` 文本色 `DarkBlue`/底色 `FloralWhite`(:107-156)，按钮字色 `DarkOrange`；末尾 `PostMessage(WM_USER_UPDATEUI, 7, 1)`(:159)。
- `CHeadDlg::OnUpdateDlg` 代码表（:304-381，返回 1）：`0` 按钮可用性（自动按钮需 `m_nIsHomeEnd&0x01`，:312）；`1` 产量文本（`m_Digitstr.SetText` 已注释，:319-320）；`2` `m_lStatus[2]` 显示+闪烁（焊接头人工处理提示）；`3` SAVECFG 使能并顺带点击；`4` 自动按钮标题切“进入自动/退出自动”(:331-340)；`5` **压差**：`m_lStatus[0]` ← `(short)(lParam&0xffff)`，格式 `%5d`，**无 break 直接落入 case 6**(:341-344)；`6` 激光控制板状态：`m_nBallAlarm&0x10`→“故障”，否则 `m_nIsLaserReady`→“正常”，否则“发射”(:344-352)，并按 `nMaxDurability/nDurability` 让 `m_lStatus[3]`（“请及时更换喷嘴”，:157）闪烁并右对齐 150px(:353-374)；`7` 氮气泡勾选态。
- `OnTimer`(:384-409)：id 1 恢复 AUTO、2 恢复 RESET、3 恢复 SAVECFG、4 空、5 恢复 DATAVIEW（均为 1s 防抖）。

### 2.2 左栏主视图 `CMainCtrlDlg`（MainCtrlDlg.cpp:67-91）
- `ON_COMMAND_RANGE(MENU_BEGINID, MENU_ENDID, OnCommandMy)`(:71) —— 树/右键菜单命令统一入口；处理函数 :1911-2383，起始有 `if ((nID >= VIEW_STYLE) && (nID < MENU_ENDID))`(:1913)；右键菜单由 `OnContextMenu`(:1588-1909) 构造（多处 `menu.AppendMenuW(MF_STRING, MENU_ENDID, "***********")` 作分隔，:1622/:1624/:1637/:1704/:1706）。
- 范围按钮：`ON_CONTROL_RANGE(BN_CLICKED, IDC_BUTTON_PUSH_BALL, IDC_BUTTON_SHOT, OnBnClickedButtonPushBall)`(:72)、`(IDC_BUTTON_BOTTOMCHECK, IDC_BUTTON_NOZZLE_CLEAN, OnBnClickedButtonNozzlePos)`(:73)、`(IDC_RADIO1, IDC_RADIO2, OnBnChangeWP)`(:74)（工位单选，`DDX_Radio(pDX, IDC_RADIO1, m_nCurWP)` :58）。
- 独立按钮：`IDC_BUTTON_REDLIGHT`(:75→:360)、`IDC_BUTTON_STOP`(:76→:464)、`IDC_CHECK_AUTOCLEAN`(:77→:2630)、`IDC_CHECK_DISABLESAFE`(:78→:2653)、`IDC_BUTTON_YLOAD`(:79→:2707)、`IDC_CHECK_LCERRORMOD`(:80→:2638)、`IDC_BUTTON_FLIP`/`IDC_BUTTON_CLAMP`（静态位图按钮，`ON_STN_CLICKED` :89-90→:2917/:2891）。
- 任务树 `IDC_TREE1`（:82-84 `NM_CLICK`/`TVN_ITEMCHANGING`/`TVN_GETINFOTIP`）+ 参数网格 `IDC_GRID_PD`（:85-87 `NM_CLICK`/`NM_DBLCLK`/`GVN_ENDLABELEDIT`）；`OnInitialUpdate`(:96)、`UpdateTreeData()`(:492 全量)/`UpdateTreeData(short,BYTE)`(:716 增量)、`AddTask/AddAct/AddTaskArray`(:1294-1461)、剪贴板 `TaskCopy/TaskCut/TaskPaste/ActCopy/ActCut/ActPaste`(:2454-2628)、`PasteTask/PasteAct(COleDataObject&)`(:2385/:2420)。
- 手动出球保护（`OnBnClickedButtonPushBall` :281-337）：`m_nSemiBallRun ^ CMainApp::STANDBY` → `LOG_WARN "任务进行中...请稍后再试"` 并返回(:285-290)；随后禁用自身按钮、`ResetEvent(m_hStopRun)`(:291-292)；未选激光通道时取 `vSprayChanel.at(0)` 并按 `fLaserMaxVolt*0.1` 缩放三路功率(:293-300)。

## 3. `WM_USER_*` 定义与分发（全部定义在 stdafx.h:756-775）

`WM_USER_SHOWTRACKER 0x100`、`INVALIDATE 0x101`、`SHOWIMAGE 0x102`、`PROCESS_MESSAGE 0x103`、`IOCHANGE 0x104`、`MOTIONPOS 0x105`、`HOMING 0x106`、`HOMED 0x107`、`MOTIONSTATUS 0x108`、`SHOWERRORINFO 0x109`、`UPDATEUI 0x10A`、`ROI 0x10B`、`TIPS 0x10C`、`SHOWPROCESS 0x10D`、`CLOSEWND 0x10E`(:758-772)；USBLMC 热插拔 `0x011/0x012` 与 `0x1F4/0x1F5`(:756-757,:774-775)。

### 3.1 `WM_USER_UPDATEUI`（跨 20+ 视图的“刷新总线”）
- **框架级**：`CMainFrame::OnUpdateMainFrm`（MainFrm.cpp:260-378）是转发中枢：`1` 标题=`"双工位锡球焊-<版本>-<工程>-<用户>"`(:265-267)；`2`→左栏 `0x12`；`3`→左栏 `0x37/0x11/0x21` + 自激 `1`(:272-277)；`4`→左栏 `0x16`；`5`→`UpdateHeadDlg(5,lParam)`（压差）+ 左栏 `0x33`(:281-284)；`6`→左栏 `0x13`；`7`→`m_pMidView->EnableLMoveFromImageInfo/EnableRMoveFromImageInfo`（按 `nImgMoveMode` bit0/bit1，:288-299）。
- **Tab 容器二次分发约定**：`wParam = (目标页+1)<<4 | 子代码`，见 MidTabbedView.cpp:130-135、RightTabbedView.cpp:129-135（LeftTabbedView 同款转发）。
- **`CMainCtrlDlg::OnUpdateDlg`**（:126-268）：`nIndex = wParam & 0xff`(:132)，`bEnable = GetUserType() && !m_nCurrentRunMode && lParam`(:133)。case `0` 手动按钮使能（出球/清理需 `m_nIsHomeEnd&0x01`，:142-148）；`2`→落入 `1`（`SetCheck(bAutoClean / nLocErrorMode)` + 依 `m_nViewStyle` 在树(`UpdateTreeData`)与网格(`UpdateVarList`)间切换，:150-169)；`3` 产量 `m_lStatus.SetText("产量：%d")` ← `nlQuantity[1].load()`，并在 `m_nCurWP^lParam` 时更新“上次加工/平均耗时”(:170-177)；`4/5` → `OnUpdateSts(nIndex&1, lParam)`(:178-182)；`6` 翻转气缸位图（依 `In_Cylinder[wp][0/1]`，未知态用 `m_UnknowBitmap`，:183-202）；`7` 夹持气缸位图（`In_ClampCylinder` 两位组合，`case 3:"已夹持"` 已注释，:203-228）；`8` `IDC_PICT00` 绿/灰 P/N 灯（`In_ClampCylinder[0] | (m_bDebugNum&1)`，:229-238）；`9` 空；`10` 变量列表模式→`OnUpdateSts(m_nCurWP, lParam+1, 1)`；`11/12/13`→`UpdateTreeData(lParam, nIndex-10)`(:241-251)；`0x10-0x14`、`0x20-0x24` 为**空占位**(:252-262)；结束 `SAFE_DELETEOBJ(old)`(:265)。
- 其他视图各自有 `OnUpdateDlg`：ActionDlg.cpp:42、BottomTabbedView.cpp:30、DrawMapView.cpp:87、DrawLabelDlg.cpp:40、DebugDlg.cpp:36、DataExChangeDlg.cpp:46、FlowJumpDlg.cpp:35、DrawToolDlg.cpp:39、EventsManage.cpp:47、HeadDlg.cpp:49、HomeSettingDlg 无、IOStatusDlg.cpp:47、LeftTabbedView.cpp:30、LightCtrolDlg.cpp:42、MainCtrlDlg.cpp:88、MyContainer.cpp:78、MsgOutPutDlg.cpp:36、MotionDlg.cpp:52、ReBallingDlg.cpp:53、PrjFileMng.cpp:43、MidTabbedView.cpp:33、PPTaskDlg.cpp:34、ProcessPackageDlg.cpp:38、RightTabbedView.cpp:30、TaskDlg.cpp:52、ReferImgMng.cpp:42、TunDlg.cpp:50、VarManageDlg.cpp:42、VisionTaskDlg.cpp:48。

### 3.2 `WM_USER_IOCHANGE`
**只在 `CMainFrame::OnIochange` 处理**（MainFrm.cpp:29 注册，:580-695 实现）——运动卡输入变化位图 `lParam` 驱动的集中互锁：
- `In_N2`（`<MAX_INPUT_PORT`）无信号 → `m_nBallAlarm |= 0x08`；有信号清 0x08(:586-601)。
- 安全光幕整段在 `/*abandon ... */` 注释内（:602-622，含 `StopAutoRun(TRUE)`、`Ou_TowerAlarm` 2500ms 蜂鸣）——**该保护已弃用**。
- `nLaserType==0` 时读 `In_LaserReady`→`m_nIsLaserReady`，`In_LaserAlarm` 拉低 → `m_nBallAlarm |= 0x10`(:623-637)；`bPopAlarm` → `theApp.SetBallAlarm()`(:638-639)。
- 气缸输入命中（`lParam & nCount`，`nCount` 由 `In_Cylinder` 中 `<16` 的端口拼位）→ 向**左栏**投 `WM_USER_UPDATEUI 0x16`；夹持气缸同款分支被注释（:640-656）。
- `In_ExtStop` 上升沿计数（`GetInputCounter`+`EnableInputCounter`）→ `StartAuto(FALSE)` + `LOG_DEBUG "设备停止按钮触发"`(:659-668)。
- 自动线程存活时：先 `CheckGateSts()` 失败即 `StartAuto(FALSE)`(:671-675)；再对 `In_ExtStart[0..1]` 外部启动，若 `m_bWaitforTrigger[i]&0x01` → `SetEvent(m_hOneCycleStart[i])` + `LOG_DEBUG "%c工位外部启动按钮触发"`(:676-692)。
- 其他 IO 相关：`WM_USER_SHOWERRORINFO` 由 MainFrm.cpp:32（→:720）与 ErrorInfoDlg.cpp:36 双端处理；`WM_USER_MOTIONPOS` 仅 MainFrm.cpp:31（→:697-719，向右上 `0x020|0x03`，`lParam&DISC_AXIS_INDIC`）；`WM_USER_HOMED` 仅 MainFrm.cpp:30（→:539）；`WM_USER_HOMING` 仅 HomeProcessDlg.cpp:34；`WM_USER_SHOWIMAGE` 由 CameraView.cpp:35、ImageView.cpp:72、MyContainer.cpp:77、MidTabbedView.cpp:35 处理；`WM_USER_ROI` 由 ImageView.cpp:73、MidTabbedView.cpp:36；`WM_USER_INVALIDATE` 由 ImageDisPlayer.cpp:70；`WM_USER_PROCESS_MESSAGE` 由 ProcessingDlg.cpp:37；`WM_USER_CLOSEWND` 由 MainFrm.cpp:33 + Left/Mid/Bottom TabbedView。
- **`WM_USER_SHOWTRACKER`、`WM_USER_TIPS`、`WM_USER_MOTIONSTATUS`、`WM_USER_SHOWPROCESS`、`WM_USER_USBLMC_*`：本次检索未发现任何 `ON_MESSAGE` 处理者**（未见证据）。

## 4. 日志分级与消息日志窗

- 级别枚举 `enum LOGTYPE { LOG_INFO = 0, LOG_WARN = 1, LOG_ERROR = 2, LOG_DEBUG = 3 }`（Include\Logger.h:75-79）——注意 `LOG_DEBUG` 数值最大（“更啰嗦”而非“更高严重度”）。
- 唯一写入口 `CMainFrame::AddedProcessMsg(BYTE nType, CString Info, BOOL bClear = FALSE)`（MainFrm.cpp:227-245）：空串直接返回；加 `[HH:MM:SS.mmm]:` 前缀(:233-237)；`theApp.m_cParam.bSaveLog` 为真时 `g_Logger.WriteLog((LOGTYPE)nType, TIME_NONE, Info)`(:238-239)；**`(nType > LOG_ERROR) && (2 != theApp.GetUserType())` → 丢弃**(:240-241)，即 `LOG_DEBUG` 只对管理员（权限 2）可见；最终 `m_pRightView->m_pDlgMsg->AddedStatusMsgNoneT(Info, bClear)`(:243-244)。
- 反向索引：`DABM\*.cpp` 内 `AddedProcessMsg(LOG_DEBUG` 与 `(LOG_WARN` 各 60 处、`(LOG_ERROR` 40 处（计数自 GBK 全文匹配，含被注释行）。
- `CMsgOutPutDlg`（MsgOutPutDlg.cpp，220 行）：`AddedStatusMsg`(:76-94) 带时间前缀、`AddedStatusMsgNoneT`(:95-109) 不带（框架已加过）；两者都 `ScopedLocker<CCriticalSection> ll(m_Critical)` + `m_cListMsg.AddTail(... + "\r\n")` + `PostMessage(WM_USER_UPDATEUI, 1, 0)`；`bClear` 为真时只投 `(1,1)`。消费者 `UpdateStatusMsg(BOOL bClear)`(:111-135)：清空 → `m_cListMsg.RemoveAll()` + `m_wndOutputMsg.ResetContent()`；否则把队列**全部搬空** `AddString` 到列表框，再 `SetTopIndex(GetCount()-5)`(:131-132) 实现“留 5 行余量的自动跟随滚动”。`OnUpdateDlg`(:40-74) 尾部还有一段按 `GetCount()` 修正 `nlast` 的滚动逻辑(:60-67)。清屏入口：`AddedStatusMsg(NULL, TRUE)`(:235)。
- `CMainFrame::DeleteProcessMsg`(:247-251) → `m_pDlgMsg->DeleteProcessMsg()`。
- 弹窗式告警走另一条路：`theApp.AddedErrorMsg(...)`（HeadDlg.cpp:172、MainFrm.cpp:614 注释内）与 `CMyMessageBox`（HeadDlg.cpp:465）。

## 5. IO 状态表刷新机制（`CIOStatusDlg`，IOStatusDlg.cpp，187 行）

- 注册：`ON_MESSAGE(WM_USER_UPDATEUI, OnUpdateDlg)`(:47)、`ON_CONTROL_RANGE(BN_CLICKED, IDC_CHECK00, IDC_CHECK17, OnOutPut)`(:46)——18 个输出复选框可直接手动写端口。
- **周期轮询，非事件驱动**：`OnTimer` 只有 `case 3`（:98-135）：`GetInput(ALL_CH, uOutValue, MC_GPO)` 取全部输入后 `uOutValue = 0x0ffff & ~uOutValue`（**输入低有效**，:101-102）；逐位 `GetGPInput(i)` → `m_btnStatic[i].SetImage(IDB_LED_ON / IDB_LED_OFF)`(:106-108)；仅在 `uoldValue ^ uOutValue` 变化时同步输出复选框勾选态（`static LONG uoldValue(0x0ff)`，:91/:109-112）；`InvalidateRect(&rc,FALSE)`（`IDC_STATIC_1` 区域，:96-97/:114）。
- 轴/报警灯：`GetSensorState(ALL_AXES, i, nStatus)` 三传感器组 × XYZ，位 `j` 与 `3+j` 分别点 `m_lStatus[i+3*j]` / `m_lStatus2[i+3*j]`，异常 `DarkRed`、正常 `DarkGreen`(:117-126)；`nAlarm = 0x03f & m_GgMotion.m_nAlarm` 点亮 6 个报警灯（`m_lStatus[9..11]`、`m_lStatus2[9..11]` 取 bit0-5）(:116/:127-132)。
- 定时器生命周期：`OnUpdateDlg` `wParam==1` 时若 `theApp.m_nHwReady` 则 `SetTimer(3, 400, NULL)`（周期 **400ms**，:163-166）；`OnClose` → `KillTimer(3)`(:139-144)；`OnShowWindow(FALSE)` → `KillTimer(3)`(:146-152)。`wParam==0` 时按 `GetUserType() && !m_nCurrentRunMode` 使能 16 个输出复选框(:156-162)。`OnOutPut`(:171+) 同样以该权限/运行态条件先行拦截。
- 事件侧的 IO 变化不经此窗：由 `CMainFrame::OnIochange` 处理业务互锁，再投 `WM_USER_UPDATEUI 0x16` 给左栏刷新气缸位图（见 §3.2）。

## 6. 状态栏（`Include\CustomStatusBar.cpp`）
- `CCustomStatusBar : public CStatusBar` 的“淡入淡出/闪烁”通用实现：`FADE_TIMER_ID = 1000`、`FADE_TIME_INTERVAL = 100`（ms）(:56-57)；`ManageTimer(bool)` `SetTimer(FADE_TIMER_ID, FADE_TIME_INTERVAL)`(:247-257)；`AlphaDraw(CDC*, CString, int nPaneNumber, CRect*)`(:111-) 用双内存 DC 叠字（源色 `m_clrPaneTextSourceColor`、目标色 `m_clrPaneTextDestColor`，:180-183）；`FadeStep()`(:353)、`DrawItem(LPDRAWITEMSTRUCT)`(:416/:435)、`OnTimer` 只对 `FADE_TIMER_ID` 调 `FadeStep`(:450-457)；对外 `InvalidatePane`(:248)、`SetPaneTextSourceColor`(:289)、`SetPaneTextDestinationColor`(:301)、`SetPaneBackgroundColor`(:312)、`EnablePaneFlashBounce`(:323)、`EnablePaneFlashing`(:333)、`CalculateWidthForText`(:98)。
- **未见证据**：在 `DABM\*.cpp`、`DABM\*.h` 中检索 `CCustomStatusBar` 返回 0 命中；`MainFrm.cpp`/`MainFrm.h`/`DABM.cpp` 内也无 `m_wndStatusBar`/`StatusBar` 创建代码（`SetMenu(NULL)` 后框架无菜单/状态栏）。即该状态栏类当前**未被主控界面实例化**。界面上的“状态”实际由 `CLabel` 承担（Label.h:31 `IsFlash()`、:43 `FlashText(BOOL)`；HeadDlg 用它显示压差/激光板状态/喷嘴寿命，MainCtrlDlg 用它显示产量）。

## 7. 未启用或存疑代码
1. `CMainFrame::OnSize` 提前 `return;`（MainFrm.cpp:162），其后分割器重算（:163-170）永不执行。
2. 安全光幕 IO 互锁整段 `/*abandon */` 注释（MainFrm.cpp:602-622）；夹持气缸 IO→UI 通知注释（:648-656）。
3. `CMainCtrlDlg::OnUpdateDlg` 的 `0x10-0x14`、`0x20-0x24` 空 case（:252-262）与 `case 9: break;`（:239-240）为占位；夹持“已夹持”态注释（:222-225）。
4. `CHeadDlg::OnUpdateDlg` case 5 缺 `break`，落入 case 6（:341-344）——压差更新顺带刷激光状态，属可疑 fall-through。
5. `CHeadDlg::OnUpdateDlg` case 1 的产量控件 `m_Digitstr.SetText` 注释（:320）；`m_BtnData.ShowWindow(nShowGlobalData)` 注释（:144）；`OnTimer case 4` 空（:401-402）。
6. `CleftTabbedView::CreatSettingView` 五个 case 全空（LeftTabbedView.cpp:186-198），`OnViewSetting` 体为空（:210-213），`OnPaint` 的 `RedrawWindow` 注释（:233-234），`OnActivateView` 空（:237-240）；`ShowTab(1, FALSE)` 亦注释（:118）。
7. `CMidTabbedView::OnUpdateDlg` `case 2/3` 空（:147-150）；`OnUpdateDisplay` `case 0/1/2` 空（:203-208）；`CRightTabbedView::OnSize` 的 `MoveWindow` 注释（:184）。
8. `BottomTabbedView` 存在完整消息映射（:30-31）但未在 `OnCreateClient` 挂载——疑遗留/待启用面板。
9. `CCustomStatusBar` 无引用（见 §6）。
10. 多处 `// TODO:` 空注释（MainCtrlDlg.cpp:128、HeadDlg.cpp:96/165/423/446、MainFrm.cpp:171、MsgOutPutDlg 未见）。
11. `WM_USER_SHOWTRACKER/TIPS/MOTIONSTATUS/SHOWPROCESS/USBLMC_*` 定义了但无处理者（见 §3.2）；`WM_USER_USBLMC_*` 用了括号形式 `(WM_USER + 0x011)` 而其余宏不加括号（stdafx.h:756-758），在表达式中使用时优先级不同，属隐患。

---

# 机器参数与配置持久化

## 职责

- 全局单例参数中心：`CMachineParam`（MachineParam.h:73，291 行头文件）承载全部机器/工程/标定/IO 映射参数，被 theApp 与各对话框共享。
- 三种持久化通道并存：① `配置文件.xml`（pugixml，中文键值平铺，root `<DABM>`）；② POD 结构二进制（`AppCfg`/`ProjectCfg`/`_FIXEDPOS`，MachineParam.h:20-71，含 `bReserve/fReserve` 占位扩展）；③ 任务/动作节点二进制流（`TaskNodeRW/ActNodeRW(CFile*)`，MachineParam.h:103-104）。
- 工程（项目）管理：`PrjFilesOP/ChangePrj/CreateNewPrj/PrjMng/CreatePrjFolders/FindPrjFolders`（MachineParam.h:93,112-115），`默认方案/` 文件夹即工程目录，`nPrjNum` 当前工程号（:75,97）。
- 原子保存：`SaveDocumentAtomic(doc, finalPath, indent, flags)`（MachineParam.h:77）对应"每次保存先备份 .bk"（更新日志 2023.01.09；运行目录可见 *.bk）。
- 修改记录深度 `nModifyRecord`、`AutoDeleteRecordFiles`（:235,101）支持配置版本回滚。

## 关键数据结构（真身）

| 结构/成员 | 位置 | 含义 |
|---|---|---|
| `_FIXEDPOS` | MachineParam.h:20-28 | 固定点位：dZPosition[2] 待机安全高、dTryLaser[2][3] 试光、dLaserCheck 试光检查、dScanCheck 扫码检查、dNozzlePolish 擦拭位 |
| `AppCfg` | MachineParam.h:30-43 | 机器级：nModeSupport(视觉/打标/固高模块开关)、nDurability、dLCCDOffset[2][3] 激光相机偏移、dNozzleClean、内嵌 _FIXEDPOS |
| `ProjectCfg` | MachineParam.h:45-71 | 工程级：Magic[2] 魔数、uGridCol/szGridCell 阵列网格、`TC_Parameters TcParameters` 激光能量参数表、bAutoClean/bAutoCleanEx 自动清洗/擦拭、bFixedPosMode/bFixedN2Mode 全局vs项目、nSupplyN2 独立供气压、`nLocErrorMode` 异常模式(0跳过/1人工/2退料,:57)、fClimbHeight[3](相机/喷嘴/换行爬升,:63)、dFixedOffset 治具高度差 |
| IO 映射 | MachineParam.h:130-174 | 输入位索引：In_SafetyInterLock/In_SafetyAlarm(光幕)/In_SafetyBackGate[4]/In_N2/In_GateLimitP,N/In_LaserReady,Alarm/In_ExtStop/In_ExtStart[2]/In_Sensor[2][2]治具感应/In_Cylinder,In_ClampCylinder[2][2]/In_Home[2]；输出：Ou_ZBreaker,GateBreaker,OpenGate,CloseGate,TowerRed,Yellow,Green,Alarm(灯塔),Emv_N2/Air(电磁阀),LaserRed,Emg,Enable,On,Reset,Cylinder,ClampCylinder,DA_Laser,DA_N2 |
| 功能开关字节 | MachineParam.h:183-215 | nFollowLaser 追光(:185)、nDisksolderMode 送球模式(触发时/完成后,:192)、nLaserType(0常规/1QCW/2QCW阉割,:195)、bSafetyHeight、nEnableSafetyDev(安全光幕,bit0/bit5 见 HomeSettingDlg)、nStopMode(异常停:当前/下一点,:201)、nDbOffset 左右独立偏移(:202)、nCheckSensor 对射传感器、nEnableCylinder 翻转气缸(:204)、nAxDirType 轴安装方向(左下/右上,:205)、nEnableHikLight 海康光源、nKqMode/nKqSkip 空缺策略(:207-208)、nActVision/nEnableMulitVision 多重视觉、nFlipHomeOverTime、nStagesHomeMode(ORG/LMT组合,:212)、nVisionFailedDropOutMode(:215) |
| 时间/阈值 | MachineParam.h:217-247 | uGateDelayTime 门动作时间(:218,对应调试命令"配置:门动作时间=")、nEmptyBall 无球阈值、nSupplyN2/nSupplyN2Low、nFallOverTime 落球超时、nLaserOnDelay(2) 出光延时、nSnapDelay=150/nSnapAfterDelay=120 拍照前后延时、nCleanTime/nCleanPower 清洗激光、nAutoHome=360min 翻转定时回零、nAutoCleanTimes=5000/nAutoCleanExTimes=500 定期清洗/擦拭间隔、nTaskOverTime=30000 任务点超时、nTimelimit=5000 出光时长限制、nPlatformAutoRzero 计数自动回零、nMaxDurability=500000 喷嘴耐久、`atomic_uint nlQuantity[2]` 双工位产量计数(:246) |
| 运动参数 | MachineParam.h:254-270 | fPosError=10 到位精度误差、fTolerance=0.1 安全位容差、dTolerance_zUp/zAbs、dSoftLimit[6][2] 六轴软限位、HOME_VEL/ACC[4]、Run_VEL/ACC[3](空跑/加工/碟片旋转)、SingleAx_VEL/ACC[3](X/Y/Z)、nPPU/rPPU 脉冲分辨率 |
| 视觉/标定 | MachineParam.h:251-283 | fAngle 坐标系相位角、fupxu/fupyu=0.001 默认像素精度、dVisionOffsetX/Y/Angle、`std::vector<double> m_CalibMatrix`(:274)、`CALIBRACTION_NODE vClibration`(:283) |
| 加工通道 | MachineParam.h:279-287 | `std::vector<SprayBallDataPackage> vSprayChanel`——注释"提供64套加工参数"（喷球/锡球通道包）；`vTaskPoint[2]` 每工位当前任务节点；`PpMap UserPP/UserCPP` 用户点位映射；`vMark: Obj_Cfg` 界面图形标记；`vLightValue<BYTE,USHORT>` 光源亮度通道 |
| 状态颜色 | MachineParam.h:275 | `cfg_RunColor`:0禁用/-1待加工/2加工中/3成功/4异常/5视觉异常（对应"开放状态指示器颜色自定义"更新日志 2022.03.25） |

## 配置文件.xml / 标定文件.xml（实测结构）

- `x64\Release\配置文件.xml`：root `<DABM>`(:2)，平铺中文元素（`<IO配置>`:9、`<N2反馈模拟口>`、`<Z1轴刹车>`、`<Home_Vel_X>`:141、`<Z轴_安全位容差_上>`:167…）——即上表成员的 XML 投影；写回经 SaveDocumentAtomic+`.bk`。
- `x64\Release\标定文件.xml`：root `<CalibInfo>`，`CalibInputParam` 下类型化参数：`CreateCalibTime`、`CalibType=NPointCalib`、`TransNum=9`（9点平移标定）、`RotNum`、`TransError=0.31751525`、`RotError`——相机-运动 N 点标定结果；程序侧对应 m_CalibMatrix/vClibration。

## 对外依赖与接口

- pugixml（读写 XML）、CFile 二进制（TaskNodeRW/ActNodeRW 供 .mdata 文档流）、Shell（工程文件夹）。
- 消费方：几乎所有对话框（HomeSettingDlg 读写 HOME_VEL/nAutoHome 等）、GgMotion（软限位/速度）、VisionTaskHandle（延时/阈值）、MachineParam 持有 Use_Camera/Use_CommDev（:125-126，相机与通讯设备开关结构）。

## 开放问题/风险

- `AppCfg/ProjectCfg` 二进制的落盘位置（DABM.dat? Res.Bin?）未在 cpp 侧验证；Magic[2] 版本迁移策略未知。
- `SprayBallDataPackage`/`TC_Parameters`/`CALIBRACTION_NODE`/`PpMap` 定义在别的头（待第 6/9 章补全）。
- `bReserve/nReserve/fReserve` 占位区随版本挪用（如 nLocErrorMode 出现在 bReserve 后），旧 XML 与新结构兼容靠 `nVersion`(:70,260)——升级迁移逻辑未读。
- `nDebugMode`(:239) 语义与调试命令解析入口在别处（第 10 章）。
- 参数名 XML↔成员映射表（LoadParameter/LoadXmlParameter 逐键）未展开，量大且低价值（MachineParam.cpp:~400-1200 区段）。

---

# 运动控制

## 职责

- 封装固高 GTS 运动控制卡（链接 `gts.lib`，GgMotion.h:8；调用 `GT_Open/GT_Reset/GT_Close`，GgMotion.cpp:96-114），向上层 `theApp.m_GgMotion` 提供：设备与轴初始化、插补坐标系、点位/轨迹运动、回零、I/O 与 AD/DA、激光能量控制、状态监视线程。
- 插补采用双坐标系 FIFO + 前瞻：`m_nCrdPrm[2]`、`m_nCrdAxis[2][4]`、前瞻缓冲 `m_tForeData[2][200]`（GgMotion.h:79-92）。
- 单位换算由每轴分辨率 `m_dAxisResolution[]`（PPU）完成：`UnitToPulse/PulseToUnit/UnitToCrd`（GgMotion.cpp:216,222,231）。
- 10ms 轮询线程镜像输入位变化、轴/坐标系状态，并回发 UI 消息（GgMotion.cpp:2974-3050）。
- UI 层只做手动移动、回零设置、回零进度显示；不含轨迹规划（MotionDlg.cpp、HomeSettingDlg.cpp、HomeProcessDlg.cpp）。
- `IMontionHandler` 是可替换运动后端的函数指针抽象（InitAllAxis/AxisHome/GetAxisCoor/AxisMoveTo/MoveTo/IsAxisMoving/StopAxisMoving/SetAxisSpeedParam，IMontionHandler.h:13-20）；当前主链路直接依赖 `CGgMotion`，未见该接口被实例化（GgMotion.h:55 无继承关系）。

## 关键类与函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| CGgMotion | GgMotion.h:55 | 运动卡封装类；私有成员 `m_Thread`、`m_pWnd`、`m_bInit`、`m_lockport`（GgMotion.h:132-138） |
| InitDevice / LoadConfig / CloseDevice | GgMotion.cpp:101 / 166 / 87 | 开卡、加载 .cfg、清状态、`GT_ZeroPos`、`GT_AxisOn`、`GT_SetStopDec(10,150)`、`GT_SetAxisBand(10,10)`、软限位放开到 0x7fffffff/0x80000000，最后 `GT_SetLaserMode(card,0)`（:114-161） |
| SetEStop / AxStop / iAxStop / AxCrdStop | GgMotion.cpp:238 / 251 / 277 / 290 | 急停与停止；坐标系停止同时 `GT_CrdClear` 并清 FIFO（:265-270） |
| AxMovePtp / AxMoveP / AxVelMove / AxMoveEx | GgMotion.cpp:510 / 574 / 617 / 668 | 单轴梯形（`GT_PrfTrap`+`GT_SetTrapPrm`+`GT_SetPos/Vel`+`GT_Update`）与 jog（`GT_PrfJog`+`GT_SetJogPrm`，:638-653）；每次启动前 `GT_SetDiReverseCount(MC_ARRIVE,...)` 复位到位计数（:538） |
| RuninConfig / RuninConfigRel / CheckRuninConfig | GgMotion.cpp:1148 / 1276 / 1133 | 建立 2/3/4 维坐标系（`dimension`、`profile[]`、`setOriginFlag=1`），`GT_SetCrdPrm`、`GT_SetCrdStopDec(10,100)`，前瞻 `lookAheadNum=200`、`time=0.05`、`radiusRatio=0.1`、`DVMax=5000`（:1157-1215） |
| AddInpTo / AddInpTo2D / AddInpTo4D | GgMotion.cpp:1474 / 1537 / 1595 | 直线段入 FIFO：`GT_LnXYZG0Ex/GT_LnXYZEx`（新前瞻）或 `GT_LnXYZG0/GT_LnXYZ`（:1505-1519）；2D/4D 对应 `GT_LnXY*`/`GT_LnXYZA*` |
| AddArcInpTo(半径) / AddArcInpTo(圆心) | GgMotion.cpp:1660 / 1704 | 圆弧：`GT_ArcXYREx/GT_ArcXYR`（半径+`nDir&0x01`，:1678）；`GT_ArcXYC/GT_ArcZXC/GT_ArcYZC`（:1726-1770） |
| RuninMove / GetRuninMoveDone / ResetRuninMoveDoneFlag / BreakRunin | GgMotion.cpp:1787 / 1835 / 1828 / 1379 | FIFO 启动 `GT_CrdStart`，状态查询 `GT_CrdStatus`（:1803-1849） |
| Buf_SetOutput / Buf_SetDelay / Buf_SetDA | GgMotion.cpp:1871 / 1897 / 1929 | 轨迹内嵌 IO/延时/模拟量：`GT_BufIO(Ex)`、`GT_BufDelay(Ex)`；延时确认用 `GT_BufDAEx(crd,1,0.0)` 作哨兵（:1913）；DA 通道写 `9+nIndex`（:1945） |
| SetLaserMode / Buf_LaserOut / SetBufLaserFollowMode / SetDirectLaserDAOut | GgMotion.cpp:3336 / 3352 / 3307 / 3285 | `GT_LaserPowerMode`（0 占空比/1 频率/2 模拟量，GgMotion.h:165）；插补内激光开关 `GT_BufLaserOnEx/OffEx/PrfCmdEx`（:3358-3374） |
| AxisComplexHome / AxisComplexHomeByLimit / AxisHomeMid / AxisHome / AxisGoLimit / HomeConfig | GgMotion.cpp:2007 / 2216 / 2283 / 2559 / 890 / 1126 | 回零族：限位寻向（`GT_GetDi MC_LIMIT_POSITIVE/NEGATIVE`，:2037-2039）、`GT_Index(...,10000*nDir,0)` + `GT_Home(...,100000*nDir,1,0.1,0)`（:2167-2168）、`GT_GoHome(THomePrm)`（:2366）、光栅捕获 `GT_SetCaptureSense(CAPTURE_HOME)`+`GT_GetCaptureStatus` 取 `capturePos`（:2431-2451），完成后 `GT_ZeroPos`（:2207,2498） |
| GetMotionStatus / GetMotionDone / CheckMotionDone / CheckCrdMotionDone / ResetAxisErr | GgMotion.cpp:405 / 728 / 786 / 747 / 995 | 到位判据：`GT_GetDi(MC_ARRIVE)`（:738）+ 轴误差 `GT_GetAxisError` 与 PRF/ENC 双源比较（:767-776）；复位报警时同步 PRF=ENC（:1010-1016） |
| GetInput / GetGPInput / SetOutput / SetOutput(带保持) / SetInputEvent / WaitInputSignal / InitEvent | GgMotion.cpp:2717 / 3231 / 2749 / 2784 / 3083 / 3098 / 3052 | IO 抽象（端口起始位为 1，GgMotion.h:113）；`SetInputEvent` 依据 gts 电平常量决定事件置位/复位（gts.h:18,21-23,28），`WaitInputSignal` 提供超时等待 |
| EnableInputCounter / GetInputCounter / CheckInputCounter | GgMotion.cpp:3133 / 3157 / 3182 | 硬件计数（默认 `nType=4` 即 MC_GPI） |
| GearConfig / GearMove | GgMotion.cpp:1960 / 1986 | 电子齿轮：`GT_SetGearMaster(...,GEAR_MASTER_ENCODER)`（gts.h:59），比率 `GT_SetGearRatio(...,4,nFactor,2)`（:1973） |
| GetMpgPos / SetMpgPos | GgMotion.cpp:332 / 350 | 手轮：把轴号 11 的编码器值当手轮位置读/写 |
| LockPort / SetIndependentAxis | GgMotion.cpp:2912 / 2923 | 输出端口锁定计时（`m_lockport`）与独立轴标识 |
| StartMotionCardMonitor / StopThread / MotionThread | GgMotion.cpp:2936 / 2959 / 2974 | 监视线程：10ms 轮询，输入位取反后逐 bit 更新 `m_bInput[]` 并 `SetInputEvent`，100ms 节流 `PostMessage(WM_USER_IOCHANGE, cardID, 变化位)`（:3025）；状态变化 `PostMessage(WM_USER_MOTIONPOS)`，`(bChangeSts>>20)` 强制直发（:3034-3040） |
| GetErrorCodeText / ErrorInfo | GgMotion.cpp:3390 | 卡返回码转中文串，经 `ShowMessage` 弹窗（GgMotion.h:101） |
| CMotionDlg::OnBnClickedMove / OnBnDownMove / OnBnClickedButtonMovStop | MotionDlg.cpp:122 / 189 / 258 | 点动（相对量 `((nDir<<1)-1)*m_fPace`，:185）与连动（固定 1000，:237）；方向按 `nAxDirType` 异或翻转（:138-146）；未回零时降速 vel=0.5/acc=1（:232-236）；停止按钮在 `m_nCurrentRunMode&0x0f` 时走 `SetEStop`，否则 `AxStop`（:262-265） |
| CMotionDlg::OnUpdateDlg / PositionAct | MotionDlg.cpp:286 / 414 | 使能门与位置列表刷新（Z1/Z2 待机高、dYPosition、dNozzleClean、dNozzleCheck、dMidX、dTryLaser、dLaserCheck、dNozzlePolish，:304-330）；`PositionAct(nWp,bSave)` 走 `GoPosition` 类点位 |
| CHomeSettingDlg::OnInitDialog / OnBnClickedButtonApply | HomeSettingDlg.cpp:209 / 200 | 装载/回写 `HOME_VEL[0..2]`、`HOME_ACC[0..2]`、`Run_VEL/ACC`、`SingleAx_VEL/ACC[1..2]`、`fClimbHeight[0..2]`（:218-233）；Apply 即时写 Z1/Z2 软限位上限（:204-205）；界面按 `GetUserType() && !m_nCurrentRunMode` 只读（:235） |
| CHomeSettingDlg::OnCbnKillfocusComboFliphome*/OnBnClickedCheckFlip | HomeSettingDlg.cpp:303,313,279 / 292 | 编辑 `nAutoHome`（翻转自动回零周期）、`nAutoCleanTimes`、`nAutoCleanExTimes`、`nEnableCylinder`（:249-268）；安全门使能对应 `nEnableSafetyDev` bit0 与 bit5（:250-252） |
| CHomeProcessDlg::OnHoming / OnCancel | HomeProcessDlg.cpp:67 / 41 | 接收 `WM_USER_HOMING(wParam=阶段, lParam=1 成功)` 更新进度条与提示（:71-114），取消时 `PostMessage(WM_USER_HOMED,0xffff,-1)`（:44） |
| CArcInfo | ArcInfo.cpp:7-81 | 椭圆弧参数与起止点同步（`SetSize/SetStartAngle/SetStartPoint` 均调 `CCommon::GetEllipseArcPoint`，:24-67）；`Transform()` 处理包角旋转（`1-cos(ArcAngle(rc_angle))<ZERO_FL` 走直通，否则构造 `TransformCoordinate{angle=-rc_angle, origin=rc_center}`，:81-100） |
| CMyCan | MyCan.cpp:159,314,482,519,557 | 独立 CAN 通道（激光控制器）：`Init/StartMonitoring/CommThread/Send/SendAndWait/WaitAndSend`；`SendAndWait` 固定 8 字节帧、按 `m_nMinSendIntervalTime` 节流并等 `m_hCanRecvEvent`（:529-540） |
| CSerialDevCtrol | SerialDevCtrol.cpp:76-98 | 串口封装，默认 9600/'N'/8/1，事件 `EV_RXFLAG|EV_RXCHAR|EV_DSR|EV_CTS`（:78-87） |

## 数据与状态

- 轴号约定：`ALL_AXES=0`、`AXIS_X=1..AXIS_R=8`、`MAX_AXIS_NUM=8`（GgMotion.h:16-26）；上层物理映射 X1=0..Z2=5、碟片 R=7（DABM.h:49-56），调用运动卡时统一 `+1`（如 MotionDlg.cpp:185）。
- 输入类型常量：`MC_LIMIT_POSITIVE=0`、`MC_HOME=3`、`MC_GPI=4`、`MC_ARRIVE=5`、`MC_GPO=12`、`CAPTURE_HOME=1`、`GEAR_MASTER_ENCODER=1`（gts.h:18-59）；回零模式 `HOME_MODE_LIMIT=10 / LIMIT_HOME=11 / LIMIT_INDEX=12 / LIMIT_HOME_INDEX=13 / HOME=20 / HOME_INDEX=22 / INDEX=30 / FORCED_HOME=40 / FORCED_HOME_INDEX=41`（gts.h:1001-1013，注释见 GgMotion.h:208-219）。
- 运行态成员：`m_bEStop`、`m_nAlarm`、`m_nLimPostive/m_nLimNegative/m_nHome`、`m_bAxisMotionDone[8]`、`m_bCrdDone[2]`、`m_dAxisCurPos[8]`（GgMotion.h:70-84）。
- 速度/加速度组：`m_dHomeVel/Acc[8]`、`m_dLimitVel/Acc[8]`、`m_dCrdVel/Acc[2]`（GgMotion.h:86-91）；上层默认值来自 `HOME_VEL/HOME_ACC/Run_VEL/Run_ACC/SingleAx_VEL/SingleAx_ACC`（HomeSettingDlg.cpp:218-228）。
- 事件：`m_hShutDown`、`m_hCrdMotionDone[2]`、`m_hEventInput`（GgMotion.h:96-98）；到位判据以 `MC_ARRIVE` DI 反向计数为基准（GgMotion.cpp:538,738）。
- 前瞻两套并存：`USING_NEWLOOKAHEAD=1` 选 `Ex` 系列 API（GgMotion.h:57-60；分支见 :1505,1882,1912,3357）。
- 界面状态：`CMotionDlg::m_bInching/m_fPace/m_nCurrentAxis/bMove`（MotionDlg.cpp:131,185,176,231）、`CHomeSettingDlg::m_dAxisSpeed[0..13]/m_dZSafePos[0..4]`（HomeSettingDlg.cpp:218-233）。

## 对外依赖与接口

- 上游驱动：`theApp.m_GgMotion`（如 DABM.cpp:595 `InitDevice(7, <程序目录>GTS_DABM.cfg)`、:2270-2626 点位与抬刀、:6988 软限位恢复）。
- 消息通道：`WM_USER_IOCHANGE`、`WM_USER_MOTIONPOS`（GgMotion.cpp:3025,3040）；回零 UI 用 `WM_USER_HOMING/WM_USER_HOMED`（HomeProcessDlg.cpp:67,44）。
- 参数来源：`m_cParam`（MachineParam 域）提供 HOME/Run/SingleAx 速度组、`dSoftLimit[][]`、`fTolerance/fPosError`、`nEnableCylinder/nEnableSafetyDev/nAutoHome/nAutoCleanTimes/nMaxDurability`（HomeSettingDlg.cpp:218-272；DABM.cpp:1680-1684,4988 区域）。
- 权限门：所有手动移动按钮要求 `theApp.GetUserType()!=0 && !m_nCurrentRunMode`（MotionDlg.cpp:124,191,290；HomeSettingDlg.cpp:235）；`m_bNeedClose` 时仅允许 Z 上移（MotionDlg.cpp:126）。
- 未回零保护：`OnBnDownMove` 需 `m_nIsHomeEnd&0x01` 才连动（MotionDlg.cpp:195），`RuninConfig` 前置 `AxCrdStop`（GgMotion.cpp:1162）。
- 外设：`CMyCan`（激光控制器）、`CSerialDevCtrol`（光源控制器）与运动卡 IO 并存，由 DABM.cpp 轮询线程选择（nLaserType 1 走 AD、USE_CAN 走 CAN）。

## 开放问题/风险

1. 错误码未集中上报：`GT_LmtsOn` 处原注释即写“返回值检测？”（GgMotion.cpp:1105），部分调用未判返回值。
2. `InitDevice` 后 `m_dAxisResolution[]` 才由上层赋值（DABM.cpp:600-602），若在赋值前调用运动函数会得到 PPU=0 的换算结果（GgMotion.cpp:216-238 未见 0 除保护）。
3. 前瞻分支重复：同一坐标系存在 `Ex`/非 `Ex` 两套调用（:1505-1519、:1882-1884、:3357-3374），切换宏后需重测，且 `ConfigForAssessTime` 只走 `Ex`（:1412）。
4. 监视线程节流逻辑可疑：`(bChangeSts>>20)` 作为“强制上报”条件与位含义未在注释中定义（:3034），位掩码语义脆弱。
5. `IMontionHandler`（IMontionHandler.h:4-22）疑似废弃抽象：无实现类引用，且拼写为 Montion；如保留会误导后端替换方案。
6. `AxisHomeMid` 同时使用捕获与 `GT_ZeroPos`（:2431-2498），捕获失败路径是否回退到 `HOME_MODE_*` 流程未见明确保护（:2486-2510）。

---

# IO 控制盒与视觉算法接口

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
| PIFunc.dll / VFunc.dll | 旧视觉算法库（退役） | **孤儿遗留部署物**：导入表无二者、Delay Import Directory=0、导出名（PI_CalPathDataInfo 等）全仓零引用（INDEX §4-U1，已收口） |
| gts.dll | 运动卡 | gts.lib（vcxproj:105,133,163,193） |

## 对外依赖与接口

- 上层入口：DABM.cpp（IO 编排）、VisionTaskHandle（算法调用）、DebugDlg（点检）、ReferImgMng（模板）、MyCan（激光 CAN）。
- 依赖：串口（MV_IO_Open）、Windows ioctl（CAN）。**Halcon 连预处理期都不进 exe**（ConvertPixel.cpp:16 `#ifdef HLIB_MAJOR_NUM`…:123 包住全部 Halcon 码；宏全仓无定义；Halcon.props 未被 Import；仓内无 halconcpp.lib——比旧结论"编译进 exe 无现役调用"更强）——运行时**没有进程内算法栈**：视觉处理整体外包给"视觉后台/海康VM"进程（RunHik DABM.cpp:7284、TCP 9527；HikViewContainer 为空 stub 零实例化）；imaq/PIFunc/VFunc/Halcon **链接与调用皆不在场**，纯遗留（INDEX §4-U1/U2/U4）。

## 开放问题/风险

- ~~PIFunc/VFunc 加载点未知~~ **已收口（INDEX §4-U1）**：无任何进程内加载证据（导入表/延迟表/LoadLibrary/导出名引用四路皆零），孤儿部署物。原"已编译的 imaq* 调用方 ReferImgMng.cpp/VisionTaskHandle.cpp"表述失效——两文件已于 75d83ed 删除（本就不在 ClCompile）。真正的遗留观察项只剩：`.sol` 方案内部构成、9527 文本协议消息全集、`LoadDone` 缺失时 m_bIsHikLoading 有无超时清除路径（静态判可疑：ShowHikWnd 11s 超时仅在 FindWindow 失败路径生效，:7377）。
- `nimachinevision.h` 无版本号；与 halconcpp 的功能分界（哪些任务用哪栈）需读 VisionTaskHandle 细节（第 6 章交叉）。
- MvIOInterfaceBox 的边沿回调线程安全性未知（RegisterEdgeDetectionCallBack 回调进入 UI?）。
- sqlite3.lib/7za.dll/Logger.dll 的链接方式（推测 delay-load 或其他 props）——第 11 章盘点。

---

# 工艺任务与流程编排

> 证据基线：本机源码快照（GBK 读取）。所有断言带 `文件:行号`；未逐行通读的推断已就地标注。

## 1. 任务点模型（CTaskPoint / TaskNode）

模型定义集中在 `DABM/stdafx.h`（不是 `DABMDoc.h`），运行期实例挂在 `MachineParam` 上。

| 结构 | 位置 | 关键字段 |
| --- | --- | --- |
| `MotionPoint` | `stdafx.h:428-430` | 三维位置基类（`PointDouble`/`EndPoint`），供 `TrackPoint` 继承 |
| `TrackPoint : MotionPoint` | `stdafx.h:510-519` | `bOn`、`uType`（0点1线2弧）、`nDir`、`CenterPt[3]`、`Vel`、`ACC` |
| `_TaskNode : TrackPoint` | `stdafx.h:585-596` | `bTaskType`、`ChnB_No` 打锡球通道、`ChnT_No`（注释＝视觉类型）、`ChnL_No` 激光通道、`nRefMarkIn`/`nRefMarkOut`、`nRunSts`、`stepName[256]`、`stepInfo[256]` |
| `TaskNode : _TaskNode` | `stdafx.h:598-602` | 追加 `cAction`（加工动作）与 `cPreAction`（前置动作，主要用于光源等操作） |
| `CTaskPoint` | `stdafx.h:605-609` | `UINT nCount; std::vector<TaskNode> vTaskList;` —— 每工位一条任务链 |

存储与访问：`theApp.m_cParam.vTaskPoint[nWp].vTaskList.at(m_nCurTaskObj[nWp])`（`DABM/DABM.cpp:941`、`MainCtrlDlg.cpp:1617`）；当前任务点索引 `CMainApp::m_nCurTaskObj[2]`（`DABM/DABM.h:158`）。插桩/复制任务点用 `std::vector<TaskNode>::iterator it = task.insert(task.begin(), task[m_nCurrentTask])`（`MainCtrlDlg.cpp:2275`）。

**类型枚举有两套语义，必须区分：**

1. **声明语义（4 值）**——`stdafx.h:587` 注释：`0-视觉拍照；1-锡球加工；2-翻面视觉拍照；3-翻面锡球加工`。运行期按整值分派的分支在 `DABM.cpp:1078`（`switch (tn.bTaskType)`），且 `tn.bTaskType &= 0xfe` 显式只清 bit0（`DABM.cpp:976`、`DABM.cpp:1059`）。
2. **分派语义（bit0）**——自动流程实际只看最低位：`if (tn.bTaskType & 0x01) bResult = ProcessAction(...); else bResult = VProcessAction(...)`（`DABM.cpp:5648-5651`），即 bit0=1 → 加工点、bit0=0 → 视觉点。同一个 `& 0x01` 还用来选 Z 轴与爬升高度下标（`DABM.cpp:5391`、`DABM.cpp:5655`、`DABM.cpp:5559-5572`）。

因此"翻面"变体（2/3）在运行期退化为 bit0 的视觉/加工二选一；bit1 及以上保留位未见生效分支（本机快照内未检出对 `bTaskType & 0x02` 的判断）。

## 2. 动作模型（CProcessAction）与类型枚举

| 结构 | 位置 | 说明 |
| --- | --- | --- |
| `_ProcessAction_NODE` | `stdafx.h:540-548` | `bOn`、`uActionType`、`nPort`、`nRunsts`、`nActValue`、`nDelayTime` |
| `CProcessAction_NODE : _ProcessAction_NODE` | `stdafx.h:550-554` | `std::vector<TrackPoint> vActionPoint`（轨迹）、`std::vector<int> vExtParam` |
| `CProcessAction` | `stdafx.h:556-561` | `UINT nCount; UINT nOverTime; std::vector<CProcessAction_NODE> vAction;` |
| `CCleanAction` | `stdafx.h:532-538` | 清喷嘴动作序列，`_CLEANACTION_NODE.uActionType`：0-清洗激光；1-判定状态；2-送球；3-延时；4-测试打球 |

`uActionType` 九类（注释原文，`stdafx.h:543`）：`0-IO；1-DA；2-相对运动；3-延时；4-锡球焊；5-加工工艺包；6-光源操作；7-视觉操作；8-视觉工艺包`。UI 侧按同一编号切列/切控件：`ActionDlg.cpp:55`（`m_data.uActionType == 5`）、`ActionDlg.cpp:91/161/256/343`（case 5）、`ActionDlg.cpp:346`（case 8）。

动作被裁剪成子序列的惯用法：`if (nStopAct && nStopAct < tn.cAction.vAction.size()) tn.cAction.vAction.resize(nStopAct);`（`DABM.cpp:5646-5647`），入口是 `CMainApp::TaskPointGetAction(USHORT nWp, TaskNode tn, USHORT nStartAct, USHORT nStopAct, BOOL bTrigger, BOOL bBase)`（声明 `DABM.h:332`，实现 `DABM.cpp:5587`）；前置就绪走 `TaskPointGetReady`（`DABM.h:331`、`DABM.cpp:5248`）。

## 3. 工艺包（ProcessPackage）如何被调用

- 结构：`ProcessPackage_BASE`（`stepName[256]`、`stepInfo[512]`，`stdafx.h:611-615`）+ `ProcessPackage : ProcessPackage_BASE { CProcessAction cAction; }`（`stdafx.h:617-620`）。即**工艺包＝一条命名的动作序列**，与任务点共用 `CProcessAction`。
- 注册表：`MachineParam.h:285` `PpMap UserPP;`（`MachineParam.cpp:1527` 从 XML 载入）；当前包号 `CMainApp::m_nCurProcessPackage`（`DABM/DABM.h:161`）。
- 取用：`CProcessAction pa = theApp.m_cParam.UserPP[theApp.m_nCurProcessPackage].cAction;`（`DABM.cpp:1160`），随后按 `nTask.nIndex & 0xff` 把包内动作裁到指定步数（`DABM.cpp:1161-1165`）。
- 动作内嵌两条路径：`uActionType = 5`（加工工艺包）走 `ProcessAction()`（`DABM.cpp:5649`），`= 8`（视觉工艺包）走 `VProcessAction()`（`DABM.cpp:5651`）。
- 线程分派：`enum { ... SLAVE_TASK_ACT, SLAVE_PP_ACT, ... }`（`DABM/DABM.h:93`）为从机任务根类型，外层 `switch(nTask.nRoot)` 在 SlaveThread（DABM.cpp:821-1213）：CLEANUP :823、MOVE_XY :831、MOVE_Z :871（空）、ACT_GATE :873、TASK_TEST :876、IMG_MOVE :891、CAM_CALI :908、TASK_SEMI :915、TASK_ACT :1098、**PP_ACT :1143-1196（UserPP 取用真身：:1160 `UserPP[m_nCurProcessPackage].cAction`、:1171 `ProcessAction`）**、RESUME :1197、DEBUG :1200。`DABM.cpp:982` 的 `case 5:` 属 TASK_SEMI 分支内**内层** `switch(nTask.nIndex)`（:944，:942 `&=0xff`；0贯穿→1、1备位 :949、2备位+执行 :952、3去视觉位 :975、4触发+基座 :979、**5=不重做备位单步执行 :982-1001**、6/7 批量 :1002/:1003、8视觉修正 :1018、9 从游标批量 :1064）。旧文"`case 5` 是 UserPP 内联展开（GetUserProcessPackage(m_nPPID)+递归 DispatchProcess）"为**幻觉**——两符号全仓不存在；DispatchProcess（:3015-3183）switch(nStep) 四路且不自调用（与 WorkProcess :5121 互调）。详见 INDEX §4-U6。
- 编辑入口：`ProcessPackageDlg`（`ProcessPackageDlg.h:21` 菜单枚举、`:30` `IDD_DIALOG_PPACKAGE`）与 `PPTaskDlg`（`PPTaskDlg.h:15` `IDD_DIALOG_PPTASK`）。

## 4. 任务点跳转与爬升高度

- 高度参数：`ProjectCfg.fClimbHeight[3]`，注释 `0：相机；1：喷嘴；2 换行`（`MachineParam.h:63`），挂在 `m_PrjCfg`（`MachineParam.h:89`）。回零/安全高度页写入：`HomeSettingDlg.cpp:180/186/192`（`fClimbHeight[k] = abs(m_dZSafePos[...])`），回填 `HomeSettingDlg.cpp:229/231`。
- 点位间跳转：`TaskPointGetAction` 起点取 `double dHop = tn.EndPoint[2];`（`DABM.cpp:5591`），末端按类型扣爬升量 `dHop -= m_cParam.m_PrjCfg.fClimbHeight[tn.bTaskType & 0x01];`（`DABM.cpp:5655`），再按 bit0 选轴绝对到位——Z1（相机）在 `DABM.cpp:5656-5667`、Z2（加工头）在 `DABM.cpp:5668-5671`，失败信息分别为"相机移动至跳转高度位置失败!"与"加工头Z2(...)移动至跳转高度位置(...)"。
- **实时位置**：跳转高度不查库，直接用当前轴位置比较 `m_GgMotion.m_dAxisCurPos[Z1_AXIS_NO]/[Z2_AXIS_NO]`（`DABM.cpp:5658`、`DABM.cpp:5669`）。
- 换行爬升：`m_bRowClimb[2]`（注释"换行标识"，`DABM/DABM.h:146`）；置位 `DABM.cpp:3116`、`DABM.cpp:3164`，清除 `DABM.cpp:3037`、`DABM.cpp:5552-5554`；生效处把换行末点压低 `list_pt.back().EndPoint[2] = m_GgMotion.m_dAxisCurPos[nAx_Z] - m_cParam.m_PrjCfg.fClimbHeight[2];`（`DABM.cpp:5395`，条件 `DABM.cpp:5391`）。单点跳升高量另有 `list_pt[0].EndPoint[2] -= m_cParam.m_PrjCfg.fClimbHeight[1];`（`DABM.cpp:6127`）。
- 跳转编排面板 `FlowJumpDlg`（`CFormView` 派生，`FlowJumpDlg.cpp:13`）：把跳转步与**全局交换变量**绑定——候选项来自 `theApp.m_ExchangeData`，按"浮点/整型/字符串"格式化列表（`FlowJumpDlg.cpp:90-99`）；参数体是 `JumpParam`（定义收尾于 `stdafx.h:704`，取用 `FlowJumpDlg.cpp:147/190/218/229/249/291`：`pdata->bType`、`pdata->nStep+1` 回显，`FlowJumpDlg.cpp:153-156`），并受 `GetSubTypeCount()/GetSubTypeName(i)` 提供子类型下拉（`FlowJumpDlg.cpp:148-149`）。确认即广播 `WM_USER_UPDATEUI, 0x24` 刷新任务概览（`FlowJumpDlg.cpp:77`）。默认构造 `JumpParam jp = { 0 };`（`VisionFncParam.cpp:3673`）。

## 5. 视觉失败介入的三模式（落点）

配置字段：`MachineParam.h:57` `BYTE nLocErrorMode = 0;` 注释即三态——**`0:跳过；1:人工接入;2:退料`**。

- **0 跳过**：唯一判定入口 `else if (m_cParam.m_PrjCfg.nLocErrorMode)`（`DABM.cpp:5503`）——模式 0 整块不进入，视觉非 OK 只记警告后继续（异常状态消息与 `bResult = 2; goto End;` 在 `DABM.cpp:5630-5642`，覆盖 `VISION_CLASSIFY_FAIL`、`VISION_STOP` 等状态）。
- **1 人工接入**：在 `DABM.cpp:5511-5521` 的 `nVisionStatus != VISION_POS_OK` 分支里，非 2 号模式时弹框"是否手动指定该位置产品的视觉识别点…"，选"是"置 `m_bManualDraw = 1`（`DABM.cpp:5524-5525`），由图像窗口双击取点，回写 `MapVD[tn.nRefMarkOut].nVisionStatus = VISION_POS_OK;`（`DABM.cpp:5542`）。人工接管对相机取点的门控在 `DABM.cpp:4096`（`nLocErrorMode == 1 && m_bManualDraw && nCam == 0x10`）。
- **2 退料**：`DABM.cpp:5513-5519` —— 报"视觉识别失败，中途退料"、`bResult = 0`、`m_bVisionFailed[nWp] = TRUE`、`goto End`。标志位 `CMainApp::m_bVisionFailed[2]`（`DABM.h:177`，清零 `DABM.cpp:297`、`DABM.cpp:5107`、`DABM.cpp:5172`）。
- 退料后的续做策略是第二个开关：`MachineParam.h:215` `nVisionFailedDropOutMode`（XML 键 `识别失败退料开启模式`，`MachineParam.cpp:1527`、`:1987`）。在自动主循环 `DABM.cpp:3126-3134`：为 0 时 `nSuccess = DropOut(nWp)`（退料实现 `CMainApp::DropOut`，`DABM.cpp:5167`）；为 1 时 `m_nSemiRun[nWp] = START_CMD` 并报"视觉识别失败退料，重新开启任务!"。
- UI 只暴露 2/非 2 两态按钮文案：`MainCtrlDlg.cpp:101-102`（`IDC_CHECK_LCERRORMOD`，文案 `视觉失败退料` / `视觉失败介入`），写回 `MainCtrlDlg.cpp:2643-2645`。**因此模式 1（人工接入）与模式 0 的切换在该复选框之外**，本机快照内未检出写入 `nLocErrorMode = 1` 的界面路径。
- 视觉结果状态常量：`VISION_PROCESSING`（`DABM.cpp:5505`）、`VISION_POS_FAIL`（`DABM.cpp:5509`）、`VISION_POS_OK`（`DABM.cpp:1039`、`DABM.cpp:5471`）、`VISION_CLASSIFY_FAIL`、`VISION_STOP`（`DABM.cpp:5630/5633`）；状态槽即 `VisionGrp.nVisionStatus` / `nExtStatus`（`stdafx.h:432-438`）。偏移超限判定（超差即视为异常）用 `dVisionOffsetX/Y`、`dVisionAngle`（`DABM.cpp:2155`）。

## 6. 视觉任务链（VisionTaskHandle）

`VisionTaskHandle.cpp` 是视觉侧的"任务点"链，与 `TaskNode` 并行：节点 `VisionTaskNode : MyNode`（`stdafx.h:367-377`），链体 `_Serialize(CArchive&, std::vector<VisionTaskNode>&)`（`VisionTaskHandle.cpp:304`，另有 `MotionPoint`/`TemplateData`/`HTemplateData` 三个重载 `:277/:350/:400`，统一入口 `Serialize` `:470`）。关键成员函数：`ReviewAllPoint()`（`:703`）、`ReviewAllAngle()`（`:886`）、`ReviewAllPointAngle()`（`:996`）、`GetPointCount(int nSeg)`（`:1231`）、`CheckTaskValidity()`（`:1279`）、`FindTaskEndIndex()`（`:1300`）、`GetPointFromResult(PointFrom&, PointFloat&)`（`:1328`）、`GetAngleFromResult`（`:1556`）。结果回捞按 `at(1)` 取计数并 `+0.01` 做浮点容差（`:797`、`:1105`、`:1661`）。编辑面板 `VisionTaskDlg`（`VisionTaskDlg.h:15` 网格 `m_lstTask`，`:19` 复用 `IDD_DIALOG_TASK`）。

## 7. 阵列生成

- 参数对话框 `CArrayDlg`：双构造 `CArrayDlg(BYTE bV, BYTE n)`（`ArrayDlg.h:13`）带视觉开关位 `m_nbIsVision = 1`（`ArrayDlg.h:9`，赋值 `ArrayDlg.cpp:28`），据此显隐两条视觉选项 `IDC_CHECK4/5`（`ArrayDlg.cpp:76-77`）；两个模型字段 `m_bAutoIncremOut`（外阵增量）、`m_bAutoIncremPos`（点阵增量），绑定见 `ArrayDlg.cpp:41-42`，联动启用 `ArrayDlg.cpp:79/111`（外阵增量关闭时禁用点阵增量）。
- 入口：任务列表右键菜单 `menu.AppendMenuW(MF_STRING, TASK_ARRAY, _T("从该点添加阵列"))`（`MainCtrlDlg.cpp:1736`），命令处理 `case TASK_ARRAY:`（`MainCtrlDlg.cpp:2269`）；绘图工具侧同名入口 `IDC_BUTTON_ARRAY`（`DrawToolDlg.cpp:56`）。
- 几何扩展依托 `ProductCell.vRelPos`（焊点相对位置）、`ProductsGrp.vLaRelPos`（产品相对治具）、`ProductsGrp.vTiGrpVision`（视觉组）三级容器（`stdafx.h:459-468`），增量模式决定这些相对位置是等差复制还是逐点指定（本机快照内未逐行通读 `MainCtrlDlg.cpp:2269` 之后的展开循环）。

## 8. 阅读顺序建议

1. `DABM/stdafx.h:428-620`（全部数据模型）→ 2. `DABM/DABM.h:73-177`（工位/枚举/运行标志）→ 3. `DABM.cpp:5095-5165`（`WorkProcess` 主循环）→ 4. `DABM.cpp:5587-5700`（`TaskPointGetAction` 动作与跳升）→ 5. `DABM.cpp:3110-3135`（失败退料回路）。

---

# 图像显示与绘图

## 职责

- 在 MFC SDI 中提供多格相机图像显示（1/4 画面）、缩放/平移、覆盖层绘制（ROI/找球结果/文本/标记）、共享内存取像缓冲，以及任务编辑界面的叠加显示。
- 存在**两代绘图代码**：旧 doc/view 矢量画布（未编译的死代码）与现役"位图+覆盖层"体系。

## 编译面事实（双重核验：DABM.vcxproj ClCompile + DABM\x64\Release\*.obj 118 个）

- **现役（编译中）**：ImageView.cpp:397、ImageDisPlayer.cpp:396、PictureEx.cpp:444、LightDrawObj.cpp:389、RotatedRect.cpp:456、ConvertPixel.cpp:380、CameraView.cpp:353、Include\DrawCommon.cpp、TrackerEx.cpp、HikViewContainer.cpp。
- **死代码（无 ClCompile 条目、无 obj）**：DrawMapView.cpp、DrawObj.cpp、DrawTool.cpp、DrawToolDlg.cpp、DrawMarker.cpp、ObjPropertyDlg.cpp、VisionFncParam.cpp、Include\Tracker.cpp（源码仍留在树里，grep 时注意甄别）。

## 关键类与函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| CImageView : CView | ImageView.cpp(975行) | 中央多格视图宿主（MidTabbedView x16 引用挂载；消息映射 :72-74：`ON_MESSAGE(WM_USER_SHOWIMAGE, OnUpdateDisplay)` / `WM_USER_ROI→OnUpdateROI` / `WM_USER_UPDATEUI→OnUpdateDlg`）；`CreatShareImageBuffer(UINT nSize)`(:11 共享图像缓冲)、`OnUpdateDisplay(WPARAM,LPARAM)`(:156 刷图入口，发送方为 MyCamera::PostUpdateDisplay :1567，`WM_USER_SHOWIMAGE = WM_USER+0x102`, stdafx.h:760)、`OnTimer case1`(:119-130 遍历 groupView 对 nCameraID≠0xff 的格补发 WM_USER_SHOWIMAGE,:137)、`OnUpdateROI`(:267)、`ModifyView(BYTE nViewID,BOOL bForceStart)`(:283)、`RecalcuView`(:333 布局重算)、`SetViewNum(BYTE)`(:489)、`SetViewStyle`(:471)、`SetViewZoomStyle(ImgViewZoom&)`(:581)、`SetShareImageMode`(:549)、`UpdateOverlay(CLightDrawObj& src, BYTE nWndID, UINT nLayer, UINT nDstGp, ...)`(:654 覆盖层合成)、`EnableViewTracker(BYTE nViewID,BYTE bOn,Obj_Cfg*,BYTE nObjID)`(:476)、OnSize(:149)/OnNotify(:608) |
| CImageDisPlayer : CWnd | ImageDisPlayer.cpp(967行) | 单格播放器（含 `m_RoiTool` 成员,:19 ctor）：`DrawImage(CDC*)`(:86)、`DrawCross(CPoint,CDC*,FLOAT fZoom)`(:194)、`DrawLayerOval(stRotatedRect<float>, CString info, UINT nLayer=IMG_LAYER, UINT nGp=0)`(:272)、`DrawLayerUserObj(Obj_Cfg*, nLayer, nGp)`(:293 ROI 配置驱动)、`DrawImageLayer`(:306)/`DrawWndLayer`(:319 分层)、`Clear/HideOverlayInfo(nLayer,nGp)`(:249,254)、`EnableViewTracker/EnableEditTracker(BYTE/USHORT nIndex)`(:344,357)、`EnableLMMove`(:370)、OnShowTracker(:331)/OnInvalidate(:337 WM_USER 消息) |
| CPictureEx | PictureEx.cpp | 第三方 GIF/位图动画控件（历史遗留，ReferImgMng.h 使用） |
| CLightDrawObj | LightDrawObj.cpp(11.4KB) | 轻量绘图对象基类（现役）；与 CImageView::UpdateOverlay 协作搬运形状到目标格 |
| stRotatedRect\<float\> | RotatedRect.cpp(7.4KB) | 旋转矩形（Halcon fit_rectangle 语义对应，更新日志 2023.11.24 "拟合矩形绘制"）；CameraView ×35、TrackerEx ×33 使用 |
| CDrawCommon | Include\DrawCommon.h/.cpp | 封装绘图工具：`DrawWindowText(rect,str,color,Alignment[,back,multi_line])`、`DrawBitmap(CBitmap/HBITMAP/UINT id, pt, size, StretchMode{STRETCH,FILL,FIT})`、`FillRect`、`DrawRectOutLine(width,dot_line)`、`GetRegionFromImage(CRgn&,CBitmap&,threshold 亮度阈值成区)`——各对话框共用（头注释引用 csdn 6589180） |
| ConvertPixel | ConvertPixel.cpp(7.4KB) | 像素格式转换（相机裸缓冲→显示位图；VTypeDef.h ×9 相关类型） |
| CCameraView | CameraView.cpp | 单相机交互视图（叠加/取像/标定交互）；引用 CImageView 家族 ×35 |
| 旧画布（死） | DrawMapView.cpp(2131行)/DrawObj.cpp(59.6KB)/DrawTool.cpp/ObjPropertyDlg.cpp:14(`CObjPropertyDlg(CDrawObj*)`) | MFC doc/view 矢量对象画布（CDrawObj::Shape_RoundRect/Shape_LinePoly 等），含标尺/网格/Doc↔Client 变换（DrawMapView.cpp:267-601）——整体未编译，勿据其推断运行时行为 |

## 数据流（现役，与第 8 章 d08 对齐）

SDK 回调 `CMainFrame::fnImageCallBack`（MainFrm.cpp:754-771）→ `CMyCamera::FillImageInfo` 写入单缓冲 `m_pBufForDriver`（MyCamera.cpp:1379-1422，持 m_mutexCam）→ `CMyCamera::PostUpdateDisplay`（:1560-1568）发 **WM_USER_SHOWIMAGE**（= WM_USER+0x102，stdafx.h:760）→ CImageView::OnUpdateDisplay（ImageView.cpp:156）/ CCameraView / CMyContainer / CMidTabbedView（:35 消息映射，:198 转发到具体格）→ `GetImageBuffer`（try_to_lock 取锁，:1010-1023）拷贝/直绘 + DrawImageLayer/DrawWndLayer 覆盖层（ROI 来自 Obj_Cfg，结果来自 CLightDrawObj/stRotatedRect）→ 子窗 WM_PAINT。连续采集模式改由 `GrabThreadFuncInternal`（:1471-1547）拉帧后走同一 PostUpdateDisplay。`CreatShareImageBuffer`（ImageView.cpp:11）是**另一条**共享缓冲通道（跨模块传图，用途未查全，见开放问题），不在相机→显示主链路上。

## 对外依赖与接口

- 上游：WM_USER_SHOWIMAGE 唯一发送方是相机层（MyCamera.cpp:137 补发、:1567 PostUpdateDisplay、MidTabbedView.cpp:198 转发）；VisionTaskHandle/视觉线程经 UpdateOverlay 推送找球/ROI 结果；任务编辑（TaskDlg/PPTaskDlg）经 EnableEditTracker 挂 ROI 手柄。
- 下游：纯 GDI（CDC/CBitmap）+ 共享内存；无 Halcon 直接调用（Halcon 结果经覆盖层对象进入）。

## 开放问题/风险

- 死代码占比大：绘图域源码量约 1/3 不编译——后续章节引用行号前必须先对 vcxproj/obj 核验（本章已核验）。
- `CreatShareImageBuffer` 的尺寸来源/多进程写者未查（视觉后台进程是否同机共享缓冲，与"服务器FOR视觉" TCP 9527 的分工待第 10 章交叉）。
- CPictureEx 为 1990s 第三方代码（无版本头），仅 ReferImgMng 使用——可否退役待评估。
- ImageView 消息映射（:72-74 三个 ON_MESSAGE）已全量核对；`WM_USER_UPDATE_DISPLAY` 不存在——本快照中显示刷新只有 WM_USER_SHOWIMAGE（此前草稿曾误用该虚构名，已更正）。

---

# 相机子系统

证据均为 文件:行号（GBK 源码，用 `Select-String -Encoding Default` 读取）。lead 给的行号与本机实测基本一致，仅总行数不同：`DABM\MyCamera.cpp` 实际 **1569 行**（非 1225），`MyCamera.h` 232 行。

### 功能清单

- **设备枚举与按名匹配上线** — 目的：把 MVS SDK 发现的相机与配置文件里登记的相机名对接。入口：`CMainApp::InitializeCamera` ← `DABM.cpp:411`（参数 `m_cParam.m_BaseCfg.nModeSupport & 0x08`，形参名 `bNonVision`，函数体内**未引用该形参**）。流程：`CMyCamera::EnumDevices(m_stMyDevList)`（`DABM.cpp:541`）→ SDK `MV_CC_EnumDevices(MV_GIGE_DEVICE|MV_USB_DEVICE,...)`（`MyCamera.cpp:64`，**不含 CameraLink**）→ 填 `CameraList`（`MyCamera.cpp:70-98`，nDeviceNumber=i+1，取 UserDefinedName/Serial/Manufacturer）→ 逐个用 `strUserDefinedName` 且 `nCameraID==0xff`（未占用）匹配（`DABM.cpp:553`）→ `Camera_Open(i)`（`:557`）→ 分配 `nCameraID=m_mapCamera.size()`、`SetConectID`（`:562-565`）。保护：枚举为空报"搜索相机为空,可能未接入"（`:544`）；配了相机但一台没开起来报"相机打开失败,可能未接入或者占用中"（`:583-586`）。返回值=在线相机数（`:587`）。
- **打开后自动参数化** — 目的：统一像素格式与 GigE 链路。`OpenDevice`（`MyCamera.cpp:103`）：`MV_CC_CreateHandle`→`MV_CC_OpenDevice`（失败即 `MV_CC_DestroyHandle`+置 `m_bOpenDevice=FALSE`，`:116-133`）；读 `PixelFormat` 枚举，彩色非 BGR8 时优先切 `PixelType_Gvsp_BGR8_Packed`、否则 RGB8，灰度非 Mono8 切 `PixelType_Gvsp_Mono8`（`:140-161`）；GigE 调 `Camera_GetOptimalPacketSize` 并写 `GevSCPSPacketSize`（`:175-177`）、心跳 `Camera_SetHeartBeatTime(3000)`（`:178`）；按 `chManufacturerName` 含 "Hik"/"Basler" 判定厂商（`:191-194`）；录像帧率对齐当前帧率（`:195`）；最后 `SetExceptionCallBack(fnExceptionCallBack,this)`（`:232`）。
- **业务侧曝光/帧率/翻转/缓存策略下发** — `DABM.cpp:566-573`：`bAutoExp` 走 `Camera_SetAutoExposure`，否则 `Camera_SetExposureTime(nExposure)`；`Camera_SetFrameRate(nFps)`；`Camera_SetMirror(nMirror)`；`0==(bAcqMode&0x10)` 时才 `Camera_SetAcqStrategy(nBufferCounter)`（即回调模式不设队列策略）。另用首台相机分辨率推默认字号：`nDefaultFontSize = cs.cx*0.005`（`:574-578`，仅当为 0 时）。
- **取像启动（回调 vs 轮询线程）** — 入口：`CMainFrame::SetHardWareRun`（`MainFrm.cpp:451`）在 `m_nHwReady&0x001` 时（`:461`）对每台相机：`SetHandleWnd(m_pMidView->GetSafeHwnd())`（`:466`）、`SetImgWndDocked(camId,camId)`（`:467`）、`bAcqMode=m_UseCamera[名称].bAcqMode`（`:468`）、`Camera_RegisterImageCallBack(fnImageCallBack)`（`:469`）、`Camera_Live(TRUE,mode)`（`:470`）；随后 `WM_USER_UPDATEUI` 0x21 / 0x22(`nCameraViewStyle`)（`:472-473`）。`Camera_Live`（`MyCamera.cpp:297`）：设备未连接→"相机未连接"（`:316-317`）；模式变化则先 `Camera_StopGrabbing` 再改 `m_nAcqMode`（`:302-306`）；`Camera_SetTriggerMode(bMode&0x01)` 成功后 `Camera_StartGrabbing`（`:307-308`）；**仅当 `m_nAcqMode` 不含 ACQ_PASSIVE(0x20) 也不含 ACQ_CALLBACK(0x10)** 才起监控线程 `StartImageMonitor(TRUE,0)`（`:309-310`）。`Camera_StartGrabbing`（`:322`）按 `PayloadSize` 扩 `m_pBufForDriver`（`:329-336`），`m_nAcqMode&ACQ_CALLBACK` 时 `MV_CC_RegisterImageCallBackEx(fnImageCallBack,this)`（`:338-339`，见 `SetImageCallBack:453-461`）。
- **一帧图像的归宿（回调路径）** — `CMainFrame::fnImageCallBack`（`MainFrm.cpp:754-771`）：`theApp.AddBuffImage(nid,pData,pFrameInfo)`（`:760`）→ `pCam->FillImageInfo(...)`（`:761`）→ `pCam->PostUpdateDisplay()`（`:762`）→ `IsRecord()` 时 `Camera_AddedRecord`（`:763-769`）。`FillImageInfo`（`MyCamera.cpp:1379`）持 `m_mutexCam` 锁，非 BGR8 彩色经 `MV_CC_ConvertPixelType` 转 BGR8 写入 `m_pBufForDriver`（`:1383-1413`），否则 `memcpy`（`:1414-1422`）。即：**帧只落进 CMyCamera 内部单缓冲 `m_pBufForDriver` + `m_stImageInfo.stFrameInfo`，没有环形队列/共享内存**；`AddBuffImage` 现为空壳：`DABM.cpp:7589-7601` 只算 `bRise`/`ncur` 后直接 `return bSuccess`（恒 FALSE）。
- **显示刷新（无定时器）** — `PostUpdateDisplay`（`MyCamera.cpp:1560-1568`）向 `m_pHandleWnd` 发 `WM_USER_SHOWIMAGE`，`wParam=this`、`lParam=(m_nCameraID<<16)|nSts`。接收方：`MidTabbedView.cpp:35`（`:198` 转发到具体视图）、`CameraView.cpp:35`、`ImageView.cpp:72`、`MyContainer.cpp:77`。取像素用 `GetImageBuffer`（`MyCamera.cpp:1010-1023`，`std::try_to_lock` 抢不到锁就返回 FALSE，调用侧 `CameraView.cpp:122`、`ImageView.cpp:235`）。显示帧率由 `m_fDisplayFpsLimit` 限制：`SetDisplayFPSLimit(fFps)` 存 `1000/fFps`（`MyCamera.h:86`），默认 `m_fDisplayFpsLimit=100.0`（`MyCamera.cpp:38`）。
- **轮询取像线程（ACQ_DEFAULT 连续采集）** — `StartImageMonitor`（`MyCamera.cpp:1425-1453`）经 `LuckyBag`（`stdafx.h:631-636`）`AfxBeginThread(ImageThread)`（`:1428-1434`）；停止时 `EnableDirectDisplay(FALSE)`+`SetEvent(m_hgrabThreadEvent[0])` 并最多等 20×10ms 直到 `m_bCameraLive` 清零（`:1444-1452`）。`GrabThreadFuncInternal`（`:1471-1547`）：`WaitForSingleObject(m_hgrabThreadEvent[0], m_nInterval)` 循环；`m_nInterval=1000/(Camera_GetFrameRate()+1)`（`:1486-1487`，初值 `m_nInterval=50`，`MyCamera.h:41`）；`nMode` 非 0 用 `Camera_GetOneFrameTimeout(...,1000)`，否则 `Camera_GetImageBuffer(...,1000)`+`FillImageInfo`+`Camera_FreeImageBuffer`（`:1489-1507`）；成功后 `PulseEvent(m_hGetImageEvent)`（`:1510`）、按需录像、按 FPS 预算 `DisplayImage`+`PostUpdateDisplay(0)`（`:1518-1535`）；取帧失败且触发模式非 1 且设备已断开则退出循环（`:1537-1542`），退出时 `PostUpdateDisplay(3)`（`:1546`）。
- **抓图/同步取帧** — `Camera_GetImage(MY_FRAME_OUT&, novertime=50)`（`MyCamera.cpp:1357-1377`）：`m_bCameraLive` 为真时直接从 `m_pBufForDriver` 拷贝（锁内），否则 `Camera_GetOneFrameTimeout(...,novertime)`。业务侧 `CMainApp::SnapImage`（`DABM.cpp:2060`）是桩，恒返回失败"抓图失败"（见 d01 记录）。
- **相机异常与掉线自动重连** — 构造即 `fnExceptionCallBack = ReconnectDevice`（`MyCamera.cpp:24`），`OpenDevice` 注册到 SDK（`:232`，底层 `MV_CC_RegisterExceptionCallBack` `:464-471`）。`ReconnectDevice(UINT nMsgType,void* pUser)`（`:1259-1307`）：仅处理 `MV_EXCEPTION_DEV_DISCONNECT`；`m_bOpenDevice` 仍为真则直接 return（`:1264-1265`）；`Camera_Close()` 后最多 4 次 `Camera_ReConnect()`（= `OpenDevice(&m_stDevInfo)`，`:1309-1312`），每次失败 `Sleep(500)`（`:1269-1283`）；若原来在采集则 `novertime=Camera_StartGrabbing()`（`:1285-1288`）；`novertime<1` 时按传输层取 `chUserDefinedName` 拼 "相机重连失败" 并 `DisplayCameraError(0,str)`（`:1289-1305`）。
- **错误文本与上报** — `DisplayCameraError(error,info)`（`:1188-1203`）：`error==0` 直接返回；`error==-1` 用 info 原文，否则格式 `"%s相机%s错误码=0x%X:"`（info, `Camera_GetName()`, error）再拼 `GetErrorCodeText`；上报 `fnShowMessage(errorMsg,TRUE,5)`（`:1199-1200`，业务侧挂钩 `pcMyCamera->fnShowMessage = ShowMessage`，`DABM.cpp:556`）；`m_bWriteLog` 时写 `g_Logger.error(TIME_LOC,"Camera:"+msg)`（`:1201-1202`）。`GetErrorCodeText`（`:1205-1257`）覆盖 MV_E_HANDLE/SUPPORT/BUFOVER/CALLORDER/PARAMETER/RESOURCE/NODATA/PRECONDITION/VERSION/NOENOUGH_BUF/ABNORMAL_IMAGE(丢包致图像不完整)/NOOUTBUF/LOAD_LIBRARY/UNKNOW、GenICam 系列（GC_GENERIC/ARGUMENT/RANGE/PROPERTY/RUNTIME/ACCESS/TIMEOUT/DYNAMICCAST/UNKNOW）、GigE（NOT_IMPLEMENTED/INVALID_ADDRESS/WRITE_PROTECT/ACCESS_DENIED/IP_CONFLICT/PACKET/BUSY/NETER）、USB（READ/WRITE/DEVICE/GENICAM/BANDWIDTH/DRIVER/UNKNOW）。每个封装调用失败都会走这里（如 `DisplayImage:429`、`SaveImage:447`、`SetImageCallBack:459`、`SetAcqStrategy:1079`）。
- **录制** — 默认 `m_stRecordPar`: fFrameRate=20、nBitRate=1300、`MV_FormatType_AVI`、路径 `./Recording.avi`（`MyCamera.cpp:39-42`）；`Camera_StartRecord`（`:925`）、`Camera_AddedRecord`（`:951`）、`Camera_SetRecordPath`（`:960`）、`Camera_SetRecordRate`（`:975`）；`ReleaseDevice` 会停录（`:1087-1088`）。
- **参数读写通路（GenICam 节点名直取）** — `GetIntValue/SetIntValue/GetFloatValue/SetFloatValue/GetEnumValue/SetEnumValue(UINT|const char*)/GetBoolValue/SetBoolValue/GetStringValue/SetStringValue/CommandExecute`（`:563-715`）；`Camera_ReadMemory/WriteMemory`（`:716-731`）；`SetEventCallBack`（`:484-491`，`MV_CC_RegisterEventCallBackEx`）。厂商参数名分支：曝光 `ExposureTime` vs `ExposureTimeAbs`（`:522`、`:531`），曝光模式 `MV_EXPOSURE_MODE_TIMED` vs `+1`（`:520`）；设置曝光前会把 `ExposureAuto`/`ExposureMode` 关掉（`:515-520`）；`Camera_SetGain` 先 `GainAuto=OFF` 再 `SetFloatValue("Gain")`（`:539-548`）。触发：`Camera_SetTriggerSource(int)`（`:797`）、`Camera_SetTriggerLevel(bFallingEdge)`（`:811`）、`Camera_SetTriggerSoftware`（`:845`）。
- **采集策略/缓存** — 默认 `m_nAcqStrategy=MV_GrabStrategy_OneByOne`（`:33`）。`Camera_SetAcqStrategy(nBuffer)`（`:1049-1081`）：`nBuffer==0` 且非 USB → `MV_GrabStrategy_UpcomingImage`（"下一帧"）；USB 时 `nBuffer=0` 落到 default（fallthrough 有意为之，`:1065`）；否则 `MV_GrabStrategy_LatestImages` + `MV_CC_SetOutputQueueSize(nBuffer)`，并在 `nBuffer>m_nBufferCount` 时先 `SetImageNodeNum(nBuffer)`（`:1067-1068`，`nNum==0` 归一为 1，`:1002-1004`）。统计：`GetAllMatchInfo(nLostFrame,nFrameCount)`（`:738`）。
- **与视觉/运动的互锁** — `m_hCamFree` 为**手动重置事件、初态 signaled**（`DABM.cpp:315`），`InitEvent` 里 `SetEvent(m_hCamFree)`（`:353`）；被 `MhWaitFor` 的等待集合 `{m_hCloseRun,m_hStopRun,m_hCamFree}` 使用（`DABM.cpp:1739`）；释放点 `DABM.cpp:1872`、`:1884`、`:5137`（配 `m_hNozzleFree` 的工位所有权握手，见 d01）。相机层本身不认识 `m_hCamFree`（`MyCamera.cpp` 无引用）——所有权在动作层维持。
- **配置界面** — `SettingCCD.cpp` 直接改在线相机：`Camera_SetMirror`（`:120`）、`Camera_SetExposureTime`（`:149/:185/:245`）、`Camera_SetAutoExposure(2)`（`:157`）、`Camera_SetFrameRate`（`:267`）；访问前用 `nCameraID >= m_mapCamera.size() || nIndex == 0xff` 跳过未上线相机（`:142/:178`）。
- **与海康 VM（VisionMaster）并行** — 相机层之外还有 VM 方案：`CMainApp::RunHik`（`DABM.cpp:7284`）在 `SetHardWareRun` 末尾无条件调用（`MainFrm.cpp:480`），另有 `DABM.cpp:7275`、`DebugDlg.cpp:311`；VM 灯控走 `SendDevMsg("SetGlobalValue:Light%d=%d")`（`SetHikLight`，见 d01 记录）。两条取像路径共存，非替换关系。

### 关键枚举与状态

- `VENDOR_TYPE{HIK,BASLER,UNDEFINE}`（`MyCamera.h:56`）→ `m_nDeviceVendor`，默认 UNDEFINE（`MyCamera.cpp:43`）。判据是厂商名字符串包含匹配（`:191-194`），注意代码用 `m_nDeviceVendor ^ BASLER ? A : B` 形式做"是否 Basler"判断。
- `ACQ_TYPE{ACQ_DEFAULT=0 连续, ACQ_TRIGGER=1, ACQ_CALLBACK=0x10, ACQ_PASSIVE=0x20}`（`Include\CommonCamera.h:32-37`）；`Camera_Live` 的 `bMode&0x01` 决定触发模式（`MyCamera.cpp:307`），`ACQ_PASSIVE|ACQ_CALLBACK` 决定不启轮询线程（`:309`）。
- `CAMERA_TYPE{UNKNOW,GIGE,USB3}`（`CommonCamera.h:27-31`）由 `m_stDevInfo.nTLayerType` 映射（`Camera_GetType`，`MyCamera.cpp:1314-1328`）。
- 状态位：`m_bOpenDevice`、`m_bStartGrabbing`（`MyCamera.h:217-218`）、`m_bCameraLive`（线程内 `:1474/:1544`）、`m_bStartRecord`、`m_nEnableShow`（`EnableDirectDisplay:1555`）。
- `PostUpdateDisplay(nSts)` 语义：0=刷图、3=取像线程结束（`MyCamera.cpp:1534/:1546`）。
- `MY_FRAME_OUT{BYTE** pBufAddr; MV_FRAME_OUT_INFO_EX stFrameInfo}`（`MyCamera.h:15-19`），`m_stImageInfo.pBufAddr` 固定指向 `&m_pBufForDriver`（`MyCamera.cpp:27`）。

### 配置/数据键（XML）

- 节点 `相机配置`（`MachineParam.cpp:1590`）属性：`多相机视图风格`（默认 1）、`默认x像素精度`（1）、`默认y像素精度`（1）、`默认座标系偏角`（0）。
- 其下每相机一节点，首属性 `名称`（用作 map 键，`:1601-1605`），其余属性：`自动曝光`→bAutoExp、`固定曝光`→nExposure、`相机帧率`→nFps、`图像翻转`→nMirror、`采集模式标识`→bAcqMode（**默认 0x10=ACQ_CALLBACK**）、`相机缓存帧数`→nBufferCounter、`像素x精度`→upxu、`像素y精度`→upyu、`座标系偏角`→fAngle、`相机默认标识`→nCameraID（默认 0xff）（`:1606-1660`）。
- 新建/初始化默认值：`nExposure=5500, nMirror=0, nFps=60, nCameraID=0xff, nIndex=0xff, bAutoExp=0`（`MachineParam.cpp:247-252`）。
- 相机标定：`m_UseCamera[name].CalibMatrix = m_cParam.m_CalibMatrix`、`nCameraID=0x10`（`DABM.cpp:3919-3920`，标定文件流程内）；像素→机械坐标按相机名查 `upxu/upyu/fAngle`（见 d09）。
- 硬编码 SDK 参数名（不在 XML）：`PixelFormat, PayloadSize, PixelSize, ExposureAuto, ExposureMode, ExposureTime/Abs, GainAuto, Gain, GevSCPSPacketSize, FrameRate, ReverseX 类（Mirror）, UserSetSave（CommandExecute）`。
- `LoadHikXml`（`MachineParam.h:107`）对应 VM 侧配置。

### 未启用或存疑代码

- 注释块：`OpenDevice` 内 FrameSpecInfo 选择器/开关全注释（`MyCamera.cpp:162-169`）；Chunk 通用开启注释（`:196-200`）；HIK/BASLER 的 Chunk 配置写在 `if (0)` 里 = **永不执行**（`:203-214`、`:218-229`，选择器 HIK 3/4/6/7、BASLER 9/11/22/19）。
- `GrabThreadFuncInternal` 内 `// pCam->Camera_Live(TRUE);` 注释（`:1465`）；`PostUpdateDisplay` 的 `IsWindow` 校验被注释掉（`:1564-1565`）→ 向可能已销毁的 `m_pHandleWnd` 发消息无保护。
- **`DisplayCameraError(0,str)` 因首行 `if (error==0) return;` 而被吞掉**（`:1190-1191` 与 `:1304`）：重连失败文案实际不会上报。
- `ReconnectDevice` 复用 `novertime` 既当重试次数又当 `Camera_StartGrabbing()` 返回值（`:1287`、`:1289`），语义混用；`Camera_StartGrabbing` 成功返回 TRUE=1，故 `novertime<1` 判定"重连后启动失败"只在返回 0 时成立——行为可疑但未崩溃。
- 重连后不重下发曝光/帧率/翻转/策略（`Camera_ReConnect` 只 `OpenDevice`，`:1311`）：像素格式与 GigE 包大小会重设，但业务层参数（`DABM.cpp:566-573`）不会重放。
- `AddBuffImage` 空壳恒 FALSE（`DABM.cpp:7589-7601`）；`SnapImage` 桩（`:2060`）；`DABM.cpp:2078` 主动刷图 PostMessage 被注释。
- 单缓冲竞态面：`FillImageInfo` 与读侧 `GetImageBuffer` 共用 `m_pBufForDriver`，读侧用 `try_to_lock` 抢锁失败即跳过（`:1012-1014`）——表现为丢帧而非撕裂；写侧锁在 `FillImageInfo` 内，无序号校验。
- `CCommonCamera`（`CommonCamera.h:39-84`）为旧抽象基类（纯虚 `Camera_Connect/Camera_SnapShot/ImagePtr ReConnectCamera` 等）：`CMyCamera` **并未继承它**（`MyCamera.h:21` 无基类），仅 `#include "CommonCamera.h"`（`:9`）复用其枚举与 `CameraList`；旧接口未见实现（未见证据）。
- `Include\Camera\` 共 **171 个文件**（13 个顶层 MVS 头：`MvCameraControl.h 138KB`、`MvSdkExport.h 248KB`、`MvObsoleteInterfaces.h 111KB`、`CameraParams.h 87KB`、`PixelType.h`、`MvErrorDefine.h` 等 + `GenICam\` 全套 GCBase/CLProtocol/GCML 头 + `.def` 文件），在 `Include\Camera` 内 grep `theApp|CMyCamera|DABM|WM_USER_|m_cParam|g_Logger` **零命中**→ 与海康 MVS SDK 发行一致，未见本地改动（无法逐字节比对官方包，未见哈希/版本清单）。
- SDK 依赖靠 `#pragma comment(lib,"MvCameraControl.lib")`（`MyCamera.h:12`），未见 `.props`/运行时拷贝脚本证据。
- 连接序号 `m_nCameraID` 与设备序号 `m_nDeviceID`（`m_nDeviceID=-1` 初始化，`MyCamera.cpp:44`）在上线流程中未见赋值（只见 `SetConectID`，`DABM.cpp:564`）→ `GetDevID()` 始终 -1。

### 一句话流程总览

`InitializeCamera`（枚举+按名打开+下发参数）→ `SetHardWareRun`（挂窗口+注册 `fnImageCallBack`+`Camera_Live`）→ SDK 回调线程 `fnImageCallBack`→`FillImageInfo` 单缓冲→`PostUpdateDisplay`→`WM_USER_SHOWIMAGE`→中列视图取 `GetImageBuffer` 显示；连续采集模式改由 `GrabThreadFuncInternal` 拉帧；断线由 SDK 异常回调 `ReconnectDevice` 关-开-重采（4×500ms）自愈。

---

# 视觉功能参数与标定

证据根目录：`DABM\` = `D:\GitHub\DABM\DABM\`。共享结构体真身在 `DABM\stdafx.h`（不是 VTypeDef.h）。
> ⚠️ **编译面警告（后补，经 118 obj + vcxproj 双核）**：本章 §1 的 `VisionFncParam.cpp` 与执行侧 `VisionTaskHandle.cpp`（属第 6 章/d12）**均不参与当前构建**——它们是旧 NI-IMAQ 算法栈的遗产代码，现役视觉执行在外部"视觉后台/海康VM"进程。现役视觉面 = TrackerEx + VTypeDef + stdafx.h 模型字段 + 标定文件.xml + d08 相机层。遗产栈规格已另立 `d12-legacy-vision.md`，本章读到时请先带着"这是历史 schema"的预期。

## 1. 视觉功能参数模型（VisionFncParam.cpp 4018 行 / VisionFncParam.h 706 行）

### 1.1 类型枚举（20 类）
`typedef enum VisionFncType_Enum { TYPE_BASE_PROCESS, TYPE_TEMPLATE, TYPE_EDGE, TYPE_FILTER, TYPE_MORPH, TYPE_THRESHOLD, TYPE_OBJFILTER, TYPE_MEASURE, TYPE_COORD, TYPE_OBJANALYSE, TYPE_MSG, TYPE_IMG, TYPE_SHAPE, TYPE_DECODER, TYPE_VARMANAGE, TYPE_FLOW, TYPE_DRAWLABEL, TYPE_MOTIONMANAGE, TYPE_MARKMANAGE, TYPE_LIGHTMANAGE, TYPE_END } VisionFncType;`（VisionFncParam.h:4-7）。

### 1.2 基类契约
- `class CVisionFncParam : public CObject`（VisionFncParam.h:9），`DECLARE_SERIAL`（:11），实例数据仅 3 项：`CStringArray options`（:16）、`void* m_pFncParam`（:22）、`std::vector<IVA_Results4Exchange> v4ExchangeParams`（:24，注释“数据交换来源”）、`VisionTaskNode m_TaskNode`（:31）、`DWORD m_ulVersion`（:13）。
- 子类协议（全 virtual）：`GetSubTypeCount/GetAllSubType/GetSubTypeName/GetType/AddParam/DelParam/SetParamSize/GetParamSize/SetParam/InsertParam/GetParam/GetProcessResults/GetSizeOfResults/ClearProcessResults/GetPointCount/GetAngleCount/Serialize`（VisionFncParam.h:34-53）。参数以 `void*` 索引存取，即“参数数组 + 类型化访问器”的双层设计。
- 构造：基类填 `m_TaskNode.stepName=_T("功能模板")`，再把常量字符串 `aVisionFnc`（`const static TCHAR aVisionFnc[256]`，VisionFncParam.h:12）按逗号 `Tokenize` 成 `options`（VisionFncParam.cpp:10-21）；`m_ulVersion=0; m_pFncParam=NULL`（:21-22）。
- 每个具体类用 `IMPLEMENT_SERIAL(CXxxFncParam, CObject, 0 | VERSIONABLE_SCHEMA)` 注册（例 VisionFncParam.cpp:624）；基类 `Serialize` 里写版本号的一段被注释掉（VisionFncParam.cpp:96-101）——**版本字段实际不落盘**。
- 基类 `TypeCount = 1`（VisionFncParam.h:28）。

### 1.3 参数数组容器与子类型数（`enum { TypeCount = n }`）
| 类 | 容器（VisionFncParam.h 行） | TypeCount |
|---|---|---|
| CEndFlagFncParam | —（:65-77） | 1（:70） |
| CLightFncParam | `std::vector<LightData> vLightParam`（:84） | 1（:87） |
| CDrawLabelFncParam | `std::vector<CDrawMarker> vOverlayParam`（:113） | 9（:116） |
| CFlowJumpFncParam | `std::vector<JumpParam> vFlowJumpParam`（:142） | 5（:145） |
| CVarFncParam | `std::vector<VarManage> vVarManageParams`（:169） | 3（:172） |
| CMotionFncParam | `std::vector<MotionParam> vMotionParams`（:196） | 3（:199） |
| CMarkFncParam | `std::vector<MarkParam> vMarkParams`（:223） | 0（:226） |
| CImageLoaderFncParam | `std::vector<ImagePack> vImageParams`（:250） | 5（:254） |
| CCoordFncParam | `vCoordParams<CoordBuilder>`(277)+`vModelData`/`vProcessData<TransformCoordinate>`(278-279) | 2（:283） |
| CMsgEventFncParam | `std::vector<TaskMessage> vMsgParams`（:314） | 3（:318） |
| CMeasureFncParam | `vParamsFrom<PointFrom>`(340)+`vProcessData<double>`(341) | 15（:345） |
| CFiltersFncParam | `std::vector<EdgeFilterData> vFilters`（:373） | 6（:376） |
| CThresholdFncParam | `std::vector<ThData> vThresholdData`（:403） | 10（:406） |
| CShapeFncParam | `vShapeFilters<ShapeSearch>`(432)+结果 `vProcessCirclData<CirclReport>`/`vProcessRectData<MatchRectReport>`(434-435) | 2（:438） |
| CTemplateFncParam | `vTempData<TemplateSearch>`(471)+`vProcessData<MatchRectReport>`(472) | 2（:469） |
| CEdgeFncParam | `vRcSearch<RotatedRect>`(517)、`vArcSearch<Annulus>`(518)、`vEdgeData<EdgeDataEx>`(519)、结果 `vProcessLineData<MyEdgeReport>`/`vProcessCirclData<CirclReport>`(521-522) | 3（:515） |
| CMorphFncParam | `std::vector<MorphotogyData> vMorphData`（:580） | 17（:583） |
| CObjFiltersFncParam | `std::vector<ObjFilterOptions> vObjFilters`（:607） | 44（:610） |
| CObjAnalysisFncParam | `vProcessData<double>`(635)+`vObjAnalysis<ObjAnalysData>`(636) | 31（:639） |
| CCodeReaderFncParam | `vProcessData<CodeDataReport>`(673)+`vCodeParam<ReadCodeData>`(674) | 2（:670） |

另有 `typedef CTypedPtrList<CObList, CVisionFncParam*> CFncParamList;`（VisionFncParam.h:62）——步骤链用 MFC 对象指针链表；`static Pfun Dispose`（:32，`typedef void(*Pfun)()` :23）为全局静态回调钩子。

### 1.4 中文步骤名与子类型选项（构造期写死）
- 基类 `_T("功能模板")`（VisionFncParam.cpp:12）；`CFiltersFncParam` `_T("边缘轮廓增强")`、`uVisionType=TYPE_FILTER`（:315-316），options 为 `"1".."TypeCount"` 数字串（:318-322）；`CShapeFncParam` `_T("标准图形搜索")`、`TYPE_SHAPE`（:435-436），options = `圆形搜索`/`矩形搜索`（:437-438）。其余类同款（ctor 行见 §1.5 索引）。
- 签名分布索引（VisionFncParam.cpp）：Filters 312-430、Shape 432-623、Template 626-965、Edge 967-1552、Morph 1554-1681、ObjFilters 1683-1884、ObjAnalysis 1886-2092、Threshold 2094-2240、Measure 2242-2485、Coord 2487-2687、MsgEvent 2689-2798、ImageLoader 2800-2907、CodeReader 2909-3232、Var 3234-3345、Motion 3347-3463、Mark 3465-3642、FlowJump 3644-3753、DrawLabel 3755-3874、Light 3876-4002、EndFlag 4004-4018。

### 1.5 默认参数样本：`CShapeFncParam::AddParam()`（VisionFncParam.cpp:456-476）
`ShapeSearch ts; bClosed=TRUE; nMode=0; nEdgeType=0; nContrast=15; nScore=800; nTarget=1; nGap=15; nWidth=10; nMinLength=25; rcSearch={0,0,600,400}; nRang[0]=10, nRang[1]=500, nRang[2]=10, nRang[3]=500; vShapeFilters.push_back(ts);`
即：评分门限按 0-1000 千分制（800），搜索框默认 600×400 像素，`nRang[4]` 为四边边缘搜索带宽度（10/500）。

### 1.6 类型化访问器（把 `void*` 语义化）
- 模板：`GetTemplateParam(nIndex, TemplateSearch&)`(:675)、`GetTemplateParam(nIndex)` 返回指针(:685)、`SetTemplateParam`(:692)、`SetGTemplate_Contrast(BYTE)`(:702)、`SetTemplate_Score(int)`(:712)、`SetTemplate_Rect(Rect&)`(:722)、`SetTemplate_Type(BYTE)`(:733)、`SetTemplate_Refer(BYTE)`(:743)、`SetTemplate_Search(BYTE)`(:753)。
- 图形：`SetShapeParam(UINT, const ShapeSearch&)`（:526，声明 VisionFncParam.h:459）。
- 边缘：`GetRotatedRect`(:988)、`GetRect`(:998)、`SetRotatedRect` 两版本(:1011,:1026)、`SetAreaCount`(:1037)/`GetAreaCount`(:1045)、`GetEdgeParam`(:1084)/`SetEdgeParam`(:1095)、逐字段 setter `SetEdge_Type/Search/Dir/Contrast/Gap/KernelSize/Width`(:1105-1173)、`GetAnnulus`(:1175)/`SetAnnulus`(:1185)——边缘功能同时支持“矩形带方向”与“环形（Annulus）”两种 ROI。
- 坐标：`GetModelResults`(:2562)、`GetProcessResults`(:2569)、`GetProcessResultsDiff`(:2576)、`GetSizeOfModelResults`(:2597)/`GetSizeOfResults`(:2602)。
- 读码：内部映射表 `CCodeReaderFncParam::CStringMap`（:2909,:2957）+ `Destroy`(:3015)，码制/等级查询 `GetGradeStandard`(:3167)、`GetSupporType` 两版本(:3190,:3202)、`GetSupporTypeID`(:3215)（拼写 `Suppor` 为原文）。

### 1.7 落盘格式（.mdata，CArchive 二进制）
- 每条记录先写 `UINT nSize` 再逐元素写字段（统一手法，例 :560-622、:106-132、:210-268）。
- `ShapeSearch` 落盘字段序：`nMode, nEdgeType, nContrast, nTarget, nGap, bClosed, nScore, nWidth, nMinLength, nRang[0..3], rcSearch.{top,left,height,width,angle}`（:571-590）。
- `VisionTaskNode`（步骤节点本身）落盘见 `CVisionFncParam::_Serialize(CArchive&, VisionTaskNode&)`（:137-185）。
- 结果交换三元组 `IVA_Results4Exchange` 落盘 `nExchangeIndex/nResultIndex/nDataIndex`（:117-119）——对应 stdafx.h:228-233。
- 变量映射 `vMyParamMapData` 落盘 `nID + resultName + type + 值`，`type` 0=double、1=int、2=定长字符串（`ar.Write(a.resultVal.strVal, sizeof(...))` :237）；**写入分支中 `default: a.type = 1;` 后无 break，落入 case 1**（:229-234），即未知类型被强制按 int 存——读分支 `default: break`（:263-264），读写不对称。
- `std::vector<double>` 结果向量专用重载（:185-208）。

## 2. 共享类型真身

### 2.1 视觉任务/结果结构在 stdafx.h
- `IVA_Results4Exchange{ UINT nExchangeIndex; UINT nResultIndex; UINT nDataIndex; }`（stdafx.h:228-233，注释“共享区序号/结果序号/数据序号”）。
- `union IVA_ResultValue{ double dVal; int intVal; TCHAR strVal[512]; }`（stdafx.h:235-240）；`IVA_Result_Struct{ CString resultName; ... }`（:242-245）。
- `PointFrom{ BYTE nType,nResultFrom,nResultIndex,nSubIndex; }`（stdafx.h:324-330，注释“类型:像素;现实”）。
- `CoordBuilder{ USHORT nType,nPointFrom,nResultIndex4Point,nPointIndex,nAngleFrom,nResultIndex4Angle,nAngleIndex; }`（stdafx.h:332-341）——`nType` 注释“XY坐标R角度;XY坐标;角度”，由多个结果点/角拟合出局部坐标系。
- `MyNode{ int nRoot,nIndex,nMark; BYTE nDir; }`（stdafx.h:351-357），`nMark` 位义：bit0 disable、1 NG、2 OK、3 NG Pass（:355）。
- `VisionTaskNode : public MyNode { BYTE uVisionType,uSubType,uImageIndex,uCoordType; USHORT uHeight; TCHAR stepName[256]; TCHAR stepInfo[256]; }`（stdafx.h:367-377）——`uImageIndex` “图像从相机;步骤;缓存索引”，`uCoordType` “0-绝对；1~N相对变换”，`uHeight` 仅界面行高。
- `ImagePack{ BYTE bType,nIndex; USHORT nTime; TCHAR ImgFilepath[256]; }`（stdafx.h:359-365，bType：缓存/硬盘-自动时间/硬盘-固定路径）。
- `Camera_Cfg`（stdafx.h:210-225）：`nIndex,nCameraID,bAcqMode`(bit0 连续/触发, bit5 手动取图/回调)`,bAutoExp,nFps,nExposure,nMirror,nBufferCounter,upxu,upyu(像素精度 um),fAngle,std::vector<double> CalibMatrix`（:224 “校正矩阵”）。
- `TransformCoordinate`（stdafx.h:414 收尾）：含 `double pos[3]`（:320 属该结构区）。

### 2.2 VTypeDef.h 真身是显示/几何层，不含视觉参数结构
- `enum DRAW_LAYER { BASIC_INFO_LAYER=0, ASSISANT_INFO_LAYER, MATCH_INFO_LAYER, CALCULATED_INFO_LAYER, LINE_DETECT_INFO_LAYER, SHAPE_DETECT_INFO_LAYER, OBJ_INFO_LAYER, MEASURE_INFO_LAYER, SEARCH_RC_TEMPLATE, RC_TEMPLATE, SEARCH_RC_LINE, CODEFIND_LAYER, LAST_LAYER, USER_LAYER }`（VTypeDef.h:28-31）。
- `enum VISION_STS { NORMAL=0, VISION_PROCESSING, VISION_POS_FAIL, VISION_POS_OK, VISION_CLASSIFY_FAIL, VISION_CLASSIFY_OK, VISION_STOP, VISION_ERROR }`（VTypeDef.h:32-34）。
- `enum UI_COLOR`（VTypeDef.h:36-98）值为 **BGR 序**（`Red=0x0000FF`、`Blue=0x8B0000`），并有 `#define RGB2COLORREF(rgb) RGB(GetBValue,GetGValue,GetRValue)`（:12）。
- 角度换算常量：`VLPI`、`RADIAN=180/π`、`ARADIAN=π/180`、`#define ArcAngle(x) (ARADIAN*x)`（:17-26）。
- 图像帧：`Image_struct{ BYTE* pBufAddr; USHORT nWidth,nHeight; UINT enPixelType,nFrameLen,nFrameNum,nTriggerIndex; USHORT nInput,nOutput; SYSTEMTIME stime; }`（:100-112）+ `ImageSharedPtr = std::shared_ptr<Image>`（:114）+ 共享内存帧描述 `MY_SHARE_DATA_CONTENT{nUseFlag,nReserved,stFrameInfo,pChunkData}`（:116-123）。
- 几何模板：`stPointT{T x,y}`（:138）、`stSizeT{T cx,cy}`（:141）、接口 `IPoint`(132)/`ILine`(145)、`RotatedRect`（:1035 收尾）。
- 参数类用到的 `ShapeSearch/TemplateSearch/EdgeDataEx/ThData/Annulus/MorphotogyData/ObjFilterOptions/ObjAnalysData/ReadCodeData/LightData/JumpParam/MarkParam/MotionParam/VarManage/TaskMessage/EdgeFilterData/MatchRectReport/CirclReport/MyEdgeReport/CodeDataReport/ImagePack(MyParamMapData)` 的定义位置：**本次检索未定位到**（在 `DABM\**\*.h` 中以 `}Name;` 形式检索仅命中 stdafx.h/VTypeDef.h 的 5 个；见 §4）。

### 2.3 跟踪器控件（画布上的 ROI 编辑对象）
- `DABM\Include\Tracker.cpp`（2088 行，`#include "Tracker.h"` :6）：`CTracker::CTracker`(:18)、`SetProfileDefaultValue`(:55)、`CalculateTraceRect`(:102)、`SetOffset/GetOffset`(:218,:229)、`Draw(CDC*,COLORREF,nPenStyle,nPenWidth)`(:235)、绘制原语 `DrawRect/DrawInverRect/DrawSolidRect/DrawCircle/DrawInverCircle/DrawInverArc/DrawArc`(:289-393)、交互 `SetCursor`(:394)、`HitTest`(:502)、`IsInCircle(pt,bIsOuter)`(:562)、`MoveToPoint`(:585)——纯 MFC 鼠标/绘制框架（79 个函数）。
- `DABM\TrackerEx.cpp`（731 行）是业务扩展：`SetTracePenSize`(:27)、`SetAreaRect`(:35)、`IsOuterOutofRange`(:40)、`EnableDrawCentreCross`(:55)、`EndChangePoint`(:60)、`StartToChange(pt,nSize)`(:69)、`ChangeToPoint`(:87)、`MoveToPoint`(:392)。关键：**直接写视觉 ROI 字段**——`m_pCurrent->obj.annulus.startAngle/endAngle = CCommon::GetAngle_H(stpt,0)`（:272,:283）、`m_pCurrent->obj.rotatedRect.rc_angle = ...`（:378，另 :140）、多边形外接矩形 `CCommon::GetPolyOutRect(m_pCurrent->vContour)`（:342）。即 UI 拖拽结果落在 `obj.annulus / obj.rotatedRect / vContour` 上（`obj` 类型定义文件未定位到）。
- `DABM\LookAheadEx.h`（434 行，注释“用户使用的头文件”:1）是**固高前瞻运动**头，与视觉标定无关：`LA_AXIS_NUM 8`(:4)、`LA_WORK_AXIS_NUM 6`(:5)、`LA_MACHINE_AXIS_NUM 5`(:6)、限位类型 `AXIS_LIMIT_NONE/MAX_VEL/MAX_ACC/MAX_DV`(:8-11)、`KIN_MSG_BUFFER_SIZE 32`(:13)、`enum EWorkLimitMode{WORK_LIMIT_INVALID=0,WORK_LIMIT_VALID}`(:16-20)。

## 3. 标定数据内容（`x64\Release\标定文件.xml`，164 行 / 4042 字节，UTF-8 声明，非 GBK）
- 根与分区：`<CalibInfo>`(:2) → `<CalibInputParam>`(:3) + `<CalibOutputParam>`；参数统一为 `<CalibParam ParamName="..." DataType="..."><ParamValue>..</ParamValue></CalibParam>`（属性普查：`ParamName` 19 次、`DataType` 19 次、`ParamValue` 23 次）。
- 标定类型与规模：`CalibType = "NPointCalib"`(:7-9)、`TransNum = 9`(:10-12，平移标定点数)、`RotNum = 0`(:13-15，旋转标定点数)、`CreateCalibTime = "2022-12-28 13:36:18"`(:4-6)。
- 质量指标：`CalibErrStatus = 0`(:16-18)、`TransError = 0.31751525`(:19-21)、`RotError = -999`(:22-24)、`TransWorldError = 0.0015394661`(:25-27)、`RotWorldError = -999`(:28-30)——`-999` 是“未标定/无效”哨兵值（因 RotNum=0）。
- 像素当量：`PixelPrecisionX = 0.0048514539`、`PixelPrecisionY = 0.0048455051`、`PixelPrecision = 0.0048484793`(:31-39)；与 stdafx.h:221-222 的 `upxu/upyu`（um/像素）同族，量级 4.85μm/px。
- 点列：`<CalibPointFListParam ParamName="ImagePointLst" DataType="CalibPointList">`(:40)；标签普查含 2 个 `CalibPointFListParam`（像方 + 物方点列）、`PointF` 20 次、`X`/`Y`/`R` 各 18 次（=2 组 × 9 点，含角度 R）、1 个 `CalibFloatListParam`（矩阵/浮点列表）。
- 输出区含旋转中心 6 元：`RotCenterImagePointX/Y`、`RotCenterImageR`、`RotCenterWorldPointX/Y`、`RotCenterWorldR`（标签普查各 1 次）。
- 运行时消费方：`ModiyCalibFileProcess`（DABM.cpp:3888）与 `ModiyCalibProcess`（:3925）、`AutoCalibProcess`（:3939）——即标定文件由示教/自动标定流程回写（详见 d04 域）。
- 存疑：行 40-164 的尾段（点列具体坐标、`CalibFloatListParam` 键名、`RotCenter*` 所在层级）未逐行精读，上述结论来自标签/属性普查与 1-40 行原文。

## 4. Halcon 出现在哪些文件
- `DABM\ConvertPixel.cpp`：`using namespace HalconCpp;`(:18)；`ConvertMono8ToHalcon(HalconCpp::HImage&, int nHeight, int nWidth, unsigned char* pData)`(:29)；`ConvertBayer8ToHalcon(..., MvGvspPixelType nPixelType, ...)`(:49)；`ConvertRGBToHalcon(...)`(:88)；`HalconDisplay(HTuple* hWindow, const HImage&, const HTuple& hImageHeight, const HTuple& hImageWidth)`(:109)。作用：把海康 MVS 原始帧（Mono8/Bayer8/RGB）转成 Halcon `HImage` 并显示。
- `DABM\ConvertPixel.h`：同名声明(:44,:56,:67,:79)；`#include "HalconCpp.h"` 与 `<HalconCpp.h>`、`<HalconCDefs.h>` 全部被注释(:2-4)。
- `DABM\HalconExt.cpp`：`#include "HalconExt.h"`(:2)、`using namespace HalconCpp;`(:5)（仅 2 处引用，实现体本次未精读）。
- `DABM\HalconExt.h`：`#include "HalconCpp.h"`(:2)；`GetRectVertex(hv_rowCenter, hv_columnCenter, hv_phi, hv_length1, hv_length2, hv_row*, hv_column*)`(:6-7)；`BOOL CreateTemplate(BYTE nType, HTuple& ModelID, HImage& Template, double AngleStart, double AngleExtent, int &xld_x, int &xld_y, double ScaleMin=0, double ScaleMax=0, int Contrast=0, int MinContrast=0, BYTE bPolarity=0, USHORT nMinDiameter=50)`(:11)——**Halcon 形状模板创建**，默认最小直径 50，缩放区间默认 0/0（=不缩放）。
- `DABM\VisionTaskHandle.cpp:687`：`// HalconCpp::ClearShapeModel(td.at(i).pTemplate);` 被注释——模板句柄的 Halcon 释放路径已停用。
- 链接状态：本次检索（`*.cpp/h/hpp/rc/xml` 内 `Halcon` 共 37 处）未见 `HalconCpp.lib` 的 `#pragma comment(lib,...)` 或 `AdditionalDependencies` 条目；且 `DABM\DABM.vcxproj` 的 ClCompile 列表（:348-474）中**不含** `HalconExt.cpp`。判定：Halcon 集成代码存在但当前构建很可能未编译/未链接（需以 .vcxproj 全文与 `DABM\Lib` 目录复核）。

## 5. 未启用或存疑代码
1. `CVisionFncParam::Serialize` 的 `m_ulVersion` 读写块被 `/* */` 注释（VisionFncParam.cpp:96-101）——`.mdata` 无 schema 版本校验，靠 `VERSIONABLE_SCHEMA` 宏名撑场面。
2. `CFiltersFncParam` 的拷贝构造与 `operator=` 整段注释（:325-335）——该参数类不可安全复制，但基类有拷贝构造（:25-44），不一致。
3. `vMyParamMapData` 写入分支 `default: a.type = 1;` 无 `break`，fall-through 进 `case 1`（:229-234）；读取分支 `default: break`（:263-264），类型 0/1/2 之外的数据读写不可逆。
4. 大量 `_Serialize` 的 `// TODO: 在此添加存储代码` 空 TODO（:112,:216,:566 等）。
5. 模板句柄释放 `HalconCpp::ClearShapeModel` 注释掉（VisionTaskHandle.cpp:687），且 `HalconExt.cpp` 不在编译列表——视觉算法实际来源存疑（另有海康 VisionMaster 外部进程路径，见 d01/d10 域）。
6. `CCodeReaderFncParam::GetSupporType/GetSupporTypeID` 拼写 `Suppor`（:3190,:3202,:3215）——非笔误即历史 API 名，改动需兼容。
7. `CMarkFncParam` 的 `TypeCount = 0`（VisionFncParam.h:226）但 `GetSubTypeCount()` 仍返回该 0——该功能子类型列表为空，疑占位实现。
8. `stdafx.h:49 // #include "LogHelper.h"` 与 `VTypeDef.h:125-131` 的 `ImagePtr` 重定义防护注释块：历史遗留。
9. 未定位到证据：§2.2 列出的 20 个视觉参数结构体的定义头文件；`CTrackerEx::m_pCurrent->obj` 的类型；`CalibFloatListParam` 的具体键名与矩阵维度。

---

# 网络通信与登录权限

## 职责

- 提供到"后台(BG)"进程/设备的 TCP 文本协议通道（HPSocket 封装），Modbus 通道（PLC/阀），以及三级登录权限模型与全局事件唤醒（m_hNetEvent）。
- 通讯设备表由 配置文件.xml `<设备 .../>` 声明，运行时批量实例化（配置驱动）。

## 关键类与函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| m_mapNetServer / m_mapNetClient | DABM.h:97-98 | `map<UINT, shared_ptr<CNetBGServer/CNetBGClient>>` 实例表 |
| CMainApp::InitializeNet | DABM.cpp:638-677 | 遍历 `m_cParam.m_UseCommDev`：nType∈{1,2}→Server（bit0=1 用 TcpPack 帧头，否则 TcpPull），nType∈{3,4}→Client；`Init(strAddres,nPort,...)`+`SetEndChar(strEnd)`；fnShowMessage=ShowMessage 回投 UI |
| CNetBGServer::Init | NetBGServer.cpp:22-41 | ITcpPackServer/ITcpPullServer 二选一（bServerType） |
| CNetBGServer::DealPacket | NetBGServer.cpp:131-204 | 协议核心（见下） |
| SendMsg / SendDevMsg | NetBGServer.cpp:111,124 | CString→指定代码页字节发送；按 DevID 路由 |
| OnAccept/OnReceive/OnSend/OnShutdown | NetBGServer.cpp:206-328+ | 连接登记与收包入口 |
| CNetBGClient | NetBGClient.cpp(全文 8KB) | 对称的 CTcpClientListener 客户端（nType 3/4），:313 SetEvent(m_hNetEvent) |
| VisionThread 等待 | DABM.cpp:6442 | `WaitForMultipleObjects(m_hCloseRun, m_hNetEvent)`——BG 消息到达唤醒视觉处理线程 |
| CPLCModbus | Include\PLCModbus.h:3-31；**PLCModbus.cpp 不在编译清单（118 obj 无此项）** | libmodbus 封装：`Initport/CoilRW/RegisterRW` + 运动语义代理——**死代码**；全库编译文件中无 `modbus_*` 调用——modbus(_d).lib 链接在场但 exe 运行时不用 Modbus |
| 链接 | DABM.vcxproj:105-193 | gts.lib+modbus(_d).lib 全部配置；HPSocket_U(_UD).lib 仅 x64 两配置 |
| CLoginDlg | LoginDlg.cpp 全文 | 登录/改密 UI（见权限模型） |

## 协议与数据

- **BG 文本协议**（NetBGServer.cpp:131-204）：
  - 注册帧：`CLIENT:<id>,<...>,<名称>`（m_ServerType 高半字节启用时）；服务器回 `Acceptable ID`/`Duplicated ID`/`Missing ID`；`SetConnectionExtra(connID,clientId)` 绑定(:173)；每设备一个手工事件 `m_NetCmd[id].evt`(:174-175)。
  - 数据帧：任意文本 → `context.buffer.enqueue(str)`（readerwriterqueue/moodycamel 无锁队列）+`SetEvent(evt)`+`SetEvent(theApp.m_hNetEvent)`(:191-198)。
  - 实测配置：`<设备 名称="服务器FOR视觉" 类型="2" 端口号="9527" IP="127.0.0.1">`（配置文件.xml:6）——DABM 本机起 TCP 服务给"视觉后台"，9527；`类型="0"` 为串口设备（通用光源控制器 COM1 9600 起始头 0x23 '#'，:7）。
- 结束符分帧：`SetEndChar(strEnd)`；TcpPack 模式用帧头标志 `SetTcpPackHeadFlag(nCheckOutType)`。
- 编码：CString(Unicode)↔`nConvertCodePage` 转码（SendMsg:111-121，GBK 兼容旧设备）。

## 登录与权限模型（LoginDlg.cpp）

- 三级：`0=操作员, 1=工程师, 2=管理员`（combo 索引=等级，:42,GetUserType/SetUserType :83,103）。
- 校验 `CheckPassword`(:38-72)：**明文数字**比对——等级1 接受 `ProjectCfg.Magic[0]` 或硬编码 `20176666`(:53)；等级2 接受 `Magic[1]` 或 `20188888`(:59)；操作员无密码。
- 改密 `OnBnClickedButtonModify`(:109-127)：写回 `Magic[nType-1]`（随工程 .mdata 持久化）。
- 界面门控示例：HomeSettingDlg `GetUserType() && !m_nCurrentRunMode`（第 4 章 :235）；"工程师权限开放自动状态界面切换"（更新日志 2022.04.06）。
- 文件名白名单：IsValidFileName.cpp（注入/非法名防护，供工程名输入）。

## 事件与变量管理

- `CEventsManage`（EventsManage.h:7-43）：全局变量/事件表格对话框（CreateVarList/UpdateVarList + GridCtrl 编辑 OnGridEndEdit），HeadDlg 一处入口；与"数据:空缺?"调试命令共享的运行时变量视图（推断，见风险）。
- `theApp.m_hNetEvent`（DABM.cpp:305）：跨通讯实例的全局唤醒事件。

## 对外依赖与接口

- HPSocket（Include\HPSocket\HPSocket.h，ITcpPackServer/ITcpPullServer/ITcpClient）；libmodbus（modbus.h/modbus.lib）；readerwriterqueue。
- 消费方：VisionThread（BG 唤醒）、DABM.cpp ShowMessage 回投、调试命令"配置:"修改设备参数（第 3 章）。

## 开放问题/风险

- **安全**：硬编码后门密码 20176666/20188888 + 明文比对 + Magic 随工程走——逆向/现场双重风险；`CheckPassword` 里 `srand/rand` 返回值当默认 nSuccess（:40-41）逻辑可疑（随机数被 switch 覆盖，仅当 case 0 时归 0——实际 nSuccess 恒 ≤2，条件 `nSuccess<3` 永真，登录失败也可能置 0 级退出，见 :101-103）。
- BG 协议消息文法（命令→响应字段）未在 server 侧解析（全部入队由消费者解析）——消费点在 VisionTaskHandle/AutoThread，需第 6 章交叉。
- `m_NetCmd[nClientId]` 索引无边界检查（nClientId 越界写风险，:143-147）。
- Modbus 连接对象（PLC? 供气阀?）与地址表未从 配置文件.xml 看到 modbus 设备条目——可能在代码固定 Initport 参数（调用点未 grep）。
- NetBGClient 主动外连的对象（"服务器FOR视觉"的对端是谁）未确认——类型 3/4 设备在实际 配置文件.xml 中不存在，可能未启用。

---

# 辅助对话框与第三方库盘点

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

---

# 视觉任务执行与算法栈（未编译遗产）

> ⚠️ 编译面判定（vcxproj ClCompile 118 项清单 + `DABM\x64\Release\*.obj` 118 个，双重核验）：
> **本章涉及的 `VisionTaskHandle.cpp`、`VisionFncParam.cpp`、`Include\NIMachineVision.c`（及 `ReferImgMng.cpp` 若存在）均不在这 118 个编译单元内——它们不参与当前构建。**
> 现役运行时视觉 = 相机取像（d08）+ 覆盖层绘制（d07）+ 外部"视觉后台/海康 VisionMaster"进程（`RunHik`，DABM.cpp:7284；相机经 HikViewContainer 挂入 VM 窗口）+ `配置文件.xml:6` 的 TCP 9527 通道（`SetGlobalValue:Light%d=%d` 灯控，见 d08/d10）。
> 本章规格这些**遗产源码**，用途：理解旧版 .mdata 序列化格式、旧算法栈、评估复活/迁移。

## 1. CVisionFncParam 算法参数框架（VisionFncParam.cpp 4018 行 / .h 706 行）

- 算法类型枚举 `VisionFncType_Enum { TYPE_BASE_PROCESS, TYPE_TEMPLATE, TYPE_EDGE, TYPE_FILTER, TYPE_MORPH, TYPE_... }`（.h）。
- 基类 `CVisionFncParam : CObject`，`DECLARE_SERIAL`（.h:9,11）；实例仅 3 成员：`CStringArray oStrings` + 参数矩阵 + 步骤名（`m_TaskNode.stepName=_T("功能模板")` 构造默认）。
- 子类协议（全 virtual）：`GetSubTypeCount/GetAllSubType/GetSubTypeName/GetType/AddParam/DelParam/SetParamSize/GetParam...`（.h:12-15）；`IMPLEMENT_SERIAL(CXxxFncParam, CObject, 0|VERSIONABLE_SCHEMA)` 逐类注册（例 .cpp:624）；`aVisionFnc[256]` 常量字符串驱动子类型菜单（基类 `TypeCount=1`，.h:28）。
- 消费方（同未编译）：`CVisionTaskHandle::InitVisionParamList(std::vector<CVisionFncParam*>&)`（VisionTaskHandle.cpp:570）、`GetFncAt`（:592）、克隆式加载 :42-49/:148-161（`new CVisionFncParam` + 链表 `VisionTaskList.GetNext`）。

## 2. NI-IMAQ 算法面（Include\NIMachineVision.c 200KB / nimachinevision.h）

- 17 个 `imaq*` 导出（FindPattern/FindCircularEdge/FindStraightEdge/LightMeter/CountObjects/Select* ROI），全带 `CoordinateTransform2*` 参数接标定（详见 d05 §3）。
- `VisionTaskHandle.cpp:271,675,698` 为 imaq* 调用点；`ReferImgMng` 做基准图/模板管理。
- 对应运行时 DLL 推断为 `PIFunc.dll/VFunc.dll`（仅存于 x64\Release 运行目录，链接清单无入口、编译面未引用——三手证据一致指向"整栈退役"）。

## 3. 标定与坐标变换

- `标定文件.xml`：`<CalibInfo> CalibType=NPointCalib TransNum=9 TransError=0.31751525`（键义与载入路径见 d03 §标定；本章不重复）。
- 相机像素→机械坐标参数（upxu/upyu/fAngle/CalibMatrix）由 `m_UseCamera[name]` 持有（d08 §配置键）；遗产执行侧经 `CoordinateTransform2` 消费。

## 4. 为什么旧任务执行代码存在但不编译（推断）

- 更新日志自 2021.03 起全部围绕**锡球焊工艺**，无任何"模板匹配/找边/滤波"视觉条目；且 2023.11.22 起光源操作走"视觉任务点预备动作"外部化、相机显示走 VM 嵌入（RunHik/HikViewContainer）——算法重心已迁出主 exe。
- `stdafx.h` 仍保留 `VisionTaskList`/`stepName`/WM_USER_*（SHOWTRACKER/SHOWPROCESS）等任务模型字段——.mdata 兼容层可能仍读写旧视觉步骤节点（未核）。

## 5. 与现役章的衔接

| 现役 | 与本章关系 |
|---|---|
| d02 主界面 | WM_USER_SHOWTRACKER/TIPS 已定义但无处理者（d02 §11）——正是本遗产栈的接口残留 |
| d06 任务 | TaskDlg/PPTaskDlg 编译中：其视觉步骤 UI 是否引用 CVisionFncParam 符号待查（若引用必链接失败——大概率注释/条件排除） |
| d08 相机 | fnImageCallBack 帧缓冲是本遗产栈旧取像入口的现役对应物 |

## 6. 开放问题

- TaskDlg 等编译文件内对遗产视觉符号的引用如何被排除（注释 vs #if）——未逐行核。
- 旧版 .mdata（含视觉步骤）在新版加载是否报错/静默丢弃——需拿旧方案文件实验。
- `ReferImgMng.cpp` 是否在 118 之外（本轮未在 obj 名单中命中，亦未在 ClCompile 正则命中）——按"不编译"处理，若后续反驳需修正。
