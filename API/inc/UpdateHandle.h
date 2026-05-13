#ifndef __UPDATEHANDLE_H
#define __UPDATEHANDLE_H

#include  <stdarg.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <math.h>
#include "File_Config.h"
#include "ff.h"			/* FatFS文件系统模块*/
#include "usbh_bsp_msc.h"

#include "RTL.h"
#include "NetWorkHandle.h"
#include "MQTT_Handle.h"
#include "eepromHandle.h"
#include "led.h"


#define USBUPDATE		1
#define NETUPDATE		2

/*外部变量声明*/
extern uint8_t USBConnectFlag;
extern OS_TID AnalysisConf ;
extern uint8_t Connectflag;

/*外部函数声明*/
extern int get_code(void);
extern int Cal_MD5(char *path,char *res);

#endif
