# 基于 i.MX6ULL 的智能停车场

## 1. 项目简介

本项目由 i.MX6ULL 开发板上的视频端和 Qt 停车管理端组成。开发板采集并广播摄像头画面，值班人员在管理端查看实时视频，点击「登记」识别车牌。同一车牌首次登记时记录入场时间，再次登记时结算停车费用。

管理端还可以查看在场车辆、用本地图片测试车牌识别，以及通过「抬杆」按钮触发板载 LED 和蜂鸣器，演示放行时的声光反馈。

## 2. 工程结构

```text
imx6ull-smart-parking/
├── video_server/            # 运行在开发板上的视频与声光控制程序
│   ├── video_server.pro     # 板端 qmake 工程
│   ├── main.cpp             # 板端程序入口
│   ├── capture_thread.cpp   # V4L2 采集、本地预览和 UDP 视频广播
│   ├── capture_thread.h     # 摄像头设备节点、缓冲区与采集线程定义
│   ├── mainwindow.cpp       # 采集界面、UDP 控制接收与板载外设操作
│   └── mainwindow.h
├── my_Qt2/                  # 停车管理端
│   ├── my_Qt2.pro           # 管理端 qmake 工程
│   ├── main.cpp             # 管理端程序入口
│   ├── dialog.cpp           # 登录校验与数据库初始化
│   ├── dialog.h
│   ├── dialog.ui            # 登录界面布局
│   ├── v4l2.cpp             # 接收画面、抓拍、发送抬杆指令
│   ├── v4l2.h               # 管理窗口与车牌登记线程，含入出场计费逻辑
│   ├── v4l2.ui              # 实时监控界面布局
│   ├── ai_all.cpp           # 获取百度访问令牌并解析车牌识别结果
│   ├── ai_all.h
│   ├── http.cpp             # 发送 HTTP 请求并读取响应
│   ├── http.h
│   ├── img.cpp              # 将图片转换为 OCR 请求所需的编码
│   ├── img.h
│   ├── plate.cpp            # 从 SQLite 加载在场车辆
│   ├── plate.h
│   └── plate.ui             # 在场车辆列表布局
├── .gitignore
└── README.md
```

## 3. 功能模块与控制原理

| 功能模块 | 工作原理 |
| --- | --- |
| 登录与后台管理 | 管理端从环境变量读取账号和密码。点击「后台管理」可从 SQLite 查看当前在场车辆的车牌号和入场时间。 |
| 视频采集与预览 | 板端采集线程通过 V4L2 请求 3 个内存映射缓冲区，循环读取摄像头画面。开启广播后，把每帧压缩为 JPEG，再经 Base64 编码发往 UDP 8888。管理端解码后水平翻转画面并显示。 |
| 抓拍与车牌识别 | 点击「登记」后，管理端将下一帧保存到 `captures/`，在后台线程中调用百度车牌识别服务。点击「测试」则从本地选择图片，只显示识别结果。 |
| 入场登记与出场计费 | 识别成功后，管理端按车牌号查询 `plate.db`。查不到记录时写入车牌和入场时间。已有记录时计算停车时长，按每分钟 0.20 元结算并删除在场记录。例如，停放 61 秒按 2 分钟计费，共 0.40 元。 |
| 手动放行演示 | 点击「抬杆」后，管理端向 UDP 9999 广播字符 `1`，约 300 毫秒后再发送 `0`。板端依次开启和关闭 LED 与蜂鸣器，完成一次声光提示。 |

视频与控制使用两条方向相反的通信路径。车牌登记和「抬杆」分别由各自的按钮触发。

```mermaid
flowchart LR
    Camera["摄像头"] -->|V4L2| Board["i.MX6ULL 视频端"]
    Board -->|"UDP 8888 · 视频帧"| Client["Qt 停车管理端"]
    Client -->|"UDP 9999 · 手动抬杆指令"| Board
    Board -->|写入设备节点| Signal["板载 LED 与蜂鸣器"]
```

## 4. 硬件配置

| 模块 | 型号 / 接口说明 |
| --- | --- |
| 主控开发板 | i.MX6ULL，运行嵌入式 Linux 和 Qt 视频端。 |
| 摄像头 | Linux V4L2 摄像头，程序默认打开 `/dev/video1`，请求 640 × 480、RGB565 格式。 |
| 显示与输入 | 板端 Qt 控制窗口初始大小为 800 × 480，可操作「本地显示」「开启广播」和采集按钮。 |
| 状态指示灯 | 板载系统 LED，通过 `/sys/devices/platform/leds/leds/sys-led/brightness` 控制。 |
| 蜂鸣器 | 板载蜂鸣器，通过 `/sys/devices/platform/leds/leds/beep/brightness` 控制。 |
| 网络 | 开发板与管理端接入可互通 UDP 广播的局域网。管理端使用在线 OCR 时还需访问百度智能云。 |

## 5. 软件环境

| 项目 | 配置 |
| --- | --- |
| 运行平台 | 视频采集面向 32 位 ARM Linux。两个工程均已在 x86_64 Linux 上使用 Qt 5.15.13 编译通过，板端采集和外设控制仍需在 i.MX6ULL 上验证。 |
| 语言与构建工具 | C++11、Qt 5、qmake、make。编译板端程序需使用与开发板系统匹配的 Qt 交叉编译 SDK。 |
| Qt 模块与插件 | 两端均使用 Core、Gui、Widgets、Network 和 JPEG 图像支持。管理端另需 Qt Sql 模块及 QSQLITE 驱动。 |
| 数据存储 | SQLite。管理端启动时在工作目录创建 `plate.db`，抓拍照片保存在同一目录下的 `captures/`。 |
| 车牌识别 | 百度智能云车牌识别 API。使用「登记」和「测试」前，需为已开通服务的应用配置 API Key 和 Secret Key。 |

### 构建与启动

**管理端**　在 Linux 开发机的仓库根目录执行以下命令。

```sh
mkdir -p build/my_Qt2
cd build/my_Qt2
qmake ../../my_Qt2/my_Qt2.pro
make -j2
```

在同一 Bash 会话中设置登录凭据。

```bash
read -rp '停车场登录账号：' PARKING_USERNAME
read -rsp '停车场登录密码：' PARKING_PASSWORD && echo
export PARKING_USERNAME PARKING_PASSWORD
```

需要在线识别车牌时，再设置百度 OCR 凭据。

```bash
read -rsp '百度 OCR API Key：' BAIDU_OCR_API_KEY && echo
read -rsp '百度 OCR Secret Key：' BAIDU_OCR_SECRET_KEY && echo
export BAIDU_OCR_API_KEY BAIDU_OCR_SECRET_KEY
```

在当前编译目录运行 `./my_Qt2`。登录界面可选用工作目录中的 `5.jpg` 作为背景图。

**视频端**　在另一个终端加载开发板 SDK 的环境，确认 `qmake` 来自该 SDK，再从仓库根目录执行以下命令。

```sh
mkdir -p build/video_server
cd build/video_server
qmake ../../video_server/video_server.pro
make -j2
```

将生成的 `video_server` 部署到开发板，在板上运行 `./video_server`。勾选「开启广播」并点击「开始采集摄像头数据」后，登录管理端即可查看画面。使用「登记」或「测试」时，对应图片会发送到百度车牌识别服务。

### 版权与许可

`video_server/` 中的摄像头采集与主窗口源码保留了 Deng Zhimao 的原始版权声明。`my_Qt2/` 目前未指定开源许可证。
