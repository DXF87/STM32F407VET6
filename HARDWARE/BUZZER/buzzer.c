#include "main.h"
#include "buzzer.h"                 

void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_AHB1PeriphClockCmd(BUZZER_GPIO_CLK, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;  
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; 
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; 
    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

void Buzzer_On(void)
{
    GPIO_SetBits(BUZZER_GPIO_PORT, BUZZER_PIN); 
}

void Buzzer_Off(void)
{
    GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_PIN); 
}

void Buzzer(void)
{
	int i;
	for(i=0;i<=100;i++)
	{
	Buzzer_On();   
	delay_us(800);
	Buzzer_Off();  
	delay_us(800);
	}
}
