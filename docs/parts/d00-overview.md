# 产品概要与版本史（逆向推断）
> **勘误指针(2026-12-18)**:PIFunc/VFunc"视觉算法库"已证伪=孤儿遗留部署物(INDEX §4-U1);线程清单唯一持有改 docs/THREADS.md(U5);SlaveThread 创建 :806/体 :816-1215(旧文 :1217 为 INDEX 笔误)。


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
- 运行时目录（x64\Release）：`gts.dll GTS_DABM.cfg`、`HPSocket_U.dll`、`Logger.dll`、`7za.dll`、`PIFunc.dll VFunc.dll`（视觉算法库）、`Res.Bin`（资源包）、`配置文件.xml 标定文件.xml DABM.dat *.bk DABM.7z`、`更新日志.txt`。
- **编译单元双重核验**（DABM.vcxproj ClCompile=118 + `DABM\x64\Release\*.obj`=118，2025-12-17 本机全新构建）：源码树 151 个 .c/.cpp 中 **34 个不参与编译**（死代码/遗留）：
  - 视觉栈：`VisionFncParam.cpp`、`VisionTaskHandle.cpp`、`ReferImgMng.cpp`、`Include\NIMachineVision.c`、`Include\Tracker.cpp`、`HalconExt.cpp`（→ 第 12 章）
  - 旧绘图：`DrawMapView/DrawObj/DrawTool/DrawToolDlg/DrawMarker/DrawSetDlg/DrawLabelDlg/ObjPropertyDlg`
  - 旧 UI/工具：`VisionTaskDlg、FlowJumpDlg、LightCtrolDlg、VarManageDlg、DataExChangeDlg、BottomTabbedView、CommuniBase、HeaderCtrlCl、ListCtrlCl`
  - 外设/通信遗留：`Include\PLCModbus.cpp`（exe 无 modbus_* 调用）、`Include\CustomStatusBar.cpp`
  - vendored 未用：`BCMenu、BtnST、ShadeButtonST、CeXDib、BufferPtr、jsoncpp、TrafficListCtrl`（jsoncpp 无任何 Json:: 引用）
  - 半死：`ConvertPixel.cpp`（编译但无人 include 其头）；`ChartCtrl 全家桶`编译且被 TunDlg 使用（产量图表）。
  - 结论：运行时**无进程内视觉算法栈**（Halcon/imaq 均"链接在场、调用缺席"），现役视觉=取像+显示+外部"视觉后台/海康VM"进程（RunHik DABM.cpp:7284、HikViewContainer、TCP 9527）。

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
