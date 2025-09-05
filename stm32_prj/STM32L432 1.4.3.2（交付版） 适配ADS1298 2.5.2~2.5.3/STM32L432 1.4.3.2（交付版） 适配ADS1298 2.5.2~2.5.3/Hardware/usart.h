#ifndef _USART_H
#define _USART_H
#include "sys.h"


/////////////////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//红茶电子科技-红茶
//淘宝 https://shop119364888.taobao.com
//创建日期:2023/06/13
//版本：V1.2
//新增串口 printf 功能
//版权所有，盗版必究。
/////////////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
#define UART_DEBUG 1 //串口使能
#define	UART_REC_LEN 		256
//#define UART_REC_LENGTH		256	//接收缓冲区
//////////////////////////////////////////////////////////////////////////////
#if UART_DEBUG == 1 
		#define Main_printf(...)    printf(__VA_ARGS__)		//串口1
#else
		#define Main_printf(...)		
#endif
//////////////////////////////////////////////////////////////////////////////
extern u8 USART1_RX_BUF[UART_REC_LEN] ;		//接收缓冲                         
extern u16 USART1_RX_LEN;
extern u16 USART1_TIME;
extern u16 USART1_RX_EVENT;

extern u8 USART2_RX_BUF[UART_REC_LEN] ;		//接收缓冲   
extern u16 USART2_RX_LEN;
extern u16 USART2_TIME;  
extern u16 USART2_RX_EVENT;
/////////////////////////////////////////////////////////////////////////////
extern UART_HandleTypeDef UART1_Handler; //UART句柄
extern UART_HandleTypeDef UART2_Handler; //UART句柄
extern UART_HandleTypeDef UART3_Handler; //UART句柄
/////////////////////////////////////////////////////////////////////////////
void uart1_init(u32 bound);
void uart2_init(u32 bound);
void uart3_init(u32 bound);
/////////////////////////////////////////////////////////////////////////////
void USART1_Clear(void);
void USART2_Clear(void);
void USART3_Clear(void);
void USART_Clear(UART_HandleTypeDef* huart);

/////////////////////////////////////////////////////////////////////////////

void USARTx_Send(UART_HandleTypeDef* huart, u8 *Data, u16 Len);


void u2_printf(char* fmt,...); 

#endif


