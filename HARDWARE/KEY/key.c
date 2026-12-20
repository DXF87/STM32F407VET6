#include "stm32f4xx.h"          
#include "main.h"
#include "key.h"                 
u8 KeyNum;		

void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(KEY1_GPIO_CLK | KEY2_GPIO_CLK | KEY3_GPIO_CLK | KEY4_GPIO_CLK | KEY5_GPIO_CLK | KEY6_GPIO_CLK,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Pin = KEY1_PIN | KEY2_PIN | KEY3_PIN | KEY4_PIN | KEY5_PIN | KEY6_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(KEY4_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(KEY5_GPIO_PORT, &GPIO_InitStructure);
	GPIO_Init(KEY6_GPIO_PORT, &GPIO_InitStructure);
}

void Key_GetNum(void)
{
	//°´¼üÒ»Òý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 1;												
	}
	//°´¼ü¶þÒý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY2_GPIO_PORT, KEY2_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY2_GPIO_PORT, KEY2_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 2;												
	}
	
	//°´¼üÈýÒý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY3_GPIO_PORT, KEY3_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY3_GPIO_PORT, KEY3_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 3;												
	}	
	
	//°´¼üËÄÒý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY4_GPIO_PORT, KEY4_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY4_GPIO_PORT, KEY4_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 4;												
	}
	
	//°´¼üÎåÒý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY5_GPIO_PORT, KEY5_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY5_GPIO_PORT, KEY5_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 5;												
	}	
	
	//°´¼üÁùÒý½Å×´Ì¬ÅÐ¶Ï
	if (GPIO_ReadInputDataBit(KEY6_GPIO_PORT, KEY6_PIN) == 0)			
	{
		delay_ms(20);											
		while (GPIO_ReadInputDataBit(KEY6_GPIO_PORT, KEY6_PIN) == 0);	
		delay_ms(20);											
		KeyNum = 6;												
	}	

}
