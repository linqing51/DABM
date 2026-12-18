# 应用入口与主框架
> **勘误指针(2026-12-18)**:本章"case 5 = UserPP 内联展开(GetUserProcessPackage(m_nPPID)+递归 DispatchProcess)"为**幻觉**,两符号全仓不存在;正确语义见 INDEX §4-U6 与 SPEC §6 修订;线程清单以 docs/THREADS.md 为准(U5)。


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
