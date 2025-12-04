#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include "stm32f1xx_hal.h"

void CMD_Init(UART_HandleTypeDef *huart);
void CMD_Process(char *cmd);

#endif
