# 基于 i.MX6ULL 的智能停车场

板端程序 `video_server/` 通过 V4L2 采集摄像头图像，向局域网广播视频。

`my_Qt2/` 是停车管理端。它接收开发板摄像头广播的画面，用百度 OCR 识别车牌，并把场内车辆记录保存在 SQLite 中。同一车牌首次登记时记录入场时间，再次登记时结算出场费用。当前费率为每分钟 0.20 元，不足一分钟按一分钟计。

## 构建管理端

需要 Qt 5、qmake、C++11 编译器和 make。Qt 需要包含 Widgets、Network、Sql 模块，以及运行时使用的 QSQLITE 和 JPEG 插件。在 Linux 上，从仓库根目录执行以下命令。在开发板上部署时，请使用与目标系统配套的 Qt 交叉编译环境。

```sh
mkdir -p build/my_Qt2
cd build/my_Qt2
qmake ../../my_Qt2/my_Qt2.pro
make -j2
```

## 配置与运行

在 Bash 中运行以下命令可设置本地登录账号和密码。程序会从当前环境读取配置。

```bash
read -rp '停车场登录账号：' PARKING_USERNAME
read -rsp '停车场登录密码：' PARKING_PASSWORD && echo
export PARKING_USERNAME PARKING_PASSWORD
```

使用「测试」或「登记」时，程序会把所选图片或抓拍图像发送到百度车牌识别服务。启用这两个功能前，请为已开通车牌识别的百度智能云应用配置凭据。

```bash
read -rsp '百度 OCR API Key：' BAIDU_OCR_API_KEY && echo
read -rsp '百度 OCR Secret Key：' BAIDU_OCR_SECRET_KEY && echo
export BAIDU_OCR_API_KEY BAIDU_OCR_SECRET_KEY
```

在编译目录中启动 `./my_Qt2`。程序在当前工作目录创建 `plate.db`，将登记抓拍保存到 `captures/`。登录背景为可选文件 `5.jpg`。

- **测试**：选择一张本地图片识别车牌，无需连接摄像头。
- **登记**：接收到下一帧画面后抓拍并识别，按该车牌是否已在场办理入场或出场。
- **后台管理**：查看 SQLite 中的在场车辆及其入场时间。

## 构建并运行视频端

在 Linux 开发机上加载与 i.MX6ULL 系统匹配的 Qt 5 交叉编译环境，再从仓库根目录执行以下命令。qmake 应来自开发板 SDK。

```sh
mkdir -p build/video_server
cd build/video_server
qmake ../../video_server/video_server.pro
make -j2
```

将生成的 `video_server` 部署到开发板，在板上运行 `./video_server`。摄像头采集使用 `/dev/video1`，请求 640×480 的 RGB565 图像。在界面中勾选「开启广播」并点击「开始采集摄像头数据」。需要在板上预览时，可勾选「本地显示」。

## 板端视频接口

管理端和 i.MX6ULL 开发板需处于能互通 UDP 广播的局域网。管理端从 UDP 8888 接收图像，每个数据报是一帧经 Base64 编码的 JPEG。点击「抬杆」后会向 UDP 9999 依次广播字符 `1` 和 `0`。视频端收到命令后切换板载 LED 和蜂鸣器状态。

## 版权与许可

`video_server/` 中的摄像头采集与主窗口源码保留了 Deng Zhimao 的原始版权声明。停车管理端 `my_Qt2/` 目前未指定开源许可证。
