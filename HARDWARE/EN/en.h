#ifndef __EN_H
#define __EN_H

#define PROTECT_PIN_PORT 		GPIOC
#define PROTECT_PIN 		GPIO_Pin_2

#define PROTECT_OFF()	 GPIO_ResetBits(PROTECT_PIN_PORT, PROTECT_PIN)
#define PROTECT_ON()  	GPIO_SetBits(PROTECT_PIN_PORT, PROTECT_PIN)

#define QD_1_PIN_PORT 		GPIOC
#define QD_1_PIN 		GPIO_Pin_3

#define QD_2_PIN_PORT 		GPIOC
#define QD_2_PIN 		GPIO_Pin_1

#define QD_1_OFF() 		GPIO_SetBits(QD_1_PIN_PORT, QD_1_PIN)
#define QD_1_ON()  		GPIO_ResetBits(QD_1_PIN_PORT, QD_1_PIN)

#define QD_2_OFF() 		GPIO_SetBits(QD_2_PIN_PORT, QD_2_PIN)
#define QD_2_ON()  		GPIO_ResetBits(QD_2_PIN_PORT, QD_2_PIN)


void SW_Init(void);
void QD_Init(void);

void qidong_view(void);
void canshu_view(void);


#endif
