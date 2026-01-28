#include "track.h"
#include "stm32f1xx_hal.h" 

#define IR1 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_8) 
#define IR2 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) 
#define IR3 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9)
#define IR4 HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8)
/* 0001 → 左偏 
0011 → 小左 
0110 → 正中 
1100 → 小右
1000 → 右偏 */
TrackState_t Track_GetState(uint8_t s1, uint8_t s2, uint8_t s3, uint8_t s4)
{ 
	/* 左直角：只有最右没有线 */ 
	
	
	/* 左直角：只有最左有线 */ 
	if (s1 && s2 && s3 && !s4)
    return TRACK_LEFT_90;  

	/* 右直角：只有最右有线 */
	if (!s1 && s2 && s3 && s4)
    return TRACK_RIGHT_90; 

	return TRACK_NORMAL; 
} 
float Track_GetError() 
{ 
	int s1 = (IR1 == GPIO_PIN_RESET); 
	int s2 = (IR2 == GPIO_PIN_RESET); 
	int s3 = (IR3 == GPIO_PIN_RESET); 
	int s4 = (IR4 == GPIO_PIN_RESET); 
	static float last_error =0.0f; 
	int sum = s1 + s2 + s3 + s4; 
	if (sum == 0){ 
		return last_error *1.5f; 
	} 
	float error = (-10.0f * s1) + (-5.0f * s2) + ( 5.0f * s3) + ( 10.0f * s4); 
	error /= sum; 
	last_error = error; 
	return error; 
}
