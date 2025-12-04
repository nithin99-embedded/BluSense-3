#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "stm32f1xx_hal.h"

void Ultrasonic_Init(GPIO_TypeDef *trigPort, uint16_t trigPin);
float Ultrasonic_Read(void);

#endif
