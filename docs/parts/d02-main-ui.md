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
