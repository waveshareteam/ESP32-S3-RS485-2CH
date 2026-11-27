#pragma once

#include "WS_GPIO.h"
#include "WS_PCF85063.h"

#define RS485_CH2_TEST_BAUD_RATE 9600
#define RS485_CH2_TEST_INTERVAL_MS 2000
#define RS485_CH2_RX_BUFFER_LEN 256
#define RS485_CH2_Received_Len_MAX 1000
#define RS485_CH2_TEST_ENABLE 1
#define RS485_CH2_AUTO_TEST_SEND 0

typedef struct {
  uint8_t DataType = 0;
  uint8_t* Read_Data;
  size_t DataLength;
} RS485_CH2_Receive;

extern char * RS485_CH2_Read_Data;
extern size_t RS485_CH2_Received_Len;
extern uint8_t RS485_CH2_Read_Data_Type;
extern unsigned long RS485_CH2_BaudRate;

void RS485_CH2_Init();
void RS485_CH2_UpdateBaudRate(unsigned long baud);
void RS485_CH2_SetData(uint8_t* data, size_t length);
void RS485_CH2_Loop();
void RS485_CH2Task(void *parameter);
void RS485_CH2_Test_Send();
