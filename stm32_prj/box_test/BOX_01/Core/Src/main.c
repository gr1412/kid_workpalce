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
#include "i2c.h"
#include "rtc.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "xl9555.h"
#include "cmd_queue.h"
#include "hmi_kid_uart.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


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



/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
u8 res_uart1,res_uart2,res_uart3;
u8 uart1_rx_data[USART_REC_LEN],uart2_rx_data[USART_REC_LEN],uart3_rx_data[USART_REC_LEN];
u8 point2;

u16 uart1_rx_sta=0;
u16 uart2_rx_sta=0;
u16 uart3_rx_sta=0;  //接收状态标记

u8 main_code[]="code is running!";

RTC_DateTypeDef GetData;  //获取日期结构体

RTC_TimeTypeDef GetTime;   //获取时间结构体

extern u8 input_values[8][2];

int fputc(int ch,FILE *f){
 uint8_t temp[1]={ch};
 HAL_UART_Transmit(&huart1,temp,1,2);
 return ch;
}


/* USER CODE END 0 */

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
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
//  MX_USART3_UART_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
	if (XL9555_Init(&hi2c1) != HAL_OK)
    {
//        // 初始化失败处理
//        while (1);
    }
	HAL_UART_Receive_IT(&huart1,&res_uart1,1);
		//等待发送完成
	while(huart1.gState != HAL_UART_STATE_READY){};
		
	HAL_UART_Receive_IT(&huart2,&res_uart2,1);
			//等待发送完成
	while(huart2.gState != HAL_UART_STATE_READY){};
		
	HAL_UART_Receive_IT(&huart3,&res_uart3,1);
//			//等待发送完成
//	while(huart3.gState != HAL_UART_STATE_READY){};

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		// 读取输入值
        if (XL9555_Read_Input(&hi2c1) != HAL_OK)
        {
            // 读取失败处理
//            while (1);
        }
				for (int i = 0; i < 8; i++)
        {
            // 打印每个芯片的输入值
            printf("Chip %d: Port0 = 0x%02X, Port1 = 0x%02X\n", i, input_values[i][0], input_values[i][1]);
        }

        HAL_Delay(1000); // 每秒读取一次
		
//		if(uart1_rx_sta & 0x8000)			//仅仅在uart1_rx_sta==0x8000时会触发
//		{
//			HAL_UART_Transmit_IT(&huart1,uart1_rx_data,uart1_rx_sta&0x7FFF);
//			while(huart1.gState != HAL_UART_STATE_READY){};
//			if(uart1_rx_data[0]=='1')
//			{
//				HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
//			}
//			uart1_rx_sta=0;
//			}
//		if(uart3_rx_sta & 0x8000)			//仅仅在uart3_rx_sta==0x8000时会触发
//		{
//			HAL_UART_Transmit_IT(&huart1,uart3_rx_data,uart1_rx_sta&0x7FFF);
//			while(huart1.gState != HAL_UART_STATE_READY){};
//			if(uart3_rx_data[0]=='o'&&uart3_rx_data[1]=='k')
//			{
//				HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
//			}
//			uart1_rx_sta=0;
//			}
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
    /* 判断是哪个串口触发的中断 */
    if(huart ->Instance == USART1)
    {
			queue_push(res_uart1);
				//等待下一次接收中断
			HAL_UART_Receive_IT(&huart1,&res_uart1,1);
    }
		
		    /* 判断是哪个串口触发的中断 */
    if(huart ->Instance == USART2)
    {
				//等待下一次接收中断
			HAL_UART_Receive_IT(&huart2,&res_uart2,1);
    }
		
		    /* 判断是哪个串口触发的中断 */
    if(huart ->Instance == USART3)//
    {
					if((uart3_rx_sta&0x8000)==0)//接收未完成
		{
			if(uart3_rx_sta&0x4000)//接收到了0x0d
			{
				if(uart3_rx_data[0]!=0x0a)uart3_rx_sta=0;//接收错误,重新开始
				else uart3_rx_sta|=0x8000;	//接收完成了 
			}
			else //还没收到0X0D
			{	
				if(res_uart3==0x0d)uart3_rx_sta|=0x4000;
				else
				{
					uart3_rx_data[uart3_rx_sta&0X3FFF]=res_uart3 ;
					uart3_rx_sta++;
					if(uart3_rx_sta>(USART_REC_LEN-1))uart3_rx_sta=0;//接收数据错误,重新开始接收	  
				}		 
			}
		}
				//等待下一次接收中断
			HAL_UART_Receive_IT(&huart3,&res_uart3,1);
    }
}


void USART2_CLR_Buf(void)                           // 串口缓存清理
{
	memset(uart2_rx_data, 0, USART_REC_LEN);      //清空
  point2 = 0;                    
}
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
