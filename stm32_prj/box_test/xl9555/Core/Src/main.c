/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "rtc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "xl9555.h"
#include "cmd_queue.h"
#include "hmi_kid_uart.h"
#include "gsm_uart.h"
#include <time.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

#define CMD_MAX_SIZE 64           // 单条指令大小，根据需要调整，尽量设置大一些
#define QUEUE_MAX_SIZE 512        // 指令接收缓冲区大小，根据需要调整，尽量设置大一些

/*设定一个结构体记录开门事件记录*/
typedef struct
{
	u8 phone_num[12];
	u16 item_id[10];
	time_t open_time;
}DoorRecord;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define Max_Recorde 100
#define open_time 1000  //门锁开门持续时间

DoorRecord door_records[Max_Recorde]; //存储数组最大为100
u16 record_count=0;										//存储计数

/*存储的物品名称*/
u8 dat_tool_0[5]={0xC2, 0xDD, 0xB6, 0xA4, 0x3B};

u8 dat_tool_1[5]={0xB0, 0xE2, 0xCA, 0xD6, 0x3B};  // 第二行初始化为全0

u8 dat_tool_num[3]={0x30,0x30,0x3B};

u8 arr[] = {
			0xEE, 0xB1, 0x52, 0x00, 0x00, 0x00, 0x03, 0x30, 0x30, 0x3B,
			0x31, 0x3B, 0x31, 0x3B, 0x31, 0x3B, 0xFF, 0xFC, 0xFF, 0xFF
	};

u8 dat_num_0[2]={0x30,0x3B};
u8 dat_num_1[2]={0x31,0x3B};
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void radom(u8 cap[4]);
void record_init(void);
/**设置时间函数*/
void Bsp_RTC_SetTime(RTC_HandleTypeDef *pRtcHandle, RTC_TimeTypeDef *pTimeStruct);
void Bsp_RTC_SetDate(RTC_HandleTypeDef *pRtcHandle, RTC_DateTypeDef *pDateStruct);
void Air780E_clock(void);
void display_record(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
unsigned short size;
u8  cmd_buffer[CMD_MAX_SIZE];                                                     //指令缓存
static uint16 current_screen_id = 0;                                                 //当前画面ID

int count_tim1;


char res_uart1,res_uart2,res_uart3;//串口数据暂存区
unsigned char uart1_rx_data[USART_REC_LEN],uart2_rx_data[USART_REC_LEN],uart3_rx_data[USART_REC_LEN];//串口数据接收buffer

u16 uart1_rx_sta=0;
u16 uart2_rx_sta=0;
u16 uart3_rx_sta=0; //串口接收标志位
/*开门标志位；验证码标志位,号码校验位，时钟标志位*/
u8 open_state,verify_state,num_state,clock_state,door_state;

u8 xl9555_data=0; //xl9555数据
u8 data_io[39][3];

RTC_DateTypeDef GetData;  //获取日期结构体
RTC_TimeTypeDef GetTime;   //获取时间结构体

char year_char[3];
char month_char[3];
char day_char[3];
char hour_char[3];
char min_char[3];
char sec_char[3];
	
u8 year,month,day,hour,min,sec;
	
int fputc(int ch,FILE *f){
 uint8_t temp[1]={ch};
 HAL_UART_Transmit(&huart1,temp,1,2);
 return ch;
}
u8 phone_num[12];//手机号
u8 phone_verify[5];
u8 radom_verify[4];

char msg[]="7EF453EF601D";//短消息


/* USER CODE END 0 */

#define TX_8(P1) SEND_DATA((P1)&0xFF)                    //发送单个字节
#define TX_8N(P,N) SendNU8((uint8 *)P,N)                 //发送N个字节
#define TX_16(P1) TX_8((P1)>>8);TX_8(P1)                 //发送16位整数
#define TX_16N(P,N) SendNU16((uint16 *)P,N)              //发送N个16位整数
#define TX_32(P1) TX_16((P1)>>16);TX_16((P1)&0xFFFF)     //发送32位整数

#define SEND_DATA(P) SendChar(P)          //发送一个字节
#define BEGIN_CMD() TX_8(0XEE)            //帧头
#define END_CMD() TX_32(0XFFFCFFFF)       //帧尾

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
	
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_RTC_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
	Receive_IT_Init();
	radom(radom_verify);
//	initair780();
	
	HAL_Delay(10);
//	Air780E_clock();

//	initair780();
//	HAL_Delay(100);
//	sendMessage(phone_num,msg);		//发送短信

/*清除记录控件信息*/
//	Record_Clear(0,3);
//	record_init();
	xl9555_io_config(XL9555_I2C_ADDR_0,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_1,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_2,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_3,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_4,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_5,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_6,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_7,0xffff, IO_SET_INPUT);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,0);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,1);
	
//	  for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
//        TX_8(arr[i]);
//    }
Record_Clear(0,3);
//	display_record();
//SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_0,dat_num_1);
//SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_0,dat_num_1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
	xl9555_io_config(XL9555_I2C_ADDR_0,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_1,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_2,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_3,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_4,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_5,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_6,0xffff, IO_SET_INPUT);
	xl9555_io_config(XL9555_I2C_ADDR_7,0xffff, IO_SET_INPUT);
		
		xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,0);
		HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,1);
		HAL_Delay(10);
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,0);
		HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,1);
		HAL_Delay(10);
		
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_6,0);
		HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_6,1);
	HAL_Delay(10);
		
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,0);
			HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,1);
	HAL_Delay(10);
	
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,0);
			HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,1);
	HAL_Delay(10);
		
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_6,0);
			HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_6,1);
	HAL_Delay(10);
		
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_7,0);
			HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_7,1);
	HAL_Delay(10);
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,0);
			HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,1);
	HAL_Delay(10);
		
				xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,0);HAL_Delay(10);
				
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,1);HAL_Delay(10);
		
			xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,0);HAL_Delay(10);
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,1);HAL_Delay(10);
		

		 size = queue_find_cmd(cmd_buffer,CMD_MAX_SIZE);                              //从缓冲区中获取一条指令         

     if(size>0&&cmd_buffer[1]!=0x07)                                              //接收到指令 ，及判断是否为开机提示
     {                                                                           
         ProcessMessage((PCTRL_MSG)cmd_buffer, size);                             //指令处理  
     }
			/*门锁开门*/		 
		 if(open_state==1&&door_state==0&&count_tim1<=open_time)
		 {
			 clock_state=1;
			 door_state=1;
			 HAL_GPIO_WritePin(Go_In_GPIO_Port,Go_In_Pin,1);
			 HAL_GPIO_WritePin(Back_In_GPIO_Port,Back_In_Pin,0);
		 }
		 else if(open_state==0&&door_state==1&&count_tim1<=open_time)
		 {
			 clock_state=1;
			 door_state=0;
			HAL_GPIO_WritePin(Go_In_GPIO_Port,Go_In_Pin,0);
			HAL_GPIO_WritePin(Back_In_GPIO_Port,Back_In_Pin,1);
		 }
		 else if(count_tim1>=open_time)
		 {
			 clock_state=0;
			 count_tim1=0;
			 verify_state=0;
			 HAL_GPIO_WritePin(Go_In_GPIO_Port,Go_In_Pin,0);
			 HAL_GPIO_WritePin(Back_In_GPIO_Port,Back_In_Pin,0);
		 }


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart == &huart1)
    {
			queue_push(res_uart1);
			HAL_UART_Receive_IT(&huart1,(u8 *)&res_uart1,1);
    }
    else if (huart == &huart2)
    {
			uart2_rx_data[uart2_rx_sta++]=res_uart2;
      HAL_UART_Receive_IT(&huart2,(u8 *)&res_uart2,1);
    }
    else if (huart == &huart3)
    {
			/*uart3_rx_sta=0x8000时 为接收完全状态*/
			if((uart3_rx_sta&0x8000)==0)
			{
				if(res_uart3==0x0d)
					uart3_rx_sta|=0x8000;
				else
				{
					uart3_rx_data[uart3_rx_sta&0x3fff]=res_uart3;
					uart3_rx_sta++;
					if(uart3_rx_sta>(USART_REC_LEN-1))uart3_rx_sta=0;
				}
			}
			else
			{
				;//当uart3_rx_sta==0x8000时不操作
			}
			HAL_UART_Receive_IT(&huart3,(u8 *)&res_uart3,1);
    }
}



/*读取io*/
void read_xl9555(void)
{
	/**/
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,0);
	for(int i =0;i<8;i++)
		data_io[i][0]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,1);
	for(int i =8;i<16;i++)
		data_io[i][0]=(xl9555_data>>(15-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,0);
	for(int i =0;i<8;i++)
		data_io[i][1]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,1);
	for(int i =8;i<16;i++)
		data_io[i][1]=(xl9555_data>>(15-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,0);
	for(int i =0;i<8;i++)
		data_io[i][2]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,1);
	for(int i =8;i<16;i++)
		data_io[i][2]=(xl9555_data>>(15-i)&&0x01);
		
		/**/
		
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,0);
	for(int i =16;i<24;i++)
		data_io[i][0]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,1);
	for(int i =24;i<32;i++)
		data_io[i][0]=(xl9555_data>>(31-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,0);
	for(int i =16;i<24;i++)
		data_io[i][1]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,1);
	for(int i =24;i<32;i++)
		data_io[i][1]=(xl9555_data>>(31-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,0);
	for(int i =16;i<24;i++)
		data_io[i][2]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,1);
	for(int i =24;i<32;i++)
		data_io[i][2]=(xl9555_data>>(31-i)&&0x01);

}

void display_record(void)
{
	u16 temp[32];
	memset(temp,0,sizeof(temp));
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,0);
	for(int i =0;i<8;i++)
		data_io[i][0]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_0,1);
	for(int i =8;i<16;i++)
		data_io[i][0]=(xl9555_data>>(15-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,0);
	for(int i =0;i<8;i++)
		data_io[i][1]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_1,1);
	for(int i =8;i<16;i++)
		data_io[i][1]=(xl9555_data>>(15-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,0);
	for(int i =0;i<8;i++)
		data_io[i][2]=(xl9555_data>>(7-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_2,1);
	for(int i =8;i<16;i++)
		data_io[i][2]=(xl9555_data>>(15-i)&&0x01);
	
		
		/**/
		
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,0);
	for(int i =16;i<24;i++)
		data_io[i][0]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_3,1);
	for(int i =24;i<32;i++)
		data_io[i][0]=(xl9555_data>>(31-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,0);
	for(int i =16;i<24;i++)
		data_io[i][1]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_4,1);
	for(int i =24;i<32;i++)
		data_io[i][1]=(xl9555_data>>(31-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,0);
	for(int i =16;i<24;i++)
		data_io[i][2]=(xl9555_data>>(23-i)&&0x01);
	
	xl9555_data=xl9555_read_port(XL9555_I2C_ADDR_5,1);
	for(int i =24;i<32;i++)
		data_io[i][2]=(xl9555_data>>(31-i)&&0x01);
		
	for(int i=0;i<32;i++)
	{
		char temp_char[3];
		if(i<10)
		{
			sprintf(temp_char,"%d",i);
			dat_tool_num[1]=temp_char[0];
		}
		else 
		{
			sprintf(temp_char,"%d",i);
			dat_tool_num[0]=temp_char[0];
			dat_tool_num[1]=temp_char[1];
		}

		temp[i] = ((data_io[i][0] << 2) + (data_io[i][1] << 1) + data_io[i][2]) & 0x07;
		switch (temp[i]) {
				case 0x00: 
					SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_0,dat_num_0);break;
				case 0x01: 
					SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_0,dat_num_1);break;
				case 0x02: 
					SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_1,dat_num_0);break;
				case 0x03: 
					SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_1,dat_num_1);break;
				case 0x04: 
					SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_0,dat_num_0);break;
				case 0x05: 
					SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_0,dat_num_1);break;
				case 0x06: 
					SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_1,dat_num_0);break;
				case 0x07: 
					SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_1,dat_num_1);break;
				default: 
					break;
		}
		HAL_Delay(10);
	}
}

/*随机数种子初始化*/
void init_rand()
{
	srand((unsigned int)(SystemCoreClock/1000));
}

void radom(u8 cap[4])
{
	int num=rand()%9000+1000;
	 cap[0] = num / 1000;         // 千位
   cap[1] = (num / 100) % 10;   // 百位
   cap[2] = (num / 10) % 10;    // 十位
   cap[3] = num % 10;           // 个位
}

void Air780E_clock(void)
{
		HAL_Delay(10);
		USART2_CLR_Buf();
		HAL_UART_Transmit(&huart2, (uint8_t *)"AT+CCLK?\r\n", strlen("AT+CCLK?\r\n"),0xFFFF); 
		HAL_Delay(100);
		for(int i=0;i<40;i++)
		{
			if(uart2_rx_data[i]==0x22)
			{
				char year_char[2]={uart2_rx_data[i+1],uart2_rx_data[i+2]};
				char month_char[2]={uart2_rx_data[i+4],uart2_rx_data[i+5]};
				char day_char[2]={uart2_rx_data[i+7],uart2_rx_data[i+8]};
				char hour_char[2]={uart2_rx_data[i+10],uart2_rx_data[i+11]};
				char min_char[2]={uart2_rx_data[i+13],uart2_rx_data[i+14]};
				char sec_char[2]={uart2_rx_data[i+16],uart2_rx_data[i+17]};
				USART2_CLR_Buf();
				break;
			}
		}
//		year=(year_char[0]-'0')*10;
//		year=year+(year_char[1]-'0');
////	  month = (month_char[0] - '0') * 10 + (month_char[1] - '0');
////	  day = (day_char[0] - '0') * 10 + (day_char[1] - '0');
////	  hour = (hour_char[0] - '0') * 10 + (hour_char[1] - '0');
////	  min = (min_char[0] - '0') * 10 + (min_char[1] - '0');
//	  sec = (sec_char[0] - '0') * 10 + (sec_char[1] - '0');
//		sscanf(year_char, "%d", &year);
//		sscanf(month_char, "%d", &month);
//		sscanf(day_char, "%d", &day);
//		sscanf(hour_char, "%d", &hour);
//		sscanf(min_char, "%d", &min);
//		sscanf(sec_char, "%d", &sec);
}

/*us级延时*/
void delay_us(u32 us)
{
	u32 delay=(HAL_RCC_GetHCLKFreq()/4000000*us);
	while(delay--)
	{
		;
	}
}
/*接收中断开启初始化*/
void Receive_IT_Init(void)
{
	HAL_UART_Receive_IT(&huart1,(u8 *)&res_uart1,1);
	HAL_UART_Receive_IT(&huart2,(u8 *)&res_uart2,1);
	HAL_UART_Receive_IT(&huart3,(u8 *)&res_uart3,1);
}
/*清除uart2buf缓存*/
void USART2_CLR_Buf(void)
{
	memset(uart2_rx_data,0,USART_REC_LEN);
	uart2_rx_sta=0;
}
/*串口接收数据处理*/
void Receive_Data_Process(void)
{
		if(uart3_rx_sta&0x8000)
	{
		if(uart3_rx_data[0]=='o'&&uart3_rx_data[1]=='k')
		{
			HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
			uart3_rx_sta=0;
		}
	}
}

/***以下函数为串口屏数据处理函数*/

void ProcessMessage( PCTRL_MSG msg, uint16 size )
{
    uint8 cmd_type = msg->cmd_type;                                                  //指令类型
    uint8 ctrl_msg = msg->ctrl_msg;                                                  //消息的类型
    uint8 control_type = msg->control_type;                                          //控件类型
    uint16 screen_id = PTR2U16(&msg->screen_id);                                     //画面ID
    uint16 control_id = PTR2U16(&msg->control_id);                                   //控件ID
    uint32 value = PTR2U32(msg->param);                                              //数值


    switch(cmd_type)
    {                                                                     
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg==MSG_GET_CURRENT_SCREEN)                                    //画面ID变化通知
            {
//                NotifyScreen(screen_id);                                            //画面切换调动的函数
            }
            else
            {
                switch(control_type)
                {
                case kCtrlButton:                                                   //按钮控件
                    NotifyButton(screen_id,control_id,msg->param[1]);                  
                    break;                                                             
                case kCtrlText:                                                     //文本控件
                    NotifyText(screen_id,control_id,msg->param);                       
                    break;                                                             
                case kCtrlProgress:                                                 //进度条控件
//                    NotifyProgress(screen_id,control_id,value);                        
                    break;                                                             
                case kCtrlSlider:                                                   //滑动条控件
//                    NotifySlider(screen_id,control_id,value);                          
                    break;                                                             
                case kCtrlMeter:                                                    //仪表控件
//                    NotifyMeter(screen_id,control_id,value);                           
                    break;                                                             
                case kCtrlMenu:                                                     //菜单控件
//                    NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);      
                    break;                                                              
                case kCtrlSelector:                                                 //选择控件
//                    NotifySelector(screen_id,control_id,msg->param[0]);                
                    break;                                                              
                case kCtrlRTC:                                                      //倒计时控件
//                    NotifyTimer(screen_id,control_id);
                    break;
                default:
                    break;
                }
            } 
            break;  
        } 
    default:
        break;
    }
}

void NotifyButton(uint16 screen_id, uint16 control_id, uint8  state)
{ 
    //按键控制曲线波形
    if(screen_id == 2)
    {
        if(control_id==2)                                                            //验证键
        {
					/**/
					if(phone_verify[0]==radom_verify[0]&&phone_verify[1]==radom_verify[1]&&phone_verify[2]==radom_verify[2]&&phone_verify[3]==radom_verify[3])
					{
						verify_state=1;
					}
					else
					{
						SetScreen(3);
					}
        }
        else if(control_id==3)                                                       //开门键
        {
					if(verify_state)
					{
						if(!open_state)
						{
							open_state=1;
							SetScreen(5);
						}
						else
						{
							open_state=0;
						}
					}
					else
					{
						;
					}
        }   
    }
     
}

void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
    if(screen_id==2&&control_id==4)                                                                 //画面ID2：文本设置和显示
    {
			if(strlen((char *)str)==11)
			{
				memcpy(phone_num,str,strlen((char *)str)+1);
				radom(radom_verify);
				read_xl9555();
			}
			else 
			{
				SetScreen(4);//验证码错误
			}
    }
		else if(screen_id==2&&control_id==5)
		{
			memcpy(phone_verify,str,strlen((char *)str));
			for(int i=0;i<4;i++)
			{
				phone_verify[i]=phone_verify[i]-'0';//将验证码赋值
			}
		}
		else
		{
			;
		}
}

/*5ms定时器*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim==&htim1)
	{
		if(clock_state)
			count_tim1++;
	}
}

/*初始化表格控件*/
//void record_init(void)
//{
//		/*设置记录控件的信息*/
//	ClearRecord(0,3);
//	SetRecord(0,3,dat_tool_num,dat_num_1,dat_num_0,dat_num_1);
//	SetRecord(0,3,dat_tool_num,dat_num_0,dat_num_0,dat_num_0);
//}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
