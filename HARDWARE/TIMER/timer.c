#include "main.h"
#include "timer.h"

//spwm输出定时器  20KHZ
void Inverter_SPWM_Init(uint32_t arr, uint16_t psc)
{
    //初始化GPIO
    GPIO_InitTypeDef	GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;
    TIM_BDTRInitTypeDef TIM_BDTRInitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
		
		//PE9 -->TIM1_CH1		PE8 -->TIM1_CH1N
		//PE11 -->TIM1_CH2	PE10 -->TIM1_CH2N
		//PE13 -->TIM1_CH3	PE12 -->TIM1_CH3N
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8 | GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_13 | GPIO_Pin_12;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOE, &GPIO_InitStruct);

    //GPIO复用
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource9, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource8, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource11, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource10, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_TIM1);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource12, GPIO_AF_TIM1);

    //初始化定时器时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    //初始化时具单元
    TIM_DeInit(TIM1);

    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_CenterAligned3;
    TIM_TimeBaseInitStruct.TIM_Period = arr;
    TIM_TimeBaseInitStruct.TIM_Prescaler = psc;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStruct);

		//通道1初始化
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_OutputNState = TIM_OutputNState_Enable;
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_OCNPolarity = TIM_OCNPolarity_High;
    TIM_OCInitStruct.TIM_OCIdleState = TIM_OCIdleState_Reset;
    TIM_OCInitStruct.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
    TIM_OCInitStruct.TIM_Pulse = 0;
    TIM_OC1Init(TIM1, &TIM_OCInitStruct);
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

		//通道2初始化
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OC2Init(TIM1, &TIM_OCInitStruct);
    TIM_OC2PreloadConfig(TIM1, TIM_OCPreload_Enable);

		//通道3初始化
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OC3Init(TIM1, &TIM_OCInitStruct);
    TIM_OC3PreloadConfig(TIM1, TIM_OCPreload_Enable);


		//死区和刹车配置
    TIM_BDTRInitStruct.TIM_OSSIState = TIM_OSSIState_Enable;
    TIM_BDTRInitStruct.TIM_OSSRState = TIM_OSSRState_Enable;
    TIM_BDTRInitStruct.TIM_LOCKLevel = TIM_LOCKLevel_1;
    TIM_BDTRInitStruct.TIM_DeadTime = 42;		//42 0.5us死区
    TIM_BDTRInitStruct.TIM_BreakPolarity = TIM_BreakPolarity_High;
    TIM_BDTRInitStruct.TIM_Break = TIM_Break_Disable;
    TIM_BDTRInitStruct.TIM_AutomaticOutput = TIM_AutomaticOutput_Disable;
    TIM_BDTRConfig(TIM1, &TIM_BDTRInitStruct);

    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE); //允许定时器1更新中断

    NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_TIM10_IRQn; //TIM1更新中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //抢占优先级0
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0; //子优先级1
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    //使能自动重装载
    TIM_ARRPreloadConfig(TIM1, ENABLE);

    //开启定时器
    TIM_Cmd(TIM1, DISABLE);

    //主输出使能
    TIM_CtrlPWMOutputs(TIM1, DISABLE);
}

//基础题全部代码
void TIM1_UP_TIM10_IRQHandler(void)	{
	
					static uint32_t idx = 0; //三相电路开环数组索引
					float base_angle;
					float value_A;
					float value_C;
	    if(TIM_GetITStatus(TIM1, TIM_IT_Update) == SET) {
				  if ((TIM1->CR1 & TIM_CR1_DIR) == 0) {		
						
				//1.软件触发ADC转换
					ADC_SoftwareStartConv(ADC1); 
					
						if(update_freq_state == 1) {
						 QPR_up(&voltage_loop_A, 0.1f, 80.0f, 2.0f * PI * base_freq, 3.1415926f, 0.00005f, 100.0f, -100.0f);
						 QPR_up(&voltage_loop_C, 0.1f, 80.0f, 2.0f * PI * base_freq, 3.1415926f, 0.00005f, 100.0f, -100.0f);
						 update_freq_state = 0; 
						}
						
        // 2. 实时计算三相相位(核心:角度连续增加)
           base_angle = increase_factor * idx; // 当前角度(弧度)
					 if (base_angle >= 2 * PI) {
					 		idx = 0;        
				 			base_angle = 0;
				  	}						
           value_A = arm_sin_f32(base_angle);          // A相相位
           value_C = arm_sin_f32(base_angle + phase_C_offset); // C相相位		
						
				//3.直流母线电压回馈和A,C相电感电流计算(真实值)
//					V_DC_feedback = (DC_voltage() /4095 *3.3 * DC_V_ratio) * 1.3333f;	//母线电压回馈值
					A_current_real = A_current();	//A相电感电流(真实值)
					C_current_real = C_current();	//C相电感电流(真实值)
					
				//4.A相,C相QPR电压环参考信号计算					
					A_QPR_ref = value_A * target_voltage;	//A相QPR电压环参考信号
					C_QPR_ref =	value_C * target_voltage;	//C相QPR电压环参考信号 					
					
				//5.参考值与瞬时值误差
					error_A = A_QPR_ref - A_voltage();	//A相误差
					error_C = C_QPR_ref - C_voltage();	//C相误差
				
				//6.QPR计算
					A_QPR_output = QPR_Bilinear(&voltage_loop_A , error_A);
					C_QPR_output = QPR_Bilinear(&voltage_loop_C , error_C);
					
				//7.计算闭环输出相位
					A_loop_output = ((P_A_loop * (A_QPR_output - A_current_real)) + A_voltage()) / V_DC_feedback;	//A相闭环输出相位
					C_loop_output = ((P_C_loop * (C_QPR_output - C_current_real)) + C_voltage()) / V_DC_feedback;	//C相闭环输出相位
					B_loop_phase = - A_loop_output - C_loop_output;	//B相闭环输出相位
					
					Sine_wave_generation(A_loop_output, B_loop_phase, C_loop_output);	//闭环输出相位归一化
					
				//8.马鞍波计算
					Wave_output(finally_phase_A, finally_phase_B, finally_phase_C);
				//9.发送调制波
					inverter_set_duty_3phase(4200, a_duty, b_duty, c_duty);
					
					idx++;
			}
				TIM_ClearITPendingBit(TIM1, TIM_IT_Update); //清除中断标志位
    }
}



////开环代码
//void TIM1_UP_TIM10_IRQHandler(void)	{
//	
//					static uint16_t idx = 0; //三相电路开环数组索引
//					
//	    if(TIM_GetITStatus(TIM1, TIM_IT_Update) == SET) {
//				  if ((TIM1->CR1 & TIM_CR1_DIR) == 0) {		
//						LCD_state = 1;
//						
//					//软件触发ADC转换
//					ADC_SoftwareStartConv(ADC1); 
//			
//					a_duty = new_phase_A[idx];
//					b_duty = new_phase_B[idx];
//					c_duty = new_phase_C[idx];
//					
//					
//					inverter_set_duty_3phase(4200, a_duty, b_duty, c_duty);
//					
//					idx = (idx + 1) % POINTS; 	
//					
//					     
////					DAC_SetChannel1Data(DAC_Align_12b_R, (duty + 1.0f) * 4095 *0.5);
////					DAC_SetChannel1Data(DAC_Align_12b_R, ADC_ConvertedValue[1]);

//			}
//				TIM_ClearITPendingBit(TIM1, TIM_IT_Update); //清除中断标志位
//    }
//}





//ADC采样更新定时器
void TIM2_Init(uint16_t arr, uint16_t psc) {
    TIM_TimeBaseInitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    TIM_InitStruct.TIM_Period = arr;         
    TIM_InitStruct.TIM_Prescaler = psc;  
    TIM_InitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_InitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_InitStruct);
    
//	  TIM_SelectOutputTrigger(TIM2, TIM_TRGOSource_Update);
	
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    TIM_Cmd(TIM2, DISABLE);
}

void TIM2_IRQHandler(void) {

    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
      calculate_rms();	
		}
			TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
}

 /*选择通道函数*/
void set_pwm(TIM_TypeDef* TIMx, u8 chx, u16 prec, u16 up)
{
	//判断输入参数是否正确
	if(chx<1||chx>4)
		return;
	if(prec>up)
		prec=up;
	//根据输入的通道设置PWM占空比
	switch(chx)
	{
		case 1:TIM_SetCompare1(TIMx,prec);break;
		case 2:TIM_SetCompare2(TIMx,prec);break;     
		case 3:TIM_SetCompare3(TIMx,prec);break;
		case 4:TIM_SetCompare4(TIMx,prec);break;           
	}
}

