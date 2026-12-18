# 视觉功能参数与标定
> **勘误指针(2026-12-18)**:§2.2"未定位类型"收口——13 个遗留结构体属**仓库外缺失 SDK 头**(nivision.h 从未入库;75d83ed^ 快照仅有使用点,宿主 .cpp 已删且从不编译);自有权威定义单套在 VTypeDef.h(sAnnulus :1007-1015 等),nimachinevision.h=零 includer 孤儿头(INDEX §4-U2);Halcon 链判"预处理期剔除"(U4);本章引用的 VisionFncParam/HalconExt/Tracker 行号读作"(75d83ed 前)"。


证据根目录：`DABM\` = `D:\GitHub\DABM\DABM\`。共享结构体真身在 `DABM\stdafx.h`（不是 VTypeDef.h）。
> ⚠️ **编译面警告（后补，经 118 obj + vcxproj 双核）**：本章 §1 的 `VisionFncParam.cpp` 与执行侧 `VisionTaskHandle.cpp`（属第 6 章/d12）**均不参与当前构建**——它们是旧 NI-IMAQ 算法栈的遗产代码，现役视觉执行在外部"视觉后台/海康VM"进程。现役视觉面 = TrackerEx + VTypeDef + stdafx.h 模型字段 + 标定文件.xml + d08 相机层。遗产栈规格已另立 `d12-legacy-vision.md`，本章读到时请先带着"这是历史 schema"的预期。

## 1. 视觉功能参数模型（VisionFncParam.cpp 4018 行 / VisionFncParam.h 706 行）

### 1.1 类型枚举（20 类）
`typedef enum VisionFncType_Enum { TYPE_BASE_PROCESS, TYPE_TEMPLATE, TYPE_EDGE, TYPE_FILTER, TYPE_MORPH, TYPE_THRESHOLD, TYPE_OBJFILTER, TYPE_MEASURE, TYPE_COORD, TYPE_OBJANALYSE, TYPE_MSG, TYPE_IMG, TYPE_SHAPE, TYPE_DECODER, TYPE_VARMANAGE, TYPE_FLOW, TYPE_DRAWLABEL, TYPE_MOTIONMANAGE, TYPE_MARKMANAGE, TYPE_LIGHTMANAGE, TYPE_END } VisionFncType;`（VisionFncParam.h:4-7）。

### 1.2 基类契约
- `class CVisionFncParam : public CObject`（VisionFncParam.h:9），`DECLARE_SERIAL`（:11），实例数据仅 3 项：`CStringArray options`（:16）、`void* m_pFncParam`（:22）、`std::vector<IVA_Results4Exchange> v4ExchangeParams`（:24，注释“数据交换来源”）、`VisionTaskNode m_TaskNode`（:31）、`DWORD m_ulVersion`（:13）。
- 子类协议（全 virtual）：`GetSubTypeCount/GetAllSubType/GetSubTypeName/GetType/AddParam/DelParam/SetParamSize/GetParamSize/SetParam/InsertParam/GetParam/GetProcessResults/GetSizeOfResults/ClearProcessResults/GetPointCount/GetAngleCount/Serialize`（VisionFncParam.h:34-53）。参数以 `void*` 索引存取，即“参数数组 + 类型化访问器”的双层设计。
- 构造：基类填 `m_TaskNode.stepName=_T("功能模板")`，再把常量字符串 `aVisionFnc`（`const static TCHAR aVisionFnc[256]`，VisionFncParam.h:12）按逗号 `Tokenize` 成 `options`（VisionFncParam.cpp:10-21）；`m_ulVersion=0; m_pFncParam=NULL`（:21-22）。
- 每个具体类用 `IMPLEMENT_SERIAL(CXxxFncParam, CObject, 0 | VERSIONABLE_SCHEMA)` 注册（例 VisionFncParam.cpp:624）；基类 `Serialize` 里写版本号的一段被注释掉（VisionFncParam.cpp:96-101）——**版本字段实际不落盘**。
- 基类 `TypeCount = 1`（VisionFncParam.h:28）。

### 1.3 参数数组容器与子类型数（`enum { TypeCount = n }`）
| 类 | 容器（VisionFncParam.h 行） | TypeCount |
|---|---|---|
| CEndFlagFncParam | —（:65-77） | 1（:70） |
| CLightFncParam | `std::vector<LightData> vLightParam`（:84） | 1（:87） |
| CDrawLabelFncParam | `std::vector<CDrawMarker> vOverlayParam`（:113） | 9（:116） |
| CFlowJumpFncParam | `std::vector<JumpParam> vFlowJumpParam`（:142） | 5（:145） |
| CVarFncParam | `std::vector<VarManage> vVarManageParams`（:169） | 3（:172） |
| CMotionFncParam | `std::vector<MotionParam> vMotionParams`（:196） | 3（:199） |
| CMarkFncParam | `std::vector<MarkParam> vMarkParams`（:223） | 0（:226） |
| CImageLoaderFncParam | `std::vector<ImagePack> vImageParams`（:250） | 5（:254） |
| CCoordFncParam | `vCoordParams<CoordBuilder>`(277)+`vModelData`/`vProcessData<TransformCoordinate>`(278-279) | 2（:283） |
| CMsgEventFncParam | `std::vector<TaskMessage> vMsgParams`（:314） | 3（:318） |
| CMeasureFncParam | `vParamsFrom<PointFrom>`(340)+`vProcessData<double>`(341) | 15（:345） |
| CFiltersFncParam | `std::vector<EdgeFilterData> vFilters`（:373） | 6（:376） |
| CThresholdFncParam | `std::vector<ThData> vThresholdData`（:403） | 10（:406） |
| CShapeFncParam | `vShapeFilters<ShapeSearch>`(432)+结果 `vProcessCirclData<CirclReport>`/`vProcessRectData<MatchRectReport>`(434-435) | 2（:438） |
| CTemplateFncParam | `vTempData<TemplateSearch>`(471)+`vProcessData<MatchRectReport>`(472) | 2（:469） |
| CEdgeFncParam | `vRcSearch<RotatedRect>`(517)、`vArcSearch<Annulus>`(518)、`vEdgeData<EdgeDataEx>`(519)、结果 `vProcessLineData<MyEdgeReport>`/`vProcessCirclData<CirclReport>`(521-522) | 3（:515） |
| CMorphFncParam | `std::vector<MorphotogyData> vMorphData`（:580） | 17（:583） |
| CObjFiltersFncParam | `std::vector<ObjFilterOptions> vObjFilters`（:607） | 44（:610） |
| CObjAnalysisFncParam | `vProcessData<double>`(635)+`vObjAnalysis<ObjAnalysData>`(636) | 31（:639） |
| CCodeReaderFncParam | `vProcessData<CodeDataReport>`(673)+`vCodeParam<ReadCodeData>`(674) | 2（:670） |

另有 `typedef CTypedPtrList<CObList, CVisionFncParam*> CFncParamList;`（VisionFncParam.h:62）——步骤链用 MFC 对象指针链表；`static Pfun Dispose`（:32，`typedef void(*Pfun)()` :23）为全局静态回调钩子。

### 1.4 中文步骤名与子类型选项（构造期写死）
- 基类 `_T("功能模板")`（VisionFncParam.cpp:12）；`CFiltersFncParam` `_T("边缘轮廓增强")`、`uVisionType=TYPE_FILTER`（:315-316），options 为 `"1".."TypeCount"` 数字串（:318-322）；`CShapeFncParam` `_T("标准图形搜索")`、`TYPE_SHAPE`（:435-436），options = `圆形搜索`/`矩形搜索`（:437-438）。其余类同款（ctor 行见 §1.5 索引）。
- 签名分布索引（VisionFncParam.cpp）：Filters 312-430、Shape 432-623、Template 626-965、Edge 967-1552、Morph 1554-1681、ObjFilters 1683-1884、ObjAnalysis 1886-2092、Threshold 2094-2240、Measure 2242-2485、Coord 2487-2687、MsgEvent 2689-2798、ImageLoader 2800-2907、CodeReader 2909-3232、Var 3234-3345、Motion 3347-3463、Mark 3465-3642、FlowJump 3644-3753、DrawLabel 3755-3874、Light 3876-4002、EndFlag 4004-4018。

### 1.5 默认参数样本：`CShapeFncParam::AddParam()`（VisionFncParam.cpp:456-476）
`ShapeSearch ts; bClosed=TRUE; nMode=0; nEdgeType=0; nContrast=15; nScore=800; nTarget=1; nGap=15; nWidth=10; nMinLength=25; rcSearch={0,0,600,400}; nRang[0]=10, nRang[1]=500, nRang[2]=10, nRang[3]=500; vShapeFilters.push_back(ts);`
即：评分门限按 0-1000 千分制（800），搜索框默认 600×400 像素，`nRang[4]` 为四边边缘搜索带宽度（10/500）。

### 1.6 类型化访问器（把 `void*` 语义化）
- 模板：`GetTemplateParam(nIndex, TemplateSearch&)`(:675)、`GetTemplateParam(nIndex)` 返回指针(:685)、`SetTemplateParam`(:692)、`SetGTemplate_Contrast(BYTE)`(:702)、`SetTemplate_Score(int)`(:712)、`SetTemplate_Rect(Rect&)`(:722)、`SetTemplate_Type(BYTE)`(:733)、`SetTemplate_Refer(BYTE)`(:743)、`SetTemplate_Search(BYTE)`(:753)。
- 图形：`SetShapeParam(UINT, const ShapeSearch&)`（:526，声明 VisionFncParam.h:459）。
- 边缘：`GetRotatedRect`(:988)、`GetRect`(:998)、`SetRotatedRect` 两版本(:1011,:1026)、`SetAreaCount`(:1037)/`GetAreaCount`(:1045)、`GetEdgeParam`(:1084)/`SetEdgeParam`(:1095)、逐字段 setter `SetEdge_Type/Search/Dir/Contrast/Gap/KernelSize/Width`(:1105-1173)、`GetAnnulus`(:1175)/`SetAnnulus`(:1185)——边缘功能同时支持“矩形带方向”与“环形（Annulus）”两种 ROI。
- 坐标：`GetModelResults`(:2562)、`GetProcessResults`(:2569)、`GetProcessResultsDiff`(:2576)、`GetSizeOfModelResults`(:2597)/`GetSizeOfResults`(:2602)。
- 读码：内部映射表 `CCodeReaderFncParam::CStringMap`（:2909,:2957）+ `Destroy`(:3015)，码制/等级查询 `GetGradeStandard`(:3167)、`GetSupporType` 两版本(:3190,:3202)、`GetSupporTypeID`(:3215)（拼写 `Suppor` 为原文）。

### 1.7 落盘格式（.mdata，CArchive 二进制）
- 每条记录先写 `UINT nSize` 再逐元素写字段（统一手法，例 :560-622、:106-132、:210-268）。
- `ShapeSearch` 落盘字段序：`nMode, nEdgeType, nContrast, nTarget, nGap, bClosed, nScore, nWidth, nMinLength, nRang[0..3], rcSearch.{top,left,height,width,angle}`（:571-590）。
- `VisionTaskNode`（步骤节点本身）落盘见 `CVisionFncParam::_Serialize(CArchive&, VisionTaskNode&)`（:137-185）。
- 结果交换三元组 `IVA_Results4Exchange` 落盘 `nExchangeIndex/nResultIndex/nDataIndex`（:117-119）——对应 stdafx.h:228-233。
- 变量映射 `vMyParamMapData` 落盘 `nID + resultName + type + 值`，`type` 0=double、1=int、2=定长字符串（`ar.Write(a.resultVal.strVal, sizeof(...))` :237）；**写入分支中 `default: a.type = 1;` 后无 break，落入 case 1**（:229-234），即未知类型被强制按 int 存——读分支 `default: break`（:263-264），读写不对称。
- `std::vector<double>` 结果向量专用重载（:185-208）。

## 2. 共享类型真身

### 2.1 视觉任务/结果结构在 stdafx.h
- `IVA_Results4Exchange{ UINT nExchangeIndex; UINT nResultIndex; UINT nDataIndex; }`（stdafx.h:228-233，注释“共享区序号/结果序号/数据序号”）。
- `union IVA_ResultValue{ double dVal; int intVal; TCHAR strVal[512]; }`（stdafx.h:235-240）；`IVA_Result_Struct{ CString resultName; ... }`（:242-245）。
- `PointFrom{ BYTE nType,nResultFrom,nResultIndex,nSubIndex; }`（stdafx.h:324-330，注释“类型:像素;现实”）。
- `CoordBuilder{ USHORT nType,nPointFrom,nResultIndex4Point,nPointIndex,nAngleFrom,nResultIndex4Angle,nAngleIndex; }`（stdafx.h:332-341）——`nType` 注释“XY坐标R角度;XY坐标;角度”，由多个结果点/角拟合出局部坐标系。
- `MyNode{ int nRoot,nIndex,nMark; BYTE nDir; }`（stdafx.h:351-357），`nMark` 位义：bit0 disable、1 NG、2 OK、3 NG Pass（:355）。
- `VisionTaskNode : public MyNode { BYTE uVisionType,uSubType,uImageIndex,uCoordType; USHORT uHeight; TCHAR stepName[256]; TCHAR stepInfo[256]; }`（stdafx.h:367-377）——`uImageIndex` “图像从相机;步骤;缓存索引”，`uCoordType` “0-绝对；1~N相对变换”，`uHeight` 仅界面行高。
- `ImagePack{ BYTE bType,nIndex; USHORT nTime; TCHAR ImgFilepath[256]; }`（stdafx.h:359-365，bType：缓存/硬盘-自动时间/硬盘-固定路径）。
- `Camera_Cfg`（stdafx.h:210-225）：`nIndex,nCameraID,bAcqMode`(bit0 连续/触发, bit5 手动取图/回调)`,bAutoExp,nFps,nExposure,nMirror,nBufferCounter,upxu,upyu(像素精度 um),fAngle,std::vector<double> CalibMatrix`（:224 “校正矩阵”）。
- `TransformCoordinate`（stdafx.h:414 收尾）：含 `double pos[3]`（:320 属该结构区）。

### 2.2 VTypeDef.h 真身是显示/几何层，不含视觉参数结构
- `enum DRAW_LAYER { BASIC_INFO_LAYER=0, ASSISANT_INFO_LAYER, MATCH_INFO_LAYER, CALCULATED_INFO_LAYER, LINE_DETECT_INFO_LAYER, SHAPE_DETECT_INFO_LAYER, OBJ_INFO_LAYER, MEASURE_INFO_LAYER, SEARCH_RC_TEMPLATE, RC_TEMPLATE, SEARCH_RC_LINE, CODEFIND_LAYER, LAST_LAYER, USER_LAYER }`（VTypeDef.h:28-31）。
- `enum VISION_STS { NORMAL=0, VISION_PROCESSING, VISION_POS_FAIL, VISION_POS_OK, VISION_CLASSIFY_FAIL, VISION_CLASSIFY_OK, VISION_STOP, VISION_ERROR }`（VTypeDef.h:32-34）。
- `enum UI_COLOR`（VTypeDef.h:36-98）值为 **BGR 序**（`Red=0x0000FF`、`Blue=0x8B0000`），并有 `#define RGB2COLORREF(rgb) RGB(GetBValue,GetGValue,GetRValue)`（:12）。
- 角度换算常量：`VLPI`、`RADIAN=180/π`、`ARADIAN=π/180`、`#define ArcAngle(x) (ARADIAN*x)`（:17-26）。
- 图像帧：`Image_struct{ BYTE* pBufAddr; USHORT nWidth,nHeight; UINT enPixelType,nFrameLen,nFrameNum,nTriggerIndex; USHORT nInput,nOutput; SYSTEMTIME stime; }`（:100-112）+ `ImageSharedPtr = std::shared_ptr<Image>`（:114）+ 共享内存帧描述 `MY_SHARE_DATA_CONTENT{nUseFlag,nReserved,stFrameInfo,pChunkData}`（:116-123）。
- 几何模板：`stPointT{T x,y}`（:138）、`stSizeT{T cx,cy}`（:141）、接口 `IPoint`(132)/`ILine`(145)、`RotatedRect`（:1035 收尾）。
- 参数类用到的 `ShapeSearch/TemplateSearch/EdgeDataEx/ThData/Annulus/MorphotogyData/ObjFilterOptions/ObjAnalysData/ReadCodeData/LightData/JumpParam/MarkParam/MotionParam/VarManage/TaskMessage/EdgeFilterData/MatchRectReport/CirclReport/MyEdgeReport/CodeDataReport/ImagePack(MyParamMapData)` 的定义位置：**本次检索未定位到**（在 `DABM\**\*.h` 中以 `}Name;` 形式检索仅命中 stdafx.h/VTypeDef.h 的 5 个；见 §4）。

### 2.3 跟踪器控件（画布上的 ROI 编辑对象）
- `DABM\Include\Tracker.cpp`（2088 行，`#include "Tracker.h"` :6）：`CTracker::CTracker`(:18)、`SetProfileDefaultValue`(:55)、`CalculateTraceRect`(:102)、`SetOffset/GetOffset`(:218,:229)、`Draw(CDC*,COLORREF,nPenStyle,nPenWidth)`(:235)、绘制原语 `DrawRect/DrawInverRect/DrawSolidRect/DrawCircle/DrawInverCircle/DrawInverArc/DrawArc`(:289-393)、交互 `SetCursor`(:394)、`HitTest`(:502)、`IsInCircle(pt,bIsOuter)`(:562)、`MoveToPoint`(:585)——纯 MFC 鼠标/绘制框架（79 个函数）。
- `DABM\TrackerEx.cpp`（731 行）是业务扩展：`SetTracePenSize`(:27)、`SetAreaRect`(:35)、`IsOuterOutofRange`(:40)、`EnableDrawCentreCross`(:55)、`EndChangePoint`(:60)、`StartToChange(pt,nSize)`(:69)、`ChangeToPoint`(:87)、`MoveToPoint`(:392)。关键：**直接写视觉 ROI 字段**——`m_pCurrent->obj.annulus.startAngle/endAngle = CCommon::GetAngle_H(stpt,0)`（:272,:283）、`m_pCurrent->obj.rotatedRect.rc_angle = ...`（:378，另 :140）、多边形外接矩形 `CCommon::GetPolyOutRect(m_pCurrent->vContour)`（:342）。即 UI 拖拽结果落在 `obj.annulus / obj.rotatedRect / vContour` 上（`obj` 类型定义文件未定位到）。
- `DABM\LookAheadEx.h`（434 行，注释“用户使用的头文件”:1）是**固高前瞻运动**头，与视觉标定无关：`LA_AXIS_NUM 8`(:4)、`LA_WORK_AXIS_NUM 6`(:5)、`LA_MACHINE_AXIS_NUM 5`(:6)、限位类型 `AXIS_LIMIT_NONE/MAX_VEL/MAX_ACC/MAX_DV`(:8-11)、`KIN_MSG_BUFFER_SIZE 32`(:13)、`enum EWorkLimitMode{WORK_LIMIT_INVALID=0,WORK_LIMIT_VALID}`(:16-20)。

## 3. 标定数据内容（`x64\Release\标定文件.xml`，164 行 / 4042 字节，UTF-8 声明，非 GBK）
- 根与分区：`<CalibInfo>`(:2) → `<CalibInputParam>`(:3) + `<CalibOutputParam>`；参数统一为 `<CalibParam ParamName="..." DataType="..."><ParamValue>..</ParamValue></CalibParam>`（属性普查：`ParamName` 19 次、`DataType` 19 次、`ParamValue` 23 次）。
- 标定类型与规模：`CalibType = "NPointCalib"`(:7-9)、`TransNum = 9`(:10-12，平移标定点数)、`RotNum = 0`(:13-15，旋转标定点数)、`CreateCalibTime = "2022-12-28 13:36:18"`(:4-6)。
- 质量指标：`CalibErrStatus = 0`(:16-18)、`TransError = 0.31751525`(:19-21)、`RotError = -999`(:22-24)、`TransWorldError = 0.0015394661`(:25-27)、`RotWorldError = -999`(:28-30)——`-999` 是“未标定/无效”哨兵值（因 RotNum=0）。
- 像素当量：`PixelPrecisionX = 0.0048514539`、`PixelPrecisionY = 0.0048455051`、`PixelPrecision = 0.0048484793`(:31-39)；与 stdafx.h:221-222 的 `upxu/upyu`（um/像素）同族，量级 4.85μm/px。
- 点列：`<CalibPointFListParam ParamName="ImagePointLst" DataType="CalibPointList">`(:40)；标签普查含 2 个 `CalibPointFListParam`（像方 + 物方点列）、`PointF` 20 次、`X`/`Y`/`R` 各 18 次（=2 组 × 9 点，含角度 R）、1 个 `CalibFloatListParam`（矩阵/浮点列表）。
- 输出区含旋转中心 6 元：`RotCenterImagePointX/Y`、`RotCenterImageR`、`RotCenterWorldPointX/Y`、`RotCenterWorldR`（标签普查各 1 次）。
- 运行时消费方：`ModiyCalibFileProcess`（DABM.cpp:3888）与 `ModiyCalibProcess`（:3925）、`AutoCalibProcess`（:3939）——即标定文件由示教/自动标定流程回写（详见 d04 域）。
- 存疑：行 40-164 的尾段（点列具体坐标、`CalibFloatListParam` 键名、`RotCenter*` 所在层级）未逐行精读，上述结论来自标签/属性普查与 1-40 行原文。

## 4. Halcon 出现在哪些文件
- `DABM\ConvertPixel.cpp`：`using namespace HalconCpp;`(:18)；`ConvertMono8ToHalcon(HalconCpp::HImage&, int nHeight, int nWidth, unsigned char* pData)`(:29)；`ConvertBayer8ToHalcon(..., MvGvspPixelType nPixelType, ...)`(:49)；`ConvertRGBToHalcon(...)`(:88)；`HalconDisplay(HTuple* hWindow, const HImage&, const HTuple& hImageHeight, const HTuple& hImageWidth)`(:109)。作用：把海康 MVS 原始帧（Mono8/Bayer8/RGB）转成 Halcon `HImage` 并显示。
- `DABM\ConvertPixel.h`：同名声明(:44,:56,:67,:79)；`#include "HalconCpp.h"` 与 `<HalconCpp.h>`、`<HalconCDefs.h>` 全部被注释(:2-4)。
- `DABM\HalconExt.cpp`：`#include "HalconExt.h"`(:2)、`using namespace HalconCpp;`(:5)（仅 2 处引用，实现体本次未精读）。
- `DABM\HalconExt.h`：`#include "HalconCpp.h"`(:2)；`GetRectVertex(hv_rowCenter, hv_columnCenter, hv_phi, hv_length1, hv_length2, hv_row*, hv_column*)`(:6-7)；`BOOL CreateTemplate(BYTE nType, HTuple& ModelID, HImage& Template, double AngleStart, double AngleExtent, int &xld_x, int &xld_y, double ScaleMin=0, double ScaleMax=0, int Contrast=0, int MinContrast=0, BYTE bPolarity=0, USHORT nMinDiameter=50)`(:11)——**Halcon 形状模板创建**，默认最小直径 50，缩放区间默认 0/0（=不缩放）。
- `DABM\VisionTaskHandle.cpp:687`：`// HalconCpp::ClearShapeModel(td.at(i).pTemplate);` 被注释——模板句柄的 Halcon 释放路径已停用。
- 链接状态：本次检索（`*.cpp/h/hpp/rc/xml` 内 `Halcon` 共 37 处）未见 `HalconCpp.lib` 的 `#pragma comment(lib,...)` 或 `AdditionalDependencies` 条目；且 `DABM\DABM.vcxproj` 的 ClCompile 列表（:348-474）中**不含** `HalconExt.cpp`。判定：Halcon 集成代码存在但当前构建很可能未编译/未链接（需以 .vcxproj 全文与 `DABM\Lib` 目录复核）。

## 5. 未启用或存疑代码
1. `CVisionFncParam::Serialize` 的 `m_ulVersion` 读写块被 `/* */` 注释（VisionFncParam.cpp:96-101）——`.mdata` 无 schema 版本校验，靠 `VERSIONABLE_SCHEMA` 宏名撑场面。
2. `CFiltersFncParam` 的拷贝构造与 `operator=` 整段注释（:325-335）——该参数类不可安全复制，但基类有拷贝构造（:25-44），不一致。
3. `vMyParamMapData` 写入分支 `default: a.type = 1;` 无 `break`，fall-through 进 `case 1`（:229-234）；读取分支 `default: break`（:263-264），类型 0/1/2 之外的数据读写不可逆。
4. 大量 `_Serialize` 的 `// TODO: 在此添加存储代码` 空 TODO（:112,:216,:566 等）。
5. 模板句柄释放 `HalconCpp::ClearShapeModel` 注释掉（VisionTaskHandle.cpp:687），且 `HalconExt.cpp` 不在编译列表——视觉算法实际来源存疑（另有海康 VisionMaster 外部进程路径，见 d01/d10 域）。
6. `CCodeReaderFncParam::GetSupporType/GetSupporTypeID` 拼写 `Suppor`（:3190,:3202,:3215）——非笔误即历史 API 名，改动需兼容。
7. `CMarkFncParam` 的 `TypeCount = 0`（VisionFncParam.h:226）但 `GetSubTypeCount()` 仍返回该 0——该功能子类型列表为空，疑占位实现。
8. `stdafx.h:49 // #include "LogHelper.h"` 与 `VTypeDef.h:125-131` 的 `ImagePtr` 重定义防护注释块：历史遗留。
9. 未定位到证据：§2.2 列出的 20 个视觉参数结构体的定义头文件；`CTrackerEx::m_pCurrent->obj` 的类型；`CalibFloatListParam` 的具体键名与矩阵维度。
