# 02_WIFI_STA

[English](README.md) | [简体中文](README_ZH.md)

## 功能

接入现有 Wi-Fi 网络，通过网页在两路 RS485 接口收发数据，并可查看板载 RTC 时间。

## 硬件需求

ESP32-S3-RS485-2CH、USB 数据线以及带浏览器的手机或电脑。测试收发时，接入参数匹配的 RS485 对端。

## 怎么运行

在示例目录打开 ESP-IDF 环境，按首页版本表选择工具链。运行以下命令构建和烧录，STA 示例在烧录前通过 `idf.py menuconfig` 的 **RS485 2CH Configuration** 设置路由器凭据。

```bash
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## 预期现象

设备取得 IP 后会在日志中显示地址。同一网络中的浏览器打开该地址即可进入双路 RS485 页面。

## 常见问题

默认日志使用 UART0 / 115200，使用原生 USB 时需在 `menuconfig` 切换控制台并核对端口。 无法获取 IP 时，检查 2.4 GHz Wi-Fi 和凭据。
