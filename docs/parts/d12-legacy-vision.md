# 视觉任务执行与算法栈（未编译遗产）
> **勘误指针(2026-12-18)**:PIFunc/VFunc 推断链补第四路证据(导入表/延迟表/导出名/exe 串全零)——整栈退役判定维持且加强;本章载体文件(VisionTaskHandle/VisionFncParam 等)已被 75d83ed 删除,所有行号读作"(75d83ed 前)"历史坐标(INDEX §4 引用失效警示)。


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
