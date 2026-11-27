# 01_WIFI_AP

[English](README.md) | [简体中文](README_ZH.md)

## 功能

创建 Wi-Fi 热点，通过网页在两路 RS485 接口收发数据，并可查看板载 RTC 时间。

## 硬件需求

ESP32-S3-RS485-2CH、USB 数据线以及带浏览器的手机或电脑。测试收发时，接入参数匹配的 RS485 对端。

## 怎么运行

安装首页版本表中的 Arduino-ESP32，复制 [libraries](../../libraries/) 内的库到草图簿的 `libraries`，打开 `01_WIFI_AP.ino`。选择 **ESP32S3 Dev Module**、**16MB Flash**、**Hardware CDC and JTAG** 和 **16M Flash (3MB APP/9.9MB FATFS)** 分区方案，启用 **USB CDC On Boot** 后上传。

## 预期现象

连接热点 `ESP32-S3-RS485-2CH`（默认密码 `waveshare`），访问 `http://192.168.4.1`。网页显示两路 RS485 的收发控件。

## 常见问题

如无日志，先核对板型、USB CDC On Boot、端口、115200 波特率和 Core Debug Level。
