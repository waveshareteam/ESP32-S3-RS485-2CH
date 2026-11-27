# 01_WIFI_AP

[English](README.md) | [简体中文](README_ZH.md)

## 功能

创建 Wi-Fi 热点，通过网页在两路 RS485 接口收发数据，并可查看板载 RTC 时间。

## 硬件需求

ESP32-S3-RS485-2CH、USB 数据线以及带浏览器的手机或电脑。测试收发时，接入参数匹配的 RS485 对端。

## 怎么运行

在示例目录打开 ESP-IDF 环境，按首页版本表选择工具链，运行以下命令构建和烧录。

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## 预期现象

连接热点 `ESP32-S3-RS485-2CH`（默认密码 `waveshare`），访问 `http://192.168.4.1`。网页显示两路 RS485 的收发控件。

## 常见问题

默认日志使用 UART0 / 115200，使用原生 USB 时需在 `menuconfig` 切换控制台并核对端口。
