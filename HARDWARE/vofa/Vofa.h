#ifndef __VOFA_H
#define __VOFA_H

#include "stm32f4xx.h"

// VOFA+?????(JustFloat??)
#define VOFA_TAIL 0x00, 0x00, 0x80, 0x7F

// VOFA?????
typedef struct {
    USART_TypeDef *USARTx;  // USART????
} VOFA_Handle;

// ????
void USART3_Init(uint32_t baudrate);
void VOFA_Init(VOFA_Handle *handle, USART_TypeDef *USARTx);
void VOFA_SendFloats(VOFA_Handle *handle, float *data, uint8_t num);

#endif
