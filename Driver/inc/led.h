#ifndef _LED_H_
#define _LED_H_

#include "stm32f4xx_gpio.h"
#include "GlobalDefine.h"

//#define LED5_ON() GPIO_SetBits(GPIOE,GPIO_Pin_6)
#define LED4_ON() GPIO_SetBits(GPIOB,GPIO_Pin_11)
#define LED3_ON() GPIO_SetBits(GPIOB,GPIO_Pin_10)
#define LED2_ON() GPIO_SetBits(GPIOE,GPIO_Pin_3)
#define LED1_ON() GPIO_SetBits(GPIOE,GPIO_Pin_2)

//#define LED5_OFF() GPIO_ResetBits(GPIOE,GPIO_Pin_6)
#define LED4_OFF() GPIO_ResetBits(GPIOB,GPIO_Pin_11)
#define LED3_OFF() GPIO_ResetBits(GPIOB,GPIO_Pin_10)
#define LED2_OFF() GPIO_ResetBits(GPIOE,GPIO_Pin_3)
#define LED1_OFF() GPIO_ResetBits(GPIOE,GPIO_Pin_2)

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
#define ONRED           1 
#define ONGREEN         2

#define BLUE_ON()        GPIO_SetBits(GPIOB,GPIO_Pin_11)
#define GREEN_ON()      GPIO_SetBits(GPIOB,GPIO_Pin_10)
#define RED_ON()        GPIO_SetBits(GPIOB,GPIO_Pin_5)


#define BLUE_OFF()      GPIO_ResetBits(GPIOB,GPIO_Pin_11)
#define GREEN_OFF()     GPIO_ResetBits(GPIOB,GPIO_Pin_10)
#define RED_OFF()       GPIO_ResetBits(GPIOB,GPIO_Pin_5)

#define TURNRED()  GPIOB->ODR ^= GPIO_Pin_5
//#define TURNLED5() GPIOE->ODR ^= GPIO_Pin_6
#define TURNLED4() GPIOB->ODR ^= GPIO_Pin_11
#define TURNLED3() GPIOB->ODR ^= GPIO_Pin_10
//#define TURNLED2() GPIOE->ODR ^= GPIO_Pin_3
//#define TURNLED1() GPIOE->ODR ^= GPIO_Pin_2

#define VBUS_SET() GPIO_SetBits(GPIOD,GPIO_Pin_13)///add by  cph


/*��������*/
extern void LEDGPIOInit(void);
extern void LEDGPIOInit_GD32f450(void);
extern void Ctrl_LED_light( u8 num );
extern void test_ON_All( void );

#endif
