#include "main.hpp"
#include "peripherals/uart.hpp"
#include "peripherals/gpio.hpp"
#include "peripherals/can.hpp"

using namespace peripheral;

// led関係の定義
GPIO led(GPIOB, GPIO_PIN_0);
GPIO led2(GPIOB, GPIO_PIN_1);
GPIO led3(GPIOB, GPIO_PIN_2);

// uartのシリアル出力系の定義
UartConsole console(huart1);

CANBus can(&hcan);
static bool canReady = false;

void mainSetup(void)
{
  led.config();
  led2.config();
  led3.config();

  canReady = can.start();
  if(canReady) {
    console.send("CAN bus started successfully.\n");
  } else {
    console.send("Failed to start CAN bus.\n");
  }
}

void mainTask(void)
{
  static uint32_t lastSend = 0;
  const uint32_t now = HAL_GetTick();
  if (!canReady || now - lastSend < 1000U) {
    return;
  }
  lastSend = now;

  const CANFrame frame{0x123, 4, false, false, {0xDE, 0xAD, 0xBE, 0xEF}};
  can.transmit(frame);
}
