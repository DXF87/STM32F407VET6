#include "main.h"
#include "pr.h"

void QPR_Init(QPR *this, float kp, float kr, 
									float w0, float wc, float ts , 
									float hLimit, float lLimit) {
								
    this->w0 = w0;
    this->wc = wc;
    this->kr = kr;
    this->kp = kp;
    this->ts = ts;
    this->hLimit = hLimit;
    this->lLimit = lLimit;

    this->temp = 4.0f / (ts * ts) + 4.0f * wc / ts + w0 * w0;
    
    this->B0 = (4.0f * kp / (ts * ts) + 4.0f * wc * (kp + kr) / ts + kp * w0 * w0) / this->temp;
    this->B1 = (-8.0f * kp / (ts * ts) + 2.0f * kp * w0 * w0) / this->temp;
    this->B2 = (4.0f * kp / (ts * ts) - 4.0f * wc * (kp + kr) / ts + kp * w0 * w0) / this->temp;
    this->A1 = (-8.0f / (ts * ts) + 2.0f * w0 * w0) / this->temp;
    this->A2 = (4.0f / (ts * ts) - 4.0f * wc / ts + w0 * w0) / this->temp;

    this->vo = 0.0f;
    this->vo_1 = 0.0f;
    this->vo_2 = 0.0f;
    this->error_1 = 0.0f;
    this->error_2 = 0.0f;
}

float QPR_Bilinear(QPR *this, float error) {
    this->vo = -this->A1 * this->vo_1 
               - this->A2 * this->vo_2 
               + this->B0 * error 
               + this->B1 * this->error_1 
               + this->B2 * this->error_2;
    
    if(this->vo > this->hLimit)
        this->vo = this->hLimit;
    else if(this->vo < this->lLimit)
        this->vo = this->lLimit;
    
    this->vo_2 = this->vo_1;
    this->vo_1 = this->vo;
    
    this->error_2 = this->error_1;
    this->error_1 = error;
    
    return this->vo;
}



void QPR_up(QPR *this, float kp, float kr, 
									float w0, float wc, float ts , 
									float hLimit, float lLimit) {
								
    this->w0 = w0;

    this->temp = 4.0f / (ts * ts) + 4.0f * wc / ts + w0 * w0;
    
    this->B0 = (4.0f * kp / (ts * ts) + 4.0f * wc * (kp + kr) / ts + kp * w0 * w0) / this->temp;
    this->B1 = (-8.0f * kp / (ts * ts) + 2.0f * kp * w0 * w0) / this->temp;
    this->B2 = (4.0f * kp / (ts * ts) - 4.0f * wc * (kp + kr) / ts + kp * w0 * w0) / this->temp;
    this->A1 = (-8.0f / (ts * ts) + 2.0f * w0 * w0) / this->temp;
    this->A2 = (4.0f / (ts * ts) - 4.0f * wc / ts + w0 * w0) / this->temp;
}

