#include "WS_RS485_CH2.h"
#include <algorithm>
#include <cstring>
#include "driver/uart.h"

static uint8_t RS485_CH2_buf[1000] = {0};
static const uart_port_t RS485_CH2_UART = UART_NUM_2;
static uint32_t RS485_CH2_frame_wait_us = 100;
static uint8_t RS485_CH2_Rx_Buffer[RS485_CH2_RX_BUFFER_LEN] = {0};
static uint32_t RS485_CH2_Last_Test_Tick = 0;
static bool RS485_CH2_uart_installed = false;
volatile bool RS485_CH2_Tx_Busy = false;
char * RS485_CH2_Read_Data;
size_t RS485_CH2_Received_Len = 0;
uint8_t RS485_CH2_Read_Data_Type = 0;
unsigned long RS485_CH2_BaudRate = RS485_CH2_TEST_BAUD_RATE;

static const char RS485_CH2_TEST_MESSAGE[] = "RS485 CH2 test\r\n";

static void RS485_CH2_UpdateTiming(unsigned long baud)
{
  if (baud == 0) {
    baud = RS485_CH2_TEST_BAUD_RATE;
  }

  uint32_t byte_time_us = (10UL * 1000000UL + baud - 1) / baud;
  RS485_CH2_frame_wait_us = byte_time_us * 16;
  if (RS485_CH2_frame_wait_us < 50) {
    RS485_CH2_frame_wait_us = 50;
  }
}

static void RS485_CH2_ClearRx()
{
  if (RS485_CH2_uart_installed) {
    uart_flush_input(RS485_CH2_UART);
  }
}

static TickType_t RS485_CH2_TxTimeoutTicks(size_t length)
{
  unsigned long baud = RS485_CH2_BaudRate ? RS485_CH2_BaudRate : RS485_CH2_TEST_BAUD_RATE;
  uint32_t tx_time_ms = (length * 12UL * 1000UL + baud - 1) / baud;
  return pdMS_TO_TICKS(std::max<uint32_t>(20, tx_time_ms + 20));
}

static void RS485_CH2_BeginSerial(unsigned long baud)
{
  if (RS485_CH2_uart_installed) {
    uart_driver_delete(RS485_CH2_UART);
    RS485_CH2_uart_installed = false;
  }

  uart_config_t uart_config;
  memset(&uart_config, 0, sizeof(uart_config));
  uart_config.baud_rate = baud;
  uart_config.data_bits = UART_DATA_8_BITS;
  uart_config.parity = UART_PARITY_DISABLE;
  uart_config.stop_bits = UART_STOP_BITS_1;
  uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
#ifdef UART_SCLK_APB
  uart_config.source_clk = UART_SCLK_APB;
#endif

  if (uart_param_config(RS485_CH2_UART, &uart_config) != ESP_OK) {
    printf("Failed to configure RS485 CH2 UART\r\n");
    return;
  }
  if (uart_set_pin(RS485_CH2_UART, TXD2, RXD2, TXD2EN, UART_PIN_NO_CHANGE) != ESP_OK) {
    printf("Failed to set RS485 CH2 UART pins\r\n");
    return;
  }
  if (uart_driver_install(RS485_CH2_UART, 4096, 0, 0, NULL, 0) != ESP_OK) {
    printf("Failed to install RS485 CH2 UART driver\r\n");
    return;
  }
  if (uart_set_mode(RS485_CH2_UART, UART_MODE_RS485_HALF_DUPLEX) != ESP_OK) {
    printf("Failed to set RS485 CH2 half duplex mode\r\n");
    return;
  }
  uart_set_rx_full_threshold(RS485_CH2_UART, 1);
  uart_set_rx_timeout(RS485_CH2_UART, 2);

  RS485_CH2_uart_installed = true;
  RS485_CH2_ClearRx();
}

void RS485_CH2_Init()
{
  RS485_CH2_BaudRate = RS485_CH2_TEST_BAUD_RATE;
  RS485_CH2_BeginSerial(RS485_CH2_BaudRate);
  printf("RS485 CH2 started: TX GPIO%d, RX GPIO%d, baud %ld\r\n", TXD2, RXD2, RS485_CH2_BaudRate);
  RS485_CH2_UpdateTiming(RS485_CH2_BaudRate);
  RS485_CH2_Read_Data = (char *)heap_caps_malloc(RS485_CH2_Received_Len_MAX, MALLOC_CAP_SPIRAM);
  if (RS485_CH2_Read_Data) {
    memset(RS485_CH2_Read_Data, 0, RS485_CH2_Received_Len_MAX);
  } else {
    printf("Failed to allocate RS485_CH2_Read_Data buffer\r\n");
  }

  xTaskCreatePinnedToCore(
    RS485_CH2Task,
    "RS485_CH2Task",
    4096,
    NULL,
    2,
    NULL,
    0
  );
}

void RS485_CH2_UpdateBaudRate(unsigned long baud)
{
  printf("Update the RS485 CH2 baud rate to:%ld\r\n", baud);
  RS485_CH2_Tx_Busy = true;
  RS485_CH2_BaudRate = baud;
  RS485_CH2_UpdateTiming(RS485_CH2_BaudRate);
  RS485_CH2_BeginSerial(RS485_CH2_BaudRate);
  RS485_CH2_Tx_Busy = false;
}

void RS485_CH2_SetData(uint8_t* data, size_t length)
{
  RS485_CH2_Tx_Busy = true;
  RS485_CH2_ClearRx();

  int written = uart_write_bytes(RS485_CH2_UART, (const char *)data, length);
  uart_wait_tx_done(RS485_CH2_UART, RS485_CH2_TxTimeoutTicks(length));
  RS485_CH2_ClearRx();
  printf("RS485 CH2 Send Data (%d/%d bytes): ", written, (int)length);
  for (size_t i = 0; i < length; i++) {
    printf("0x%02X ", data[i]);
  }
  printf("\r\n");
  RS485_CH2_Tx_Busy = false;
}

void RS485_CH2_Test_Send()
{
  RS485_CH2_SetData((uint8_t *)RS485_CH2_TEST_MESSAGE, strlen(RS485_CH2_TEST_MESSAGE));
  printf("RS485 CH2 Send Data: %s", RS485_CH2_TEST_MESSAGE);
}

void RS485_CH2_Loop()
{
#if RS485_CH2_AUTO_TEST_SEND
  uint32_t now = millis();
  if (now - RS485_CH2_Last_Test_Tick >= RS485_CH2_TEST_INTERVAL_MS) {
    RS485_CH2_Last_Test_Tick = now;
    RS485_CH2_Test_Send();
  }
#endif

  if (RS485_CH2_Tx_Busy) {
    return;
  }

  size_t Receive_Flag = 0;
  uart_get_buffered_data_len(RS485_CH2_UART, &Receive_Flag);
  if (Receive_Flag <= 0) {
    return;
  }

  delayMicroseconds(RS485_CH2_frame_wait_us);
  uart_get_buffered_data_len(RS485_CH2_UART, &Receive_Flag);
  if (Receive_Flag == 0) {
    return;
  }
  if (Receive_Flag > sizeof(RS485_CH2_buf)) {
    Receive_Flag = sizeof(RS485_CH2_buf);
  }

  int read_len = uart_read_bytes(RS485_CH2_UART, RS485_CH2_buf, Receive_Flag, 0);
  if (read_len <= 0) {
    return;
  }
  Receive_Flag = read_len;

  printf("RS485 CH2 Read Data (%d bytes): ", (int)Receive_Flag);
  for (int i = 0; i < Receive_Flag; i++) {
    printf("0x%02X ", RS485_CH2_buf[i]);
  }
  printf("\r\n");

  char datetime_str[50];
  datetime_to_str(datetime_str, datetime);
  if (!RS485_CH2_Read_Data) {
    return;
  }
  if (RS485_CH2_Received_Len + sizeof(datetime_str) + Receive_Flag * 6 + 3 >= RS485_CH2_Received_Len_MAX) {
    printf("Note : The data received by RS485 CH2 is full.\r\n");
    RS485_CH2_Received_Len = 0;
    memset(RS485_CH2_Read_Data, 0, RS485_CH2_Received_Len_MAX);
  }
  if (RS485_CH2_Read_Data_Type) {
    char temp[Receive_Flag * 6 + 1] = {0};
    for (int i = 0; i < Receive_Flag; i++) {
      char hex_byte[6];
      snprintf(hex_byte, sizeof(hex_byte), "0x%02X ", RS485_CH2_buf[i]);
      strcat(temp, hex_byte);
    }
    RS485_CH2_Received_Len += snprintf(RS485_CH2_Read_Data + RS485_CH2_Received_Len, RS485_CH2_Received_Len_MAX - RS485_CH2_Received_Len, "%s :%s\n", datetime_str, temp);
  }
  else {
    char temp[Receive_Flag + 1] = {0};
    memcpy(temp, RS485_CH2_buf, Receive_Flag);
    temp[Receive_Flag] = '\0';
    RS485_CH2_Received_Len += snprintf(RS485_CH2_Read_Data + RS485_CH2_Received_Len, RS485_CH2_Received_Len_MAX - RS485_CH2_Received_Len, "%s :%s\n", datetime_str, temp);
  }

  Receive_Flag = 0;
  memset(RS485_CH2_buf, 0, sizeof(RS485_CH2_buf));
  memset(RS485_CH2_Rx_Buffer, 0, sizeof(RS485_CH2_Rx_Buffer));
}

void RS485_CH2Task(void *parameter)
{
  while (1) {
    RS485_CH2_Loop();
    vTaskDelay(pdMS_TO_TICKS(50));
  }
  vTaskDelete(NULL);
}
