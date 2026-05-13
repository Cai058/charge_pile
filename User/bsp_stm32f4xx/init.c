/*
*********************************************************************************************************
*
*	模块名称 : BSP模块(For STM32F4XX)
*	文件名称 : bsp.c
*	版    本 : V1.1
*	说    明 : 这是硬件底层驱动程序的主文件。每个c文件可以 #include "bsp.h" 来包含所有的外设驱动模块。
*			   bsp = Borad surport packet 板级支持包
*	修改记录 :
*		版本号  日期        作者     说明
*		V1.0    2013-03-01  armfly   正式发布
*		V1.1    2013-06-20  armfly   规范注释，添加必要说明
*
*	Copyright (C), 2013-2014, 安富莱电子 www.armfly.com
*
*********************************************************************************************************
*/

#include "init.h"


//变量定义
uint8_t USBConnectFlag=0;		//USB连接标志
uint8_t Connectflag=0;			//连接服务器标志
uint8_t volatile _485Revflag=0;			//485接收到一帧数据标志
uint8_t volatile _232Revflag=0;			//232接收到一帧数据标志
uint8_t	HWVersion=0;				//硬件版本号
uint16_t Feeddogflag=0x0000;	//看门狗标志
uint8_t Transmodeflag=0;		//2G模块传输模式标志（0：透传；1：AT指令）
volatile uint8_t Publishflag=0;			//接收到配置指令标志
uint8_t Systemrebootflag=0;		//重启标志：断电重启flag=0；复位重启flag=1
//uint8_t Timesource=0;///by cph 0813
uint8_t commitMethod=0;		//上传方式的标志位， 1= 本地组网的网口  0=4G模块
u32 Feeddogtime=0; //喂狗计时
uint8_t simIsReady =0;//SIM卡就绪标志
uint8_t Slave485Working=0;///by cph 0716
uint8_t Workmode=0;//工作模式
unsigned int Freq;
unsigned int Wavepoints=0;

uint8_t g_TskCreate_success =0;
uint16_t g_TskBitAll =0;///by cph 0630

S_ATM90E36_COMM_VALUE 		atm90e36ElecValue;

//函数声明
void SystemReboot(void);
void CheckUSBConect(void);
void PowerOnCalibrationTime(void);
void CreateUpgradeFileApp(char *path,char *Data);//Test


void PowerOnCalibrationTime(void)
{
	int trytime, ret;
	char time[50] = {0};
	RTCDateTime pcf8563time;

	/*对时*/
	DEBUGPRINT("First>>Start Check Net_Time.\r\n");

	for ( trytime=0; trytime<CMD_4G_COUNTS; trytime++ )
	{
		ret = GetNetTime(time);
		if (ret == 0)
			break;
		else
		{
			printf("Get AT-HTTP-Net time again[%d]\r\n",trytime);
			continue;
		}
	}
	
	if ( trytime >= CMD_4G_COUNTS )
	{
		DEBUGPRINT("Check out the Time of NET is Failed\r\n");
		DEBUGPRINT("Please check 4G module and don't start systerm.\r\n");
		DEBUGPRINT("Please check 4G module and don't start systerm.\r\n");
		DEBUGPRINT("Please check 4G module and don't start systerm.\r\n");
		__set_FAULTMASK(1); 	 
		NVIC_SystemReset();///by cph 0813   
	}
	else
	{
		/*对时成功，修改RTC时间*/
		//DEBUGPRINT("time:%s\r\n",time);
		RTC_GetDateTime(&pcf8563time);
		DEBUGPRINT("RTC Time(Before Change)	:%04d-%02d-%02d %02d:%02d:%02d\r\n",pcf8563time.bYears+2000,pcf8563time.bMonths,
				pcf8563time.bDays,pcf8563time.bHours,pcf8563time.bMinutes,pcf8563time.bSeconds);
		
		/*PCF8563*/
		pcf8563time.bYears=(time[2]-48)*10+time[3]-48;
		pcf8563time.bMonths=(time[4]-48)*10+time[5]-48;
		pcf8563time.bDays=(time[6]-48)*10+time[7]-48;
		pcf8563time.bHours=(time[8]-48)*10+time[9]-48;
		pcf8563time.bMinutes=(time[10]-48)*10+time[11]-48;
		pcf8563time.bSeconds=(time[12]-48)*10+time[13]-48;
		RTC_SetDateTime(&pcf8563time);
		
		RTC_GetDateTime(&pcf8563time);
		DEBUGPRINT("RTC Time(After Change)	:%04d-%02d-%02d %02d:%02d:%02d\r\n",pcf8563time.bYears+2000,pcf8563time.bMonths,
				pcf8563time.bDays,pcf8563time.bHours,pcf8563time.bMinutes,pcf8563time.bSeconds);
		
		//Timesource=USENETTIME;
	}

}



/***************************** 安富莱电子 www.armfly.com (END OF FILE) *********************************/
