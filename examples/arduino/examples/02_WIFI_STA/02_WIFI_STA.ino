
#include "WS_Bluetooth.h"
#include "WS_RS485_CH1.h"
#include "WS_RS485_CH2.h"
#include "WS_RTC.h"
#include "WS_WIFI.h"


uint32_t Simulated_time=0;      // Analog time counting

/********************************************************  Initializing  ********************************************************/
void setup() { 
  I2C_Init();
  RS485_CH1_Init();
  RS485_CH2_Init();
  RTC_Init();// RTC
  WIFI_Init();// WIFI
  Bluetooth_Init();// Bluetooth
  
  printf("Connect your computer or phone to the same router, then access the device IP address printed above.\r\n");
}

/**********************************************************  While  **********************************************************/
void loop() {

}
