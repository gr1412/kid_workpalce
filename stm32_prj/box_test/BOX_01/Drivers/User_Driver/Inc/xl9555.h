#ifndef _XL9555_
#define _XL9555_

#include "usart.h"
#include "main.h"

// 定义XL9555的I2C地址
#define XL9555_I2C_ADDR_0 0x20
#define XL9555_I2C_ADDR_1 0x21
#define XL9555_I2C_ADDR_2 0x22
#define XL9555_I2C_ADDR_3 0x23
#define XL9555_I2C_ADDR_4 0x24
#define XL9555_I2C_ADDR_5 0x25
#define XL9555_I2C_ADDR_6 0x26
#define XL9555_I2C_ADDR_7 0x27

// 定义XL9555的寄存器地址
#define XL9555_INPUT_PORT0 0x00 // 输入端口0寄存器地址
#define XL9555_INPUT_PORT1 0x01 // 输入端口1寄存器地址
#define XL9555_OUTPUT_PORT0 0x02 // 输出端口0寄存器地址
#define XL9555_OUTPUT_PORT1 0x03 // 输出端口1寄存器地址
#define XL9555_POL_INV_PORT0 0x04 // 极性反转端口0寄存器地址
#define XL9555_POL_INV_PORT1 0x05 // 极性反转端口1寄存器地址
#define XL9555_CFG_PORT0 0x06 // 配置端口0寄存器地址
#define XL9555_CFG_PORT1 0x07 // 配置端口1寄存器地址



HAL_StatusTypeDef XL9555_Init(I2C_HandleTypeDef* hi2c);
HAL_StatusTypeDef XL9555_Read_Input(I2C_HandleTypeDef* hi2c);

#endif      //_XL9555_
