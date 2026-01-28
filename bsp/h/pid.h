#ifndef __PID_H 
#define __PID_H 
typedef struct 
{ float kp; 
	float ki; 
	float kd; 
	float error; 
	float last_error; 
	float integral; 
	float out_max; 
} PID_t;
void PID_Init(PID_t *pid, float kp, float ki, float kd, float out_max); 

float PID_Calc(PID_t *pid, float error); 
void PID_Reset(PID_t *pid); 
#endif
