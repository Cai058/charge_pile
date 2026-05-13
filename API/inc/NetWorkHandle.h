#ifndef __NETWORKHANDLE_H
#define __NETWORKHANDLE_H

#include "2GModuleHandle.h"
#include "ETHModuleHandle.h"
#include "MQTT_Handle.h"
#include "eeprom.h"//add  by hzl  0813

extern void Device_Net_State_log(void);//by cph 0715
extern int GetNetTime(char *timestr);
extern int GetServerIP(char *IPaddr,char *port);
extern int GetDemolish(void);
#endif
