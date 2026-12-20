#include "stm32f4xx.h"
#include "dac.h"

void DAC_Config(void) {
    GPIO_InitTypeDef GPIO_InitStruct;
    DAC_InitTypeDef DAC_InitStruct;
    
    // 1. ????
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);
    
    // 2. ??PA4?????
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AN;    // ????
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 3. DAC??1??
    DAC_InitStruct.DAC_Trigger = DAC_Trigger_None;          // ????
    DAC_InitStruct.DAC_WaveGeneration = DAC_WaveGeneration_None; // ??????
    DAC_InitStruct.DAC_OutputBuffer = DAC_OutputBuffer_Enable;   // ??????
    DAC_Init(DAC_Channel_1, &DAC_InitStruct);
    
    // 4. ??DAC??1
    DAC_Cmd(DAC_Channel_1, ENABLE);
}
