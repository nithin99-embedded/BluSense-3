#include "command_parser.h"
#include "dht11.h"
#include "ultrasonic.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern TIM_HandleTypeDef htim3;
UART_HandleTypeDef *CMD_uart;

void send(char *s)
{
    HAL_UART_Transmit(CMD_uart, (uint8_t*)s, strlen(s), 100);
}

void CMD_Init(UART_HandleTypeDef *huart)
{
    CMD_uart = huart;
}

void CMD_Process(char *cmd)
{
    if(strcmp(cmd, "temp?") == 0)
    {
        DHT11_Data d = DHT11_Read();
        if(!d.ok) send("DHT FAIL\r\n");
        else {
            char buff[40];
            sprintf(buff, "Temp: %d C\r\n", d.temperature);
            send(buff);
        }
    }
    else if(strcmp(cmd, "humidity?") == 0)
    {
        DHT11_Data d = DHT11_Read();
        if(!d.ok) send("DHT FAIL\r\n");
        else {
            char buff[40];
            sprintf(buff, "Humidity: %d%%\r\n", d.humidity);
            send(buff);
        }
    }
    else if(strcmp(cmd, "distance?") == 0)
    {
        float dist = Ultrasonic_Read();
        char buff[40];
        sprintf(buff, "Distance: %.1f cm\r\n", dist);
        send(buff);
    }
    else if(strcmp(cmd, "led on") == 0)
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 999);
        send("LED ON\r\n");
    }
    else if(strcmp(cmd, "led off") == 0)
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
        send("LED OFF\r\n");
    }
    else if(strncmp(cmd, "led brightness ", 15) == 0)
    {
        int val = atoi(&cmd[15]);
        if(val<0 || val>100) send("Invalid\r\n");
        else {
            int pwm = (val * 999) / 100;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pwm);
            char buff[40];
            sprintf(buff, "Brightness: %d%%\r\n", val);
            send(buff);
        }
    }
    else send("Wrong Command\r\n");
}
