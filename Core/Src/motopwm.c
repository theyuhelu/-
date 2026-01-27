#include "motopwm.h"
#include "main.h"
#include "tim.h"

TIM_HandleTypeDef htim4;
TIM_OC_InitTypeDef sConfigOC ={0};


void pwm_init_hal(uint16_t arr,uint16_t psc){
	GPIO_InitTypeDef GPIO_InitStruct ={0};
	
	
	__HAL_RCC_TIM4_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitStruct.Pin =GPIO_PIN_6;
	GPIO_InitStruct.Mode =GPIO_MODE_AF_PP;
	GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_HIGH;
	
	HAL_

}