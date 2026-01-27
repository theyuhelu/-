#include "moto.h"

/**************************
控制正反转
********************************/

void moto(int mode)
{
	if(mode==1){
		HAL_GPIO_WritePin(GPIOB,GPIO_Pin_0,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_RESET);	
	}
	if(mode==0){
		HAL_GPIO_WritePin(GPIOB,GPIO_Pin_0,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_1,GPIO_PIN_SET);
	}
}

