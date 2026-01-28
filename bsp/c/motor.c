#include "motor.h" 
#include "tim.h" 
#include "gpio.h" 
#define LIMIT(x) ((x)>999?999:((x)<-999?-999:(x))) 
#define MIN_PWM 200
float LEFT_GAIN  = 1.0f;   // 左轮乘以的比例
float RIGHT_GAIN = 0.97f;  // 右轮稍慢，需要衰减
void Motor_Init(void) 
{ 
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); 
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2); 
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3); 
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4); 
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0); 
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,0); 
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0); 
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,0);
} 
void Motor_Set(int left_pwm, int right_pwm) 
{ 
	left_pwm = LIMIT(left_pwm); 
	right_pwm = LIMIT(right_pwm);

	// // 左电机 正转 // 
//	if(left_pwm > 0 && left_pwm < MIN_PWM) left_pwm = MIN_PWM;
//	if(left_pwm < 0 && left_pwm > -MIN_PWM) left_pwm = -MIN_PWM;
//	if(right_pwm > 0 && right_pwm < MIN_PWM) right_pwm = MIN_PWM;
//	if(right_pwm < 0 && right_pwm > -MIN_PWM) right_pwm = -MIN_PWM;
	if(left_pwm>=0){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, left_pwm*LEFT_GAIN); 
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2,0); 
	}else if(left_pwm<0){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2,-left_pwm*LEFT_GAIN); 
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1,0);
	}
	if(right_pwm>=0){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, right_pwm*RIGHT_GAIN); 
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3,0);
	}else if(right_pwm<0){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3,-right_pwm*RIGHT_GAIN); 
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4,0);
		
	} 
}