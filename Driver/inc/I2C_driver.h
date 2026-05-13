/******************************************************************************

  Copyright (C), 2001-2011, DCN Co., Ltd.

 ******************************************************************************
  File Name     : eepromrtci2cdriver.h
  Version       : Initial Draft
  Author        : lory
  Created       : 2013/8/6
  Last Modified :
  Description   : eepromrtci2cdriver.c header file
  Function List :
  History       :
  1.Date        : 2013/8/6
    Author      : lory
    Modification: Created file

******************************************************************************/

#ifndef __I2C_DRIVER_H__
#define __I2C_DRIVER_H__

#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"

#ifdef	I2CDriever_Global
#define	I2CDRIVER
#else
#define	I2CDRIVER	extern
#endif

//Define I2C GPIO                                 
#define cOutputPin          1
#define cInputPin           0

#define RCC_I2C			RCC_AHB1Periph_GPIOH								/* RCC ±÷”≈‰÷√ */

#define RTC_GPIO_PORT_I2C	GPIOH												/* GPIO≈‰÷√ */
#define GPIO_PIN_SCL	GPIO_Pin_7
#define GPIO_PIN_SDA	GPIO_Pin_8

#define	mI2CClockHigh()		GPIO_SetBits(RTC_GPIO_PORT_I2C, GPIO_PIN_SCL)		/* ∫Ø ˝≈‰÷√ */
#define	mI2CClockLow()		GPIO_ResetBits(RTC_GPIO_PORT_I2C, GPIO_PIN_SCL)
#define	mI2CDataHigh()		GPIO_SetBits(RTC_GPIO_PORT_I2C, GPIO_PIN_SDA)
#define	mI2CDataLow()		GPIO_ResetBits(RTC_GPIO_PORT_I2C, GPIO_PIN_SDA)
#define	mI2CReadData()		GPIO_ReadInputDataBit(RTC_GPIO_PORT_I2C, GPIO_PIN_SDA)

I2CDRIVER void		bsp_InitI2C(void);
I2CDRIVER void		sI2CBitStart(void);
I2CDRIVER void		sI2CBitStop(void);
I2CDRIVER uint8_t	sI2CBitIn(void);
I2CDRIVER uint8_t	sI2CByteOut(uint8_t data);
I2CDRIVER uint8_t	sI2CByteIn(void);
I2CDRIVER void		sWriteACK(void);
I2CDRIVER void		sWriteNAK(void);
I2CDRIVER void		sDelay2us(void);
#endif /* __EEPROMRTCI2CDRIVER_H__ */
