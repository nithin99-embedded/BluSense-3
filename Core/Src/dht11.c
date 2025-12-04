#include "dht11.h"
#include "delay_us.h"

static GPIO_TypeDef *DHT_PORT;
static uint16_t DHT_PIN;

static void pin_output(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin = DHT_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT_PORT, &g);
}

static void pin_input(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin = DHT_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT_PORT, &g);
}

void DHT11_Init(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    DHT_PORT = GPIOx;
    DHT_PIN = GPIO_Pin;
}

DHT11_Data DHT11_Read(void)
{
    DHT11_Data out = {0,0,0};
    uint8_t data[5] = {0};

    pin_output();
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_SET);
    delay_us(30);
    pin_input();

    uint32_t timeout;

    timeout = 200;
    while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET)
        if(!timeout--) return out;

    timeout = 200;
    while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_RESET)
        if(!timeout--) return out;

    timeout = 200;
    while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET)
        if(!timeout--) return out;

    for(int i=0; i<40; i++)
    {
        timeout = 200;
        while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_RESET)
            if(!timeout--) return out;

        delay_us(35);

        if(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN))
            data[i/8] |= (1 << (7-(i%8)));

        timeout = 200;
        while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET)
            if(!timeout--) return out;
    }

    if(data[0] + data[1] + data[2] + data[3] != data[4])
        return out;

    out.humidity = data[0];
    out.temperature = data[2];
    out.ok = 1;
    return out;
}
