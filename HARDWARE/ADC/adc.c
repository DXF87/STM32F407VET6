#include <stdint.h>        
#include "main.h"
#include "adc.h"

#define ADC1_DR_Address   ((uint32_t)&(ADC1->DR))
__IO uint16_t ADC_ConvertedValue[ADC_sise];//全局变量//AD采样存放空间

void  Adc_Init(void)
{    
  GPIO_InitTypeDef       GPIO_InitStructure;
	ADC_CommonInitTypeDef  ADC_CommonInitStructure;
	ADC_InitTypeDef        ADC_InitStructure;
	
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); 

	//PA1 --> ADC1_IN1  PA2 --> ADC1_IN2  PA3 --> ADC1_IN3  
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;
  GPIO_Init(GPIOA, &GPIO_InitStructure);
	//PC0 --> ADC1_IN10  PC1 --> ADC1_IN11
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
	
  ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
  ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
  ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_1;
  ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;
  ADC_CommonInit(&ADC_CommonInitStructure);

  ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
  ADC_InitStructure.ADC_ScanConvMode = ENABLE;         
  ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	
//使用外部触发
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	
//不使用的话那么这条语句也就失去了作用	
//	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T2_TRGO;
  ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
//需要配置的数据通道
	ADC_InitStructure.ADC_NbrOfConversion = ADC_sise;
  ADC_Init(ADC1, &ADC_InitStructure);
 
  ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_3Cycles);		    
  ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 2, ADC_SampleTime_3Cycles);
  ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 3, ADC_SampleTime_3Cycles);
  ADC_RegularChannelConfig(ADC1, ADC_Channel_10, 4, ADC_SampleTime_3Cycles);
  ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 5, ADC_SampleTime_3Cycles);
		
	ADC_EOCOnEachRegularChannelCmd(ADC1, ENABLE);

	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);
  ADC_DMACmd(ADC1, ENABLE);
	ADC_Cmd(ADC1, ENABLE);	
	
}				  
   


void Dma_Init(void)
{
    DMA_InitTypeDef DMA_InitStructure;
	
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE); 
	
    DMA_InitStructure.DMA_Channel = DMA_Channel_0; // DMA通道配置
    DMA_InitStructure.DMA_PeripheralBaseAddr = ADC1_DR_Address;	// 外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)ADC_ConvertedValue;//内存地址，即数据地址 
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;	 // 数据传输方向
    DMA_InitStructure.DMA_BufferSize = ADC_sise;	 // 传输数据数量
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;  // 外设地址是否自增
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;   // 内存地址是否自增
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;   // 外设数据字节
		DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;	  // 内存数据字节
		DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;   // 是否启动循环模式
		DMA_InitStructure.DMA_Priority = DMA_Priority_High;   // DMA传输优先级
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;  
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;  
		DMA_Init(DMA2_Stream0, &DMA_InitStructure);
	
		// 启用DMA流
		DMA_Cmd(DMA2_Stream0, ENABLE);
}
