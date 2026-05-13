#include "TaskLCD.h"



void ExistRXDataFromUsart3(void);
extern USARTBUFF_T     g_tF030Buff ;
extern u8 Tasks_priority[14];////by cph 0812
extern OS_MUT MutReadIC;////by cph 0812

/*
*********************************************************************************************************
*	函 数 名: TaskLCD()
*	功能说明: 测试LCD 
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskLCD(void)
{
	//static u32 SendF103delay;
	//SendF103delay=sysTickGetTick();
	printf(">>>>>Start TaskLCD.[%d]\r\n",Tasks_priority[12]);
	while(1)
	{
	//	printf("Thead.LCD>>Rev cmd and send ELE data to F030.\r\n");
		ExistRXDataFromUsart3();//等待F030请求数据 收到请求返回
		os_dly_wait(13250);
		
	}
}

void ExistRXDataFromUsart3(void)
{
	u16 crccode=0;
	u8 crcL=0,crcH=0;

	if(_F030Revflag==1)
	{
		if((g_tF030Buff.RxBuf[4]==0x04)&&(g_tF030Buff.RxBuf[6]==0x01))//请求电气量数据
		{
			crccode=GetCRC16(&g_tF030Buff.RxBuf[6],g_tF030Buff.RxBuf[5]-2);
			crcL=(u8)((crccode&0xff00)>>8);
			crcH=(u8)(crccode&0x00ff);
			if((crcL==g_tF030Buff.RxBuf[7])&&(crcH==g_tF030Buff.RxBuf[8]))
			{
				get030StruData();//获取数据
				sendDatatoF030();//发送
			}
		}
		_F030Revflag=0;
		memset(g_tF030Buff.RxBuf,0,sizeof(USART3_RX_BUFSIZE));///by cph 0812
	}
}

