# 网络通信与登录权限

## 职责

- 提供到"后台(BG)"进程/设备的 TCP 文本协议通道（HPSocket 封装），Modbus 通道（PLC/阀），以及三级登录权限模型与全局事件唤醒（m_hNetEvent）。
- 通讯设备表由 配置文件.xml `<设备 .../>` 声明，运行时批量实例化（配置驱动）。

## 关键类与函数

| 名称 | 文件:行 | 作用 |
|---|---|---|
| m_mapNetServer / m_mapNetClient | DABM.h:97-98 | `map<UINT, shared_ptr<CNetBGServer/CNetBGClient>>` 实例表 |
| CMainApp::InitializeNet | DABM.cpp:638-677 | 遍历 `m_cParam.m_UseCommDev`：nType∈{1,2}→Server（bit0=1 用 TcpPack 帧头，否则 TcpPull），nType∈{3,4}→Client；`Init(strAddres,nPort,...)`+`SetEndChar(strEnd)`；fnShowMessage=ShowMessage 回投 UI |
| CNetBGServer::Init | NetBGServer.cpp:22-41 | ITcpPackServer/ITcpPullServer 二选一（bServerType） |
| CNetBGServer::DealPacket | NetBGServer.cpp:131-204 | 协议核心（见下） |
| SendMsg / SendDevMsg | NetBGServer.cpp:111,124 | CString→指定代码页字节发送；按 DevID 路由 |
| OnAccept/OnReceive/OnSend/OnShutdown | NetBGServer.cpp:206-328+ | 连接登记与收包入口 |
| CNetBGClient | NetBGClient.cpp(全文 8KB) | 对称的 CTcpClientListener 客户端（nType 3/4），:313 SetEvent(m_hNetEvent) |
| VisionThread 等待 | DABM.cpp:6442 | `WaitForMultipleObjects(m_hCloseRun, m_hNetEvent)`——BG 消息到达唤醒视觉处理线程 |
| CPLCModbus | Include\PLCModbus.h:3-31；**PLCModbus.cpp 不在编译清单（118 obj 无此项）** | libmodbus 封装：`Initport/CoilRW/RegisterRW` + 运动语义代理——**死代码**；全库编译文件中无 `modbus_*` 调用——modbus(_d).lib 链接在场但 exe 运行时不用 Modbus |
| 链接 | DABM.vcxproj:105-193 | gts.lib+modbus(_d).lib 全部配置；HPSocket_U(_UD).lib 仅 x64 两配置 |
| CLoginDlg | LoginDlg.cpp 全文 | 登录/改密 UI（见权限模型） |

## 协议与数据

- **BG 文本协议**（NetBGServer.cpp:131-204）：
  - 注册帧：`CLIENT:<id>,<...>,<名称>`（m_ServerType 高半字节启用时）；服务器回 `Acceptable ID`/`Duplicated ID`/`Missing ID`；`SetConnectionExtra(connID,clientId)` 绑定(:173)；每设备一个手工事件 `m_NetCmd[id].evt`(:174-175)。
  - 数据帧：任意文本 → `context.buffer.enqueue(str)`（readerwriterqueue/moodycamel 无锁队列）+`SetEvent(evt)`+`SetEvent(theApp.m_hNetEvent)`(:191-198)。
  - 实测配置：`<设备 名称="服务器FOR视觉" 类型="2" 端口号="9527" IP="127.0.0.1">`（配置文件.xml:6）——DABM 本机起 TCP 服务给"视觉后台"，9527；`类型="0"` 为串口设备（通用光源控制器 COM1 9600 起始头 0x23 '#'，:7）。
- 结束符分帧：`SetEndChar(strEnd)`；TcpPack 模式用帧头标志 `SetTcpPackHeadFlag(nCheckOutType)`。
- 编码：CString(Unicode)↔`nConvertCodePage` 转码（SendMsg:111-121，GBK 兼容旧设备）。

## 登录与权限模型（LoginDlg.cpp）

- 三级：`0=操作员, 1=工程师, 2=管理员`（combo 索引=等级，:42,GetUserType/SetUserType :83,103）。
- 校验 `CheckPassword`(:38-72)：**明文数字**比对——等级1 接受 `ProjectCfg.Magic[0]` 或硬编码 `20176666`(:53)；等级2 接受 `Magic[1]` 或 `20188888`(:59)；操作员无密码。
- 改密 `OnBnClickedButtonModify`(:109-127)：写回 `Magic[nType-1]`（随工程 .mdata 持久化）。
- 界面门控示例：HomeSettingDlg `GetUserType() && !m_nCurrentRunMode`（第 4 章 :235）；"工程师权限开放自动状态界面切换"（更新日志 2022.04.06）。
- 文件名白名单：IsValidFileName.cpp（注入/非法名防护，供工程名输入）。

## 事件与变量管理

- `CEventsManage`（EventsManage.h:7-43）：全局变量/事件表格对话框（CreateVarList/UpdateVarList + GridCtrl 编辑 OnGridEndEdit），HeadDlg 一处入口；与"数据:空缺?"调试命令共享的运行时变量视图（推断，见风险）。
- `theApp.m_hNetEvent`（DABM.cpp:305）：跨通讯实例的全局唤醒事件。

## 对外依赖与接口

- HPSocket（Include\HPSocket\HPSocket.h，ITcpPackServer/ITcpPullServer/ITcpClient）；libmodbus（modbus.h/modbus.lib）；readerwriterqueue。
- 消费方：VisionThread（BG 唤醒）、DABM.cpp ShowMessage 回投、调试命令"配置:"修改设备参数（第 3 章）。

## 开放问题/风险

- **安全**：硬编码后门密码 20176666/20188888 + 明文比对 + Magic 随工程走——逆向/现场双重风险；`CheckPassword` 里 `srand/rand` 返回值当默认 nSuccess（:40-41）逻辑可疑（随机数被 switch 覆盖，仅当 case 0 时归 0——实际 nSuccess 恒 ≤2，条件 `nSuccess<3` 永真，登录失败也可能置 0 级退出，见 :101-103）。
- BG 协议消息文法（命令→响应字段）未在 server 侧解析（全部入队由消费者解析）——消费点在 VisionTaskHandle/AutoThread，需第 6 章交叉。
- `m_NetCmd[nClientId]` 索引无边界检查（nClientId 越界写风险，:143-147）。
- Modbus 连接对象（PLC? 供气阀?）与地址表未从 配置文件.xml 看到 modbus 设备条目——可能在代码固定 Initport 参数（调用点未 grep）。
- NetBGClient 主动外连的对象（"服务器FOR视觉"的对端是谁）未确认——类型 3/4 设备在实际 配置文件.xml 中不存在，可能未启用。
