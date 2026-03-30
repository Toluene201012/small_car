/*
 * PS2.c
 *
 *  Created on: Mar 30, 2026
 *      Author: Admin
 */

#include "PS2.h"

uint8_t PS2_RawData[9] = {0}; // 原始数据缓冲区
PS2_TypeDef PS2_Data = {0};

/* 底层模拟 SPI 信号 */
void PS2_CS(uint8_t Val)  { HAL_GPIO_WritePin(PS2_CS_GPIOx, PS2_CS_Pin, Val ? GPIO_PIN_SET : GPIO_PIN_RESET); }
void PS2_CLK(uint8_t Val) { HAL_GPIO_WritePin(PS2_CLK_GPIOx, PS2_CLK_Pin, Val ? GPIO_PIN_SET : GPIO_PIN_RESET); }
void PS2_DO(uint8_t Val)  { HAL_GPIO_WritePin(PS2_DO_GPIOx, PS2_DO_Pin, Val ? GPIO_PIN_SET : GPIO_PIN_RESET); }
uint8_t PS2_Read_DI()     { return HAL_GPIO_ReadPin(PS2_DI_GPIOx, PS2_DI_Pin); }

uint8_t PS2_ReadWrite_Byte(uint8_t TxData)
{
    uint8_t TX = TxData, RX = 0;
    for (int i = 0; i < 8; i++)
    {
        PS2_DO(TX & 0x01);
        TX >>= 1;
        PS2_CLK(1); for (int j = 0; j < 50; j++) __NOP();
        PS2_CLK(0);
        RX >>= 1;
        RX |= (PS2_Read_DI() << 7);
        for (int j = 0; j < 50; j++) __NOP();
        PS2_CLK(1);
    }
    return RX;
}

void PS2_Read_Data(void)
{
    PS2_CS(0);
    PS2_ReadWrite_Byte(0x01);
    (void)PS2_ReadWrite_Byte(0x42); // 0x42 是请求数据命令
    PS2_ReadWrite_Byte(0xFF);
    for (int i = 0; i < 6; i++) PS2_RawData[i] = PS2_ReadWrite_Byte(0xFF);
    PS2_CS(1);

    /* 解析摇杆数据 (0-255 转化为 -128 到 127) */
    PS2_Data.Rocker_RX = PS2_RawData[1] - 128;
    PS2_Data.Rocker_RY = 128 - PS2_RawData[2]; // 反向处理，符合直觉
    PS2_Data.Rocker_LX = PS2_RawData[3] - 128;
    PS2_Data.Rocker_LY = 128 - PS2_RawData[4];

    /* 解析按键 (0为按下) */
    PS2_Data.Key_L1 = !(PS2_RawData[0] & 0x04);
    PS2_Data.Key_R1 = !(PS2_RawData[0] & 0x08);
}
