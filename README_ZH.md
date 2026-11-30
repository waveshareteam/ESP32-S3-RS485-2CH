<div align="center">
  <h1>ESP32-S3-RS485-2CH</h1>
  <p><strong>基于 ESP32-S3 的双路隔离 RS485 网关</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-RS485-2CH"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-RS485-2CH"></a>
  </p>
  <p>
    <a href="https://www.waveshare.net/shop/ESP32-S3-RS485-2CH.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="docs/HARDWARE_REFERENCE_ZH.md">📖 文档</a>
  </p>
  <p><img src="docs/images/ESP32-S3-RS485-2CH.jpg" alt="ESP32-S3-RS485-2CH 开发板" width="500"></p>
</div>


---

## ✨ 概述

板卡提供两路隔离半双工 RS485、Wi-Fi、低功耗蓝牙和实时时钟。示例演示在 Wi-Fi 热点和客户端模式下通过网页收发 RS485 数据。

| 功能 | 器件或接口 |
| --- | --- |
| MCU | ESP32-S3R8 |
| 存储器 | 16 MB Flash，8 MB PSRAM |
| RS485 | 2 × 隔离半双工 |
| RTC | PCF85063AT（I²C） |

## 📦 快速开始

发布后，可使用[最新版本](https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest)中打包好的可烧录固件。

1. 下载所需示例和框架版本对应的 `*-combined.zip`。
2. 解压后通过 `python -m pip install esptool` 安装 esptool。
3. 通过 USB 连接开发板。
4. Windows 运行 `flash_combined.bat COMx`，Linux 运行 `./flash_combined.sh <port>`。
5. 如果开发板未自动重启，请手动复位。

## 🧪 示例

### ESP-IDF

| 示例 | 主要功能 |
| --- | --- |
| [01_WIFI_AP](examples/esp-idf/01_WIFI_AP/README_ZH.md) | 创建热点并提供双路 RS485 网页 |
| [02_WIFI_STA](examples/esp-idf/02_WIFI_STA/README_ZH.md) | 接入路由器并提供双路 RS485 网页 |

### Arduino

| 示例 | 主要功能 |
| --- | --- |
| [01_WIFI_AP](examples/arduino/examples/01_WIFI_AP/README_ZH.md) | 创建热点并提供双路 RS485 网页 |
| [02_WIFI_STA](examples/arduino/examples/02_WIFI_STA/README_ZH.md) | 接入路由器并提供双路 RS485 网页 |

草图使用的库随仓库提供，位于 [`examples/arduino/libraries`](examples/arduino/libraries/)。

## 🛠️ 开发环境

| 开发框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v5.5.2` | 2 |
| Arduino-ESP32 | `3.2.1` | 2 |

## 📚 资料

- [原理图](hardware/schematic/ESP32-S3-RS485-2CH-Schematic.pdf)
- [产品页](https://www.waveshare.net/shop/ESP32-S3-RS485-2CH.htm)
- [硬件参考](docs/HARDWARE_REFERENCE_ZH.md)

## 🤝 支持

- 产品使用、硬件或订单问题：[微雪技术支持](https://docs.waveshare.net/support/)。

## 📄 许可证

Apache License 2.0，详见 [LICENSE](LICENSE)。
