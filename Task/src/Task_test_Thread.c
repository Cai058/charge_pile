#include "Task_test_Thread.h"
#include "DiDoAi.h"
#include "PCF8563_driver.h"///by cph 0709

//extern  uint8_t volatile g_Send_Flie_FinshFlg;////by cph 0806
extern  u8 Tasks_priority[14];///by cph 0730
extern __IO float OSCPUUsage;


extern u32   Cal_Days_fileNums(void);//by cph 0710
extern u16 Read_1Hour_fileNums(u8 day_Hour,u8 time_hour);///1 ==hour,0 ==day
extern void GPRS_Reset(void);////by cph 0930
extern void ReSet4GModule_AT(void);///by cph 0930


void DisPlay_FileCount(void)
{
	u32 day_files=0;
	u16 i=0;
	int j=0;
	RTCDateTime RTCtime;

	RTC_GetDateTime(&RTCtime);
	if (RTCtime.bDays==1)
		RTCtime.bDays =30;
	else
		RTCtime.bDays -=1;
	
	if (RTCtime.bHours==0)
		RTCtime.bHours = 23;
	else
		RTCtime.bHours -=1;

	day_files = Cal_Days_fileNums();
	printf("Task_test_thread.fileSums:[%d]\r\n",day_files);
	for(i=0;i<5;i++)
	{
		j=RTCtime.bHours-i;
		if(j<0) j= 24+j;
		printf("Lst.H[%02d],files[%02d]\r\n",j,Read_1Hour_fileNums(1,j));
	}

}

/*
*********************************************************************************************************
*	函 数 名: Task_test_Thread()
*	功能说明: 测试线程
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void Task_test_Thread()
{
	//u8 static count1=0;
	OS_RESULT Led3_evt=OS_R_OK;///by cph 0930
	printf(">>>>>Start Task_test_Thread.[%d]\r\n",Tasks_priority[4]);
	while(1)
	{
		if((Workmode==NORMALMODE) && (g_TskCreate_success==1))
		{
			  #if FILE_COUNT_E2PROM
			  DisPlay_FileCount();
			  #endif 
			  Led3_evt=os_evt_wait_and(0x0001,0xFFFF);
			  if(Led3_evt==OS_R_EVT)///by cph 0930
			  {
					// GPRS_Reset();
				//ReSet4GModule_AT();
			  }
			  //printf("Led3.\r\n");
		}
		else///test mode...
		{
			//TURNLED3();
			TURNLED4();
		}
		
		//if(Workmode == NORMALMODE)///by cph 0722
		//{
		//printf("TaskLED.CPU:%5.2f%% \r\n",OSCPUUsage);
		//}	
		os_dly_wait(978);
		
	}
}

