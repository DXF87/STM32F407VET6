#include "main.h"
#include "member.h"

int LCD_state=0;

float32_t value_A;	// A相的相位
//float32_t value_B;
float32_t value_C;	// C相的相位
const float base_factor = 2.0f * PI / POINTS;
float base_angle;  
//const float phase_B_offset = 4.0f * PI / 3.0f;	//B滞后A 120°
const float phase_C_offset = 2.0f * PI / 3.0f;	//C超前A 120°
	
float B_loop_phase;	//B相闭环相位
float P_A_loop = 5.0f;		//A相闭环比例项
float P_C_loop = 5.0f;		//C相闭环比例项
float a_duty;		//A相占空比
float b_duty;		//B相占空比
float c_duty;		//C相占空比
float V_DC_feedback = 54.0f * 1.333333f;;	//直流母线电压补偿
float A_QPR_ref;	//	A相QPR电压环参考信号
float C_QPR_ref;	//	C相QPR电压环参考信号
float A_current_real;	//	A相电感电流
float C_current_real;	//	C相电感电流
float error_A;		//A相误差
float error_C;		//C相误差
float A_QPR_output;		//A相QPR输出
float C_QPR_output;		//C相QPR输出
float A_loop_output;		//A相闭环输出
float C_loop_output;		//C相闭环输出
					
volatile uint8_t base_freq = 50;
volatile float increase_factor;         // 每次中断的角度增量
const uint16_t F_INT = 20000; // 开关20KHz
volatile int update_freq_state=0;

void SetFrequency(uint8_t freq) {
    if (freq < 20) freq = 20;
    if (freq > 100) freq = 100;
    base_freq = freq;
    increase_factor = (2 * PI * base_freq) / F_INT; // 更新角度增量
}

void IncFrequency(void) {
    if (base_freq < 100) {
				base_freq++;
        increase_factor = (2 * PI * base_freq) / F_INT;
    }
}

void DecFrequency(void) {
    if (base_freq > 20) {
				base_freq--;
        increase_factor = (2 * PI * base_freq) / F_INT;
    }
}
