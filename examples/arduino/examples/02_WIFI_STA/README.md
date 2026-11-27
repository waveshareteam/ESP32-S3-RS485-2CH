# 02_WIFI_STA

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Joins an existing Wi-Fi network and serves a browser interface for both RS485 channels and the onboard RTC.

## Hardware Required

ESP32-S3-RS485-2CH, a USB data cable and a phone or computer with a browser. Connect a compatible RS485 peer to test traffic.

## How to Run

Install the Arduino-ESP32 version listed on the homepage, copy the [bundled libraries](../../libraries/) into the sketchbook libraries folder, and open `02_WIFI_STA.ino`. Select **ESP32S3 Dev Module**, **16MB Flash**, **Hardware CDC and JTAG**, and the **16M Flash (3MB APP/9.9MB FATFS)** partition scheme, then enable **USB CDC On Boot** and upload. Before uploading, set `STASSID` and `STAPSK` in `WS_Information.h`.

## Expected Result

After the board gets an IP address, the console prints it. Open that address from a browser on the same network to use the RS485 interface.

## Troubleshooting

If the console is blank, check the board, USB CDC On Boot, port, 115200 baud and Core Debug Level. If it keeps waiting for a connection, check the 2.4 GHz Wi-Fi credentials.
