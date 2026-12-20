#ifndef __PR_H
#define __PR_H
#include "sys.h"

// PR控制器结构体
typedef struct {
    // ??
    float w0, wc;                   // ??????
    float kr, kp;                   // ???????
    float ts;                       // ????(s)
    float hLimit, lLimit;           // ????
    
    // ??????
    float temp;                     // ???????
    float A1, A2, B0, B1, B2;      // ?????
    
    // ????
    float error_1, error_2;         // ?????
    float vo, vo_1, vo_2;           // ????????
} QPR;

void QPR_Init(QPR *this, float32_t w0, float32_t wc, float32_t kr, float32_t kp, float32_t hLimit, float32_t lLimit, float32_t ts);
float QPR_Bilinear(QPR *this, float32_t error);
void QPR_up(QPR *this, float kp, float kr, float w0, float wc, float ts , float hLimit, float lLimit);


#endif


