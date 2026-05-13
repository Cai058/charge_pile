#include "TaskCalibrationTime.h"

/*变量声明*/
//static uint8_t Totalfailtime=10;
//uint8_t Calfailtime=0;
extern  u8 Tasks_priority[14];///by cph 0730

/*函数声明*/
__task void TaskCalibrationTime(void);
void CalTimeInConnected(void);
//void CalTimeInDisconnected(void);
//int GetSignalDaliy(void);
extern void Device_Net_State_log(void);///by cph 0715



/*
*********************************************************************************************************
*	函 数 名: TaskCalibrationTime()
*	功能说明: 对时任务
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskCalibrationTime(void)
{

	OS_RESULT feedresult;///by cph 0727
	
	printf(">>>>>Start TaskCalibrationTime.[%d]\r\n",Tasks_priority[7]); 
	while(1)
	{
		
		if( Workmode==NORMALMODE)///by cph 0728
		{
			feedresult=os_evt_wait_and(0x0001,0xFFFF);
			if(feedresult==OS_R_EVT)
			{
				SYS_general_Log("Start Check the RTC_Time from HTTP NET...");
				tsk_lock();///by cph 0915
				CalTimeInConnected();
				tsk_unlock();
				Device_Net_State_log();// 	by hzl 11.17
			}
		}
		else
		{
			;
		}
		
		//Feeddogflag=Feeddogflag | TASK_BIT_3;
		os_dly_wait(800);
	}			
}

/*
*********************************************************************************************************
*	函 数 名: CalTimeInConnected()
*	功能说明: 网络连接情况下对时（1天1次）
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
void CalTimeInConnected(void)
{
	char time[50]={0};
	int ret=1;
	RTCDateTime pcf8563time;
	RTCDateTime settime;
	//tsk_lock();
	Transmodeflag=1;
	Reset4GCOMData();
	SendDisconnect();//to check
	//os_dly_wait(1000);
	delay_1ms(500);///by cph 0702
	Connectflag=0;
	DEBUGPRINT("Start Check Time In Net Connected\r\n");
	ret=GetNetTime(time);
	
	/*对时成功，修改RTC时间*/
	if(ret==0)
	{
		DEBUGPRINT("time:%s\r\n",time);
		RTC_GetDateTime_first(&pcf8563time);///by cph 0727
		DEBUGPRINT("RTC Time(Before Change)	:%04d-%02d-%02d %02d:%02d:%02d\r\n",pcf8563time.bYears+2000,pcf8563time.bMonths,
				pcf8563time.bDays,pcf8563time.bHours,pcf8563time.bMinutes,pcf8563time.bSeconds);
		
		settime.bYears=(time[2]-48)*10+time[3]-48;
		settime.bMonths=(time[4]-48)*10+time[5]-48;
		settime.bDays=(time[6]-48)*10+time[7]-48;
		settime.bHours=(time[8]-48)*10+time[9]-48;
		settime.bMinutes=(time[10]-48)*10+time[11]-48;
		settime.bSeconds=(time[12]-48)*10+time[13]-48;
		RTC_SetDateTime_first(&settime);
		RTC_GetDateTime_first(&pcf8563time);
		DEBUGPRINT("RTC Time(After Change)	:%04d-%02d-%02d %02d:%02d:%02d\r\n",pcf8563time.bYears+2000,pcf8563time.bMonths,
				pcf8563time.bDays,pcf8563time.bHours,pcf8563time.bMinutes,pcf8563time.bSeconds);
						
	}
	else
	{
		DEBUGPRINT("Check Time Failed\r\n");
	}

	Device_Net_State_log();
	ConnectServer();
	Transmodeflag=0;
	
}

/*
*********************************************************************************************************
*	函 数 名: CalTimeInDisconnected()
*	功能说明: 网络未连接情况下对时
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/

/*
void CalTimeInDisconnected(void)
{
	char time[50]={0};
	int ret=1;
	RTCDateTime settime;
	
	Transmodeflag=1;
	Reset4GCOMData();
	Connectflag=0;
	
	DEBUGPRINT("Start Check Time In NetDisconnected \r\n");
	ret=GetNetTime(time);
	
	//对时成功，修改RTC时间//
	if(ret==0)
	{
		DEBUGPRINT("time:%s\r\n",time);
		DEBUGPRINT("RTC Time(Before Change):%04d-%02d-%02d %02d:%02d:%02d\r\n",settime.bYears+2000,settime.bMonths,
				settime.bDays,settime.bHours,settime.bMinutes,settime.bSeconds);
		
		settime.bYears=(time[2]-48)*10+time[3]-48;
		settime.bMonths=(time[4]-48)*10+time[5]-48;
		settime.bDays=(time[6]-48)*10+time[7]-48;
		settime.bHours=(time[8]-48)*10+time[9]-48;
		settime.bMinutes=(time[10]-48)*10+time[11]-48;
		settime.bSeconds=(time[12]-48)*10+time[13]-48;
		RTC_SetDateTime(&settime);
		
		DEBUGPRINT("RTC Time(After Change):%04d-%02d-%02d %02d:%02d:%02d\r\n",settime.bYears+2000,settime.bMonths,
				settime.bDays,settime.bHours,settime.bMinutes,settime.bSeconds);
		
		if(Workmode==RTCWRONGMODE)
		{
			printf("work mode is err ,reboot the system\r\n");
			__set_FAULTMASK(1);      
			NVIC_SystemReset();
		}
		else
		{
			Calfailtime=0;
			Totalfailtime=10;
			GetServerIP(Addr,Port);
			ConnectServer();
		}
	}
	else
	{
		DEBUGPRINT("get net time fail\r\n");
		Calfailtime++;
		if(Calfailtime>Totalfailtime)
		{
			Calfailtime=0;
			if(Totalfailtime<40)
				Totalfailtime=Totalfailtime*2;
			
		//	ErrorRebootTest("Task CalTime Fail(Disconnect)");
			Reboot4GModule();				//重启4G模块
			_4GModuleReadyToConnect();
			Device_Net_State_log();
		}
	}
	
	Transmodeflag=0;
	//calstarttime=sysTickGetTick();
}



//断网监测信号强度 然后再连MQTT服务器
int GetSignalDaliy(void)
{
	int temp=0;
	int Rssi_part=0;
	DEBUGPRINT("Disconnect server.\r\n");
	SendDisconnect();
	temp=CheckSignalStrength();
	Rssi_part=-113+temp*2;
	ConnectServer();
	return Rssi_part;
}

*/

