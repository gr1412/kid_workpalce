#ifndef _XL9555_
#define _XL9555_

#include "usart.h"
#include "main.h"

#define XL_PORT0_ALL_PIN 0x00FF
#define XL_PORT1_ALL_PIN 0xFF00

#define SDA_H()  HAL_GPIO_WritePin(SDA_GPIO_Port, SDA_Pin, GPIO_PIN_SET)
#define SDA_L()  HAL_GPIO_WritePin(SDA_GPIO_Port, SDA_Pin, GPIO_PIN_RESET)
#define SCL_H()  HAL_GPIO_WritePin(SCL_GPIO_Port, SCL_Pin, GPIO_PIN_SET)
#define SCL_L()  HAL_GPIO_WritePin(SCL_GPIO_Port, SCL_Pin, GPIO_PIN_RESET)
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


// 定义存储输入值的数组
extern uint8_t input_values[8][2];

typedef enum
{
  IO_SET_OUTPUT = 0x00,  
  IO_SET_INPUT,       
} io_mode_t;


// 初始化所有XL9555芯片为输入模式
HAL_StatusTypeDef XL9555_Init(void);

// 读取所有XL9555芯片的输入值
HAL_StatusTypeDef XL9555_Read_Input(void);

// 函数声明
void GPIO_Init(void);
void IIC_Init_PP(void);
void IIC_Init_Pullup(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_WriteByte(u8 data);

void xl9555_write_reg(u8 addr,u8 reg,u8 data);
u8 xl9555_read_reg(u8 addr,u8 reg);
u8 xl9555_read_port(u8 addr,u8 portx);

void xl9555_write_port(u8 portx, u8 data);

void xl9555_io_config(u8 addr,u16 port_pin, io_mode_t mode);
u8 xl9555_get_pin(u8 addr,u16 port_pin);
u8 I2C_ReadByte(void);


//HAL_StatusTypeDef XL9555_Init(I2C_HandleTypeDef* hi2c);
//HAL_StatusTypeDef XL9555_Read_Input(I2C_HandleTypeDef* hi2c);

#endif      //_XL9555_
