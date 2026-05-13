#ifndef __DIDOAI_H_
#define __DIDOAI_H_

#include "stm32f4xx_gpio.h"
#include "GlobalDefine.h"/////by cph 0830

#define AI_SW_A	  GPIO_Pin_13
#define AI_SW_B	  GPIO_Pin_14
#define AI_SW_C   GPIO_Pin_15

#define AI_SW_A_0()	    GPIO_ResetBits(GPIOH, AI_SW_A)
#define AI_SW_A_1()	    GPIO_SetBits(GPIOH, AI_SW_A)
#define AI_SW_B_0()	    GPIO_ResetBits(GPIOH, AI_SW_B)
#define AI_SW_B_1()	    GPIO_SetBits(GPIOH, AI_SW_B)
#define AI_SW_C_0()	    GPIO_ResetBits(GPIOH, AI_SW_C)
#define AI_SW_C_1()	    GPIO_SetBits(GPIOH, AI_SW_C)

//#define RELAY_A	  	GPIO_Pin_4
#define RELAY_B		GPIO_Pin_3

#if(SHIDIAN_SPI==1)////by cph 0830
#define RELAY_C	  	GPIO_Pin_4////>>>==AAA by cph 0830
#else
#define RELAY_C	  	GPIO_Pin_5////>>>==AAA by cph 0830
#endif 


#define DI1				GPIO_Pin_6
#define DI2				GPIO_Pin_7

//#define ON_RELAY_A()	  GPIO_SetBits(GPIOB, RELAY_A)
//#define OFF_RELAY_A()	  GPIO_ResetBits(GPIOB, RELAY_A)

#define ON_RELAY_B()	  GPIO_SetBits(GPIOB, RELAY_B)
#define OFF_RELAY_B()	  GPIO_ResetBits(GPIOB, RELAY_B)

#define ON_RELAY_C()	  GPIO_SetBits(GPIOB, RELAY_C)
#define OFF_RELAY_C()	  GPIO_ResetBits(GPIOB, RELAY_C)

#define READ_DI1()       	GPIO_ReadInputDataBit(GPIOB, DI1) 
#define READ_DI2()		 	GPIO_ReadInputDataBit(GPIOB, DI2) 

/*º¯ÊýÉùÃ÷*/
extern void DiDoAiGPIOInit(void);
extern float fCurrentTemp[4];
extern void testRelayPwrOnOff(void) ; 
extern void relayInit(void) ;
extern void relayPwrOn(void) ; 
extern void relayPwrOff(void) ;
extern void SelectCorrespondingPhase( u8 typ ) ; 
#endif
