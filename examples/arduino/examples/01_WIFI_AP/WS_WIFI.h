#pragma once

#include "stdio.h"
#include <stdint.h>
#include <WiFi.h>
#include <WebServer.h> 
#include <WiFiClient.h>
#include <WiFiAP.h>
#include "WS_PCF85063.h"
#include "WS_Information.h"
#include "WS_Struct.h"
#include "WS_RTC.h"
#include "WS_RS485_CH1.h"
#include "WS_RS485_CH2.h"

extern char ipStr[16];

void handleGetRS485_CH1Data();
void handleRS485_CH1Send();
void handleGetRS485_CH2Data();
void handleRS485_CH2Send();

void handleSwitch1();
void WIFI_Init();
void WebTask(void *parameter);

bool ParseRTCData(const char* Text, datetime_t* dt, Web_Receive* SerialData, Repetition_event* cycleEvent);
bool ParseRtcConfig(const char* Text, datetime_t* dt);
bool ParseRS485_CH1Config(const char* Text,uint8_t* RS485_CH1_Read_Data_Type);
bool ParseRS485_CH1Data(const char* Text, RS485_CH1_Receive* RS485_CH1Data);
bool ParseRS485_CH1BaudRateConfig(const char* Text,  unsigned long * RS485_CH1_BaudRate);
bool ParseRS485_CH2Config(const char* Text,uint8_t* RS485_CH2_Read_Data_Type);
bool ParseRS485_CH2Data(const char* Text, RS485_CH2_Receive* RS485_CH2Data);
bool ParseRS485_CH2BaudRateConfig(const char* Text,  unsigned long * RS485_CH2_BaudRate);




