#ifndef __TASKSAVEDEVICEDATA_H
#define __TASKSAVEDEVICEDATA_H
#include <math.h>
#include <stdint.h>
#include "meterHandle.h"
#include "TaskEventRecord.h"
#include "TaskRecognition.h"///by cph 0622
#include "timer.h"	
/*�ṩ���ⲿ�ı���*/
extern __task void TaskSaveDeviceData(void);
extern void eepromHandle(void);
extern int is_float_invalid(float val) ;
/*�ⲿ����*/
extern uint8_t Systemrebootflag;
extern PARAMS ParamsStruct;

extern OS_MUT MutReadIC;
#endif

