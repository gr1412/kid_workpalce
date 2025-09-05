#include "xl9555.h"
#include "gpio.h"
#include "main.h"

// 定义存储输入值的数组
u8 input_values[8][2]; // 8个芯片，每个芯片2个端口
void I2C_Start(void)
{
    SDA_H();
    SCL_H();
    delay_us(5); // 稳定时间
    SDA_L();
    delay_us(5); // 稳定时间
		SCL_L();
}

void I2C_Stop(void)
{
    SDA_L();
    SCL_H();
    delay_us(5); // 稳定时间
    SDA_H();
    delay_us(5); // 稳定时间
}

void I2C_WriteByte(uint8_t data)
{
    for (int i = 0; i < 8; i++)
    {
        // 先发送最高位
        if (data & 0x80)
        {
            SDA_H();
        }
        else
        {
            SDA_L();
        }
				delay_us(5);
        // SCL从低到高，发送数据位
        SCL_H();
        delay_us(1); // 稳定时间
        SCL_L();
        delay_us(1); // 稳定时间

        // 左移数据，准备发送下一位
        data <<= 1;
    }
		SDA_H();
		delay_us(5);
		SCL_H();
		delay_us(5);
		SCL_L();
}

uint8_t I2C_ReadByte(void)
{
    uint8_t data = 0;

    IIC_Init_Pullup(); // SDA设置为输入
    for (int i = 0; i < 8; i++)
    {
			SCL_H();
			delay_us(5);
			data<<=1;
        // 读取SDA引脚的状态
      if (HAL_GPIO_ReadPin(SDA_GPIO_Port,SDA_Pin) == GPIO_PIN_SET)
       {
           data++;
       }
			 SCL_L();
    }
    IIC_Init_PP(); // SDA恢复为输出
		SDA_L();
		delay_us(5);
		SCL_H();
		delay_us(5);
		SCL_L();
    return data;
}
/*写寄存器*/
void xl9555_write_reg(u8 addr,u8 reg,u8 data)
{
	I2C_Start();
	I2C_WriteByte(addr<<1);
	I2C_WriteByte(reg);
	I2C_WriteByte(data);
	I2C_Stop();
}
/*寄存器读取*/
u8 xl9555_read_reg(u8 addr,u8 reg)
{
	/*写寄存器*/
	u8 data = 0xff;
	I2C_Start();
	I2C_WriteByte(addr<<1);
	I2C_WriteByte(reg);
	I2C_Stop();
	/*读寄存器*/
	I2C_Start();
	I2C_WriteByte((addr<<1)|0x01);
	data=I2C_ReadByte();
	I2C_Stop();
	return data;
}

/*读取端口的所有值*/
u8 xl9555_read_port(u8 addr,u8 portx)
{
	return xl9555_read_reg(addr,portx ? XL9555_INPUT_PORT0 : XL9555_INPUT_PORT1);
}


void xl9555_io_config(u8 addr,u16 port_pin,io_mode_t  mode)
{
    uint8_t config_reg = 0;
    uint8_t config_value = 0;

    config_reg  = xl9555_read_reg(addr,port_pin > XL_PORT0_ALL_PIN ? XL9555_CFG_PORT1 : XL9555_CFG_PORT0);   /* 先读取设置Pin所在的寄存器情况 */

    if (mode == IO_SET_OUTPUT)    /* 根据 mode参数 设置输入输出情况，不能影响其他IO */
    {
        config_value = config_reg & (~(port_pin >> (port_pin > XL_PORT0_ALL_PIN ? 8 : 0)));   /* 得到某个IO设置为输出功能后的PORT值但不影响未设置的其他IO的状态 */
    }
    else
    {
        config_value = config_reg | (port_pin >> (port_pin > XL_PORT0_ALL_PIN ? 8 : 0));      /* 得到某个IO设置为输入功能的PORT值但不影响未设置的其他IO的状态 */
    }

    xl9555_write_reg(addr,port_pin > XL_PORT0_ALL_PIN ? XL9555_CFG_PORT1 : XL9555_CFG_PORT0, config_value);    /* 向配置寄存器设置IO输入输出状态 */
}

/*
addr 为输入地址，port为端口引脚。
*/

u8 xl9555_get_pin(u8 addr,u16 port_pin)
{
    uint8_t pin_state = 0;
    uint8_t port_value = 0;

    port_value = xl9555_read_reg(addr,port_pin > XL_PORT0_ALL_PIN ? XL9555_INPUT_PORT1 : XL9555_INPUT_PORT0);  /* 读取pin所在port的状态：1没有按下，0按下 */
    pin_state = port_pin >> (port_pin > XL_PORT0_ALL_PIN ? 8 : 0);    /* 假如是PORT1的PIN需要先右移8位 */
    pin_state = pin_state & port_value;                               /* 得到需要查询位的状态 */

    return pin_state ? 1 : 0;
}




