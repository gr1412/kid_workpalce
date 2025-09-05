#ifndef __TIMER_H
#define __TIMER_H	 
#include "sys.h"  



extern TIM_HandleTypeDef TIM1_Handler;      //定时器句柄
extern TIM_HandleTypeDef TIM2_Handler;      //定时器句柄
extern TIM_HandleTypeDef TIM6_Handler;      //定时器句柄
extern TIM_HandleTypeDef TIM7_Handler;      //定时器句柄
extern TIM_HandleTypeDef TIM15_Handler;      //定时器句柄
extern TIM_HandleTypeDef TIM16_Handler;      //定时器句柄

extern u16 TIM1_FLAG;
extern u16 TIM2_FLAG;
extern u16 TIM6_FLAG;
extern u16 TIM7_FLAG;
extern u16 TIM15_FLAG;
extern u16 TIM16_FLAG;

extern u16 TIM1_Timing;
extern u16 TIM2_Timing;
extern u16 TIM6_Timing;
extern u16 TIM7_Timing;
extern u16 TIM15_Timing;
extern u16 TIM16_Timing;



void TIM1_Init(u16 arr, u16 psc);
void TIM2_Init(u16 arr, u16 psc);
void TIM6_Init(u16 arr, u16 psc);
void TIM7_Init(u16 arr, u16 psc);
void TIM15_Init(u16 arr, u16 psc);
void TIM16_Init(u16 arr, u16 psc);



#endif
