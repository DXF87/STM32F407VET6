#ifndef __MEASURE_H
#define __MEASURE_H



typedef struct _AC_RMS  //定义有效值结构体
{
	float V_DC;   //母线直流电压
	float A_rms;   //A相电压有效值  
	float B_rms;   //B相电压有效值  
	float C_rms;   //C相电压有效值  
	float A_I;	 //A相电流有效值
	float	C_I;	//C相电流有效值
	float ab;	 //ab线电压
	float	bc;	//bc线电压
	
}rms_type;

extern rms_type AC_rms;


void calculate_rms(void);
float ab_line_voltage(void);	//ab线电压
float bc_line_voltage(void);	//bc线电压 
float A_voltage(void);	//A相电压
float C_voltage(void);	//C相电压
float A_current(void);	//A相电感电流
float C_current(void);	//C相电感电流
float DC_voltage(void);	//直流母线电压


float measure_rms(u8 x , u8 i);//均方根算法,x代表行数,i代表我们采样的点数


#endif
