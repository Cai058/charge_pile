#ifndef _ADC_H_
#define _ADC_H_

#include "stm32f4xx_rcc.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_tim.h"
#include "stm32f4xx_adc.h"
#include "stm32f4xx_dma.h"
#include "misc.h"
#include <stdio.h>

typedef __IO uint16_t vu16;	
	
#define ADC_RESLUTION 4095//4096 - 1
#define ADC_VREF_P 3.300f
#define ADC_VREF_N 0.000f
	
/*
*define Sample conut of  every channel.
*每个通道的采样次数
*/
#define N 4
/*
*define ADC channel.
*定义通道数量= 6个电压电流+ 1个AI外部采样 = 7
*/
#define M 7
/*定义 ADC转换精度，扩大倍数
* 1/MULTI_TIMES v级别
*/
#define MULTI_TIMES 10000

#define getAIpointNumber 16000 //8600>>>16000

/*本函数对外的引用部分*/
extern void ADCInit(void);

extern u16 ADCGetChannelVal(u8 channel);

extern void ADCFilter(void);

extern vu16 After_filter[M];

/*从其引用的函数或者变量*/
extern u16 hisLCwaveCnter;

#endif
