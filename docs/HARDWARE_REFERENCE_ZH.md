# ESP32-S3-RS485-2CH 硬件参考

[English](HARDWARE_REFERENCE.md)

本页汇总原理图和示例中的板级引脚、外设和接口。

## 1. 板卡概览

- 产品：`ESP32-S3-RS485-2CH`
- 主控：`ESP32-S3R8`
- 外置 Flash：`XM25QH128DHIQT`，128 Mbit / 16 MB
- 主要板载资源：两路隔离 RS485、USB Type-C、PCF85063AT RTC、32.768 kHz RTC 晶振、40 MHz 主晶振、隔离电源、ESP32-S3 原生 USB 下载/日志接口、UART 扩展接口、20Pin 扩展排针
- RS485 通道：
  - RS485 CH1：ESP32-S3 UART + 数字隔离器 + RS485 收发器，GPIO 控制收发方向
  - RS485 CH2：ESP32-S3 UART + 数字隔离器 + RS485 收发器，GPIO 控制收发方向

## 2. 板载外设

| 模块 | 器件 / 功能 | 接口 | 参数 | GPIO / 信号 |
|---|---|---|---|---|
| 主控 | ESP32-S3R8 | - | Wi-Fi / BLE，内置 PSRAM 型号封装 | - |
| 外置 Flash | XM25QH128DHIQT | SPI Flash | 128 Mbit / 16 MB | `SPID` / `SPIQ` / `SPICLK` / `SPICS0` / `SPIWP` / `SPIHD` |
| RS485 CH1 | UART + 数字隔离器 U9 + RS485 收发器 U8 | UART / GPIO | 隔离半双工 RS485，终端电阻位置 `R25` | TX=`GPIO17` (`TXD1`)，RX=`GPIO18` (`RXD1`)，EN=`GPIO21` (`RS485_EN_1`) |
| RS485 CH2 | UART + 数字隔离器 U9/U11 + RS485 收发器 U10 | UART / GPIO | 隔离半双工 RS485，终端电阻位置 `R40` | TX=`GPIO15` (`TXD2`)，RX=`GPIO16` (`RXD2`)，EN=`GPIO41` (`RS485_EN_2`) |
| RTC | PCF85063AT | I2C | 7-bit 地址通常为 `0x51`，32.768 kHz 晶振 | SCL=`GPIO38`，SDA=`GPIO39`，INT=`GPIO40` |
| USB Type-C | ESP32-S3 原生 USB | USB | 下载、日志、USB 通信 | D-=`GPIO19` (`USB_N` / `D_N`)，D+=`GPIO20` (`USB_P` / `D_P`) |
| UART0 | 默认串口 | UART | 扩展排针引出 | TX=`U0TXD` / `GPIO43`，RX=`U0RXD` / `GPIO44` |
| BOOT 按键 | Key1 | GPIO / strapping | 下载模式按键 | `GPIO0` |
| RESET 按键 | Key2 | 复位 | `CHIP_PU` / `RESET` | `RESET` |
| 3.3 V 电源 | MP1605GTF-Z | 电源 | 5 V 转系统 3.3 V | `3V3` |
| 隔离 5 V | B0505LS-1W | 隔离电源 | RS485 隔离侧供电 | `Relay-5V` / `SGND` |
| 隔离 3.3 V | ME6217C33M5G | 电源 | 隔离侧 3.3 V | `Relay-3V3` / `SGND` |

## 3. GPIO 分配

下表按 ESP32-S3 GPIO 编号升序列出原理图中明确占用或标注的信号。

| GPIO | 原理图信号 | 连接到 | 备注 |
|---:|---|---|---|
| GPIO0 | `IO0` / `GPIO0` | BOOT 按键 | Strapping pin，按住复位可进入下载模式 |
| GPIO1 | `IO1` / `GPIO1` | J4 扩展接口 | J4-1 |
| GPIO2 | `IO2` / `GPIO2` | J4 扩展接口 | J4-2 |
| GPIO3 | `IO3` / `GPIO3` | P1 扩展接口 | P1-9 |
| GPIO4 | `IO4` / `GPIO4` | P1 扩展接口 | P1-11 |
| GPIO5 | `IO5` / `GPIO5` | P1 扩展接口 | P1-13 |
| GPIO6 | `IO6` / `GPIO6` | P1 扩展接口 | P1-15 |
| GPIO7 | `IO7` / `GPIO7` | P1 扩展接口 | P1-17 |
| GPIO8 | `IO8` / `GPIO8` | P1 扩展接口 | P1-19 |
| GPIO9 | `IO9` / `GPIO9` | P1 扩展接口 | P1-20 |
| GPIO10 | `IO10` / `GPIO10` | P1 扩展接口 | P1-18 |
| GPIO11 | `IO11` / `GPIO11` | P1 扩展接口 | P1-16 |
| GPIO12 | `IO12` / `GPIO12` | P1 扩展接口 | P1-14 |
| GPIO13 | `IO13` / `GPIO13` | P1 扩展接口 | P1-12 |
| GPIO14 | `IO14` / `GPIO14` | P1 扩展接口 | P1-10 |
| GPIO15 | `TXD2` | RS485 CH2 TX，接隔离器后到 RS485 收发器 | RS485 CH2 UART TX |
| GPIO16 | `RXD2` | RS485 CH2 RX，接隔离器后到 RS485 收发器 | RS485 CH2 UART RX |
| GPIO17 | `TXD1` | RS485 CH1 TX，接隔离器后到 RS485 收发器 | RS485 CH1 UART TX |
| GPIO18 | `RXD1` | RS485 CH1 RX，接隔离器后到 RS485 收发器 | RS485 CH1 UART RX |
| GPIO19 | `D_N` / `USB_N` | USB Type-C D- / P1 扩展接口 | ESP32-S3 原生 USB，P1-8 |
| GPIO20 | `D_P` / `USB_P` | USB Type-C D+ / P1 扩展接口 | ESP32-S3 原生 USB，P1-6 |
| GPIO21 | `RS485_EN_1` | RS485 CH1 收发方向控制 | 控制 CH1 收发器 DE/RE |
| GPIO33 | `IO33` | 内部占用 | 不建议作为普通 GPIO |
| GPIO34 | `IO34` | 内部占用 | 不建议作为普通 GPIO |
| GPIO35 | `IO35` | 内部占用 | 不建议作为普通 GPIO |
| GPIO36 | `IO36` | 内部占用 | 不建议作为普通 GPIO |
| GPIO37 | `IO37` | 内部占用 | 不建议作为普通 GPIO |
| GPIO38 | `RTC_SCL` | PCF85063AT SCL | RTC I2C SCL |
| GPIO39 | `RTC_SDA` | PCF85063AT SDA | RTC I2C SDA |
| GPIO40 | `RTC_INT` | PCF85063AT INT | RTC 中断输入 |
| GPIO41 | `RS485_EN_2` | RS485 CH2 收发方向控制 | 控制 CH2 收发器 DE/RE |
| GPIO42 | `IO42` | - | 未标注板载外设占用 |
| GPIO43 | `TXD` / `U0TXD` | UART0 TX / P1 扩展接口 | 默认日志串口 TX，P1-5 |
| GPIO44 | `RXD` / `U0RXD` | UART0 RX / P1 扩展接口 | 默认日志串口 RX，P1-7 |
| GPIO45 | `IO45` | - | ESP32-S3 strapping 相关，使用需谨慎 |
| GPIO46 | `IO46` | - | ESP32-S3 strapping 相关，通常仅输入，使用需谨慎 |
| GPIO47 | `IO47` | - | - |
| GPIO48 | `IO48` | - | - |

## 4. RS485 接口

| 通道 | 控制器 | MCU 侧接口 | 隔离 / 收发 | 外部接口 | 终端电阻 |
|---|---|---|---|---|---|
| RS485 CH1 | ESP32-S3 UART | TX=`GPIO17`，RX=`GPIO18`，EN=`GPIO21` | U9 数字隔离器 + U8 RS485 收发器 | `RS485_1` / `RS485A_1` / `RS485B_1` | `R25`，阻值及装配状态待 BOM 确认 |
| RS485 CH2 | ESP32-S3 UART | TX=`GPIO15`，RX=`GPIO16`，EN=`GPIO41` | U9/U11 数字隔离器 + U10 RS485 收发器 | `RS485_2` / `RS485A_2` / `RS485B_2` | `R40`，阻值及装配状态待 BOM 确认 |

CH1 和 CH2 的 RS485 总线侧使用隔离电源域，原理图中以 `Relay-5V`、`Relay-3V3` 和 `SGND` 标注。两路 RS485 共用隔离侧电源域。接外部 RS485 总线时注意区分逻辑侧 `GND` 与隔离侧 `SGND`。

两路 RS485 均为半双工接口，通过独立的 `RS485_EN_1` 和 `RS485_EN_2` 信号控制收发方向。原理图中 DE 与低有效的 RE 控制端共用方向控制信号，通常高电平为发送模式，低电平为接收模式。发送数据后需等待 UART 实际发送完成，再切换回接收模式。

## 5. I2C / RTC

| 设备 | 器件 | I2C 地址 | 引脚 |
|---|---|---:|---|
| RTC | PCF85063AT | `0x51` | SCL=`GPIO38`，SDA=`GPIO39`，INT=`GPIO40` |

原理图中 RTC 使用 32.768 kHz 晶振 `Y2`，SCL/SDA 有 10K 上拉到 `3V3`。

## 6. 扩展接口

原理图中的 `P1` 为 20Pin 扩展排针，可见信号包括：

| P1 引脚 | 信号 | P1 引脚 | 信号 |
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

具体排针脚序请以原理图 `P1` 和板载丝印 / pinout 图为准；占用在 RS485、USB、RTC、Flash 上的 GPIO 不建议再作为普通扩展 GPIO 使用。

原理图中另有 `J4` 4Pin 扩展接口，引出 `GPIO1`、`GPIO2`、`3V3` 和 `GND`。

## 7. 使用注意

- Arduino / ESP32 项目排查外设不工作时，优先检查板型是否选择 ESP32-S3、端口、波特率、`USB CDC On Boot`、`Core Debug Level` 等 IDE/编译设置。
- `GPIO17/GPIO18/GPIO21` 已用于 RS485 CH1 的 UART TX/RX 和收发方向控制，不要与其它外设复用。
- `GPIO15/GPIO16/GPIO41` 已用于 RS485 CH2 的 UART TX/RX 和收发方向控制，不要与其它外设复用。RS485 为半双工通信，发送前需要使能发送模式，发送完成后切换回接收模式。
- `GPIO19/GPIO20` 已连接 USB Type-C 的 D-/D+，不建议作为普通 GPIO 使用。
- `GPIO38/GPIO39/GPIO40` 已用于 PCF85063AT RTC；外接 I2C 设备时避免与 `0x51` 地址冲突。
- `GPIO0` 是 BOOT 按键 / strapping pin，`RESET` 是 `CHIP_PU` 复位信号，不建议作为普通用户输入使用。
- `GPIO33` 至 `GPIO37` 不建议作为普通 GPIO 使用。
- RS485 总线调试时，除代码波特率、数据位、校验位、停止位外，还要确认收发方向控制是否正确、外部总线是否有正确终端电阻、RS485 A/B 是否接反、隔离侧地参考是否符合现场接线要求。总线通常只在物理两端配置匹配终端电阻，避免重复端接。

## 8. 参考资料

| 类型 | 链接 |
|---|---|
| 原理图 | [PDF](../hardware/schematic/ESP32-S3-RS485-2CH-Schematic.pdf) |
| ESP-IDF BSP 引脚定义 | [bsp_common.h](../examples/esp-idf/01_WIFI_AP/components/esp_bsp/bsp_common.h) |
