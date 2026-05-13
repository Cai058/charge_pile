#include "SystemTask.h"
#include <stdint.h>
#include <RTL.h>
//#include "poolchunk.h"
#include "GlobalDefine.h"
#include "TaskGprsSendRecv.h"
#include "transport.h"
#include "TaskAnalysisConf.h"

/*��������*/
static uint64_t AppTaskRecognitionStk[4096/8] 		 		__attribute__((at(0x10000000)));  		  	//8K///by cph 0622
static uint64_t AppTaskAnalysisConfStk[8192/8] 	 			__attribute__((at(0x10000000+1024*4)));   	//__attribute__((at(0x10000000+1024*4))); //4K
static uint64_t AppTaskSaveDeviceDataStk[8192/8] ;			//__attribute__((at(0x10000000+1024*6))); 	//4K
static uint64_t AppTaskCalibratTimeStk[2048/8] 				__attribute__((at(0x10000000+1024*12)));  	//2K
static uint64_t AppTaskWatchdogStk[1024/8]	  				__attribute__((at(0x10000000+1024*14)));  	//1K
static uint64_t AppTaskDebugUARTStk[2048/8];	
static uint64_t AppTaskLEDStk[1024/8] ;						//  __attribute__((at(0x10000000+1024*15)));   //1K
static uint64_t AppTask_2G_SendRecvStk[8192/8]   			__attribute__((at(0x10000000+1024*15)));       //8K
//static uint64_t AppTask_2G_SendRecvStk[8192/8]; 
static uint64_t	AppTaskEventStk[4096/8] ;					//__attribute__((at(0x10000000+1024*24)));     //4K 
//static uint64_t AppTaskADScopeStk[4096/8];
//static uint64_t AppTaskADScopeSaveFileStk[4096/8];
//static uint64_t AppTaskDiDoAiStk[2048/8];////by cph 0622
static uint64_t AppTaskLCDStk[1024/8] ;///by cph 0702
static uint64_t AppTask_485_Stk[4096/8];// hzl 9.26


OS_TID Tid_LEDTestAPP;////by cph 0716
OS_TID Tid_GprsSendRecv;
OS_TID Tid_AnalysisConf ;
OS_TID Tid_SaveDeviceData ;
OS_TID Tid_CalibrationTime ;
OS_TID Tid_Operation_485 ;
OS_TID Tid_FeedWatchdog;
OS_TID Tid_DebugUART;
OS_TID Tid_EventRecord;
OS_TID Tid_ADScopeAPP;
OS_TID Tid_ADScopeSaveFileAPP;

//OS_TID TCPMainAPP;
//OS_TID TCPTimeTickAPP;
//OS_TID TCPRevHandleAPP;
OS_TID Tid_DiDoAi;
OS_TID Tid_Recognition;///by cph 0622
OS_TID Tid_Lcd;///by cph 0702

__task void AppTaskStatistic (void);
OS_TID HandleTaskStat = NULL;

//
__IO uint8_t   OSStatRdy;        //
__IO uint32_t  OSIdleCtr;        //
__IO float     OSCPUUsage;       //cpu
uint32_t       OSIdleCtrMax;     // 1s
uint32_t       OSIdleCtrRun;     // 1s

////By cph 0730
#define TSK_4G_SEND 		11
#define TSK_4G_ANALY 		12
#define TSK_RD_CHIP 		10
#define TSK_DEBUG_UART	 	2

#define TSK_EVENT_RECORD 	5

#define TSK_FEED_DOG 		13
#define TSK_TEST_THREAD 	8 
#define TSK_CALI_TIME	 	4
#define Task_RECON			3 // hzl 11.26

#define Task_AD_SCOPE		7///by cph 0826
#define Task_Save_SCOPE		9
#define Task_DIDO_Temp		8/////by cph 0826

#define Task_Lcd			14//by cph 0812
#define Task_485			6//by hzl 0926

////By cph 0730

u8 Tasks_priority[14]={TSK_RD_CHIP,TSK_DEBUG_UART,TSK_EVENT_RECORD,TSK_FEED_DOG,//3///
					  TSK_TEST_THREAD,TSK_4G_SEND,TSK_4G_ANALY,TSK_CALI_TIME,///7
					  Task_RECON,Task_AD_SCOPE,Task_Save_SCOPE,Task_DIDO_Temp,Task_Lcd,Task_485};//12
////By cph 0730


///
void AppTaskCreate_1 (SystemTask_1 *SysTask,uint8_t mode);
void AppTaskCreate_2 (SystemTask_2 *SysTask,uint8_t mode);


/*
*********************************************************************************************************
*	AppTaskStatistic
*********************************************************************************************************
*/
void  OSStatInit (void)
{
	OSStatRdy = FALSE;
    os_dly_wait(2u);         
    //__disable_irq();
    OSIdleCtr    = 0uL;      
	//__enable_irq();
    os_dly_wait(100);      
   	//__disable_irq();
    OSIdleCtrMax = OSIdleCtr;  
    OSStatRdy    = TRUE;
	//__enable_irq();
}

__task void  AppTaskStatistic (void)
{
    while (OSStatRdy == FALSE) 
	{
        os_dly_wait(200);    
    }

    OSIdleCtrMax /= 100uL;
    if (OSIdleCtrMax == 0uL) 
		{
        OSCPUUsage = 0u;
    }
	
    //__disable_irq();
    OSIdleCtr = OSIdleCtrMax * 100uL; 
	//__enable_irq();
	
    for (;;) 
	{
        //__disable_irq();
        OSIdleCtrRun = OSIdleCtr;   
        OSIdleCtr    = 0uL;         
       	//__enable_irq();         
        OSCPUUsage   = (100uL - (float)OSIdleCtrRun / OSIdleCtrMax);
		
		//printf("CPU:%5.2f%% \r\n",OSCPUUsage);
        os_dly_wait(100);        
    }
}


/*
*********************************************************************************************************
*	�� �� ��: AppTaskCreate_1
*	����˵��: ��������
*	��    ��: ��
*	�� �� ֵ: ��
*********************************************************************************************************
*/

void AppTaskCreate_1 (SystemTask_1 *SysTask,uint8_t mode)
{		
/*
	//���ȴ���ͳ������//by cph 0607
	HandleTaskStat = os_tsk_create_user(AppTaskStatistic,       //
	                                    1,                      //
					                    &AppTaskStatStk,        //
					                    sizeof(AppTaskStatStk)); //
	OSStatInit();
*/
	//-------------------------------------------------------------//
	if(mode==NORMALMODE)
	{
		Tid_SaveDeviceData = os_tsk_create_user(SysTask->TaskSaveDeviceData,////2000
										  Tasks_priority[0], //
										  &AppTaskSaveDeviceDataStk,
										  sizeof(AppTaskSaveDeviceDataStk));
		
		Tid_DebugUART =    os_tsk_create_user(SysTask->TaskDebugUART,///50
										  Tasks_priority[1],
										  &AppTaskDebugUARTStk,
										  sizeof(AppTaskDebugUARTStk));

	#if 0	
		Tid_EventRecord =   os_tsk_create_user(SysTask->TaskEventRecord,///1000
										  Tasks_priority[2],
										  &AppTaskEventStk,
										  sizeof(AppTaskEventStk));
	#endif	

		Tid_FeedWatchdog = os_tsk_create_user(SysTask->TaskFeedWatchdog,
										  Tasks_priority[3],
										  &AppTaskWatchdogStk,
										  sizeof(AppTaskWatchdogStk));
		
		if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN))///by cph 0723
		{						  
			// Tid_LEDTestAPP = os_tsk_create_user(SysTask->Task_test_Thread,///800
			// 							  Tasks_priority[4],
			// 							  &AppTaskLEDStk,
			// 							  sizeof(AppTaskLEDStk));
		}
		else if((HWVersion >=G060_5A_SHIDIAN_LCD)  &&( HWVersion <=G061_2_400A_ANDIAN_LCD))////LCD  by cph 0702
		{
			// Tid_Lcd = os_tsk_create_user(SysTask->TaskLCD,////1500
			// 							  Tasks_priority[12],///by cph 0818
			// 							  &AppTaskLCDStk,
			// 							  sizeof(AppTaskLCDStk));
		}
								  
	}
	else if(Workmode==TESTMODE)
	{
		Tid_DebugUART =    os_tsk_create_user(SysTask->TaskDebugUART,
										  4,
										  &AppTaskDebugUARTStk,
										  sizeof(AppTaskDebugUARTStk));
		if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN))///by cph 0702
		{	
			Tid_LEDTestAPP = os_tsk_create_user(SysTask->Task_test_Thread,
										    2,
										    &AppTaskLEDStk,
										    sizeof(AppTaskLEDStk));
		}
		else if((HWVersion >=G060_5A_SHIDIAN_LCD)&&( HWVersion <=G061_2_400A_ANDIAN_LCD))////LCD  by cph 0702
		{
			Tid_Lcd = os_tsk_create_user(SysTask->TaskLCD,
										  3,
										  &AppTaskLCDStk,
										  sizeof(AppTaskLCDStk));
		}
	}
}


void AppTaskCreate_2 (SystemTask_2 *SysTask,uint8_t mode)
{
	if(mode==NORMALMODE)
	{
		/////4G send--------------------------------------------
		////һ��һ����
		if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN_LCD))///by cph 0702
		{
			Tid_AnalysisConf = os_tsk_create_user(SysTask->Task_4GAnalysisConf,///by cph 0716.////4000
											  Tasks_priority[6],
											  &AppTaskAnalysisConfStk,
											  sizeof(AppTaskAnalysisConfStk));

			Tid_GprsSendRecv = os_tsk_create_user(SysTask->TaskGprsSendRecv,///900
											  Tasks_priority[5],
											  &AppTask_2G_SendRecvStk,
											  sizeof(AppTask_2G_SendRecvStk));
			#if  0
			Tid_CalibrationTime = os_tsk_create_user(SysTask->TaskCalibrationTime,///800
											  Tasks_priority[7],
											  &AppTaskCalibratTimeStk,
											  sizeof(AppTaskCalibratTimeStk));
			

			Tid_Operation_485=	os_tsk_create_user(SysTask->TaskOperation_485,////by zl 0716////2000
													Tasks_priority[13],
													&AppTask_485_Stk,
													sizeof(AppTask_485_Stk));		
			#endif	
		}
		
		#if  0
		////ʶ��TASK-----///by cph 0702
		if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD )|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///By cph 0702
		{
				Tid_Recognition = os_tsk_create_user(SysTask->Task_Recognition,///800
											  Tasks_priority[8],
											  &AppTaskRecognitionStk,
											  sizeof(AppTaskRecognitionStk));///by cph 0622	
		}

		
		////����TASK ----///by cph 0702
		if((HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN)
		||(HWVersion ==G061_5A_ANDIAN_LCD )|| (HWVersion == G061_2_400A_ANDIAN_LCD))///By cph 0609
		{
				Tid_ADScopeAPP  = os_tsk_create_user(SysTask->TaskADScope,///10
											  Tasks_priority[9],
											  &AppTaskADScopeStk,
											  sizeof(AppTaskADScopeStk));

				Tid_ADScopeSaveFileAPP = os_tsk_create_user(SysTask->TaskADScopeSaveFile,///100
											  Tasks_priority[10],
											  &AppTaskADScopeSaveFileStk,
											  sizeof(AppTaskADScopeSaveFileStk));

				Tid_DiDoAi =   os_tsk_create_user(SysTask->TaskDiDOAi_Temp,////by zl 0716////2000
											  Tasks_priority[11],
											  &AppTaskDiDoAiStk,
											  sizeof(AppTaskDiDoAiStk));
		}
		#endif
										  
	}
}





