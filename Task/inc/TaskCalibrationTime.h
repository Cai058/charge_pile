#ifndef __TASKCALIBRATIONTIOME_H
#define __TASKCALIBRATIONTIOME_H

#include "MQTT_Handle.h"
#include "timer.h"	
#include "PCF8563_driver.h"
/*宏定义*/

/*提供给外部的函数*/
extern __task void TaskCalibrationTime(void);

/*外部变量*/
extern uint16_t Feeddogflag;///by cph 0517
extern OS_MUT Mutpublish;
extern int rssi;
extern char Addr[20];
extern char Port[20]; 
/*外部函数*/
extern void SystemReboot(void);


#endif
