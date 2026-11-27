# 02_WIFI_STA

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Joins an existing Wi-Fi network and serves a browser interface for both RS485 channels and the onboard RTC.

## Hardware Required

ESP32-S3-RS485-2CH, a USB data cable and a phone or computer with a browser. Connect a compatible RS485 peer to test traffic.

## How to Run

Open an ESP-IDF environment in the example directory using the version listed on the homepage. Build and flash as shown below. Before flashing, use `idf.py menuconfig` to set router credentials under **RS485 2CH Configuration**.

```bash
idf.py set-target esp32s3
idf.py menuconfig
idf.py build flash monitor
```

## Expected Result

After the board gets an IP address, the console prints it. Open that address from a browser on the same network to use the RS485 interface.

## Troubleshooting

The default console uses UART0 at 115200 baud. For native USB, select a USB console in `menuconfig` and verify the monitor port. If the board cannot get an IP address, verify the 2.4 GHz Wi-Fi credentials.
