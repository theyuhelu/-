#include "mpu6050.h"

static float GyroZ_Offset = 0;
static float Current_Yaw = 0;
static float Last_GyroZ = 0;
static uint32_t Last_Tick = 0;

// --- 模拟 I2C 底层驱动 (针对 PB14, PB15) ---
static void I2C_Delay(void) {
    for(volatile int i=0; i<30; i++); 
}

static void I2C_Start(void) {
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_SET);
    I2C_Delay();
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_RESET);
    I2C_Delay();
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_RESET);
}

static void I2C_Stop(void) {
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
    I2C_Delay();
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_SET);
    I2C_Delay();
}

static void I2C_SendByte(uint8_t byte) {
    for (int i = 0; i < 8; i++) {
        HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, (byte & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        byte <<= 1;
        I2C_Delay();
        HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
        I2C_Delay();
        HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_RESET);
    }
    // 应答位处理
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
    I2C_Delay();
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_RESET);
}

static uint8_t I2C_ReadByte(uint8_t ack) {
    uint8_t byte = 0;
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, GPIO_PIN_SET);
    for (int i = 0; i < 8; i++) {
        byte <<= 1;
        HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
        I2C_Delay();
        if(HAL_GPIO_ReadPin(MPU_PORT, MPU_SDA_PIN)) byte |= 0x01;
        HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_RESET);
        I2C_Delay();
    }
    HAL_GPIO_WritePin(MPU_PORT, MPU_SDA_PIN, (ack ? GPIO_PIN_RESET : GPIO_PIN_SET));
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_SET);
    I2C_Delay();
    HAL_GPIO_WritePin(MPU_PORT, MPU_SCL_PIN, GPIO_PIN_RESET);
    return byte;
}

// --- 应用层函数 ---

void MPU_Init(void) {
    // 唤醒 MPU6050
    I2C_Start();
    I2C_SendByte(MPU_ADDR);
    I2C_SendByte(MPU_PWR_MGMT_1);
    I2C_SendByte(0x00);
    I2C_Stop();
    HAL_Delay(50);
    // 设置量程 +/- 2000 deg/s
    I2C_Start();
    I2C_SendByte(MPU_ADDR);
    I2C_SendByte(MPU_GYRO_CONFIG);
    I2C_SendByte(0x18); 
    I2C_Stop();
    Last_Tick = HAL_GetTick();
}

int16_t MPU_ReadRawZ(void) {
    uint8_t h, l;
    I2C_Start();
    I2C_SendByte(MPU_ADDR);
    I2C_SendByte(MPU_GYRO_ZOUT_H);
    I2C_Start();
    I2C_SendByte(MPU_ADDR | 0x01);
    h = I2C_ReadByte(1);
    l = I2C_ReadByte(0);
    I2C_Stop();
    return (int16_t)((h << 8) | l);
}

void MPU_Calibrate(uint16_t samples) {
    long sum = 0;
    for(int i = 0; i < samples; i++) {
        sum += MPU_ReadRawZ();
        HAL_Delay(2);
    }
    GyroZ_Offset = (float)sum / (float)samples;
    Current_Yaw = 0;
}

// 等价替换获取角速度
float MPU6050_GetGyroZ(void) {
    float gz = (MPU_ReadRawZ() - GyroZ_Offset) / 16.4f;
    // 简单的死区滤波，防止静止漂移
    if(gz > -0.05f && gz < 0.05f) return 0;
    return gz; // 如果转向方向反了，去掉这里的负号
}

// 等价替换更新角度逻辑
void MPU6050_UpdateYaw(void) {
    uint32_t now = HAL_GetTick();
    float dt = (now - Last_Tick) / 1000.0f;
    float gz = MPU6050_GetGyroZ();
    
    // 梯形积分
    Current_Yaw += (gz + Last_GyroZ) * dt / 2.0f;
    
    Last_GyroZ = gz;
    Last_Tick = now;
}

float MPU6050_GetYaw(void) {
    return Current_Yaw;
}

void MPU6050_ResetYaw(void) {
    Current_Yaw = 0;
}
