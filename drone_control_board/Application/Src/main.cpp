#include "main.hpp"
#include "usart.h"
#include "gpio.hpp"

using namespace peripheral;

// led関係の定義
GPIO led(GPIOB, GPIO_PIN_0);
GPIO led2(GPIOB, GPIO_PIN_1);
GPIO led3(GPIOB, GPIO_PIN_2);



void mainSetup(void){
  led.config();
  led2.config();
  led3.config();
}

void mainTask(void)
{
  // const uint8_t message[] = "Hello from STM32!\r\n";
  // HAL_UART_Transmit(&huart1, message, sizeof(message) - 1, 100);
}
