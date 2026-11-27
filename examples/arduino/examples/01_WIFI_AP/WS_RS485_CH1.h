#pragma once

#include "WS_GPIO.h"
#include "WS_PCF85063.h"

#define Extension_CH1       1     // Expansion Channel 1
#define Extension_CH2       2     // Expansion Channel 2
#define Extension_CH3       3     // Expansion Channel 3
#define Extension_CH4       4     // Expansion Channel 4
#define Extension_CH5       5     // Expansion Channel 5
#define Extension_CH6       6     // Expansion Channel 6
#define Extension_CH7       7     // Expansion Channel 7
#define Extension_CH8       8     // Expansion Channel 8
#define Extension_ALL_ON    9     // Expansion ALL ON
#define Extension_ALL_OFF   10    // Expansion ALL OFF

#define RS485_CH1_Received_Len_MAX 1000  // Indicates the number of timers that can be set

typedef struct {
  datetime_t Time;                    // data time generator
  uint8_t DataType = 0;
  uint8_t* Read_Data;
  size_t DataLength;
} RS485_CH1_Receive;

extern char * RS485_CH1_Read_Data;
extern size_t RS485_CH1_Received_Len;
extern uint8_t RS485_CH1_Read_Data_Type;   
extern unsigned long RS485_CH1_BaudRate; 

void RS485_CH1_SetData(uint8_t* data, size_t length);   // Send data from RS485 CH1
void RS485_CH1_ReadData(uint8_t* buf, uint8_t length);  // Data is received over RS485 CH1

void RS485_CH1_Init();         // Example Initialize the system serial port and RS485 CH1
void RS485_CH1_UpdateBaudRate(unsigned long baud);
void RS485_CH1_Loop();         // Read RS485 CH1 data, parse and control relays
void RS485_CH1Task(void *parameter);
