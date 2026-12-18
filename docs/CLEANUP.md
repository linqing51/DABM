# 死代码清理 · 最终状态（2025-12-18）

## 已完成并提交（已推送 origin+gitee，至 `51ce560`）
- **S1 = `75d83ed`**：删除 34 个不参与编译的 .c/.cpp（清单见 commit 与 SPEC「编译单元双重核验」节）。门控：当时 VS Community 工具链下基线 gateI.bin，PASS（白名单 11 字节）。
- **S2 = `6551481`**：删除 12 个零引用死类头。门控：4 轮协议（A=HEAD 基线 exeA.bin；B/C/D=删除子集），**B/C/D vs exeA 全部恰白名单 6 runs（@0x128 + 4×节戳 + PDB GUID 16B@0xef940），.text 差异 0**（lead 独立字节复核 + 子代理 runcount1.ps1 双重一致，SHA256 对齐：exeA=23A90482…、exeD=EDE6A3DB…）。

## 永久保留（活 include 边，勿删）
- `DABM/CommuniBase.h` ← MyCan.h:2、SerialDevCtrol.h:2（SerialDevCtrol.h:6 还有 `public ICommuniBase`——该符号是否存在另议，include 边已证活）。
- `DABM/DrawObj.h` ← DABMDoc.h:7。
- 全部 `DABM/Include/*.h`（经 AdditionalIncludeDirectories 参与编译，引号+尖括号复核无法穷尽 → 不删）。
- `Include/LookAheadEx.h` ← GgMotion.h:7（其 .cpp 不在 ClCompile——若删 .cpp 属二级候选，未做）。
- CAdjustableViewEx 在存活代码中仅以 `MotionDlg.h:6 #define CAdjustableViewEx CFormView` 宏形出现，无真实依赖。

## 保留裁定清单（不参与编译但**保留原样**，2026-12-18 裁定）
以下文件不在 `DABM.vcxproj` ClCompile（= 不参与编译，字节门控意义上删之无害），但按语义价值裁定**永久保留、不移除、不归档、不改动**：
- `CommuniBase.cpp`、`DrawObj.cpp`——其 **.h 是活 include 边**（见上节），保留 .cpp 维持"接口-旧实现"对照语义；删 .cpp 会让头显得无源可依。
- `GetHSystemParam/GetImgaeParam/MyShow2DCodeParam/MyShow2DSearchParam/MyShow3DCodeParam/MyShowCalibParam/MyShowImgaeParam/MyShowLableCodeParam/MyShowMatchParam/MyShowPointExtractParam/MyStart1OfNParam.cpp`（11 个）+ `VisionFncParam` 侧参数显示族——**.mdata 序列化格式的历史活文档**：旧版 .mdata 兼容性验证（INDEX §4）需要逐字段对照这些显示/装载代码；STYLE §0 已将其列为对齐豁免。
- 处置原则：如未来要移除任何上述文件，必须先在 INDEX 登记新未决项并等待旧 .mdata 兼容结论收口，不得顺手清理。

## 证伪记录（防重蹈）
- 子代理首轮"12 头删除致 RTTI/COMDAT 级联、rdata+16B"——错：+16B 是环境差异（exeA 同有）。其 gate4.ps1 的 REGIONS 会合并/丢弃短 run，数字严重低估；以 runcount（逐 run）为准。
- 二级候选"PictureEx/MyCamera/TrackerEx/MyContainer 死"——全部证伪（活跃）；"继承 CommuniBase、CPooledArray"——幻觉。
- gateI.bin 不可跨环境复现：S1 之后本机 MSBuild 由 `Program Files\...\Community` 变为 `Program Files (x86)\...\BuildTools`（17.14.60，MSVC 14.44.35207）——原因未查明（可能自动更新）。**字节门控只在同一环境、同命令、清两棵中间树（DABM\x64、DABM\DABM\x64）的全清重建内有效。**

## 进行中
- ~~E 轮 include 移除试验~~ **已证伪（E 轮 FAIL，已回退）**：移除 DABMView.cpp:9 / MyPropertyWithButton.cpp:5 的 `#include "DABM.h"` → vs exeA 689 runs（.text 406），真实代码变化——DABM.h 携带宏/inline/资源 ID 参与这两 TU 编译，文本零引用≠编译零参与。**include 移除子项永久关闭。**（顺带闭环 R2 之谜：其超额差异与该 689/406 指纹完全一致。）
- 二级候选（头活/cpp 死对，如 LookAheadEx）：**不再做文件级删除**——字节门控环境成本高、收益小；建议保持现状，仅留本文档。

## 死链登记（2026-12-18 U3 收口新增，只登记不处置）
- `modbus.lib / modbus_d.lib`：在 vcxproj AdditionalDependencies（:105,133,163,193）但为**死链项**——唯一引用头 `Include\PLCModbus.h` 无 includer（其 .cpp 已删于 75d83ed），exe 内嵌字符串 modbus 族=0（链接器未拉入任何成员）。**不得**顺手从链接清单移除：AdditionalDependencies 属构建面改动，需单独门控轮。
- `Lib\`、`Lib\x64\` 不在库搜索路径（工程无 AdditionalLibraryDirectories；LibraryPath 追加仅 :84/:92=`Lib\Camera\win64`+`Include\bit7z\lib`）。`Lib\x64\sqlite3.lib` 等能被解析属链接器对 obj 同目录的隐式搜索——环境巧合，勿依赖。
- GenICam 的 `CLProtocolLinkage.h:41`/`GenApiLinkage.h:40-41` 等 `#pragma comment(lib)` 全部位于零 includer 的死 include 树内——"pragma 在场"≠"生效"。

## 命令修订门控（2026-12-18）
AGENTS §2 构建命令移除不存在的 include 目录 `DABM\Include\nimachinevision`（无害冗余）后全新 Rebuild：exe 长度 5,326,848 不变，vs 基线 exeA.bin diff = 恰白名单 6 runs（@296 len2 + 4×节戳 + PDB GUID 16B@981312），`.text` 差异 = 0（样本 `.deadcode_probe/exeDOCS.bin`）。命令修订认证为行为不变。

## 工件索引
探针工件（exe 样本、构建日志、脚本）保存在未跟踪的工作目录 `.deadcode_probe/`：exeA/B/C/D.bin(.exe)、logR[A-D].txt、round.ps1、runcount1.ps1、gate3/gate4.ps1（区域合并法，慎用）、includes.md、S2_RESULTS.md、msg_s1/s2.txt。基线 exe 哈希见上；任何新门控先重建当环境 exeA 等价物。
