#ifndef __KEY_H
#define __KEY_H

#define KEY1_PIN 		GPIO_Pin_9
#define KEY1_GPIO_PORT 		GPIOG               
#define KEY1_GPIO_CLK 		RCC_AHB1Periph_GPIOG

#define KEY2_PIN 		GPIO_Pin_14
#define KEY2_GPIO_PORT 		GPIOG              
#define KEY2_GPIO_CLK 		RCC_AHB1Periph_GPIOG

#define KEY3_PIN 		GPIO_Pin_13
#define KEY3_GPIO_PORT 		GPIOG              
#define KEY3_GPIO_CLK 		RCC_AHB1Periph_GPIOG

#define KEY4_PIN 		GPIO_Pin_12
#define KEY4_GPIO_PORT 		GPIOG             
#define KEY4_GPIO_CLK 		RCC_AHB1Periph_GPIOG

#define KEY5_PIN 		GPIO_Pin_2
#define KEY5_GPIO_PORT 		GPIOE               
#define KEY5_GPIO_CLK 		RCC_AHB1Periph_GPIOE

#define KEY6_PIN 		GPIO_Pin_3
#define KEY6_GPIO_PORT 		GPIOE               
#define KEY6_GPIO_CLK 		RCC_AHB1Periph_GPIOE


extern uint8_t KeyNum;		



void Key_Init(void);
void Key_GetNum(void);
	

#endif
