<div align="center">
  <h1>ESP32-S3-RS485-2CH</h1>
  <p><strong>Dual isolated RS485 gateway based on ESP32-S3</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-RS485-2CH"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-RS485-2CH"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/esp32-s3-rs485-2ch.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="docs/HARDWARE_REFERENCE.md">📖 Documentation</a>
  </p>
  <p><img src="docs/images/ESP32-S3-RS485-2CH.jpg" alt="ESP32-S3-RS485-2CH 开发板" width="500"></p>
</div>


---

## ✨ Overview

The board provides two isolated half-duplex RS485 channels, Wi-Fi, Bluetooth LE and a real-time clock. The examples provide browser-based RS485 communication in Wi-Fi access point and station modes.

| Feature | Device / interface |
| --- | --- |
| MCU | ESP32-S3R8 |
| Memory | 16 MB Flash, 8 MB PSRAM |
| RS485 | 2 × isolated half-duplex channels |
| RTC | PCF85063AT (I²C) |

## 📦 Quick Start

When a release is available, use a ready-to-flash package from the
[latest release](https://github.com/waveshareteam/ESP32-S3-RS485-2CH/releases/latest).

1. Download the `*-combined.zip` package for the example and framework version you need.
2. Extract the archive and install esptool with `python -m pip install esptool`.
3. Connect the board over USB.
4. Run `flash_combined.bat COMx` on Windows or `./flash_combined.sh <port>` on Linux.
5. Reset the board if it does not restart automatically.

## 🧪 Examples

### ESP-IDF

| Example | Main feature |
| --- | --- |
| [01_WIFI_AP](examples/esp-idf/01_WIFI_AP/) | Hosts the two-channel RS485 web interface on a Wi-Fi access point |
| [02_WIFI_STA](examples/esp-idf/02_WIFI_STA/) | Hosts the two-channel RS485 web interface on an existing Wi-Fi network |

### Arduino

| Example | Main feature |
| --- | --- |
| [01_WIFI_AP](examples/arduino/examples/01_WIFI_AP/) | Hosts the two-channel RS485 web interface on a Wi-Fi access point |
| [02_WIFI_STA](examples/arduino/examples/02_WIFI_STA/) | Hosts the two-channel RS485 web interface on an existing Wi-Fi network |

Libraries used by the sketches are bundled in [`examples/arduino/libraries`](examples/arduino/libraries/).

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v5.5.2` | 2 |
| Arduino-ESP32 | `3.2.1` | 2 |

## 📚 Resources

- [Schematic](hardware/schematic/ESP32-S3-RS485-2CH-Schematic.pdf)
- [Product page](https://www.waveshare.com/esp32-s3-rs485-2ch.htm)
- [Hardware reference](docs/HARDWARE_REFERENCE.md)

## 🤝 Support

- Example or repository problem: [open an issue](https://github.com/waveshareteam/ESP32-S3-RS485-2CH/issues/new/choose).
- Product usage, hardware or order questions: [Waveshare support](https://service.waveshare.com/).

## 📄 License

Apache License 2.0. See [LICENSE](LICENSE).
