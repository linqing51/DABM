# 运动控制
> **勘误指针(2026-12-18)**:CMyCan/独立 CAN 通道属**未编译域**(USE_CAN 全仓未定义、DABM.h:105 成员注释),见 INDEX §4-U5;MotionThread 台账入 docs/THREADS.md。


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
