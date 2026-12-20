#ifndef __MEMBER_H
#define __MEMBER_H


extern float32_t value_A;
//extern float32_t value_B;
extern float32_t value_C;
extern const float base_factor;
extern float base_angle;  
//extern const float phase_B_offset;	//B滞后A 120°
extern const float phase_C_offset;	//C超前A 120°
	
extern float B_loop_phase;	//B相闭环相位
extern float P_A_loop;		//A相闭环比例项
extern float P_C_loop;		//C相闭环比例项
extern float a_duty;		//A相占空比
extern float b_duty;		//B相占空比
extern float c_duty;		//C相占空比
extern float V_DC_feedback;	//直流母线电压补偿
extern float A_QPR_ref;	//	A相QPR电压环参考信号
extern float C_QPR_ref;	//	C相QPR电压环参考信号
extern float A_current_real;	//	A相电感电流
extern float C_current_real;	//	C相电感电流
extern float error_A;		//A相误差
extern float error_C;		//C相误差
extern float A_QPR_output;		//A相QPR输出
extern float C_QPR_output;		//C相QPR输出
extern float A_loop_output;		//A相闭环输出
extern float C_loop_output;		//C相闭环输出
extern int LCD_state;
extern volatile uint8_t base_freq;
extern volatile float increase_factor;         // 每次中断的角度增量
extern const uint16_t F_INT; // 开关20KHz
extern volatile int update_freq_state;


void SetFrequency(uint8_t freq);
void IncFrequency(void);
void DecFrequency(void);

#endif
