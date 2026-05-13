#include "TaskFeedWatchdog.h"

extern __IO float OSCPUUsage;
extern  u8 Tasks_priority[14];///by cph 0730

/*
*********************************************************************************************************
*	�� �� ��: TaskFeedWatchdog()
*	����˵��: ���Ź�ι������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
__task void TaskFeedWatchdog(void)
{
	OS_RESULT feedresult;
	
	//DEBUGPRINT("FeedDog Timing Begins	\r\n");
	printf(">>>>>Start TaskFeedWatchdog.[%d]\r\n",Tasks_priority[3]);
	Feeddogtime=sysTickGetTick();
	while(1)
	{
	
		DEBUGPRINT("Thread.feedwatchdong.\r\n");
		feedresult=os_evt_wait_and(0x0001,0xFFFF);
		
		if(feedresult==OS_R_EVT)
		{
			printf("No feeddog,Please reboot.Feeddogflag = 0x%04x\r\n",Feeddogflag);
			SystemReboot();			
		}
		os_dly_wait(12000);
	}	
}

