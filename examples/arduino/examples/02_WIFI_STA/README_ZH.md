# 02_WIFI_STA

[English](README.md) | [简体中文](README_ZH.md)

## 功能

接入现有 Wi-Fi 网络，通过网页在两路 RS485 接口收发数据，并可查看板载 RTC 时间。

## 硬件需求

ESP32-S3-RS485-2CH、USB 数据线以及带浏览器的手机或电脑。测试收发时，接入参数匹配的 RS485 对端。

## 怎么运行

安装首页版本表中的 Arduino-ESP32，复制 [libraries](../../libraries/) 内的库到草图簿的 `libraries`，打开 `02_WIFI_STA.ino`。选择 **ESP32S3 Dev Module**、**16MB Flash**、**Hardware CDC and JTAG** 和 **16M Flash (3MB APP/9.9MB FATFS)** 分区方案，启用 **USB CDC On Boot** 后上传。 上传前，在 `WS_Information.h` 设置 `STASSID` 和 `STAPSK`。

## 预期现象

设备取得 IP 后会在日志中显示地址。同一网络中的浏览器打开该地址即可进入双路 RS485 页面。

## 常见问题

如无日志，先核对板型、USB CDC On Boot、端口、115200 波特率和 Core Debug Level。 若连不上路由器，核对 2.4 GHz Wi-Fi 和凭据，初始化会等待连接成功。
