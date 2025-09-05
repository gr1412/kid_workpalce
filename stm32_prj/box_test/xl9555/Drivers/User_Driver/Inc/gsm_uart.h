#ifndef _GSM_UART_
#define _GSM_UART_

#include "usart.h"
#include "main.h"


unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry);
void errorLog(int num);
void initair780(void);
unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry);
void sendMessage(char *number,char *msg);
unsigned char nibble2c(unsigned char c);
unsigned char hex2c(unsigned char c1, unsigned char c2);
unsigned int sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry);



extern u8 uart2_rx_data[USART_REC_LEN];


#endif      //_HMI_DRIVER_
