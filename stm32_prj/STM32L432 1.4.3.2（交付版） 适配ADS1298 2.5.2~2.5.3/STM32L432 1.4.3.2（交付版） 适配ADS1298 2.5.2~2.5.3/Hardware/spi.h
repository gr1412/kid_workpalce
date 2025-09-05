#ifndef __SPI_H
#define __SPI_H
#include "sys.h"


/////////////////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//红茶电子科技-红茶
//淘宝 https://shop119364888.taobao.com
//创建日期:2023/06/13
//版本：V1.1
//首次创建
//版权所有，盗版必究。
/////////////////////////////////////////////////////////////////////////////////////////////



extern SPI_HandleTypeDef SPI1_Handler;  //SPI句柄
extern SPI_HandleTypeDef SPI2_Handler;  //SPI句柄
extern SPI_HandleTypeDef SPI3_Handler;  //SPI句柄
	



void SPI1_Init(void);			 //初始化SPI口
void SPI2_Init(void);			 //初始化SPI口	
void SPI3_Init(void);			 //初始化SPI口


u8 SPI1_ReadWriteByte(u8 TxData);
u8 SPI2_ReadWriteByte(u8 TxData);
u8 SPI3_ReadWriteByte(u8 TxData);


u8 SPI_Fast_ReadWriteByte(SPI_HandleTypeDef *hspi, uint8_t TxData);


u8 SPI_ReadWriteByte(SPI_HandleTypeDef* hspi,u8 TxData,u16 time);
void SPI_SetSpeed(SPI_HandleTypeDef* hspi,u8 SPI_BaudRatePrescaler);

void SPI1_SetSpeed(u8 SpeedSet);
void SPI3_SetSpeed(u8 SpeedSet);

#endif


