# DABM · 最高规则（AGENTS.md）

本文件是本仓库所有自动化代理与贡献者必须遵守的最高规则。冲突时：本文件 > 其它文档；事实问题以下列权威文档为准。

## 1. 规则文件体系与权威文档（改动前必读）
优先级：本文件 > `docs/` 各文档 > `README.md`；同级冲突以本文件裁定表为准。

| 文件 | 角色 | 约束力 |
|---|---|---|
| `AGENTS.md`（本文件） | 最高规则：流程、红线、门控标准 | 最高，覆盖一切 |
| `docs/SPEC.md` | 行为规格（13 章，逆向还原）。代码与 SPEC 冲突时，先怀疑代码理解有误，再怀疑 SPEC | 事实权威 |
| `docs/INDEX.md` | 溯源台账 + §4 未决冲突清单（旧版 .mdata 兼容、TaskDlg 遗产符号引用方式等 6 条）。动手前先查是否撞上未决冲突 | 事实权威 |
| `docs/THREADS.md` | 线程台账（13 线程创建/线程体/停止机制/事件闸门，唯一持有）。任何涉及线程的改动先对照台账，勿在章节文档重复维护清单 | 事实权威 |
| `docs/CLEANUP.md` | 死代码清理全部已认证结论（含"永久保留""永久关闭"裁定）与门控方法学。任何"这个文件没人用"的判断先对照它的证伪记录 | 规则级（结论不可逆，除非新一轮门控推翻） |
| `docs/STYLE.md` | 编程风格 + 对齐操作的字节安全白/黑名单与两级门控（风格类改动按它执行；豁免第三方目录） | 规则级（从属于本文件 §2/§3） |
| `docs/parts/d00–d12.md` | SPEC 的分模块源材料（d01-app … d12-legacy-vision 等 13 份）。按需查阅；如与 SPEC 正文表述不一，以 SPEC 为准并可提请修订 | 素材级 |
| `README.md` | 项目简介、功能、依赖、构建速览（§6.1 含清理记录摘要） | 介绍级，规则以本文件为准 |
| `.gitignore` | 入库边界：构建输出/中间产物/运行时目录/`.deadcode_probe/` 不入库 | 规则级 |
| `.deadcode_probe/`（不入库） | 探针工作记录：STATUS.md（CLEANUP 前身草稿，以 CLEANUP.md 为准）、S2_RESULTS.md（A/B/C/D 四轮原始数字）、includes.md、vcxproj.md（复核证据）、exeA–E.bin、gate*.ps1、runcount1.ps1、round.ps1、logR*.txt | 证据级（可随时重建） |

## 2. 构建（逐字使用，禁止自创方式）
```
& 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\amd64\MSBuild.exe' `
  'DABM/DABM.vcxproj' /t:Rebuild /p:Configuration=Release /p:Platform=x64 `
  /p:WindowsTargetPlatformVersion=10.0.26100.0 `
  '/p:AdditionalIncludeDirectories="D:\GitHub\DABM\DABM;D:\GitHub\DABM\DABM\Include;D:\GitHub\DABM\DABM\ChartCtrl"' /m
```
- 注（2026-12-18）：旧命令含 `DABM\Include\nimachinevision` 路径——该目录不存在（孤儿头在 `DABM\Include\` 根下），已移除；移除前后构建产物经字节门控一致（见 CLEANUP「命令修订门控」）。
- 工程标称 v143(x64)/v140(Win32)、SDK 10.0.19041.0；本机用命令行覆盖到已装 SDK，**不得为此改 vcxproj**。
- 含 `;` 的属性必须整体内嵌引号，否则 MSB1006。exe/obj 实际落 `DABM\DABM\x64`，运行时目录（gts.dll、Res.Bin、配置文件.xml 等数据文件）在仓库根 `x64\Release`，清中间产物只清 `DABM\x64` 与 `DABM\DABM\x64` 两棵树，**绝不清运行时目录**。

## 3. 字节门控（"行为不变"的唯一可接受证据）
任何删除/重构类改动必须证明：改动前后（各自清两棵中间树、逐字相同命令全新 Rebuild）exe **长度一致**，且 diff 只落在白名单：`0x128`(TimeDateStamp) + `0xe80b4/0xe80d0/0xe80ec/0xe8108`(节戳) + `0xef940..0xef950`(PDB GUID 16B)。`.text(0x400..0xC7600)` 差异必须为 0。工具：`.deadcode_probe/runcount1.ps1`（逐 run；勿用 gate4.ps1 的 REGIONS——它合并/丢弃短 run，会严重低估）。

## 4. 血泪教训（违反 = 直接回退）
- **文本零引用 ≠ 编译零参与**：删 `#include "DABM.h"` 实测产生 689 runs/.text 406——宏/inline/资源 ID 隐形参与。include 移除子项已永久关闭（CLEANUP.md）。
- 头文件可能是活 include 边而其 .cpp 已死：`CommuniBase.h`、`DrawObj.h` 永久保留。
- 未使用 `#include` 的行也可能改变内联代码生成（include 顺序敏感）——S1 期间已验证并回退过一次。
- 门控只在**同一工具链环境**内有效（gateI 因 VS Community→BuildTools 切换已不可复现）；新一轮门控必须先重建当环境基线 exe（先存 exe 再 diff）。
- 构建可复现性未认证：本机未启用 `/deterministic`；不要在未认证时引用 exe 哈希做跨环境对比。
- 子代理/工具的数字结论必须用独立方法复核后才能作为提交依据（本次 S2 曾出现"6 runs"实为 13,301）。

## 5. 文件与编码
- 源码为 GBK/无 BOM、CRLF，**编辑必须字节级保持**（勿用会把整文件重编码为 UTF-8 的工具写源文件）；`git add` 时出现 LF/CRLF warning 属正常，勿全局 `core.autocrlf`。
- `.rtf` 是 GBK 遗留文档；更新日志为 `更新日志.txt`（GBK）。
- 仓库根的 `x64\Release\`、`.deadcode_probe\`、构建中间产物不入库（见 .gitignore）；探针工件可随时重建，exe 样本已列 CLEANUP.md 哈希。

## 6. 提交流程
- **修改后必须提交存档（红线）**：对仓库的任何修改（源码、文档、配置）在该步工作完成时必须形成 git 提交并推送 `origin` + `gitee` 双远端；工作区任何时刻不得滞留未提交的源文件改动。验证失败的试验性改动要么回退到 HEAD、要么以回退提交存档——不允许悬空状态。
- 一个提交一个意图；message 中文、说明验证方法（参照 75d83ed / 6551481 格式）。
- 每个提交推送 `origin`（GitHub）与 `gitee` 双远端 main。
- 破坏性文件操作（删除/移动）前先 `git status` 核对暂存区，提交前重跑相关门控。
- 代码与文档不一致时（INDEX §4 之外的新发现），同一提交内修正文档并登记 INDEX 台账。

## 7. 并行加速：子代理使用规则
- **鼓励**将可分解的工作并行派给子代理加速：多文件只读分析、多模块审查、独立试验轮等，按**互不相交的写作用域**切分任务（一个文件/一类产物只归一个代理）。
- 子代理的数字/结论**必须由主代理用独立方法复核后**才能进入提交（见 §4 教训条目）；给子代理的任务指令中必须包含本文件相关约束（逐字构建命令、字节门控、字节级编码保持、双远端推送）。
- **门控构建（字节 diff 类）串行单代理执行**——并行会争用两棵中间树、互相覆盖 exe，且多代理时间戳混杂使归因失效；只有可与构建隔离的分析类工作才并行。
- 并行产出的合并提交由主代理审查全量 diff 后统一提交存档（§6 红线仍由主代理兜底）。
