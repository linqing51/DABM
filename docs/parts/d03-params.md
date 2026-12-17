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
