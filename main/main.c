
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "string.h"

#define BAUD_RATE_LORA 9600
#define UART1_TXD_PIN 19
#define UART1_RXD_PIN 18

void lora_task(void *param) {
  // when detect 사람
  char detect[6] = {0x10, 0x02, 0x01, 0x79, 0x65, 0x73};
  while (1) {
    int send_byte = uart_write_bytes(UART_NUM_1, detect, 6);
    ESP_LOGI("LORA_TASK", "it send %d bytes", send_byte);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void app_main(void) {
  ////////////////// lora task
  // gpio config
  gpio_config_t lora_rx_config = {
      .pin_bit_mask = 1ULL << UART1_RXD_PIN,
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
  };
  gpio_config_t lora_tx_config = {
      .pin_bit_mask = 1ULL << UART1_TXD_PIN,
      .mode = GPIO_MODE_OUTPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
  };
  gpio_config(&lora_rx_config);
  gpio_config(&lora_tx_config);

  // uart init
  const uart_config_t uart_config_lora = {
      .baud_rate = BAUD_RATE_LORA,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_DEFAULT,
  };

  uart_driver_install(UART_NUM_1, 1024, 0, 0, NULL, 0);
  uart_param_config(UART_NUM_1, &uart_config_lora);
  uart_set_pin(UART_NUM_1, UART1_TXD_PIN, UART1_RXD_PIN, UART_PIN_NO_CHANGE,
               UART_PIN_NO_CHANGE);
  xTaskCreate(lora_task, "lora_task", 4096, NULL, 12, NULL);
}
