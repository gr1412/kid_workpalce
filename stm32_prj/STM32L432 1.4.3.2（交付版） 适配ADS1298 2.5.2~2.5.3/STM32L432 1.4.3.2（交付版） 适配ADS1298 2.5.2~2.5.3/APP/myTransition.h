#ifndef _myTransition_H
#define _myTransition_H

#include "sys.h"  

/////////////////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//红茶电子科技-红茶
//淘宝 https://shop119364888.taobao.com
//创建日期:2023/06/13
//版本：V1.1
//新增串口 整合一些常用字符处理函数
//版权所有，盗版必究。
/////////////////////////////////////////////////////////////////////////////////////////////


s32 get_volt(u32 num);

s16 UART_SendCmd(UART_HandleTypeDef* huart,u8* cmd, u8* buf,u16 *len,u8* result, u16 timeOut);

s16 Str_search(u8* buf,u16 *len,u8* result);//判断指定字符串是否在数组中
s16 Char_search(u8* buf,u16 *len,u8 result);//判断指定字符是否在数组中


int Str_To_Int(u8 *buf);
float Str_To_Float(u8 *buf);
double Str_To_Double(u8 *buf);
u8 GetComma(u8 num,u8 *str);
int Get_Int_Number(u8 *s);
float Get_Float_Number(u8 *s);
double Get_Double_Number(u8 *s);


#endif



