#ifndef __TASKFEEDWATCHDOG_H
#define __TASKFEEDWATCHDOG_H

#include "stm32f4xx.h"
#include "SaveLog.h"
#include "eeprom.h"
#include "timer.h"	

extern void SystemReboot(void);
extern __task void TaskFeedWatchdog(void);
#endif



