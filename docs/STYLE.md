# DABM · 编程风格（STYLE.md）

服从 `AGENTS.md` 规则体系（AGENTS.md > 本文件）。本文件定义 DABM 自有源码的编程风格与**对齐操作的字节安全边界**。
**存在理由**：任何风格对齐都必须通过字节门控——产出的 exe 与原程序一致。门控分两级（见 §5 与 AGENTS.md §3）。

## 0. 适用范围与文件形态基线（2026-12-18 实测）
- **适用**：`git ls-files` 中 `DABM/*.cpp`（118 个编译单元）、`DABM/*.h`（根目录头）与项目自有的 `DABM/Include` 手写头（MyCan.h、SerialDevCtrol.h、LookAheadEx.h 等）。
- **豁免（一律不动）**：`DABM/ChartCtrl/`、`DABM/Include/` 全部（含手写头——它们被 SDK 头 included，include-graph 风险与收益不成比例）、`DABM/concurrentqueue.h`、`DABM/blockingconcurrentqueue.h`、`DABM/lightweightsemaphore.h`（moodycamel 第三方）、12 个不在 vcxproj 的 `MyShow*/Get*Param.cpp`（保留裁定见 CLEANUP.md「保留裁定清单」）。第三方代码保持原样是唯一原则。
- **编码（2026-12-18 对齐后状态）**：在编译范围 154 文件已统一为 **GBK 无 BOM**——原 38 个 UTF-8+BOM 文件经无损 round-trip 断言转换（提交 `cded112`，字节门控认证 exe 不变）。豁免区仍有 BOM 文件保持原样。**新代码一律 GBK 无 BOM**；对已规范化文件增删 BOM 或再转编码仍是禁区。
- 行尾：在编译范围已统一 **CRLF**（此前 4 个在编译文件含 lone-LF，如 AdjustableDialogEx.*；实测仓库级 42 个文件有 lone-LF，均在豁免区或已归一）。文件末尾恰好一个换行（末尾换行的增删不改变 `__LINE__` 有效行号）。
- 注：早先"实测无 lone-LF"为扫描 bug，已证伪并修正。

## 1. 总原则
1. **保持既有主流风格，不做审美重写**。调查基线（2026-12-18）：413 个受控 cpp/h 中 tab 缩进 148、空格缩进 117、混合 130；366 个文件函数左大括号在换行。风格文件固化主流，而非强推新审美。
2. 大括号：**Allman**（控制语句/函数左括号独占一行，与主流一致），单行 if 不许省略括号——但**已有省略保持原样**（补括号会移动行号，违反 §5 硬门控）。
3. 命名：匈牙利前缀（C 类、m_ 成员、p 指针、b 布尔、n 整型…）——存量不改名（类名进 RTTI 字符串、inline 函数签名改动可能翻转 COMDAT 折叠，改名属禁止操作 §4）。新代码新符号沿用现有前缀。
4. 注释：中文注释保持 GBK；`//` 风格与块注释均允许，不做转换。

## 2. 排版规范（目标态）
- 缩进：**规范形 = n 个 TAB + 0–3 个 SPACE**（4 列显示宽度换算，列位置逐列保持）；行首空白不允许其它排列（如 8 空格、TAB+3TAB 混排）。**行内**任意两个非空白字符之间的空白（续行对齐、列对齐）一律不动。
- 行尾空白（空格/tab）一律清除。
- 文件末尾必须且只有一个换行符。
- 预处理指令（`#include`/`#define`/`#ifdef`）从列 1 开始，不加缩进。
- 超过 ~120 列的语句可折行；**宏定义续行 `\` 的增删移动绝对禁止**（见 §4）。

## 3. 对齐操作白名单（仅这些改动允许）
1. 行首缩进空格↔tab（tab 化）；
2. 行尾空白清除；
3. 文件末尾换行规范；
4. 纯空白行的增删（行号影响见 §5 门控分级）；
5. 注释文本内容本身的重排（注释在 §4 名单之外时）。

## 4. 对齐操作黑名单（任何情况下禁止）
- 改任何字符串/字符字面量（GBK 字节原样；包括 `"DABM.h"` 这类路径串）。
- 增/删/移动/重排 `#include`（含注释化 include）。
- 增/删/移动宏定义与续行 `\`；改任何宏体。
- 改行号：`__LINE__` 实测被大量使用（错误上报如 `GetResString(IDS_NOT_INIT)+CString(format(_T("（第 %d 行）"), __LINE__))` 遍布 GgMotion/NetBG/MotionDlg），此外 assert/日志文本会随行号变化。
- 改标识符拼写/大小写（`__if_exists(CTab2::OnNcHitTest)` 按名字匹配；类名进 RTTI；inline 签名参与 COMDAT 折叠）。
- 改 `#pragma`、编译指示、属性、段指令。
- 触碰 §0 豁免目录。
- 把 `else if` 链拆/并、把单行控制语句补/去括号（改变行数或 token）。

## 5. 门控（硬门控，校准已认证）
- **硬门控（唯一采用）**：改动前后 exe 逐字节 diff 恰为白名单 6 runs——`0x128`(TimeDateStamp) + `0xe80b4/0xe80d0/0xe80ec/0xe8108`(节戳) + `0xef940..0xef950`(PDB GUID 16B)；长度必须一致；`.text(0x400..0xC7600)` 差异 = 0。适用于全部对齐轮验收。
- **校准结果（2026-12-18，已认证）**：同源码连续两次全清 Rebuild（BuildTools 17.14.60），rep1 vs rep2 逐字节 diff = **恰 6 runs**（`0x128`、`0xe80b4`、`0xe80d0`、`0xe80ec`、`0xe8108` 各 1B TimeDateStamp/节戳 + `0xef940` 16B PDB GUID），长度同为 5,326,848。**本环境硬门控完全适用**，风格对齐一律用硬门控验收（软门控作废不用）。校准样本：`.deadcode_probe/rep1.bin`、`rep2.bin`。
- **两阶段对齐验收记录（2026-12-18）**：
  - 编码阶段 exeEnc：vs 基线 exeA = 恰 6 白名单 runs，.text 0（提交 `cded112`）。
  - 排版阶段 exeWS：vs exeEnc = 恰 6 runs；合并态重验 vs exeA 仍恰 6 runs、长度 5,326,848 不变（提交 `becc646`）。
  - 独立复核：对全部改动文件忽略空白字节与 BOM 后与 HEAD 逐字节恒等（`.deadcode_probe/cidcheck.ps1`）；幂等复扫 wsnorm5 dry changed=0。
- 门控构建流程按 AGENTS.md §2/§3 逐字执行（清两棵中间树、先存 exe 再 diff、串行单代理）。工具：`.deadcode_probe/runcount1.ps1`。

## 6. 落地流程
1. ~~校准~~ ✔（§5，硬门控适用）。
2. ~~全范围对齐~~ ✔ 两阶段提交 `cded112`（编码 38 文件）+ `becc646`（排版 107 文件；154 文件范围，37 个已合规）。工具链：`.deadcode_probe/bom2gbk.ps1`（无损断言转换）、`.deadcode_probe/wsnorm5.ps1`（字节级、幂等）、`.deadcode_probe/cidcheck.ps1`（内容恒等复核）。
3. 增量规则：**新改动**必须走同一工具链 + 硬门控才能提交；门控构建串行单代理（AGENTS §7）。
4. 工具要求：字节级处理（GBK 原样、CRLF 原样），禁用会把文件重编码为 UTF-8 或自动加 BOM 的工具；每片提交前 `git status` 核对只有授权文件变更。
