#ifndef __TASKLCD_H
#define __TASKLCD_H

//#include "led.h"
#include "RTL.h"
///#include "485uart.h"
#include "usart3.h"
#include "timer.h"	

extern __task void TaskLCD(void);

extern void ExistRXDataFromUsart3(void);

#endif
