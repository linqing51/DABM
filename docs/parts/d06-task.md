# 工艺任务与流程编排
> **勘误指针(2026-12-18)**:":982 case 5 属 SLAVE_* 枚举分派链"应精确为:属 TASK_SEMI(:915)下**内层** switch(nTask.nIndex&0ff)(:944)——"不重做备位单步执行";两级 switch 全 case 表与 UserPP 真身(:1143-1196)见 INDEX §4-U6/SPEC §6。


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
- 线程分派：`enum { ... SLAVE_TASK_ACT, SLAVE_PP_ACT, ... }`（`DABM/DABM.h:93`）为工艺包动作单列从机状态；`DABM.cpp:982` 的 `case 5:` 属该分派链（具体分支体未逐行通读）。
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
