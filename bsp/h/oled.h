#ifndef __OLED_H
#define __OLED_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* ===== OLED GPIO 定义（只改这里就能移植） ===== */
#define OLED_RST_PORT   GPIOB
#define OLED_RST_PIN    GPIO_PIN_4

#define OLED_DC_PORT    GPIOB
#define OLED_DC_PIN     GPIO_PIN_3

#define OLED_SCL_PORT   GPIOC
#define OLED_SCL_PIN    GPIO_PIN_14

#define OLED_SDA_PORT   GPIOB
#define OLED_SDA_PIN    GPIO_PIN_5

/* ===== GPIO 操作宏 ===== */
#define OLED_RST_Clr()  HAL_GPIO_WritePin(OLED_RST_PORT, OLED_RST_PIN, GPIO_PIN_RESET)
#define OLED_RST_Set()  HAL_GPIO_WritePin(OLED_RST_PORT, OLED_RST_PIN, GPIO_PIN_SET)

#define OLED_DC_Clr()   HAL_GPIO_WritePin(OLED_DC_PORT, OLED_DC_PIN, GPIO_PIN_RESET)
#define OLED_DC_Set()   HAL_GPIO_WritePin(OLED_DC_PORT, OLED_DC_PIN, GPIO_PIN_SET)

#define OLED_SCL_Clr()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_RESET)
#define OLED_SCL_Set()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_SET)

#define OLED_SDA_Clr()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_RESET)
#define OLED_SDA_Set()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_SET)

/* ===== OLED 控制宏 ===== */
#define OLED_CMD   0
#define OLED_DATA  1

/* ===== 显存 ===== */
extern uint8_t OLED_GRAM[128][8];

/* ===== API ===== */
void OLED_Init(void);
void OLED_Clear(void);
void OLED_Refresh(void);
void OLED_Display_On(void);
void OLED_Display_Off(void);

void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t);
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode);
void OLED_ShowNumber(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size);
void OLED_ShowString(uint8_t x, uint8_t y, const uint8_t *p);

#endif
