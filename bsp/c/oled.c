#include "oled.h"
#include "oledfont.h"

uint8_t OLED_GRAM[128][8];

/* ===== 写一个字节 ===== */
static void OLED_WR_Byte(uint8_t dat, uint8_t cmd)
{
    uint8_t i;

    if (cmd)
        OLED_DC_Set();
    else
        OLED_DC_Clr();

    for (i = 0; i < 8; i++)
    {
        OLED_SCL_Clr();
        if (dat & 0x80)
            OLED_SDA_Set();
        else
            OLED_SDA_Clr();
        OLED_SCL_Set();
        dat <<= 1;
    }
    OLED_DC_Set();
}

/* ===== 刷新全屏 ===== */
void OLED_Refresh(void)
{
    uint8_t i, n;
    for (i = 0; i < 8; i++)
    {
        OLED_WR_Byte(0xB0 + i, OLED_CMD);
        OLED_WR_Byte(0x00, OLED_CMD);
        OLED_WR_Byte(0x10, OLED_CMD);
        for (n = 0; n < 128; n++)
            OLED_WR_Byte(OLED_GRAM[n][i], OLED_DATA);
    }
}

/* ===== 清屏 ===== */
void OLED_Clear(void)
{
    uint8_t i, n;
    for (i = 0; i < 8; i++)
        for (n = 0; n < 128; n++)
            OLED_GRAM[n][i] = 0x00;
    OLED_Refresh();
}

/* ===== 画点 ===== */
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t)
{
    uint8_t pos, bx, temp;
    if (x > 127 || y > 63) return;

    pos = 7 - y / 8;
    bx  = y % 8;
    temp = 1 << (7 - bx);

    if (t) OLED_GRAM[x][pos] |= temp;
    else   OLED_GRAM[x][pos] &= ~temp;
}

/* ===== 显示字符 ===== */
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
{
    uint8_t t, t1, temp;
    uint8_t y0 = y;

    chr -= ' ';
    for (t = 0; t < size; t++)
    {
        temp = (size == 12) ? oled_asc2_1206[chr][t]
                            : oled_asc2_1608[chr][t];
        for (t1 = 0; t1 < 8; t1++)
        {
            OLED_DrawPoint(x, y, (temp & 0x80) ? mode : !mode);
            temp <<= 1;
            y++;
            if ((y - y0) == size)
            {
                y = y0;
                x++;
                break;
            }
        }
    }
}

/* ===== 显示字符串 ===== */
void OLED_ShowString(uint8_t x, uint8_t y, const uint8_t *p)
{
    while (*p)
    {
        OLED_ShowChar(x, y, *p, 12, 1);
        x += 8;
        p++;
    }
}

/* ===== 初始化 ===== */
void OLED_Init(void)
{
    OLED_RST_Clr();
    HAL_Delay(100);
    OLED_RST_Set();

    OLED_WR_Byte(0xAE, OLED_CMD);
    OLED_WR_Byte(0xA8, OLED_CMD);
    OLED_WR_Byte(0x3F, OLED_CMD);
    OLED_WR_Byte(0xD3, OLED_CMD);
    OLED_WR_Byte(0x00, OLED_CMD);
    OLED_WR_Byte(0x40, OLED_CMD);
    OLED_WR_Byte(0xA1, OLED_CMD);
    OLED_WR_Byte(0xC0, OLED_CMD);
    OLED_WR_Byte(0xDA, OLED_CMD);
    OLED_WR_Byte(0x12, OLED_CMD);
    OLED_WR_Byte(0x81, OLED_CMD);
    OLED_WR_Byte(0x7F, OLED_CMD);
    OLED_WR_Byte(0xA4, OLED_CMD);
    OLED_WR_Byte(0xA6, OLED_CMD);
    OLED_WR_Byte(0xAF, OLED_CMD);

    OLED_Clear();
}