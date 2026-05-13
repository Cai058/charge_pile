#ifndef __SAVELOG_H__
#define __SAVELOG_H__
#include <stdbool.h>
#include <RTL.h>
#include "GlobalDefine.h"

extern OS_MUT FileMutex;///by cph 0811
extern  char SaveLogBuff[1024];////by cph 0915

extern uint8_t g_TskCreate_success ;//by cph 0811
extern void SaveLog(char *Contex,const char *LogPath,u8 info_type);///by cph 0811
extern u8 SaveLog_toNandFlash(char *Contex,u8 info_type);///by cph 0914


/*
*SAVELOG -- 保存日志宏控
*@x : 模式选择，0：直接打印，调试阶段可以设置为0。 1: 直接写入日志文件，写入有利于诊断异常的信息
*@Contex：需写入的内容
*@LogPath: 每个模块的日志存储位置，由调用者确定，但必须存储在"N0:\\Log"目录下
*#使用方法：
*(0)初始化SaveLogInit()；
*(1)调用者在该宏上在封装一次，以减少代码编写量，最好每个模块封装一个。视具体情况定
*(2)配置SAVELOG的三个参数：
*如：封PackLog
*#define  PackLogTest(format, Args...)   SAVELOG(1, "N0:\\Log\\Packprag.log", format, ##Args)
*调用方式：
*PackLogTest("This is test log \r\n");
*/
//#define  _2GLogTest(format, Args...)   SAVELOG(1, "N0:\\Log\\ERROR2GError.log", format, ##Args)
//#define  MQTTLogTest(format, Args...)  SAVELOG(1, "N0:\\Log\\ERRORMQTTError.log", format, ##Args)
//#define  PackLog(format, Args...)  	   SAVELOG(1, "N0:\\Log\\PackPrag.log", format, ##Args)
//#define  GetFileLog(format, Args...)   SAVELOG(1, "N0:\\Log\\GetFileLog.log", format, ##Args)
//#define  ErrorRebootTest(format, Args...) SAVELOG(1, "N0:\\SendData\\ERRORRebootError.log", format, ##Args)
//#define  ReadConfigLog(format, Args...)	  SAVELOG(1,"N0:\\Log\\ReadConfigError.log", format, ##Args)
//#define  NANDFlashLog(format, Args...)	  SAVELOG(1,"N0:\\Log\\NandFlashError.log", format, ##Args)


#define  RTC_FLASH_MEM_Log(format, Args...)	  	SAVELOG(1,format,##Args)
#define  SYS_general_Log(format, Args...)	  	SAVELOG(0,format,##Args)///by cph 0915
#define  SYS_ERR_Log(format, Args...)	  		SAVELOG(1,format,##Args)///by cph 0915

///by cph 0811
//if(g_TskCreate_success ==1)\
//{os_mut_wait(&FileMutex, 2000);}\
//if(g_TskCreate_success ==1)\
//{os_mut_release(&FileMutex);}\

/*
#define SAVELOG(x, LogPath , format, Args...)\
  {\
	memset(SaveLogBuff, 0, sizeof(SaveLogBuff));\
	sprintf(SaveLogBuff, "[FILE]:%s,[LINE]:%d,[Msg]:"format"", __FILE__, __LINE__, ##Args);\
	SaveLog(SaveLogBuff,LogPath,x);\
  }

*/
#define SAVELOG(x, format, Args...)\
  {\
	memset(SaveLogBuff, 0, sizeof(SaveLogBuff));\
	sprintf(SaveLogBuff, "[FILE]:%s,[LINE]:%d,[Msg]:"format"", __FILE__, __LINE__, ##Args);\
	SaveLog_toNandFlash(SaveLogBuff,x);\
  }


#endif






