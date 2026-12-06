#include "main.hpp"
#include "peripherals/uart.hpp"
#include "peripherals/gpio.hpp"
#include "peripherals/can.hpp"
#include "peripherals/spi.hpp"
#include "peripherals/pwm.hpp"
#include "peripherals/adc.hpp"
#include <cstdio>

using namespace peripheral;

// led関係の定義
GPIO led(GPIOB, GPIO_PIN_0);
GPIO led2(GPIOB, GPIO_PIN_1);
GPIO led3(GPIOB, GPIO_PIN_2);

// uartのシリアル出力系の定義
UartConsole console(huart1);

// canの定義
CANBus can(&hcan);
static bool canReady = false;

// spiの定義
SPI spi(&hspi1, GPIOA, GPIO_PIN_4, GPIOB, GPIO_PIN_12);

// adcの定義
ADC adc(hadc1);

// pwmの定義
PWM pwm1(&htim2, TIM_CHANNEL_1);
PWM pwm2(&htim2, TIM_CHANNEL_2);
PWM pwm3(&htim2, TIM_CHANNEL_3);
PWM pwm4(&htim2, TIM_CHANNEL_4);

void mainSetup(void)
{
  led.config();
  led2.config();
  led3.config();

  pwm1.start();
  pwm2.start();
  pwm3.start();
  pwm4.start();
  adc.calibrate();

  canReady = can.start();
  if(canReady) {
    console.send("CAN bus started successfully.\n");
  } else {
    console.send("Failed to start CAN bus.\n");
  }
}

void mainTask(void)
{
  // const char* line = console.pollCharacter();
  // if(line != nullptr) {
  //   switch(line[0]) {
  //     case '1':
  //       pwm1.setDutyCycle(0.12f);
  //       pwm2.setDutyCycle(0.12f);
  //       pwm3.setDutyCycle(0.12f);
  //       pwm4.setDutyCycle(0.12f);
  //       break;
  //     case '2':
  //       pwm1.setDutyCycle(0.0f);
  //       pwm2.setDutyCycle(0.0f);
  //       pwm3.setDutyCycle(0.0f);
  //       pwm4.setDutyCycle(0.0f);
  //       break;
  //     case '3':
  //       pwm1.setDutyCycle(0.15f);
  //       pwm2.setDutyCycle(0.15f);
  //       pwm3.setDutyCycle(0.15f);
  //       pwm4.setDutyCycle(0.15f);
  //       break;
  //     default:
  //       break;
  //   }
  // }

  // 100msごとにADCの生値をシリアルモニターへ出力する。
  static uint32_t lastAdcPrint = 0;
  const uint32_t now = HAL_GetTick();
  if (now - lastAdcPrint >= 100U) {
    lastAdcPrint = now;
    const auto value = adc.read(10);
    if (value.has_value()) {
      char message[32];
      std::snprintf(message, sizeof(message), "ADC: %lu\r\n",
                    static_cast<unsigned long>(*value));
      console.send(message);
    } else {
      console.send("ADC read failed\r\n");
    }
  }
}
