# DABM

> ⚠️ 非官方逆向工程说明（unofficial）。`docs/SPEC.md` 及本 README 基于对源码的静态分析撰写，与原厂无关。

![version](https://img.shields.io/badge/version-2.4.0.1-blue)
![stack](https://img.shields.io/badge/stack-C%2B%2B%2F%20MFC-orange)

DABM 是一款基于 **MFC（SDI 文档/视图架构）** 的工业设备上位机控制软件，用于激光锡球焊（植球）设备：在界面中编辑**方案 / 任务点 / 阵列 / 工艺包 / 动作**，驱动**固高运动控制卡、激光控制器、相机与视觉（Halcon）**完成加工，并提供参数管理、日志、撤销、调试等完整配套能力。

- 文档类型：`.mdata`（方案数据文件，默认方案存于 `默认方案/`）
- 字符集：Unicode；平台：x64 / Win32
- 当前版本：**2.4.0.1**（变更记录见 [`DABM/更新日志.txt`](DABM/更新日志.txt)，2021.03 首发 → 2025.09 持续更新）

---

## 主要功能

| 模块 | 说明 |
| --- | --- |
| **方案 / 任务编辑** | 任务点、阵列、任务点间跳转（实时位置 + 爬升高度）、动作编排（锡球焊、相对运动等）、工艺包封装重复加工动作 |
| **图形绘制框架** | 现役：ImageView / ImageDisPlayer / LightDrawObj / RotatedRect / TrackerEx（ROI 与覆盖层）；DrawObj/DrawTool/DrawMapView/DrawMarker 为**未编译的旧画布**（见 SPEC 第 7 章） |
| **运动控制** | 固高 GTS 运动控制卡（`GgMotion`，`gts.lib`/`gts.dll`）、平台手动、回零（HomeProcess / HomeSetting）、双工位左右独立偏移 |
| **激光控制** | 激光控制器通讯（使能 / 出光 / 急停 / 复位 / 红光）、追光激光模式、激光参数分段传送、气压调试曲线 |
| **机器视觉** | 海康机器人 MVS 相机 SDK（`MvCameraControl`，GigE/USB3，含 Basler 兼容）取像+显示；算法在外部"视觉后台"（海康 VM，TCP 9527 通道）；Halcon/NI-IMAQ/PIFunc 栈为**已退役遗留**（SPEC 第 5/9/12 章） |
| **通信 / IO** | CAN（AdvCan）、串口（SerialPort / SerialDevCtrol）、HPSocket 网络（NetBGClient / NetBGServer）、IO 状态监控、激光器/灯塔/阀门等 IO 映射（Modbus/PLCModbus 为未编译遗留） |
| **数据与参数** | `配置文件.xml`（pugixml）、`DABM.dat`、`GTS_DABM.cfg`、变量管理、工程文件管理（PrjFileMng）、7z 打包（bit7z）、DXF 导入（AdvDXFReader）、sqlite3 |
| **基础设施** | 撤销/重做（MyUndo / Undoable）、日志输出（MsgOutPutDlg / Logger）、崩溃转储（mdump）、多线程队列（concurrentqueue 系列）、登录权限、数据交换、事件管理 |

## 技术栈

- **语言 / 框架**：C++、MFC（SDI 文档视图）、Unicode
- **IDE / 工具集**：Visual Studio 2015（v140，Win32 配置）/ Visual Studio 2022（v143，x64 配置）；Windows 10 SDK（10.0.19041.0）
- **第三方库**：Halcon、海康 MVS、固高 GTS、HPSocket、pugixml、jsoncpp、fmt、bit7z、modbus、sqlite3、ChartCtrl、GridCtrl、concurrentqueue 等（详见 [`DABM/Lib`](DABM/Lib)、[`DABM/Include`](DABM/Include)）

## 目录结构

```
DABM/
├── DABM.sln                  # VS 解决方案
├── README.md
├── .gitignore
├── DABM/                     # 主工程
│   ├── DABM.vcxproj(.filters/.user)
│   ├── Halcon.props           # Halcon 属性表（依赖 HALCONROOT 环境变量）
│   ├── 环境变量.props          # include/lib 路径与 setupapi.lib
│   ├── *.cpp / *.h            # MFC 源码（对话框、视图、控制、绘图等）
│   ├── ChartCtrl/             # 图表控件
│   ├── Include/               # 第三方头文件与源码（bit7z、Camera/GenICam、GridCtrl、HPSocket、json、…）
│   ├── Lib/                   # 第三方库（gts、HPSocket、modbus、sqlite3、Logger、Camera/GenICam、x64/…）
│   ├── res/                   # 资源（图标、位图、光标）
│   ├── DABM.rc / resource.h   # 资源脚本
│   └── 更新日志.txt            # 变更记录（2021.03 → 2025.09）
└── x64/                      # 构建输出（Debug / Release，已被 .gitignore 忽略）
    └── <配置>/               # DABM.exe、DLL、配置文件.xml、DABM.dat、默认方案/、日志/ 等
```

## 构建与运行

1. **安装环境**：Visual Studio 2022（x64，v143 工具集）或 Visual Studio 2015（Win32，v140 工具集）+ Windows 10 SDK（10.0.19041.0）。
2. **配置 Halcon**：设置 `HALCONROOT` 环境变量指向 Halcon 安装目录（`Halcon.props` 依赖 `$(HALCONROOT)\include`、`$(HALCONROOT)\lib`）。
3. **打开解决方案**：`DABM.sln`，选择 `Debug/Release` × `Win32/x64`，编译 `DABM` 工程。
4. **运行依赖**：输出目录需有 `gts.dll`、`HPSocket_*.dll`、`Logger.dll`、`7za.dll`、Halcon 运行库（在 PATH 中）等；首次运行会生成/读取 `配置文件.xml`、`DABM.dat`、`GTS_DABM.cfg`、`默认方案/`、`日志/`。

## 仓库

- GitHub：<https://github.com/linqing51/DABM>
- 分支：`main`

## 文档

- 完整逆向规格：[`docs/SPEC.md`](docs/SPEC.md)（13 章 ≈ 930 行，断言带 文件:行号）
- 章节台账与一致性核查：[`docs/INDEX.md`](docs/INDEX.md)
- 分章源文件：[`docs/parts/`](docs/parts)
