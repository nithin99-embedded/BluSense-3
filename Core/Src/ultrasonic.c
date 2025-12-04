#include "ultrasonic.h"

extern TIM_HandleTypeDef htim2;

static GPIO_TypeDef *TRIG_PORT;
static uint16_t TRIG_PIN;

static uint32_t ic_val1 = 0;
static uint32_t ic_val2 = 0;
static uint8_t first_captured = 0;
static float distance = 0;

void Ultrasonic_Init(GPIO_TypeDef *trigPort, uint16_t trigPin)
{
    TRIG_PORT = trigPort;
    TRIG_PIN = trigPin;
    HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
}

float Ultrasonic_Read(void)
{
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
    delay_us(10);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

    HAL_Delay(5);

    return distance;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2)
    {
        if(first_captured == 0)
        {
            ic_val1 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
            first_captured = 1;
            __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_FALLING);
        }
        else
        {
            ic_val2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

            uint32_t diff = (ic_val2 > ic_val1) ?
                            (ic_val2 - ic_val1) :
                            ((0xFFFFFFFF - ic_val1) + ic_val2);

            distance = diff * 0.0343f / 2.0f;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_RISING);
            first_captured = 0;
        }
    }
}
