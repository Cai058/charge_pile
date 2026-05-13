#ifndef __EEPROM_H_
#define __EEPROM_H_

#include <stdio.h>
#include <sys.h>
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "timer.h"

#define EE_PAGE_SIZE		64			/* 页面大小(字节) */

extern void I2CeepromInit(void);
extern int writeE2promData(u32 startaddr,void* data,u32 len);
extern int readE2promData(u32 startaddr,void* data,u32 len);

#endif
