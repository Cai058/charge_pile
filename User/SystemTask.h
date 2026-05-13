#ifndef __SYSTEMTASK_H
#define __SYSTEMTASK_H
#include <RTL.h>
#include <stdint.h>
//#include <poolchunk.h>


#include "TaskGprsSendRecv.h"
#include "TaskSaveDeviceData.h"
#include "TaskCalibrationTime.h"
#include "TaskDebugUART.h"
#include "TaskFeedWatchdog.h"
#include "Task_test_Thread.h"
#include "TaskDiDoAi_Temp.h"
#include "TaskAnalysisConf.h"
#include "TaskADScope.h"
#include "TaskRecognition.h"///by cph 0622
#include "TaskLCD.h"
#include "TaskOperation_485.h"// hzl 10.11

typedef struct SystemTaskStruct{
	/**
	*数据发送接收任务
	*/
	void (* TaskGprsSendRecv)(void);
	
	/**
	*配置文件解析任务
	*/
	void (*Task_4GAnalysisConf)(void);///by cph 0716

	/**
	*数据保存任务
	*/
	void (*TaskSaveDeviceData)(void);

	/**
	*对时	任务
	*/
	void (*TaskCalibrationTime)(void);

	/**
	*485从机任务
	*/

	void (*TaskOperation_485)(void);

	/**
	*喂狗任务
	*/
	void (*TaskFeedWatchdog)(void);
  void (*TaskDiDOAi_Temp)(void);//by cph 0722
	/**
	*串口调试任务
	*/
	void (*TaskDebugUART)(void);

	/**
	*压缩和解压
	*/
	void (*TaskComPressUncompress)(void);
	
	/**
	*LED
	*/
	void (*Task_test_Thread)(void);
	
	/**
	*AD录波
	*/
	void (*TaskADScope)(void);
	
	/**
	*AD录波保存数据
	*/
	void (*TaskADScopeSaveFile)(void);
	///识别任务
	void (*Task_Recognition)(void);///by cph 0622 
	void (*TaskLCD)(void);///by cph 0702
		
}SystemTask;

typedef struct SystemTaskStruct_1{
	void (*TaskSaveDeviceData)(void);
	void (*TaskDebugUART)(void);
	void (*TaskComPressUncompress)(void);
	void (*Task_test_Thread)(void);
	void (*TaskEventRecord)(void);
	void (*TaskFeedWatchdog)(void);
	void (*TaskLCD)(void);
}SystemTask_1;

typedef struct SystemTaskStruct_2{

	void (* TaskGprsSendRecv)(void);
	void (*Task_4GAnalysisConf)(void);///by cph 0716
	void (*TaskCalibrationTime)(void);
	void (*TaskDiDOAi_Temp)(void);///by cph 0722
	void (*TaskADScope)(void);
	void (*TaskADScopeSaveFile)(void);
	void (*TaskOperation_485)(void);
	void (*TaskTCPMain)(void);
	void (*Task_Recognition)(void);///by cph 0622
	
}SystemTask_2;


extern void AppTaskCreate_1 (SystemTask_1 *SysTask,uint8_t mode);
extern void AppTaskCreate_2 (SystemTask_2 *SysTask,uint8_t mode);


extern OS_TID Tid_LEDTestAPP;
extern OS_TID Tid_GprsSendRecv;
extern OS_TID Tid_AnalysisConf ;
extern OS_TID Tid_SaveDeviceData ;
extern OS_TID Tid_CalibrationTime ;
extern OS_TID Tid_Operation_485 ;
extern OS_TID Tid_FeedWatchdog;
extern OS_TID Tid_DebugUART;
extern OS_TID Tid_EventRecord;
extern OS_TID Tid_ADScopeAPP;
extern OS_TID Tid_ADScopeSaveFileAPP;
extern OS_TID TCPMainAPP;
extern OS_TID TCPTimeTickAPP;
extern OS_TID TCPRevHandleAPP;
extern OS_TID Tid_DiDoAi;
extern OS_TID Tid_Recognition;////by cph 0622

extern uint8_t commitMethod;


#endif


