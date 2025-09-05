#include "myTransition.h"
#include "myMalloc.h"

#include "usart.h"
#include "delay.h"       //延时

#include "stdio.h"
#include "string.h"
#include "stdarg.h"

/////////////////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//红茶电子科技-红茶
//淘宝 https://shop119364888.taobao.com
//创建日期:2023/08/08
//版本：V1.2
//新增F1固件库的支持
//新增串口 整合一些常用字符处理函数
//版权所有，盗版必究。
/////////////////////////////////////////////////////////////////////////////////////////////




//m^n函数 计算指数
u32 mypow(u8 m,u8 n)
{
		u32 result=1;	 
		while(n--)result*=m;
		return result;
}



//把3个字节转成有符号32位数 
s32 get_volt(u32 num)
{		
			s32 change;			
			change = num;
			change <<= 8;
			change >>= 8;
			return change;
}


//发送指令，并判断指定字符串是否缓冲区中
//返回-1 没有指定的串
//0-125 字符串在数组中的位置
s16 UART_SendCmd(UART_HandleTypeDef* huart,u8* cmd, u8* buf,u16 *len,u8* result, u16 timeOut)
{		
		s16 res;
	
	  USART_Clear(huart);//清空缓冲区	
    USARTx_Send(huart,(uint8_t*) cmd, strlen(cmd));
		delay_ms(timeOut);
		//Main_printf("rsp:%s \r\n",BG22AX_RX_BUF);		
		Main_printf("cmd %s buf %s len %d\r\n",cmd,buf,*len);	
	
		res = Str_search(buf,len,result);//查询字符串
	
		//Main_printf("result %s res %d\r\n",result,res);	

		return res;
}

////发送指令，并判断指定字符串是否缓冲区中
////返回-1 没有指定的串
////0-125 字符串在数组中的位置
//s16 UART_SendCmd(USART_TypeDef* USARTx,u8* cmd, u8* buf,u16 *len,u8* result, u16 timeOut)
//{		
//		s16 res;
//	
//	  USART_Clear(USARTx);//清空缓冲区	
//    USARTx_Send(USARTx,(uint8_t*) cmd, strlen(cmd));
//		delay_ms(timeOut);
//		
//		res = Str_search(buf,len,result);//查询字符串
//	
//		//Main_printf("rsp:%s \r\n",BG22AX_RX_BUF);		
//		Main_printf("cmd %s buf %s len %d res %d\r\n",cmd,buf,*len,res);	
//	
//		//Main_printf("result %s res %d\r\n",result,res);	

//		return res;
//}


//判断指定字符串是否在数组中
//返回-1 没有指定的串
//0-125 字符串在数组中的位置
s16 Str_search(u8* buf,u16 *len,u8* result)
{
			u8 *res;
			s16 num;
			
			res =  strstr((const u8 *)buf, (const u8 *)result); //返回result在buf中首次出现的地址
	
			//Main_printf("res %d\r\n",res);
	
			if(res != NULL)	//判断是否有预期的结果
			{
					num=res-buf;
				
					//Main_printf("NUM %d\r\n",num);

					if(num< *len)
					{
						//Main_printf("得到预期结果,数组中第 %d 个开始\r\n",res-buf);
						return res-buf;
					}
			}
			//Main_printf("没有预期结果\r\n");
			return -1;
}


//判断指定字符是否在数组中
//返回-1 没有指定的串
//0-125 字符串在数组中的位置
s16 Char_search(u8* buf,u16 *len,u8 result)
{
			u8 *res;
			u8 num;
			
			res =  strchr((const u8 *)buf, result); 	
			if(res != NULL)	//判断是否有预期的结果
			{
					num=res-buf;
					if(num< *len)
					{
						//Main_printf("得到预期结果,数组中第 %d 个开始\r\n",res-buf);
						return res-buf;
					}
			}
			//Main_printf("没有预期结果\r\n");
			return -1;
}





//====================================================================//
// 语法格式:  Str_To_Int(char *buf)
// 实现功能： 把一个字符串转化成整数
// 参    数：字符串
// 返 回 值：转化后整数值
//====================================================================//
int Str_To_Int(u8 *buf)
{
	int rev = 0;
	int dat;
	//指针赋值
	char *str = buf;
	//按照字符串长度循环，数组最后一位是'\0'
	while(*str != '\0')
	{
		switch(*str)
		{
			case '0':
				dat = 0;
				break;
			case '1':
				dat = 1;
				break;
			case '2':
				dat = 2;
				break;		
			case '3':
				dat = 3;
				break;
			case '4':
				dat = 4;
				break;
			case '5':
				dat = 5;
				break;
			case '6':
				dat = 6;
				break;
			case '7':
				dat = 7;
				break;
			case '8':
				dat = 8;
				break;
			case '9':
				dat = 9;
				break;
		}
		//  例 字符串123 =
		//        0*10+1 = 1
		//				1*10+2 = 12	
		//        12*10+3= 123
		rev = rev * 10 + dat;
		//指针自增
		str ++;
	}

	return rev;
}

//====================================================================//
// 语法格式:  Str_To_Float(char *buf)
// 实现功能： 把一个字符串转化成浮点数
// 参    数：字符串
// 返 回 值：转化后单精度值
//====================================================================//
float Str_To_Float(u8 *buf)
{
	float rev = 0;
	float dat;
	int integer = 1;
	u8 *str = buf;
	int i;
	//按照字符串长度循环，数组最后一位是'\0'
	while(*str != '\0')
	{
		switch(*str)
		{
			case '0':
				dat = 0;
				break;
			case '1':
				dat = 1;
				break;
			case '2':
				dat = 2;
				break;		
			case '3':
				dat = 3;
				break;
			case '4':
				dat = 4;
				break;
			case '5':
				dat = 5;
				break;
			case '6':
				dat = 6;
				break;
			case '7':
				dat = 7;
				break;
			case '8':
				dat = 8;
				break;
			case '9':
				dat = 9;
				break;
			case '.':
				dat = '.';
				break;
		}
		
		//如果为小数点
		if(dat == '.')
		{
			integer = 0;
			i = 1;
			str ++;
			//退出本次循环，继续下一次循环判断
			continue;
		}
		
		//先计算整数部分
		if( integer == 1 )
		{
			rev = rev * 10 + dat;
		}
		//后计算小数部分
		else
		{
			//整数部分+小数部分
			rev = rev + dat / (10 * i);
			i = i * 10 ;
		}
		//指针自增
		str ++;
	}
	return rev;
}

//====================================================================//
// 语法格式: Str_To_Double(char *buf)
// 实现功能：把一个字符串转化成浮点数
// 参    数：字符串
// 返 回 值：转化后双精度值
//====================================================================//
double Str_To_Double(u8 *buf)
{
	double rev = 0;
	double dat;
	int integer = 1;
	u8 *str = buf;
	int i;
	while(*str != '\0')
	{
		switch(*str)
		{
			case '0':
				dat = 0;
				break;
			case '1':
				dat = 1;
				break;
			case '2':
				dat = 2;
				break;		
			case '3':
				dat = 3;
				break;
			case '4':
				dat = 4;
				break;
			case '5':
				dat = 5;
				break;
			case '6':
				dat = 6;
				break;
			case '7':
				dat = 7;
				break;
			case '8':
				dat = 8;
				break;
			case '9':
				dat = 9;
				break;
			case '.':
				dat = '.';
				break;
		}
		if(dat == '.')
		{
			integer = 0;
			i = 1;
			str ++;
			continue;
		}
		if( integer == 1 )
		{
			rev = rev * 10 + dat;
		}
		else
		{
			rev = rev + dat / (10 * i);
			i = i * 10 ;
		}
		str ++;
	}
	return rev;
}
												
//====================================================================//
// 语法格式：GetComma(uchar num,char *str)
// 实现功能：计算字符串中各个逗号的位置
// 参    数：要查找的逗号是第几个，需要查找的字符串
// 返 回 值：如果有，则返回逗号在字符串中的位置，从1开始计数
//====================================================================//
u8 GetComma(u8 num,u8 *str)
{
	u8 i,j = 0;
	
	//计算指定字符串str长度
	int len=strlen(str);
	//查找逗号
	for(i = 0;i < len;i ++)
	{
		//如果遇到逗号，逗号数量+1
		if(str[i] == ',')
			j++;
		//如果得到第num个逗号
		if(j == num)
			//返回逗号在字符串中的位置 从1开始计数 [或者返回逗号之字符的位置]
			return i + 1;	
	}

	return 0;	
}

//====================================================================//
// 语法格式: Get_Int_Number(char *s)
// 实现功能：把给定字符串第一个逗号之前的字符转化成整型
// 参    数：字符串
// 返 回 值：转化后整数值
//====================================================================//
int Get_Int_Number(u8 *s)
{
	u8 buf[10];
	u8 i;
	int rev;
	//找到第1个逗号在字符串中的位置i 
	i=GetComma(1, s);
	//计算逗号前字符串总长度
	i = i - 1;
	//将s中的内容复制到buf，长度为i
	strncpy(buf, s, i);
	//第i个数赋值为0[舍掉最后一位数]
	buf[i] = 0;
	//把字符串中的数转化成整数
	rev=Str_To_Int(buf);
	//返回数值
	return rev;	
}

//====================================================================//
// 语法格式: Get_Float_Number(char *s)
// 实现功能： 把给定字符串第一个逗号之前的字符转化成单精度型
// 参    数：字符串
// 返 回 值：转化后单精度值
//====================================================================//
float Get_Float_Number(u8 *s)
{
	u8 buf[10];
	u8 i;
	float rev;
	//得出第一个逗号在字符串中的位置i  字符串从1开始计数
	i=GetComma(1, s);
	//计算逗号前字符串长度
	i = i - 1;
	//将s中的内容复制到buf，长度为i
	strncpy(buf, s, i);
	//第i个数赋值为0[舍掉最后一位数]
	buf[i] = 0;
	//把字符串中的数转化成浮点数
	rev=Str_To_Float(buf);
	//返回数值
	return rev;	
}

//====================================================================//
// 语法格式: Get_Double_Number(char *s)
// 实现功能：把给定字符串第一个逗号之前的字符转化成双精度型
// 参    数：字符串
// 返 回 值：转化后双精度值
//====================================================================//
double Get_Double_Number(u8 *s)
{
	u8 buf[10];
	u8 i;
	double rev;
	//得到字符串第1个逗号之后字符的位置
	i=GetComma(1, s);
	//得到字符串之后第1个逗号的位置[计算数据长度]
	i = i - 1;
	//将数据复制给buf
	strncpy(buf, s, i);
	//舍去最后一位数
	buf[i] = 0;
	//将字符串转换为数值
	rev=Str_To_Double(buf);
	return rev;	
}

