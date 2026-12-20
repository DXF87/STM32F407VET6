#ifndef __BUZZER_H
#define __BUZZER_H

#define BUZZER_PIN GPIO_Pin_4
#define BUZZER_GPIO_PORT GPIOE              
#define BUZZER_GPIO_CLK RCC_AHB1Periph_GPIOE

void Buzzer_Init(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer(void);

#endif
