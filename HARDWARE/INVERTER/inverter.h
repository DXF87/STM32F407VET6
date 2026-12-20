#ifndef __INVERTER_H
#define __INVERTER_H

#define POINTS 400 

extern float phase_A[POINTS];
extern float phase_B[POINTS];
extern float phase_C[POINTS];

extern float phase_A_Limit[POINTS];
extern float phase_B_Limit[POINTS];
extern float phase_C_Limit[POINTS];

extern float new_phase_A[POINTS];
extern float new_phase_B[POINTS];
extern float new_phase_C[POINTS];

extern float finally_phase_A;
extern float finally_phase_B;
extern float finally_phase_C;


void Sine_wave_generation(float A_phase, float B_phase, float C_phase);
void Wave_output(float A_phase, float B_phase, float C_phase);


void Generate_SPWM_Arrays(void);
void Generate_SPWM_Limit(void);
void ProcessSPWMArrays(void);

void inverter_set_duty_3phase(uint32_t arr, float32_t duty_a, float32_t duty_b, float32_t duty_c);


#endif


