# 01_WIFI_AP

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Starts a Wi-Fi access point and serves a browser interface for both RS485 channels and the onboard RTC.

## Hardware Required

ESP32-S3-RS485-2CH, a USB data cable and a phone or computer with a browser. Connect a compatible RS485 peer to test traffic.

## How to Run

Open an ESP-IDF environment in the example directory using the version listed on the homepage. Build and flash as shown below.

```bash
idf.py set-target esp32s3
idf.py build flash monitor
```

## Expected Result

Join `ESP32-S3-RS485-2CH` (default password `waveshare`) and open `http://192.168.4.1` to use both RS485 channels.

## Troubleshooting

The default console uses UART0 at 115200 baud. For native USB, select a USB console in `menuconfig` and verify the monitor port.
