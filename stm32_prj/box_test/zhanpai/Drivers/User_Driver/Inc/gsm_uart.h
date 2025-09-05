#ifndef _GSM_UART_
#define _GSM_UART_

#include "usart.h"
#include "main.h"


extern unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry);
extern void errorLog(int num);
extern void initair780(void);
extern unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry);
extern void sendMessage(char *number,char *msg);
extern unsigned char nibble2c(unsigned char c);
extern unsigned char hex2c(unsigned char c1, unsigned char c2);
extern unsigned int sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry);



extern u8 uart2_rx_data[USART_REC_LEN];


#endif      //_HMI_DRIVER_
