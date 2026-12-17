# 图像显示与绘图

## 职责

- 在 MFC SDI 中提供多格相机图像显示（1/4 画面）、缩放/平移、覆盖层绘制（ROI/找球结果/文本/标记）、共享内存取像缓冲，以及任务编辑界面的叠加显示。
- 存在**两代绘图代码**：旧 doc/view 矢量画布（未编译的死代码）与现役"位图+覆盖层"体系。

## 编译面事实（双重核验：DABM.vcxproj ClCompile + DABM\x64\Release\*.obj 118 个）

- **现役（编译中）**：ImageView.cpp:397、ImageDisPlayer.cpp:396、PictureEx.cpp:444、LightDrawObj.cpp:389、RotatedRect.cpp:456、ConvertPixel.cpp:380、CameraView.cpp:353、Include\DrawCommon.cpp、TrackerEx.cpp、HikViewContainer.cpp。
- **死代码（无 ClCompile 条目、无 obj）**：DrawMapView.cpp、DrawObj.cpp、DrawTool.cpp、DrawToolDlg.cpp、DrawMarker.cpp、ObjPropertyDlg.cpp、VisionFncParam.cpp、Include\Tracker.cpp（源码仍留在树里，grep 时注意甄别）。

## 关键类与函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| CImageView : CView | ImageView.cpp(975行) | 中央多格视图宿主（MidTabbedView x16 引用挂载；消息映射 :72-74：`ON_MESSAGE(WM_USER_SHOWIMAGE, OnUpdateDisplay)` / `WM_USER_ROI→OnUpdateROI` / `WM_USER_UPDATEUI→OnUpdateDlg`）；`CreatShareImageBuffer(UINT nSize)`(:11 共享图像缓冲)、`OnUpdateDisplay(WPARAM,LPARAM)`(:156 刷图入口，发送方为 MyCamera::PostUpdateDisplay :1567，`WM_USER_SHOWIMAGE = WM_USER+0x102`, stdafx.h:760)、`OnTimer case1`(:119-130 遍历 groupView 对 nCameraID≠0xff 的格补发 WM_USER_SHOWIMAGE,:137)、`OnUpdateROI`(:267)、`ModifyView(BYTE nViewID,BOOL bForceStart)`(:283)、`RecalcuView`(:333 布局重算)、`SetViewNum(BYTE)`(:489)、`SetViewStyle`(:471)、`SetViewZoomStyle(ImgViewZoom&)`(:581)、`SetShareImageMode`(:549)、`UpdateOverlay(CLightDrawObj& src, BYTE nWndID, UINT nLayer, UINT nDstGp, ...)`(:654 覆盖层合成)、`EnableViewTracker(BYTE nViewID,BYTE bOn,Obj_Cfg*,BYTE nObjID)`(:476)、OnSize(:149)/OnNotify(:608) |
| CImageDisPlayer : CWnd | ImageDisPlayer.cpp(967行) | 单格播放器（含 `m_RoiTool` 成员,:19 ctor）：`DrawImage(CDC*)`(:86)、`DrawCross(CPoint,CDC*,FLOAT fZoom)`(:194)、`DrawLayerOval(stRotatedRect<float>, CString info, UINT nLayer=IMG_LAYER, UINT nGp=0)`(:272)、`DrawLayerUserObj(Obj_Cfg*, nLayer, nGp)`(:293 ROI 配置驱动)、`DrawImageLayer`(:306)/`DrawWndLayer`(:319 分层)、`Clear/HideOverlayInfo(nLayer,nGp)`(:249,254)、`EnableViewTracker/EnableEditTracker(BYTE/USHORT nIndex)`(:344,357)、`EnableLMMove`(:370)、OnShowTracker(:331)/OnInvalidate(:337 WM_USER 消息) |
| CPictureEx | PictureEx.cpp | 第三方 GIF/位图动画控件（历史遗留，ReferImgMng.h 使用） |
| CLightDrawObj | LightDrawObj.cpp(11.4KB) | 轻量绘图对象基类（现役）；与 CImageView::UpdateOverlay 协作搬运形状到目标格 |
| stRotatedRect\<float\> | RotatedRect.cpp(7.4KB) | 旋转矩形（Halcon fit_rectangle 语义对应，更新日志 2023.11.24 "拟合矩形绘制"）；CameraView ×35、TrackerEx ×33 使用 |
| CDrawCommon | Include\DrawCommon.h/.cpp | 封装绘图工具：`DrawWindowText(rect,str,color,Alignment[,back,multi_line])`、`DrawBitmap(CBitmap/HBITMAP/UINT id, pt, size, StretchMode{STRETCH,FILL,FIT})`、`FillRect`、`DrawRectOutLine(width,dot_line)`、`GetRegionFromImage(CRgn&,CBitmap&,threshold 亮度阈值成区)`——各对话框共用（头注释引用 csdn 6589180） |
| ConvertPixel | ConvertPixel.cpp(7.4KB) | 像素格式转换（相机裸缓冲→显示位图；VTypeDef.h ×9 相关类型） |
| CCameraView | CameraView.cpp | 单相机交互视图（叠加/取像/标定交互）；引用 CImageView 家族 ×35 |
| 旧画布（死） | DrawMapView.cpp(2131行)/DrawObj.cpp(59.6KB)/DrawTool.cpp/ObjPropertyDlg.cpp:14(`CObjPropertyDlg(CDrawObj*)`) | MFC doc/view 矢量对象画布（CDrawObj::Shape_RoundRect/Shape_LinePoly 等），含标尺/网格/Doc↔Client 变换（DrawMapView.cpp:267-601）——整体未编译，勿据其推断运行时行为 |

## 数据流（现役，与第 8 章 d08 对齐）

SDK 回调 `CMainFrame::fnImageCallBack`（MainFrm.cpp:754-771）→ `CMyCamera::FillImageInfo` 写入单缓冲 `m_pBufForDriver`（MyCamera.cpp:1379-1422，持 m_mutexCam）→ `CMyCamera::PostUpdateDisplay`（:1560-1568）发 **WM_USER_SHOWIMAGE**（= WM_USER+0x102，stdafx.h:760）→ CImageView::OnUpdateDisplay（ImageView.cpp:156）/ CCameraView / CMyContainer / CMidTabbedView（:35 消息映射，:198 转发到具体格）→ `GetImageBuffer`（try_to_lock 取锁，:1010-1023）拷贝/直绘 + DrawImageLayer/DrawWndLayer 覆盖层（ROI 来自 Obj_Cfg，结果来自 CLightDrawObj/stRotatedRect）→ 子窗 WM_PAINT。连续采集模式改由 `GrabThreadFuncInternal`（:1471-1547）拉帧后走同一 PostUpdateDisplay。`CreatShareImageBuffer`（ImageView.cpp:11）是**另一条**共享缓冲通道（跨模块传图，用途未查全，见开放问题），不在相机→显示主链路上。

## 对外依赖与接口

- 上游：WM_USER_SHOWIMAGE 唯一发送方是相机层（MyCamera.cpp:137 补发、:1567 PostUpdateDisplay、MidTabbedView.cpp:198 转发）；VisionTaskHandle/视觉线程经 UpdateOverlay 推送找球/ROI 结果；任务编辑（TaskDlg/PPTaskDlg）经 EnableEditTracker 挂 ROI 手柄。
- 下游：纯 GDI（CDC/CBitmap）+ 共享内存；无 Halcon 直接调用（Halcon 结果经覆盖层对象进入）。

## 开放问题/风险

- 死代码占比大：绘图域源码量约 1/3 不编译——后续章节引用行号前必须先对 vcxproj/obj 核验（本章已核验）。
- `CreatShareImageBuffer` 的尺寸来源/多进程写者未查（视觉后台进程是否同机共享缓冲，与"服务器FOR视觉" TCP 9527 的分工待第 10 章交叉）。
- CPictureEx 为 1990s 第三方代码（无版本头），仅 ReferImgMng 使用——可否退役待评估。
- ImageView 消息映射（:72-74 三个 ON_MESSAGE）已全量核对；`WM_USER_UPDATE_DISPLAY` 不存在——本快照中显示刷新只有 WM_USER_SHOWIMAGE（此前草稿曾误用该虚构名，已更正）。
