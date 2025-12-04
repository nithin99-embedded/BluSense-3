#ifndef DHT11_H
#define DHT11_H

#include "stm32f1xx_hal.h"

typedef struct {
    uint8_t temperature;
    uint8_t humidity;
    uint8_t ok;
} DHT11_Data;

void DHT11_Init(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
DHT11_Data DHT11_Read(void);

#endif
