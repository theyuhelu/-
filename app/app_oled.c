#include "app_oled.h"
#include "oled.h"
#include <stdio.h>
#include <string.h>

void OLED_ShowYaw(float yaw){
	char a[20];
	
	sprintf(a,"Yaw = %7.2f",yaw);
	
	OLED_ShowString(0,0,a);
	
}