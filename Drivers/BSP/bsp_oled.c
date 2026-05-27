#include "bsp_oled.h"
#include <stdarg.h>
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

#define OLED_ADDR 0x78
#define OLED_CMD  0x00
#define OLED_DATA 0x40

static uint8_t OLED_DisplayBuf[8][128];

static void OLED_WriteCommand(uint8_t Command)
{
    uint8_t buffer[2] = {OLED_CMD, Command};
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, buffer, 2, HAL_MAX_DELAY);
}

static void OLED_WriteData(uint8_t *Data, uint8_t Count)
{
    uint8_t buffer[130];
    buffer[0] = OLED_DATA;
    for (uint8_t i = 0; i < Count; i++)
    {
        buffer[i + 1] = Data[i];
    }
    HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDR, buffer, Count + 1, HAL_MAX_DELAY);
}

void OLED_Init(void)
{
    HAL_Delay(100);

    OLED_WriteCommand(0xAE);
    OLED_WriteCommand(0xD5);
    OLED_WriteCommand(0x80);
    OLED_WriteCommand(0xA8);
    OLED_WriteCommand(0x3F);
    OLED_WriteCommand(0xD3);
    OLED_WriteCommand(0x00);
    OLED_WriteCommand(0x40);
    OLED_WriteCommand(0xA1);
    OLED_WriteCommand(0xC8);
    OLED_WriteCommand(0xDA);
    OLED_WriteCommand(0x12);
    OLED_WriteCommand(0x81);
    OLED_WriteCommand(0xCF);
    OLED_WriteCommand(0xD9);
    OLED_WriteCommand(0xF1);
    OLED_WriteCommand(0xDB);
    OLED_WriteCommand(0x30);
    OLED_WriteCommand(0xA4);
    OLED_WriteCommand(0xA6);
    OLED_WriteCommand(0x8D);
    OLED_WriteCommand(0x14);
    OLED_WriteCommand(0xAF);

    OLED_Clear();
    OLED_Update();
}

void OLED_Clear(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        for (uint8_t j = 0; j < 128; j++)
        {
            OLED_DisplayBuf[i][j] = 0x00;
        }
    }
}

void OLED_Update(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        OLED_WriteCommand(0xB0 | i);
        OLED_WriteCommand(0x10);
        OLED_WriteCommand(0x00);
        OLED_WriteData(OLED_DisplayBuf[i], 128);
    }
}

extern const uint8_t OLED_F6x8[][6];
extern const uint8_t OLED_F8x16[][16];

void OLED_ShowChar(int16_t X, int16_t Y, char Char, uint8_t FontSize)
{
    if (FontSize == OLED_8X16)
    {
        uint8_t page = Y / 8;
        uint8_t shift = Y % 8;
        for (uint8_t i = 0; i < 8; i++)
        {
            if (X + i >= 0 && X + i < 128 && page < 8)
            {
                OLED_DisplayBuf[page][X + i] |= OLED_F8x16[Char - ' '][i] << shift;
                if (page + 1 < 8)
                {
                    OLED_DisplayBuf[page + 1][X + i] |= OLED_F8x16[Char - ' '][i] >> (8 - shift);
                }
            }
        }
        for (uint8_t i = 0; i < 8; i++)
        {
            if (X + i >= 0 && X + i < 128 && page + 1 < 8)
            {
                OLED_DisplayBuf[page + 1][X + i] |= OLED_F8x16[Char - ' '][i + 8] << shift;
                if (page + 2 < 8)
                {
                    OLED_DisplayBuf[page + 2][X + i] |= OLED_F8x16[Char - ' '][i + 8] >> (8 - shift);
                }
            }
        }
    }
    else if (FontSize == OLED_6X8)
    {
        uint8_t page = Y / 8;
        for (uint8_t i = 0; i < 6; i++)
        {
            if (X + i >= 0 && X + i < 128 && page < 8)
            {
                OLED_DisplayBuf[page][X + i] = OLED_F6x8[Char - ' '][i];
            }
        }
    }
}

void OLED_ShowString(int16_t X, int16_t Y, char *String, uint8_t FontSize)
{
    while (*String)
    {
        OLED_ShowChar(X, Y, *String, FontSize);
        X += FontSize;
        String++;
    }
}

void OLED_ShowNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
    for (uint8_t i = 0; i < Length; i++)
    {
        uint8_t digit = Number / (uint32_t)pow(10, Length - i - 1) % 10;
        OLED_ShowChar(X + i * FontSize, Y, digit + '0', FontSize);
    }
}

void OLED_ShowSignedNum(int16_t X, int16_t Y, int32_t Number, uint8_t Length, uint8_t FontSize)
{
    if (Number >= 0)
    {
        OLED_ShowChar(X, Y, '+', FontSize);
    }
    else
    {
        OLED_ShowChar(X, Y, '-', FontSize);
        Number = -Number;
    }
    for (uint8_t i = 0; i < Length; i++)
    {
        uint8_t digit = (uint32_t)Number / (uint32_t)pow(10, Length - i - 1) % 10;
        OLED_ShowChar(X + (i + 1) * FontSize, Y, digit + '0', FontSize);
    }
}

void OLED_ShowFloatNum(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize)
{
    if (Number >= 0)
    {
        OLED_ShowChar(X, Y, '+', FontSize);
    }
    else
    {
        OLED_ShowChar(X, Y, '-', FontSize);
        Number = -Number;
    }

    uint32_t IntNum = (uint32_t)Number;
    double FraNum = Number - IntNum;

    for (uint8_t i = 0; i < IntLength; i++)
    {
        uint8_t digit = IntNum / (uint32_t)pow(10, IntLength - i - 1) % 10;
        OLED_ShowChar(X + (i + 1) * FontSize, Y, digit + '0', FontSize);
    }

    OLED_ShowChar(X + (IntLength + 1) * FontSize, Y, '.', FontSize);

    for (uint8_t i = 0; i < FraLength; i++)
    {
        FraNum *= 10;
        uint8_t digit = (uint8_t)FraNum;
        OLED_ShowChar(X + (IntLength + 2 + i) * FontSize, Y, digit + '0', FontSize);
        FraNum -= digit;
    }
}

void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...)
{
    char buffer[100];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    OLED_ShowString(X, Y, buffer, FontSize);
}