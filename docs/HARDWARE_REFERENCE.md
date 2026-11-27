# ESP32-S3-RS485-2CH Hardware Reference

[简体中文](HARDWARE_REFERENCE_ZH.md)

This reference summarizes the board pins, peripherals and interfaces documented in the schematic and examples.

## 1. Board Overview

- Product: `ESP32-S3-RS485-2CH`
- Main controller: `ESP32-S3R8`
- External Flash: `XM25QH128DHIQT`, 128 Mbit / 16 MB
- Main onboard resources: dual isolated RS485 channels, USB Type-C, PCF85063AT RTC, 32.768 kHz RTC crystal, 40 MHz main crystal, isolated power supply, ESP32-S3 native USB download/log interface, UART expansion interface, 20-pin expansion header
- RS485 channels:
  - RS485 CH1: ESP32-S3 UART + digital isolator + RS485 transceiver, with GPIO-controlled transmit/receive direction
  - RS485 CH2: ESP32-S3 UART + digital isolator + RS485 transceiver, with GPIO-controlled transmit/receive direction

## 2. Onboard Peripherals

| Module | Device / Function | Interface | Parameters | GPIO / Signal |
|---|---|---|---|---|
| Main controller | ESP32-S3R8 | - | Wi-Fi / BLE, package with built-in PSRAM | - |
| External Flash | XM25QH128DHIQT | SPI Flash | 128 Mbit / 16 MB | `SPID` / `SPIQ` / `SPICLK` / `SPICS0` / `SPIWP` / `SPIHD` |
| RS485 CH1 | UART + digital isolator U9 + RS485 transceiver U8 | UART / GPIO | Isolated half-duplex RS485, termination resistor position `R25` | TX=`GPIO17` (`TXD1`), RX=`GPIO18` (`RXD1`), EN=`GPIO21` (`RS485_EN_1`) |
| RS485 CH2 | UART + digital isolators U9/U11 + RS485 transceiver U10 | UART / GPIO | Isolated half-duplex RS485, termination resistor position `R40` | TX=`GPIO15` (`TXD2`), RX=`GPIO16` (`RXD2`), EN=`GPIO41` (`RS485_EN_2`) |
| RTC | PCF85063AT | I2C | 7-bit address usually `0x51`, 32.768 kHz crystal | SCL=`GPIO38`, SDA=`GPIO39`, INT=`GPIO40` |
| USB Type-C | ESP32-S3 native USB | USB | Download, logs, USB communication | D-=`GPIO19` (`USB_N` / `D_N`), D+=`GPIO20` (`USB_P` / `D_P`) |
| UART0 | Default serial port | UART | Routed to the expansion header | TX=`U0TXD` / `GPIO43`, RX=`U0RXD` / `GPIO44` |
| BOOT button | Key1 | GPIO / strapping | Download-mode button | `GPIO0` |
| RESET button | Key2 | Reset | `CHIP_PU` / `RESET` | `RESET` |
| 3.3 V power | MP1605GTF-Z | Power | 5 V to system 3.3 V | `3V3` |
| Isolated 5 V | B0505LS-1W | Isolated power | RS485 isolated-side supply | `Relay-5V` / `SGND` |
| Isolated 3.3 V | ME6217C33M5G | Power | Isolated-side 3.3 V | `Relay-3V3` / `SGND` |

## 3. GPIO Assignment

The table below lists signals explicitly assigned or labeled in the schematic, in ascending ESP32-S3 GPIO number order.

| GPIO | Schematic Signal | Connected To | Notes |
|---:|---|---|---|
| GPIO0 | `IO0` / `GPIO0` | BOOT button | Strapping pin; hold the BOOT button during reset to enter download mode |
| GPIO1 | `IO1` / `GPIO1` | J4 expansion connector | J4-1 |
| GPIO2 | `IO2` / `GPIO2` | J4 expansion connector | J4-2 |
| GPIO3 | `IO3` / `GPIO3` | P1 expansion header | P1-9 |
| GPIO4 | `IO4` / `GPIO4` | P1 expansion header | P1-11 |
| GPIO5 | `IO5` / `GPIO5` | P1 expansion header | P1-13 |
| GPIO6 | `IO6` / `GPIO6` | P1 expansion header | P1-15 |
| GPIO7 | `IO7` / `GPIO7` | P1 expansion header | P1-17 |
| GPIO8 | `IO8` / `GPIO8` | P1 expansion header | P1-19 |
| GPIO9 | `IO9` / `GPIO9` | P1 expansion header | P1-20 |
| GPIO10 | `IO10` / `GPIO10` | P1 expansion header | P1-18 |
| GPIO11 | `IO11` / `GPIO11` | P1 expansion header | P1-16 |
| GPIO12 | `IO12` / `GPIO12` | P1 expansion header | P1-14 |
| GPIO13 | `IO13` / `GPIO13` | P1 expansion header | P1-12 |
| GPIO14 | `IO14` / `GPIO14` | P1 expansion header | P1-10 |
| GPIO15 | `TXD2` | RS485 CH2 TX, routed through an isolator to the RS485 transceiver | RS485 CH2 UART TX |
| GPIO16 | `RXD2` | RS485 CH2 RX, routed through an isolator to the RS485 transceiver | RS485 CH2 UART RX |
| GPIO17 | `TXD1` | RS485 CH1 TX, routed through an isolator to the RS485 transceiver | RS485 CH1 UART TX |
| GPIO18 | `RXD1` | RS485 CH1 RX, routed through an isolator to the RS485 transceiver | RS485 CH1 UART RX |
| GPIO19 | `D_N` / `USB_N` | USB Type-C D- / P1 expansion header | ESP32-S3 native USB, P1-8 |
| GPIO20 | `D_P` / `USB_P` | USB Type-C D+ / P1 expansion header | ESP32-S3 native USB, P1-6 |
| GPIO21 | `RS485_EN_1` | RS485 CH1 transmit/receive direction control | Controls CH1 transceiver DE/RE |
| GPIO33 | `IO33` | Used internally | Not recommended as a general-purpose GPIO |
| GPIO34 | `IO34` | Used internally | Not recommended as a general-purpose GPIO |
| GPIO35 | `IO35` | Used internally | Not recommended as a general-purpose GPIO |
| GPIO36 | `IO36` | Used internally | Not recommended as a general-purpose GPIO |
| GPIO37 | `IO37` | Used internally | Not recommended as a general-purpose GPIO |
| GPIO38 | `RTC_SCL` | PCF85063AT SCL | RTC I2C SCL |
| GPIO39 | `RTC_SDA` | PCF85063AT SDA | RTC I2C SDA |
| GPIO40 | `RTC_INT` | PCF85063AT INT | RTC interrupt input |
| GPIO41 | `RS485_EN_2` | RS485 CH2 transmit/receive direction control | Controls CH2 transceiver DE/RE |
| GPIO42 | `IO42` | - | No onboard peripheral assignment indicated |
| GPIO43 | `TXD` / `U0TXD` | UART0 TX / P1 expansion header | Default log UART TX, P1-5 |
| GPIO44 | `RXD` / `U0RXD` | UART0 RX / P1 expansion header | Default log UART RX, P1-7 |
| GPIO45 | `IO45` | - | ESP32-S3 strapping-related pin; use with caution |
| GPIO46 | `IO46` | - | ESP32-S3 strapping-related pin, generally input-only; use with caution |
| GPIO47 | `IO47` | - | - |
| GPIO48 | `IO48` | - | - |

## 4. RS485 Interfaces

| Channel | Controller | MCU-side Interface | Isolation / Transceiver | External Interface | Termination |
|---|---|---|---|---|---|
| RS485 CH1 | ESP32-S3 UART | TX=`GPIO17`, RX=`GPIO18`, EN=`GPIO21` | U9 digital isolator + U8 RS485 transceiver | `RS485_1` / `RS485A_1` / `RS485B_1` | `R25`, resistance and population status to be confirmed against the BOM |
| RS485 CH2 | ESP32-S3 UART | TX=`GPIO15`, RX=`GPIO16`, EN=`GPIO41` | U9/U11 digital isolators + U10 RS485 transceiver | `RS485_2` / `RS485A_2` / `RS485B_2` | `R40`, resistance and population status to be confirmed against the BOM |

The RS485 bus side of CH1 and CH2 uses an isolated power domain, marked in the schematic as `Relay-5V`, `Relay-3V3`, and `SGND`. Both RS485 channels share this isolated power domain. When connecting an external RS485 bus, distinguish the logic-side `GND` from the isolated-side `SGND`.

Both RS485 channels are half-duplex interfaces, with transmit/receive direction controlled by the independent `RS485_EN_1` and `RS485_EN_2` signals. In the schematic, DE and the active-low RE input share the same direction control signal. A high level typically selects transmit mode, and a low level selects receive mode. After sending data, wait until UART transmission has actually completed before switching back to receive mode.

## 5. I2C / RTC

| Device | Component | I2C Address | Pins |
|---|---|---:|---|
| RTC | PCF85063AT | `0x51` | SCL=`GPIO38`, SDA=`GPIO39`, INT=`GPIO40` |

In the schematic, the RTC uses the 32.768 kHz crystal `Y2`; SCL/SDA have 10K pull-ups to `3V3`.

## 6. Expansion Interfaces

The schematic shows `P1` as a 20-pin expansion header with the following signals:

| P1 Pin | Signal | P1 Pin | Signal |
|---:|---|---:|---|
| 1 | `3V3` | 2 | `5V` |
| 3 | `GND` | 4 | `GND` |
| 5 | `TXD(GPIO43)` | 6 | `D_P(GPIO20)` |
| 7 | `RXD(GPIO44)` | 8 | `D_N(GPIO19)` |
| 9 | `IO3(GPIO3)` | 10 | `IO14(GPIO14)` |
| 11 | `IO4(GPIO4)` | 12 | `IO13(GPIO13)` |
| 13 | `IO5(GPIO5)` | 14 | `IO12(GPIO12)` |
| 15 | `IO6(GPIO6)` | 16 | `IO11(GPIO11)` |
| 17 | `IO7(GPIO7)` | 18 | `IO10(GPIO10)` |
| 19 | `IO8(GPIO8)` | 20 | `IO9(GPIO9)` |

Use the schematic `P1` symbol and board silkscreen / pinout diagram as the final reference for physical pin order. GPIOs assigned to RS485, USB, RTC, and Flash are not recommended for reuse as general-purpose expansion GPIOs.

The schematic also includes the `J4` 4-pin expansion connector, which exposes `GPIO1`, `GPIO2`, `3V3`, and `GND`.

## 7. Usage Notes

- When troubleshooting nonfunctional peripherals in Arduino / ESP32 projects, first check that the selected board is ESP32-S3, and verify the port, baud rate, `USB CDC On Boot`, `Core Debug Level`, and other IDE/build settings.
- `GPIO17/GPIO18/GPIO21` are assigned to RS485 CH1 UART TX/RX and transmit/receive direction control. Do not reuse them for other peripherals.
- `GPIO15/GPIO16/GPIO41` are assigned to RS485 CH2 UART TX/RX and transmit/receive direction control. Do not reuse them for other peripherals. RS485 communication is half-duplex: enable transmit mode before sending, and switch back to receive mode after transmission completes.
- `GPIO19/GPIO20` are connected to USB Type-C D-/D+ and are not recommended for use as general-purpose GPIOs.
- `GPIO38/GPIO39/GPIO40` are used by the PCF85063AT RTC; avoid I2C address conflicts with `0x51` when adding external I2C devices.
- `GPIO0` is the BOOT button / strapping pin, and `RESET` is the `CHIP_PU` reset signal. They are not recommended as general-purpose user inputs.
- `GPIO33` to `GPIO37` are not recommended as general-purpose GPIOs.
- When debugging the RS485 bus, in addition to the baud rate, data bits, parity, and stop bits configured in code, verify that transmit/receive direction control is correct, the external bus has proper termination, RS485 A/B are not swapped, and the isolated-side ground reference meets the field wiring requirements. Matching termination resistors are normally installed only at the two physical ends of the bus; avoid duplicate termination.

## 8. References

| Type | Link |
|---|---|
| Schematic | [PDF](../hardware/schematic/ESP32-S3-RS485-2CH-Schematic.pdf) |
| ESP-IDF BSP pin definitions | [bsp_common.h](../examples/esp-idf/01_WIFI_AP/components/esp_bsp/bsp_common.h) |
