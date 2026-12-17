# DABM 源码行为规格 — 汇总索引与一致性核查

生成时间 2026-12-17；证据根目录 `D:\GitHub\DABM\DABM\`（源码 GBK/936）。本文件只做三件事：**① 全局索引 ② 一致性核查（含独立复核结论） ③ 去重与结构建议**。逐域细节在 [docs/parts/](<D:\GitHub\DABM\docs\parts>) 各章，本索引不复制细节。

## 1. 章节台账（12 章，761 行）

| 章 | 标题 | 行数 | 首行标题 |
|---|---|---|---|
| [d00-overview.md](<D:\GitHub\DABM\docs\parts\d00-overview.md>) | 产品概要与版本史（逆向推断） | 42 | `# 产品概要与版本史（逆向推断）` |
| [d01-app.md](<D:\GitHub\DABM\docs\parts\d01-app.md>) | 应用入口与主框架 | 58 | `# 应用入口与主框架` |
| [d02-main-ui.md](<D:\GitHub\DABM\docs\parts\d02-main-ui.md>) | 主控界面 | 118 | `# 主控界面` |
| [d03-params.md](<D:\GitHub\DABM\docs\parts\d03-params.md>) | 机器参数与配置持久化 | 42 | `# 机器参数与配置持久化` |
| [d04-motion.md](<D:\GitHub\DABM\docs\parts\d04-motion.md>) | 运动控制 | 70 | `# 运动控制` |
| [d05-io-vision.md](<D:\GitHub\DABM\docs\parts\d05-io-vision.md>) | IO 控制盒与视觉算法接口 | 48 | `# IO 控制盒与视觉算法接口` |
| [d06-task.md](<D:\GitHub\DABM\docs\parts\d06-task.md>) | 工艺任务与流程编排 | 79 | `# 工艺任务与流程编排` |
| [d07-draw.md](<D:\GitHub\DABM\docs\parts\d07-draw.md>) | 图像显示与绘图 | 41 | `# 图像显示与绘图` |
| [d08-camera.md](<D:\GitHub\DABM\docs\parts\d08-camera.md>) | 相机子系统 | 58 | `# 相机子系统` |
| [d09-vision.md](<D:\GitHub\DABM\docs\parts\d09-vision.md>) | 视觉功能参数与标定 | 120 | `# 视觉功能参数与标定` |
| [d10-net-sec.md](<D:\GitHub\DABM\docs\parts\d10-net-sec.md>) | 网络通信与登录权限 | 57 | `# 网络通信与登录权限` |
| [d11-dialogs-vend.md](<D:\GitHub\DABM\docs\parts\d11-dialogs-vend.md>) | 辅助对话框与第三方库盘点 | 98 | `# 辅助对话框与第三方库盘点` |

## 2. 推荐阅读路径（总→分）

1. d00（定位/版本史/编译事实/模块地图）→ 2. d01（进程与线程总控）→ 3. d03（参数与持久化：所有键名真身）→ 4. 按子系统取用：d04 运动 / d08 相机 → d07 显示 / d05 算法接口 → d06 任务编排 → d09 视觉参数与标定 / d10 网络与权限 → d02 界面操作面 / d11 辅助与 vendored 清单。
2. 跨域关键链路（四章串读）：`配置文件.xml`(d03) → `InitializeCamera`(d08) → `WorkProcess/DispatchProcess`(d01) → `VisionTaskHandle`(d06) → `标定文件.xml`(d09)。
3. 术语单一事实源（SSOT）约定见 §5：共享类型只在 d09 §2 定义，消息总线只在 d02 §3 定义，XML 键名只在 d03 + d10 定义。

## 3. 一致性核查：已复核并纠正

以下每条我都在源码侧独立复核（复核方式列在括号内）。

| # | 冲突/错误 | 判定 | 依据（本次复核） |
|---|---|---|---|
| C1 | d07:29/:33 用 `WM_USER_UPDATE_DISPLAY` 描述显示刷新，并称"DABM.cpp PollingThread :7372 发送" | **错误**：该标识符全库不存在 | 精确 grep `WM_USER_UPDATE_DISPLAY` 于 `DABM\*.cpp/*.h/Include\*` = **0 命中**；`stdafx.h:756-775` 的 `WM_USER_*` 全集中无此项；`DABM.cpp:7368-7376` 实测 7372 行是 `::PostMessage(pWndPrev, WM_SIZE, 0, 0);`，位于 `ShowHikWnd`（:7336-7382），与 PollingThread（:7508，见 d01）无关 |
| C2 | 显示刷新的真实通道 | 应为 `WM_USER_SHOWIMAGE`（`WM_USER + 0x102`，`stdafx.h:760`） | 发送方 `MyCamera.cpp:1560-1568`；处理方 `CameraView.cpp:35`、`ImageView.cpp:72`、`MidTabbedView.cpp:35`（:198 转发）、`MyContainer.cpp:77`（与 d08:12、d02:29 一致） |
| C3 | d00 模块地图第 09 章列 `LookAheadEx` 为"视觉参数与标定"材料 | **归类错误** | d09 §2.3 已判定 `Include\LookAheadEx.h` 是**固高前瞻运动**头（`LA_AXIS_NUM 8`、`AXIS_LIMIT_*`、`EWorkLimitMode`），应归 d04 运动域；d04 现未收录该头 → 归属缺口 |
| C4 | d00:26 与 d07:11、d05:45 的"死代码清单" | **正确**（我一开始 grep 到 `DrawObj.cpp` 命中 vcxproj:389 是**子串误报**） | `DABM.vcxproj:389` 实为 `<ClCompile Include="LightDrawObj.cpp" />`；`DrawObj.cpp / DrawMapView.cpp / DrawTool.cpp / DrawToolDlg.cpp / DrawMarker.cpp / ObjPropertyDlg.cpp / VisionFncParam.cpp / Include\Tracker.cpp / TrackerEx?` 逐项核验：`Tracker.cpp`=NONE、`TrackerEx.cpp`=vcxproj:471（存在）；`x64\Release`（118 obj）中争议项仅见 `DrawCommon.obj / LightDrawObj.obj / TrackerEx.obj / HikViewContainer.obj`，无 `DrawObj.obj / VisionFncParam.obj / DrawMapView.obj / Tracker.obj` |
| C5 | d00:39、d08:3 说 `MyCamera.cpp` = 1569 行；lead 材料给 1225 行 | **1569 为准** | 实测 `DABM\MyCamera.cpp` = 1569 行（`MyCamera.h` 232） |
| C6 | d07:29 提"相机回调(MyCamera/**HikApi**)" | **无此文件** | 全树 `HikApi.*` = 0 个（只有 `HikViewContainer.cpp`(65 行)/`.h`，vcxproj:384）；海康 VM 侧入口实名是 `LoadHikXml`（`MachineParam.h:107`）与 `SendDevMsg`（d10） |
| C7 | `Camera_Cfg` 类型名与位置 | 一致，但 d08 未登记 | 真身 `typedef struct CAMERA_CFG`（`stdafx.h:210`），`typedef std::map<CString, Camera_Cfg> Use_Camera`（`stdafx.h:226`），成员 `m_UseCamera`（`MachineParam.h:125`）；d09 §2.1 已记，d08 §配置键 未记该结构真身 |
| C8 | `bAcqMode` 位义表述不一（d08 用 `ACQ_CALLBACK=0x10 / ACQ_PASSIVE=0x20`，d09 写"bit0 连续/触发, bit5 手动取图/回调"） | **不矛盾但表述误导**，应统一 | d08:27 引 `Include\CommonCamera.h:32-37` 的 `ACQ_TYPE`；`Camera_Live` 判据是 `ACQ_PASSIVE|ACQ_CALLBACK`（`MyCamera.cpp:309-310`）；"bit5"= 0x20 恰为 `ACQ_PASSIVE`，措辞须改为枚举名而非位号 |
| C9 | 标定文件.xml 内容（d03:29 摘要 vs d09:93-101 详表） | **不冲突，d09 为超集** | d09 给出 `TransError=0.31751525`、`PixelPrecisionX=0.0048514539`、`RotNum=0` 与 `-999` 哨兵值；d03 只列 `CalibType/TransNum/RotNum/TransError` → 按 §5 去重 |
| C10 | 各章 `MachineParam.cpp` 行号引用（d03:42 `~400-1200`、d06:42/:63 `:1527/:1987`、d08:35 `:1590`） | **一致** | 实测 `MachineParam.cpp` = 2735 行，与 d00:34 台账 `MachineParam(2735)` 相符；d08 的 `相机配置` 节点 :1590 落在 d03 所称"逐键映射未展开"区段内，无冲突 |
| C11 | d04:33 的监视线程行号（`StartMotionCardMonitor/StopThread/MotionThread` = `GgMotion.cpp:2936/2959/2974`）与 `WM_USER_IOCHANGE`@:3025、`WM_USER_MOTIONPOS`@:3040 | **正确** | 实测 `GgMotion.cpp:2936` 函数定义、`:2952` `AfxBeginThread(MotionThread,this)`、`:2974` 线程体、`:3025`/`:3040` 两处 PostMessage；`GgMotion.cpp` = 3420 行 |
| C12 | d01 称 `EventsManage.cpp` 属 d10 网络与权限域，但它同时是视觉结果编辑 UI | **归属重叠未互指** | d10:12 已声明"EventsManage 由 d01/d10 共担"；但 `EventsManage.cpp` 全文（组/工位/结果编辑，`VISION_STS` 网格）只由 d01 记录过，d09 §2.1 与 d10:50-52 均未回指 → 交叉引用缺失 |
| C13 | d09:5 称"本章未精读 `VisionTaskHandle.cpp`（执行侧，属 d04/d10）" | **归属错误** | d06 才是任务执行域（`VisionTaskHandle(1677)` 在 d00:36 归 06 章）；d06:56-64 已覆盖视觉失败介入三模式的落点 |
| C14 | d11 章名/条目含 `ObjPropertyDlg`（d00:42 也把 ObjPropertyDlg 列入 11 章材料） | **与死代码判定并存但未互相标注** | `ObjPropertyDlg.cpp` 无 ClCompile 条目（d07:11 判死），d11:16-19 却按现役对话框逐条拆解其消息映射 → 需在 d11 首行加"该类不参与编译（见 d07）" |
| C15 | 行数台账 | **一致** | 实测 `DABM.cpp 7805 / GgMotion.cpp 3420 / MachineParam.cpp 2735 / VisionFncParam.cpp 4018 / MyCamera.cpp 1569 / Include\Tracker.cpp 2088 / DrawMapView.cpp 2131 / HikViewContainer.cpp 65` 全部与 d00:34-42 模块地图相符 |

## 4. 一致性核查：未决冲突（需下轮补证）

- U1 `PIFunc.dll / VFunc.dll`（d00:25 称视觉算法库、d05:45 称"源码未见加载点"）：**加载方式仍未知**，两章表述互补但都无证据；建议 d05 记录 dumpbin 导入表结果或明确"未见证据"。
- U2 `nimachinevision.h` 17 个导出函数（d05:22）与 d09 §2.2"`ShapeSearch/TemplateSearch/Annulus/ThData` 等定义位置未定位"：**同一批类型的归属未收口**——`Annulus` 在 `Include\nimachinevision.h:303` 作为形参类型出现，但 `VisionFncParam.h` 用的 `obj.annulus`（`TrackerEx.cpp:272`）究竟属于哪个头文件仍未定位；两章应共用一条"未定位类型清单"。
- U3 `sqlite3.lib`、`AdvDXFReader.lib`、`fmt_U.lib`、GenICam 系列 lib、`Include\jsoncpp.cpp`、`Include\NIMachineVision.c`、BCMenu/BtnST（d11:94 列为"未见链接证据"）：与 d00 编译事实段无对应说明，**"引用存在但可能未链接"仍无定论**。
- U4 视觉算法实际栈（NI-IMAQ 风格 d05 vs Halcon d09 §4 vs 海康 VM 的 `RunHik`/`LoadHikXml`）：三套并存，**没有一章给出"哪条链现役"的判定**；d01 仅证 `RunHik` 在 `MainFrm.cpp:480` 无条件调用。
- U5 线程清单缺主：`HomeThread`、`VisionThread`、`PollingThread`、`BallThread`、`SlaveThread`、`SubThread`（d01 有行号）与 `ImageThread/GrabThreadFuncInternal`（d08）、`MotionThread`（d04）分散三章，**无一处汇总**；且 `BallThread`/`SlaveThread` 的行号（`DABM.cpp:1642`/`:1217`）与 d01 一致但 d04/d06 未回指。
- U6 d06:45 说 `DABM.cpp:982` 的 `case 5:` "属该分派链（分支体未逐行通读）"，d01 已给出 `case 5:` 是 `UserPP` 内联展开（`GetUserProcessPackage(m_nPPID)` + 递归 `DispatchProcess`）→ **d06 应改引 d01 结论**，两章行号不冲突（`:982`）。

## 5. 去重建议（谁持有、谁引用）

| 主题 | 重复出现 | 建议唯一持有者 | 其余章节改为引用 |
|---|---|---|---|
| `WM_USER_*` 全集与分发 | d02 §3、d07:29/:33、d08:12、d04:57、d10 | **d02 §3**（含 stdafx.h:756-775 定义表） | d07/d08/d04/d10 只写"发/收 `WM_USER_SHOWIMAGE`(见 d02 §3)" |
| 共享类型 `VisionTaskNode / MyNode / CoordBuilder / PointFrom / IVA_* / ImagePack / CAMERA_CFG / TransformCoordinate` | d09 §2.1、d08（间接）、d01（`m_ExchangeData`） | **d09 §2.1** | d08 §枚举 引 d09；d01 §数据与状态 引 d09 |
| `VISION_STS / DRAW_LAYER / UI_COLOR / 角度常量` | d09 §2.2、d02（日志色）、d07（图层名） | **d09 §2.2**（真身 `VTypeDef.h`） | d07 图层表引 d09 |
| `ACQ_TYPE / CAMERA_TYPE / VENDOR_TYPE` | d08 §枚举、d09（`bAcqMode` 位义） | **d08 §枚举**（引 `CommonCamera.h:32-37`） | d09 用枚举名描述 `bAcqMode`（见 C8） |
| `标定文件.xml` 结构 | d03:29、d09 §3、d08:38、d05:27 | **d09 §3** | d03 保留一行指针；d05/d08 只写"消费点" |
| 相机 XML 键（`相机配置` + 11 属性） | d08 §配置键、d03（键名总表意图） | **d08 §配置键**（实测 `MachineParam.cpp:1590-1660`） | d03 的键表指向 d08，避免两处属性名漂移 |
| 网络/通讯设备 XML（`<设备 名称 类型 端口号 IP>`） | d10:29、d03（配置文件.xml 结构） | **d10 §协议与数据** | d03 不重复 |
| 权限模型 `EM_USER_RIGHTS / GetUserType` | d10 §登录与权限、d02（界面只读门）、d04（`GetUserType()` 只读）、d09 未见 | **d10** | d02/d04 写"按 `GetUserType()` 只读（见 d10）" |
| 第三方库/链接事实 | d11 §B、d05 §运行时 DLL、d00 §编译事实、d07 §编译面事实 | **d11 §B**（唯一清单） | d00/d05/d07 只列各自域的链接行 + 指向 d11 |
| 死代码/未编译清单 | d00:26、d07:11、d05:45、d09 §5、d11 §存疑 | **d00 §编译事实**（汇总） | 各章只保留本域条目并指向 d00 |
| 视觉失败介入三模式 | d06 §5、d01（DropOut）、d03（开关字节表） | **d06 §5** | d01/d03 指向 d06 |

## 6. 覆盖缺口（模块地图 vs 实际章节内容）

| 模块地图（d00:33-42）声明的材料 | 实际收录章节 | 缺口状态 |
|---|---|---|
| `DABMDoc/DABMView`、`mdump`（01 行） | d01 只登记了 `mdump`（`Enable/TakeSnapshot`）与 `DABM.cpp` | **缺**：`DABMDoc.cpp` / `DABMView.cpp`（文档-视图骨架，`DABMView.cpp` 在 vcxproj:469）无规格 |
| `PrjFileMng`、`DataExChangeDlg`（03 行） | d03 未展开；`m_ExchangeData` 仅在 d01/d06 被引用 | **缺** |
| `MyCan / SerialDevCtrol`（04 行） | d04:57 与 d05:20 各提一次（CMyCan = 激光 CAN） | **未收口**：无独立小节，串口/ CAN 参数无默认值记录 |
| `Include\LookAheadEx.h`（错列 09 行） | d04 未收录 | **缺**（见 C3） |
| `ReBallingDlg / ArrayDlg`（06 行） | d06:70-72 覆盖 ArrayDlg 与 `ReBallProcess`（`DABM.cpp:3644`） | 部分覆盖；`ReBallingDlg.cpp` 自身 UI 行为未记 |
| `HikViewContainer`（08 行，65 行文件） | d08 只提 `WM_USER_SHOWIMAGE` 处理方 `MyContainer.cpp:77` | **缺**：`HikViewContainer.cpp`（已编译，vcxproj:384）无规格 |
| `Common`（10 行） | d10 未展开 `Common.h`（`CCommon::GetAngle_H/GetPolyOutRect` 在 d09 §2.3 被调用） | **缺**：几何工具函数无规格 |
| `Tracker.cpp`（09 行，判死） | d09 §2.3 已记 | 已覆盖（含死代码标注） |
| 12 章标题与 d00"模块地图（11 章）"标题 | — | 地图标题写"11 章"、实为 **12 个文件**（含 d00 自身）→ d00 措辞需改 |

## 7. 格式/体例差异（合并成单文档前必须统一）

- 三类模板并存：A `职责/关键类与函数/数据与状态/对外依赖与接口/开放问题·风险`（d01,d03,d04,d05,d07,d10）；B `功能清单/关键枚举与状态/配置·数据键/未启用或存疑代码`（d08）；C 叙述式编号小节（d02,d06,d09,d11）；d00 为总览。→ 建议统一为 B 的四段骨架 + A 的"开放问题/风险"，共 5 段。
- 六章缺"开放问题/风险"：**d02、d06、d08、d09、d11、d00**（d08 有"未启用或存疑代码"可视为近亲，d09 有 §5 同义）。
- 证据标注密度不齐：d02/d09 每行带 `file:line`；d01 部分条目只有函数名；d03 表格有行号但正文有"未展开"声明；d06 有行号但个别结论自称"分支体未逐行通读"（d06:45）。
- 术语不统一：`lead 材料` / `第 N 章` / `dNN` 混用（d05:27 写"第 3/9 章"、d10:12 写"d01/d10"、d01 写"第 2/4 章交叉"）→ 统一为 `dNN`。
- 空/占位表述：多处"未见证据"是好实践；但 d05:47、d10:56-57、d06:45 的"未知/未 grep"应升级为待办清单（本文 §4）。

## 8. 建议的最终修订顺序（不改内容，只改交叉引用）

## 9. 勘误与后补（lead，2025-12-17 19:2x）
- **编译面终局事实**（取代 §3 C4 的逐条说法）：151 个 .c/.cpp 源文件中 34 个不在 118 编译单元内。完整清单见 d00 §编译面事实（含新发现：`Include\PLCModbus.cpp`、`HalconExt.cpp`、`VarManageDlg/DataExChangeDlg/VisionTaskDlg/FlowJumpDlg/LightCtrolDlg/BottomTabbedView/CommuniBase/HeaderCtrlCl/ListCtrlCl/DrawSet/DrawLabelDlg`、`jsoncpp(无任何 Json:: 引用)`、`NIMachineVision.c`）。`ConvertPixel` 编译但无 includer（半死）；`ChartCtrl` 全家被 TunDlg 使用（现役产量图表）。
- §3 C1/C2 已改：d07 数据流重写为 `fnImageCallBack→FillImageInfo(m_pBufForDriver)→PostUpdateDisplay→WM_USER_SHOWIMAGE(stdafx.h:760)`；`WM_USER_UPDATE_DISPLAY` 确认为笔误名，全链已清除。
- §3 C3/C13 已改：d00 模块地图 04 行补 LookAheadEx、06/09 行改标遗留、新增第 12 行；d09 顶部加编译面警告横幅。
- **新增第 12 章** `parts\d12-legacy-vision.md`：遗留视觉执行栈规格（VisionTaskHandle 链表模型/CVisionFncParam 序列化框架/imaq 栈/PIFunc-VFunc 退役论证）。
- 运行时定论：exe **无进程内视觉算法**（Halcon 仅 ConvertPixel 引用且无人 include；modbus 无调用；imaq 消费者全部不编译）——算法外包给海康 VM"视觉后台"（RunHik DABM.cpp:7284、HikViewContainer.cpp、TCP 9527、`SetGlobalValue:Light%d=%d`）。
§4 未决 6 条中"EventsManage 视觉结果编辑行为"随 d12 定论降级为遗留问题。

1. 先修 **C1/C2**（d07 的消息名与行号是错误事实，非体例问题）与 **C6**（HikApi 不存在）。
2. 再修 **C3/C13**（`LookAheadEx`、`VisionTaskHandle` 归属），避免读者按地图找错章。
3. 按 §5 做去重指针化（尤其 XML 键与共享类型），消除两处键名漂移风险（C8/C9/C10）。
4. 补 §6 缺口：`DABMDoc/DABMView`、`HikViewContainer`、`Common` 几何工具、`PrjFileMng`/`DataExChangeDlg`、CAN/串口参数默认值。
5. 统一体例（§7），并在 d00 增加"线程清单汇总"（收 U5）与"视觉算法栈现役判定"（收 U4）。
