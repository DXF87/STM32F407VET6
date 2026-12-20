#include "main.h"
#include "inverter.h"

//正弦波数组
float phase_A[POINTS];
float phase_B[POINTS];
float phase_C[POINTS];

//正弦波数组(归一化)
float phase_A_Limit[POINTS];
float phase_B_Limit[POINTS];
float phase_C_Limit[POINTS];

//马鞍波数组
float new_phase_A[POINTS];
float new_phase_B[POINTS];
float new_phase_C[POINTS];

float finally_phase_A;
float finally_phase_B;
float finally_phase_C;

////三相正弦波生成 (1.0f -- -1.0f)
//void Generate_SPWM_Arrays(void)
//{
//    int i;
//    float32_t value;
//    const float base_factor = 2.0f * PI / POINTS;
//    float base_angle;  
//    const float phase_B_offset = 2.0f * PI / 3.0f; 
//    const float phase_C_offset = 4.0f * PI / 3.0f;
//		
//    for(i = 0; i < POINTS; i++)
//    {
//        base_angle = base_factor * i;
//        
//        // A相正弦波 0°
//				value = arm_sin_f32(base_angle);
//        phase_A[i] = value;
//        
//        // B相正弦波 120°
//        value = arm_sin_f32(base_angle + phase_B_offset);
//        phase_B[i] = value;
//        
//        // C相正弦波 240°
//        value = arm_sin_f32(base_angle + phase_C_offset);
//        phase_C[i] = value;
//    }
//}

//三相正弦相位闭环生成 归一化
void Sine_wave_generation(float A_phase, float B_phase, float C_phase)
{
    finally_phase_A = (A_phase + 1.0f) * 0.5f;         
    finally_phase_B = (B_phase + 1.0f) * 0.5f; 
    finally_phase_C = (C_phase + 1.0f) * 0.5f; 
}

//三相马鞍波闭环生成 归一化
void Wave_output(float A_phase, float B_phase, float C_phase)
{
				float offset_factor;

        //计算当前相位点的最大值和最小值
        float max_val = A_phase;
        float min_val = A_phase;
        
        if(B_phase > max_val) max_val = B_phase;
        if(C_phase > max_val) max_val = C_phase;
        
        if(B_phase < min_val) min_val = B_phase;
        if(C_phase < min_val) min_val = C_phase;
        
        offset_factor = 1.0f - max_val - min_val;
        
        a_duty = A_phase + offset_factor * 0.5f;
        b_duty = B_phase + offset_factor * 0.5f;
        c_duty = C_phase + offset_factor * 0.5f;
}


//三相正弦波生成 归一化
void Generate_SPWM_Limit(void)
{
    int i;
    float32_t value;
    const float base_factor = 2.0f * PI / POINTS;
    float base_angle;  
    const float phase_B_offset = 4.0f * PI / 3.0f;	//B滞后A 120°
    const float phase_C_offset = 2.0f * PI / 3.0f;	//C超前A 120°
	
	
    for(i = 0; i < POINTS; i++)
    {
        base_angle = base_factor * i;
        
        value = arm_sin_f32(base_angle);
        phase_A_Limit[i] = (value + 1.0f) * 0.5f; 
        
        value = arm_sin_f32(base_angle + phase_B_offset);
        phase_B_Limit[i] = (value + 1.0f) * 0.5f; 
        
        value = arm_sin_f32(base_angle + phase_C_offset);
        phase_C_Limit[i] = (value + 1.0f) * 0.5f; 
    }
}

//马鞍波计算  (正弦波未归一化)
//void ProcessSPWMArrays(void)
//{
//		int i;
//		float offset_factor;
//    for(i = 0; i < POINTS; i++)
//    {
//        // 获取当前相位点的三相值
//        float a_val = phase_A[i];
//        float b_val = phase_B[i];
//        float c_val = phase_C[i];
//        
//        // 1. 计算当前相位点的最大值和最小值
//        float max_val = a_val;
//        float min_val = a_val;
//        
//        if(b_val > max_val) max_val = b_val;
//        if(c_val > max_val) max_val = c_val;
//        
//        if(b_val < min_val) min_val = b_val;
//        if(c_val < min_val) min_val = c_val;
//        
//        offset_factor = 1.0f - max_val - min_val;
//        
//        new_phase_A[i] = (a_val + 1.0f) * 0.5f + offset_factor;
//        new_phase_B[i] = (b_val + 1.0f) * 0.5f + offset_factor;
//        new_phase_C[i] = (c_val + 1.0f) * 0.5f + offset_factor;
//    }
//}


//马鞍波计算(正弦波归一化)
void ProcessSPWMArrays(void)
{
		int i;
		float offset_factor;
    for(i = 0; i < POINTS; i++)
    {
        // 获取当前相位点的三相值
        float a_val = phase_A_Limit[i];
        float b_val = phase_B_Limit[i];
        float c_val = phase_C_Limit[i];
        
        // 1. 计算当前相位点的最大值和最小值
        float max_val = a_val;
        float min_val = a_val;
        
        if(b_val > max_val) max_val = b_val;
        if(c_val > max_val) max_val = c_val;
        
        if(b_val < min_val) min_val = b_val;
        if(c_val < min_val) min_val = c_val;
        
        offset_factor = 1.0f - max_val - min_val;
        
        new_phase_A[i] = a_val + offset_factor * 0.5f;
        new_phase_B[i] = b_val + offset_factor * 0.5f;
        new_phase_C[i] = c_val + offset_factor * 0.5f;
    }
}

void inverter_set_duty_3phase(uint32_t arr, float32_t duty_a, float32_t duty_b, float32_t duty_c) {
    
		set_pwm(TIM1, 1, (uint32_t)(arr * duty_a), 4100);  // A相
    set_pwm(TIM1, 2, (uint32_t)(arr * duty_b), 4100);  // B相
    set_pwm(TIM1, 3, (uint32_t)(arr * duty_c), 4100);  // C相
}



//void inverter_set_duty_single_polarity_type2(float32_t duty) {
//    if(duty > 0.0f){
//        set_pwm(TIM1,1, 4200 * duty, 4100);	
//        set_pwm(TIM1,2, 0, 0);
//    }
//    else{
//			set_pwm(TIM1,1,	0, 0);	
//			set_pwm(TIM1,2, -4200 * duty, 4100);	
//    }
//}

