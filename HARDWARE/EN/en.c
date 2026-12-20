#include "main.h"
#include "en.h"

//继电保护使能脚初始化
void SW_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
}

//mos驱动芯片使能
void QD_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 |GPIO_Pin_3 ;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
}

//启动界面
void qidong_view(void)
{
	LCD_Clear(); 
	LCD_DisplayText(30,40,"Please--choice");
	LCD_DisplayText(100,100,"Start!!");
	LCD_DisplayText(40,160,"LONG GUO YANG");
}


void canshu_view(void)//启动界面
{
	LCD_Clear(); 
	LCD_DisplayText(10,10,"A_V:");
	LCD_DisplayText(150,10,"V");
	
	LCD_DisplayText(10,40,"B_V:");
	LCD_DisplayText(150,40,"V");
	
	LCD_DisplayText(10,70,"C_V:");
	LCD_DisplayText(150,70,"V");
		
	LCD_DisplayText(10,100,"A_I:");
	LCD_DisplayText(150,100,"A");
	
	LCD_DisplayText(10,130,"C_I:");
	LCD_DisplayText(150,130,"A");
	
	LCD_DisplayText(10,160,"freq:");
	LCD_DisplayText(150,160,"HZ");	
}
