#include "gsm_uart.h"
#include "stdio.h"
#include "string.h"

unsigned long  Time_Cont = 0;       //定时器计数器
#define Success 1U
#define Failure 0U

char phoneNumber[] = "173xxxxxxx1";		//替换成目标手机号
char msg[] = "7EF453EF601D";	//维可思	//中文短信，用uicode工具转换,然后把空格去掉	


void sendMessage(char *number,char *msg)
{
	char send_buf[40] = {0};
	memset(send_buf, 0, 40);    //清空
	strcpy(send_buf, "AT+CMGS=\"");
	strcat(send_buf, number);
	strcat(send_buf, "\"\r\n");
	if (sendCommand(send_buf, ">", 3000, 10) == Success);
	else errorLog(7);

	if (sendCommandHex(msg, 3000, 10) == Success);
	else errorLog(8);

	memset(send_buf, 0, 40);    //清空
	send_buf[0] = 0x1a;
	send_buf[1] = '\0';
	if (sendCommand(send_buf, "OK\r\n", 10000, 30) == Success);
	else errorLog(9);
}

void initair780(void)
{
	if (sendCommand("AT\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);

	if (sendCommand("AT&F\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);

	if (sendCommand("AT+CSQ\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (sendCommandReceive2Keyword("AT+CPIN?\r\n", "READY","OK\r\n" ,3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (sendCommand("AT+COPS?\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (sendCommandReceive2Keyword("AT+CREG?\r\n", ",1","OK\r\n", 3000, 10) == Success);	//本地SIM卡
	else if(sendCommandReceive2Keyword("AT+CREG?\r\n", ",5", "OK\r\n",3000, 10) == Success	);//漫游SIM卡
	else	errorLog(3);

	if (sendCommand("AT+CMGF=1\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(5);
	HAL_Delay(10);

	if (sendCommand("AT+CSCS?\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(5);
	HAL_Delay(10);

	if (sendCommand("AT+CSMP=17,167,0,8\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(6);
	HAL_Delay(10);

}

void Sys_Soft_Reset(void)
{  
    SCB->AIRCR =0X05FA0000|(uint32_t)0x04;      
}

void errorLog(int num)
{
	//printf("ERROR%d\r\n",num);
	while (1)
	{
		if (sendCommand("AT\r\n", "OK\r\n", 100, 10) == Success)
		{
			Sys_Soft_Reset();
		}
		HAL_Delay(200);
	}
}

unsigned char nibble2c(unsigned char c)
{
   if ((c>='0') && (c<='9'))
      return c-'0' ;
   if ((c>='A') && (c<='F'))
      return c+10-'A' ;
   if ((c>='a') && (c<='a'))
      return c+10-'a' ;
   return 0 ;
}

unsigned char hex2c(unsigned char c1, unsigned char c2)
{
   if((int)c1>= 0)
     return c1*16 + c2 ;
   return 0 ;
}

unsigned int sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	unsigned char dat = 0,dat1 = 0,dat_hex = 0;
	USART2_CLR_Buf();
	for (n = 0; n < Retry; n++)
	{
		char send_buf[100] = {0};
		memset(send_buf, 0, 100);    //清空 
		
		printf("\r\n***************send****************\r\n");
		printf((const char*)Command);
		
		for(int i = 0 ; i < strlen(Command) ;i++)
		{
			
			if(i%2==0)
			{
				dat = nibble2c(Command[i]);	//获取奇数位的数据
			}
				
			if(i%2==1)
			{
				dat1 = nibble2c(Command[i]);	//获取偶数位的数据

				dat_hex = hex2c(dat,dat1);	//汇总成一个HEX数据	

				send_buf[i/2]=dat_hex;	//拼接到send_buf，等待发送
			}
					
		}
		printf((const char*)send_buf);
		HAL_UART_Transmit(&huart2, (uint8_t *)send_buf, strlen(send_buf),0xFFFF);
		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)uart2_rx_data, (const char*)send_buf) != NULL)
			{				
				printf("\r\n***************receive****************\r\n");
				printf((const char*)uart2_rx_data);
				USART2_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
	printf("\r\n***************receive****************\r\n");
	printf((const char*)uart2_rx_data);
	USART2_CLR_Buf();
	return Failure;
}

unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	USART2_CLR_Buf();
	for (n = 0; n < Retry; n++)
	{
		HAL_UART_Transmit(&huart2, (uint8_t *)Command, strlen(Command),0xFFFF); 

		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)uart2_rx_data, (const char*)Response) != NULL)
			{				
				USART2_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
	USART2_CLR_Buf();
	return Failure;
}

unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	USART2_CLR_Buf();
	for (n = 0; n < Retry; n++)
	{
		HAL_UART_Transmit(&huart2, (uint8_t *)Command, strlen(Command),0xFFFF); 
		
		printf("\r\n***************send****************\r\n");
		printf((const char*)Command);
		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)uart2_rx_data, (const char*)Response) != NULL  && strstr((const char*)uart2_rx_data, (const char*)Response2) != NULL)
			{				
				printf("\r\n***************receive****************\r\n");
				printf((const char*)uart2_rx_data);
				USART2_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
	printf("\r\n***************receive****************\r\n");
	printf((const char*)uart2_rx_data);
	USART2_CLR_Buf();
	return Failure;
}



