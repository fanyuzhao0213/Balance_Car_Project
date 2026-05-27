#include "bsp_key.h"

static uint8_t Key_Num = 0;

void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = KEY1_PIN | KEY2_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(KEY1_PORT, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin = KEY3_PIN | KEY4_PIN;
    HAL_GPIO_Init(KEY3_PORT, &GPIO_InitStruct);
}

uint8_t Key_GetState(void)
{
    if (HAL_GPIO_ReadPin(KEY1_PORT, KEY1_PIN) == GPIO_PIN_RESET) return 1;
    if (HAL_GPIO_ReadPin(KEY2_PORT, KEY2_PIN) == GPIO_PIN_RESET) return 2;
    if (HAL_GPIO_ReadPin(KEY3_PORT, KEY3_PIN) == GPIO_PIN_RESET) return 3;
    if (HAL_GPIO_ReadPin(KEY4_PORT, KEY4_PIN) == GPIO_PIN_RESET) return 4;
    return 0;
}

uint8_t Key_GetNum(void)
{
    uint8_t temp = Key_Num;
    Key_Num = 0;
    return temp;
}

void Key_Tick(void)
{
    static uint8_t count = 0;
    static uint8_t curr_state = 0, prev_state = 0;
    
    count++;
    if (count >= 20)
    {
        count = 0;
        prev_state = curr_state;
        curr_state = Key_GetState();
        
        if (curr_state == 0 && prev_state != 0)
        {
            Key_Num = prev_state;
        }
    }


}