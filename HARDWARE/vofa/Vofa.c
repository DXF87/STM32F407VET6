#include "vofa.h"
#include <stdint.h>

static void SendByte_Blocking(USART_TypeDef *USARTx, uint8_t byte) {
    while (!(USARTx->SR & USART_SR_TXE)) {}
    USARTx->DR = byte;
}

static void SendFloat(VOFA_Handle *handle, float value) {
    uint8_t *bytes;
    int i;
    
    bytes = (uint8_t *)&value;
    
    for (i = 0; i < 4; i++) {
        SendByte_Blocking(handle->USARTx, bytes[i]);
    }
}

void VOFA_Init(VOFA_Handle *handle, USART_TypeDef *USARTx) {
    handle->USARTx = USARTx;
}


void VOFA_SendFloats(VOFA_Handle *handle, float *data, uint8_t num) {
    const uint8_t tail[] = {VOFA_TAIL};  
    int i;
    int j;
    
    for (i = 0; i < num; i++) {
        SendFloat(handle, data[i]);
    }
    
    for (j = 0; j < 4; j++) {
        SendByte_Blocking(handle->USARTx, tail[j]);
    }
}

void USART3_Init(uint32_t baudrate) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
		USART_InitTypeDef USART_InitStruct = {0};
//		NVIC_InitTypeDef NVIC_InitStruct = {0};  
		
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9; // TX=PD8, RX=PD9
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;                
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;           
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;              
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;                
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_USART3);  
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_USART3);  

    USART_InitStruct.USART_BaudRate = baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART3, &USART_InitStruct);

//    NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;           // USART3????
//    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 4;   // ?????(??????)
//    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;          // ????
//    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;             // ??????
//    NVIC_Init(&NVIC_InitStruct);

//    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);  // ??????

    USART_Cmd(USART3, ENABLE);
}
