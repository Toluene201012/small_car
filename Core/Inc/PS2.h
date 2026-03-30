#ifndef __PS2_H
#define __PS2_H

#include "main.h"

/* 根据 OpenRF1 原理图定义的 PS2 引脚 */
#define PS2_CS_GPIOx    GPIOB
#define PS2_CS_Pin      GPIO_PIN_12

#define PS2_CLK_GPIOx   GPIOB
#define PS2_CLK_Pin     GPIO_PIN_13

#define PS2_DO_GPIOx    GPIOB
#define PS2_DO_Pin      GPIO_PIN_15

#define PS2_DI_GPIOx    GPIOB
#define PS2_DI_Pin      GPIO_PIN_14

/* 手柄解析后的数据结构 */
typedef struct
{
    int8_t Rocker_RX, Rocker_RY, Rocker_LX, Rocker_LY; // 摇杆: -128 到 127
    uint8_t Key_L1, Key_R1, Key_L2, Key_R2;           // 常用功能按键
    uint8_t Key_Select, Key_Start;
} PS2_TypeDef;

extern PS2_TypeDef PS2_Data;

void PS2_Read_Data(void); // 读取并解析手柄数据

#endif
