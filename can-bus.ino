#include "driver/twai.h"
#include <Arduino.h>

// PIN CONFIGURATION
static const gpio_num_t CAN_TX_PIN = GPIO_NUM_4;
static const gpio_num_t CAN_RX_PIN = GPIO_NUM_5;

uint8_t hexToNibble(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return 0;
}

void handleSavvyCANTransmit(String cmd){
  if (cmd.length() < 5) return;
  bool isExtended = (cmd[0] == 'T');
  if (cmd[0] != 't' && cmd [0] !='T') return;
  twai_message_t tx_msg = {};
  tx_msg.extd = isExtended ? 1 : 0;
  int idLen = isExtended ? 8 : 3;
  tx_msg.identifier = strtol(cmd.substring(1, 1 + idLen).c_str(), NULL, 16);
  tx_msg.data_length_code = hexToNibble(cmd[1 + idLen]);
  for (int i = 0; i < tx_msg.data_length_code; i++){
    tx_msg.data[i] = strtol(cmd.substring(2 + idLen + (i*2), 4 + idLen + (i * 2)).c_str(), NULL , 16); 
  }
  twai_transmit(&tx_msg, pdMS_TO_TICKS(5));
}

void setup(){
  Serial.begin(115200); // High-speed serial for Packet Storms // you can also use 912600 for other applications but in my experience but savvy can doesn't support it 
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN, CAN_RX_PIN, TWAI_MODE_NORMAL);
  g_config.rx_queue_len = 1000;
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK) {
    twai_start();
  }
}

void loop(){
  twai_message_t rx_msg;
  while (twai_receive(&rx_msg, 0) == ESP_OK){
    if (!(rx_msg.flags & TWAI_MSG_FLAG_RTR)){
      Serial.print(rx_msg.extd ? 'T' : 't');
      if (rx_msg.extd) Serial.printf("%08X", rx_msg.identifier);
      else Serial.printf("%03X", rx_msg.identifier);
      Serial.print(rx_msg.data_length_code);
      for (int i = 0; i < rx_msg.data_length_code; i++){
        Serial.printf("%02X", rx_msg.data[i]);
      }
      Serial.print('\r');
    }
  }
  twai_status_info_t status;
  twai_get_status_info(&status);
  if (status.state == TWAI_STATE_BUS_OFF) {
    twai_initiate_recovery();
  }
  if (Serial.available()) {
    String command = Serial.readStringUntil('\r');
    handleSavvyCANTransmit(command);
  }
  delay(1);
}