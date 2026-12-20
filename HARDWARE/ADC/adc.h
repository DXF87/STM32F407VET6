#ifndef ADC_H
#define ADC_H


#define ADC_sise  5

extern __IO uint16_t ADC_ConvertedValue[ADC_sise];//全局变量//AD采样存放空间

void Adc_Init(void);
void Dma_Init(void);

#endif 

