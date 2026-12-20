#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"

extern float Finally_M;
extern float V_ref;
extern float I_ref;
extern float avg;


//extern float ac_v_avg;
//extern float ac_i_avg;


void Inverter_SPWM_Init(uint32_t pfreq,uint16_t psc);
void Base_Iint(uint32_t arr, uint16_t psc);
void TIM2_Init(uint16_t arr, uint16_t psc);
void TIM3_Init(uint16_t arr, uint16_t psc);
void set_pwm(TIM_TypeDef* TIMx,u8 chx,u16 prec,u16 up);

#endif


