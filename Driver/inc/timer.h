#ifndef _TIMER_H
#define _TIMER_H

#include "stm32f4xx.h"
//#include "TaskADScope.h"  //todo 
#include "RTL.H"

#ifndef u32
typedef unsigned int u32;
#endif

#ifndef u16
typedef unsigned short u16;
#endif

extern u8 faultLED ; 

/*�ⲿ����*/ //todo 
extern uint16_t Feeddogflag;
extern u32 Feeddogtime;
extern OS_TID Tid_FeedWatchdog ;
extern void ADC_sample(void);
extern u32 U32_AbsDiff(u32 a, u32 b) ; 
/*��������*/
extern void TIM3_Int_Init(u16 arr,u16 psc);
extern void TIM4_Int_Init(u16 arr,u16 psc);
extern void TIM5_Int_Init(u16 arr,u16 psc);
extern void HW_WatchdogInit(void);
extern u32  sysTickGetTick(void);
extern void delay_10us_nop(void) ;
extern 	void delay_1ms(uint32_t count);///by cph 0702
extern u32 GetSysMinuteTim(void);
extern u32 GetKeepLiveMinTim(void);
extern u32 ClearKeepLiveMinTim(void);
#endif
