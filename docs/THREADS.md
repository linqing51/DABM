# 线程台账（唯一持有，2026-12-18 conf-threads 穷尽 grep + lead 行号直读双重复核）

创建点穷尽方法：全仓 `AfxBeginThread|CreateThread|_beginthread|std::thread` 共 14 处命中（含 2 处注释：ReBallingDlg.cpp:307、SerialPort.cpp:440）；std::thread 仅 concurrentqueue.h 用 `std::thread::id`，无创建。

| # | 线程函数 | 创建点 | 线程体（行区间） | 停止机制 | 职责 |
|---|---|---|---|---|---|
| 1 | CMainApp::SlaveThread | DABM.cpp:806（StartSlaveThread :758-814） | DABM.cpp:816-1215 | 一次性任务自退（:1214 return 1）；体内 m_hStopRun 中断（:1088）；标志 m_bAutoThreadAlive | 从机任务单发执行器（12 种 nRoot） |
| 2 | CMainApp::AutoThread | DABM.cpp:1691（StartAuto :1648-1718；守卫 :1655/:1659/:1665，封顶4500 :1682-1684） | DABM.cpp:1517-1607 | m_hStopRun（StopAutoRun :1720-1732 SetEvent :1725 或 :1582 自发）；等 m_hSubEvent[2]（MasterEndWaitFor :2987-3013） | 自动模式调度器：起 SubThread×2（:1567） |
| 3 | CMainApp::SubThread | DABM.cpp:1626（StartSubWork :1609-1633） | DABM.cpp:1635-1640 → WorkProcess :5095-5165 | DispatchProcess :3028-3030 探 m_hCloseRun/m_hStopRun 即返；退出释放 TAKE_CAM/NOZZLE（:5129-5148）+ SetEvent(m_hSubEvent)（:5161） | 工位工作线程包装 |
| 4 | CMainApp::BallThread | DABM.cpp:7410（StartBallingWork :7406-7414） | DABM.cpp:1642-1646 → AutoBallProcess :3185-3351 | wait {m_hCloseRun, m_hBallProcStartEvent}（:3198）；m_hCloseRun→break（:3344-3346） | 锡球/焊接头状态机 |
| 5 | CMainApp::HomeThread | DABM.cpp:6546（StartReturnHome :6516-6558） | DABM.cpp:6707-6731 | 无循环跑完即退；m_hStopRun 中止；完成 PostMessage WM_USER_HOMED（:6704） | 回零分派（0=HomeProcess :6560、1=XY :6904、2=Disc :7022、3=Flip :7057） |
| 6 | CMainApp::VisionThread | DABM.cpp:6416（StartVision :6400-6431） | DABM.cpp:6433-6451 | wait {m_hCloseRun, m_hNetEvent} INFINITE（:6442-6443）；m_hCloseRun←MainFrm OnClose :396 | 网络视觉结果泵→VisionResultProcess :2909 |
| 7 | CMainApp::PollingThread | DABM.cpp:7399（StartPolling :7392-7404） | DABM.cpp:7508-7557 | 500ms wait {m_hPollingStop, m_hAggressiveEvent}（:7532-7551）；m_hPollingStop←MainFrm.cpp:394 | 周期监控 PollingHandle :7416-7507（USE_CAN 段未编译） |
| 8 | CMainApp::StartUpThread | MainFrm.cpp:349（WM_USER_UPDATEUI case 0x0e0；InitInstance DABM.cpp:195 触发） | DABM.cpp:7164-7167 → StartUpProcess :7153-7162 | 一次性：InitHardware+SetHardWareRun+SetEvent(m_hStartUpEvent)+Post 0xe1（MainFrm.cpp:352 恢复窗口） | 启动工作线程 |
| 9 | CGgMotion::MotionThread | GgMotion.cpp:2952（StartMotionCardMonitor :2936-2958；调用 MainFrm.cpp:192） | GgMotion.cpp:2974-3050 | wait m_hShutDown 10ms（:2988）→AfxEndThread(20211001)（:2993-2995）；StopThread :2959-2972 忙等标志 | 运动卡监视→WM_USER_IOCHANGE :3025 / WM_USER_MOTIONPOS :3040 |
| 10 | CMyCamera::ImageThread | MyCamera.cpp:1434（StartImageMonitor :1425-1454） | MyCamera.cpp:1456-1469 → GrabThreadFuncInternal :1471-1548 | SetEvent(m_hgrabThreadEvent[0]) + 等 m_bCameraLive 清零（:1444-1451） | 连续采集取像→WM_USER_SHOWIMAGE（:1567；消息号 stdafx.h:760） |
| 11 | CSerialPort::CommThread | Include\SerialPort.cpp:441（::CreateThread；链：SerialDevCtrol.cpp:90-94 ← DABM.cpp:447/:449） | Include\SerialPort.cpp:241-432 | `for(; port->m_hComm;)`（:265）——Close 置 NULL 即退（:430） | 光源串口接收（SendMessage WM_COMM_* :410-418） |
| 12 | CPictureEx::_ThreadAnimation | PictureEx.cpp:400（_beginthreadex，Draw() :386-409 内） | PictureEx.cpp:718-733 → ThreadAnimation :735- | Stop() :878-894（m_bExitThread+SetEvent+Wait5s）；:726 return 后 :728-732 上游死码 | GIF 动画（ProcessingDlg） |
| 13 | CMyCan::CommThread | MyCan.cpp:48（StartMonitoring :38-58）——**无活跃创建路径**：USE_CAN 全仓未定义（vcxproj 0 命中）、DABM.h:105 m_LaserCtrl 声明已注释 | MyCan.cpp:60-（循环 :76） | m_hShutdownEvent | CAN 激光收包——未编译域 |
| — | CCommonCamera::ImageThread | 无创建点（m_pImageThread CommonCamera.cpp:15 从不赋值；CMyCamera 不继承该类） | Include\CommonCamera.cpp:28-47 | — | 编译在场的僵尸基类版 |

事件与闸门：创建集中于 InitialDefine DABM.cpp:305-334（m_hNetEvent :305、m_hStartUpEvent :306、m_hCloseRun :307、m_hStopRun :308、m_hPollingStop :309、m_hOneCycleStart :311、m_hVisonEvent :313、m_hCamFree/m_hNozzleFree :315、m_hAggressiveEvent :317、m_hSubEvent[2] :324、m_hBallProcStartEvent :334）；总闸门=MainFrm OnClose :389-396（SetEvent m_hPollingStop/m_hStopRun/m_hCloseRun）。常驻仅 5（Polling/Ball/Vision/Motion/Image），其余任务型自退。
SlaveThread 内层 switch 见 SPEC §6 勘误（INDEX §4 U6 收口条目）。
