#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f1xx_hal.h"

// 引脚定义：PB14-SCL, PB15-SDA
#define MPU_PORT          GPIOB
#define MPU_SCL_PIN       GPIO_PIN_14
#define MPU_SDA_PIN       GPIO_PIN_15

// MPU6050 寄存器
#define MPU_ADDR          0xD0
#define MPU_PWR_MGMT_1    0x6B
#define MPU_GYRO_CONFIG   0x1B
#define MPU_GYRO_ZOUT_H   0x47

// 函数声明 - 完美匹配你的 main.c 调用
void  MPU_Init(void);
void  MPU_Calibrate(uint16_t samples);
void  MPU6050_UpdateYaw(void);   // 计算积分
float MPU6050_GetYaw(void);      // 获取当前角度
float MPU6050_GetGyroZ(void);    // 获取当前角速度
void  MPU6050_ResetYaw(void);    // 重置角度

#endif
