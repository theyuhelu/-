#include "pid.h" 

void PID_Init(PID_t *pid, float kp, float ki, float kd, float out_max) 
{ 
	pid->kp = kp; 
	pid->ki = ki; 
	pid->kd = kd; 
	pid->out_max = out_max; 
	pid->error = 0; 
	pid->last_error = 0; 
	pid->integral = 0; 
} 
float PID_Calc(PID_t *pid, float error) 
{ 
	pid->error = error; 
	pid->integral += error; 
	float derivative = error - pid->last_error; 
	float out = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative; 
	if (out > pid->out_max) out = pid->out_max; 
	if (out < -pid->out_max) out = -pid->out_max; 
	pid->last_error = error; return out; 
} 
void PID_Reset(PID_t *pid) 
{ 
	pid->integral = 0; 
	pid->last_error = 0; 
}