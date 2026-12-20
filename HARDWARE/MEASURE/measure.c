#include "main.h"
#include "measure.h"
#include "math.h"

#define SAMPLE_LEN 400    //采样的点数，经计算得知

/*
ADC1 CH1 PA1 采集交流电压输入
ADC1 CH2 PA2 采集交流电流输入
*/

extern __IO uint16_t ADC_ConvertedValue[ADC_sise];

rms_type AC_rms={0,0,0,0,0,0,0,0};//存放rms_type中的AC有效值
float AC_sample_mat[8][SAMPLE_LEN]={0};//用来暂时保存各点采样值并最终将结果送入有效值中

void calculate_rms(void) //计算采样函数
{
	static u32 count=0;
	u32 temp=count %SAMPLE_LEN;
	count++;
	AC_sample_mat[6][temp]= ab_line_voltage();	//ab线电压
	AC_sample_mat[7][temp]= bc_line_voltage();	//bc线电压	
	AC_sample_mat[0][temp]= A_voltage(); //A相电压计算
	AC_sample_mat[1][temp]= C_voltage(); //C相电压计算
	AC_sample_mat[2][temp]= A_current(); //A相电流计算
	AC_sample_mat[3][temp]= C_current(); //C相电流计算	
	AC_sample_mat[4][temp]= DC_voltage();	//直流母线电压计算
	AC_sample_mat[5][temp]= -A_voltage() -C_voltage();	//B相电压计算
	if(temp == SAMPLE_LEN-1)//如果检测到检测周期内的最后一个采样点
	{
		count=0;
		
		arm_rms_f32(AC_sample_mat[0], SAMPLE_LEN, &AC_rms.A_rms);	//A相电压 真实值
		arm_rms_f32(AC_sample_mat[5], SAMPLE_LEN, &AC_rms.B_rms);	//B相电压 真实值		
		arm_rms_f32(AC_sample_mat[1], SAMPLE_LEN, &AC_rms.C_rms);	//C相电压 真实值
		arm_rms_f32(AC_sample_mat[2], SAMPLE_LEN, &AC_rms.A_I);	//A相电流	
		arm_rms_f32(AC_sample_mat[3], SAMPLE_LEN, &AC_rms.C_I);	//C相电流 
		arm_rms_f32(AC_sample_mat[6], SAMPLE_LEN, &AC_rms.ab);	//ab线电压
		arm_rms_f32(AC_sample_mat[7], SAMPLE_LEN, &AC_rms.bc);	//bc线电压
		
//		arm_mean_f32(AC_sample_mat[6], SAMPLE_LEN, &AC_rms.ab);	
//		arm_mean_f32(AC_sample_mat[7], SAMPLE_LEN, &AC_rms.bc);
//		arm_mean_f32(AC_sample_mat[2], SAMPLE_LEN, &AC_rms.A_I);	
//		arm_mean_f32(AC_sample_mat[3], SAMPLE_LEN, &AC_rms.C_I);
//		arm_mean_f32(AC_sample_mat[4], SAMPLE_LEN, &AC_rms.V_DC);	//AD值

		//保护判断
//		if( (AC_rms.A_rms >= 25.0f) || 
//				(AC_rms.B_rms >= 25.0f) || 
//				(AC_rms.C_rms >= 25.0f) ) 
//		{
//				protect_status = 1;
//		}
//		else if( (AC_rms.A_I >= 2.5f) || 
//						 (AC_rms.C_I >= 2.5f) ) 
//		{
//				protect_status = 1;
//		}
//		else 
//		{
//				protect_status = 0;
//		}

	}
}

//ab线电压	(AD值)
float ab_line_voltage(void)
{
	float32_t ab_v=0;
	ab_v = ADC_ConvertedValue[0];
	return ab_v - ab_voltage_vref;
//	return ab_v;
}


//cb线电压 (AD值)
float bc_line_voltage(void)
{
	float32_t bc_v=0;
	bc_v = ADC_ConvertedValue[1];
	return -(bc_v - bc_voltage_vref);
//	return bc_v;
}

//A相电压 (真实值)
float A_voltage(void)
{
	float32_t Uab=0,Ubc=0;
	float32_t A=0;
	
	Uab = ab_line_voltage() /4095.0f *3.3f * ab_voltage_ratio;	//ab线电压
	Ubc	=	bc_line_voltage() /4095.0f *3.3f * bc_voltage_ratio;	//bc线电压 
	A = (2.0f * Uab + Ubc) * 0.33333f;
	return A;
}

//C相电压 (真实值)
float C_voltage(void)
{
	float32_t Uab=0,Ubc=0;
	float32_t C=0;
	
	Uab = ab_line_voltage() /4095.0f *3.3f * ab_voltage_ratio;	//ab线电压
	Ubc	=	bc_line_voltage() /4095.0f *3.3f * bc_voltage_ratio;	//bc线电压 
	C = ((-Uab) - 2.0f * Ubc) * 0.33333f;	
	return C;
}

//A相电感电流	(真实值)
float A_current(void)
{
	float32_t I_A=0;
	I_A = (ADC_ConvertedValue[2] - A_current_vref)/4095.0f *3.3f * A_current_ratio;
//	I_A = (ADC_ConvertedValue[2] - A_current_vref)/4095.0f *3.3f;
//	I_A = ADC_ConvertedValue[2];
	return I_A;
}

//C相电感电流 (真实值)
float C_current(void)
{
	float32_t I_C=0;
	I_C = (ADC_ConvertedValue[3] - C_current_vref)/4095.0f * 3.3f * C_current_ratio;
//	I_C = (ADC_ConvertedValue[3] - C_current_vref)/4095.0f * 3.3f;
//	I_C = ADC_ConvertedValue[3];
	return I_C;
}




//直流母线电压
float DC_voltage(void)
{
	u16 V_DC=0;
	V_DC = ADC_ConvertedValue[4];
	return V_DC;
}


//	均方根算法
//	x=0:求电压均方根 x=1:求电流均方根
float measure_rms(u8 x , u8 i)//均方根算法
{
	float sum=0,result;
  int j;
  for(j=0;j<i;j++)
	{
		sum+=(AC_sample_mat[x][j]*AC_sample_mat[x][j]);
	}
	sum=sum/i;
	result=sqrt(sum);
	return result;
}

