#include "TaskDiDOAi_Temp.h"
#include "cJSON.h"///by cph 0622
#include "PCF8563_driver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


__task void TaskDiDOAi_Temp(void);
//extern OS_MUT Mutpublish;
u8 readDiState(void);
u8 readAiValue(void);
void TempInit(void);
void UpdateMinTemp(void);
void SaveADIO(void);
void compareDiAi(void);

u8 EnableDiDoAiTopical;
u8 saveDiDoAiFlag = 0;
u8 ReadCount=0;

extern void AiProData(void);
extern float getRMSvalue(void);///by cph 0807
//extern float leakageCurrent40WaveRMS[40];
extern void sortLeakCurrentRMS(float *sort, u16 len);

extern int DIDOCONTROLBUTTON[2];////by zl 0716
//float LeakCurrentArr[SAVER_LC_CNTER]={0};///by cph 0807
void Switch_StateInit(void);
u8 SwitchState=0;//开关状态 开机认为是断开(0) 闭合对应1
extern DIDO_WORKTIME StartWorkTimeS1;
extern DIDO_WORKTIME StopWorkTimeS1;///by hzl 7.13
extern DIDO_WORKTIME StartWorkTimeS2;
extern DIDO_WORKTIME StopWorkTimeS2;
extern u8 workatNight[2];///by hzl 7.13

extern void UpdataDOON(void);
extern void UpdataDOOFF(void);
extern void UpdataDOONTime(u8 whichS);//by hzl 0817
extern void UpdataDOOFFTime(u8 whichS);
extern void DIDO_OutputConrtol_TIM(void);//by hzl 0817
extern int  WriteFileToNand(char *TextBuff, int TextSize, int FileType);///by cph 0622

extern int SwitchType;
extern u8 TurnOnFLag[2];
extern char SID[12];///by cph 0622
extern u8 Tasks_priority[14];///by cph 0803

extern DEVICESTRUCTURE DevicePointsID;////by zl 0716

/*
*********************************************************************************************************
*	函 数 名: TaskDiDoAi()
*	功能说明: 采集DIAI,对满足条件的DO进行输出
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskDiDOAi_Temp(void)
{

	u32 saveAIDOTime=sysTickGetTick();
	printf(">>>>>Start TaskDiDOAi_Temp.[%d]\r\n",Tasks_priority[11]);
	//初始化温度通道，预防上电后，马上出现温度突变的告警。
	TempInit();
	if((DIDOCONTROLBUTTON[0]==1)||(DIDOCONTROLBUTTON[1]==1))
		Switch_StateInit();
	
	while(1)
	{
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
	
		if((HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_2_400A_ANDIAN)
		||(HWVersion==G061_5A_ANDIAN_LCD)||(HWVersion==G061_2_400A_ANDIAN_LCD))///////by zl 0716
		{
			//间隔1min扫描一次状态，间隔1min保存文件//
			if(sysTickGetTick()-saveAIDOTime>=550) //by cph 0906
			{
				saveAIDOTime = 	sysTickGetTick();
				DIDO_OutputConrtol_TIM();
				AiProData();//读取瞬时
				UpdateMinTemp();	
				SaveADIO();
			}
	 	}	
		///os_dly_wait(800);
		BACK:
		Feeddogflag=Feeddogflag | TASK_BIT_8;
		os_dly_wait(2222);//by cph 0906
	}
}

/*
*********************************************************************************************************
*	函 数 名: compareDiAi()
*	功能说明: 当DI的状态和AI的设定值超过范围，则保存数据
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
void compareDiAi(void)
{
	/*读取当前的状态与历史状态一样，则保存数据*/
  if(readDiState()==1)
	{
		
	}
}
/*
*********************************************************************************************************
*	函 数 名: readDiState()
*	功能说明: 当DI的状态与历史状态对比，
*	形    参：返回0，代表DI状态一样，不需要保存数据
*	返 回 值: 无
*********************************************************************************************************/
u8 readDiState(void)
{
//	u8 i;
//	if((GPIO_ReadInputDataBit()==DI[0])&&(GPIO_ReadInputDataBit()==DI[1])&&(GPIO_ReadInputDataBit()==DI[0]))
//	{
//		return 0
//	}
//	else
		return 1 ;
}


/*
*********************************************************************************************************
*	函 数 名: SaveADIO()
*	功能说明: 保存ADIO
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
void SaveADIO(void)
{

	cJSON *item = NULL;
	cJSON *dido = NULL;
	cJSON *temperature = NULL;	
	char *Getdata=NULL;
	int trytime=0;
	u8 ret =0;
	RTCDateTime RTCtime;
	//u32 waittime=0;
	char time[30]={0};
	cJSON *root = cJSON_CreateObject();
	ret = RTC_GetDateTime(&RTCtime);
	if((ret==1)|| (root==NULL))///by cph 0813
	{	if(ret==1)
		{
		printf("SaveADIO_RTC error.\r\n");
		cJSON_Delete(root);
		}
		if(root==NULL)
		{
		printf("cJSON_CreateObject NULL.\r\n");
		}
		return ;
	}
	
	if(RTCtime.bSeconds==59)
	{
		RTCtime.bSeconds = RTCtime.bSeconds -1;///by cph 0716
	}
	
	if(fLeakCurrent>700.0f||fLeakCurrent<0.0f)//防止出现nan 超出了量层
	{
		printf("save fLeakCurrent>700.0f||fLeakCurrent<0.0f!!!\r\n");
		fLeakCurrent=0;
	}	
	sprintf(time,"%04d-%02d-%02d %02d:%02d:%02d",RTCtime.bYears+2000,RTCtime.bMonths,RTCtime.bDays,
													  RTCtime.bHours,RTCtime.bMinutes,RTCtime.bSeconds);
	//JSON格式化//
	cJSON_AddStringToObject(root,"eq_type", "iotmtA");	
	cJSON_AddStringToObject(root,"data_topic", "adio");
	cJSON_AddStringToObject(root,"sid", SID);
	cJSON_AddStringToObject(root,"time", time);
	cJSON_AddStringToObject(root,"soft_hardware_version", TD_SOFT_VERSION);
	cJSON_AddStringToObject(root,"meter_sn", SID);
	
	if((DevicePointsID.CompanyID==0)||(DevicePointsID.MonitorID[0]==0))////by zl 0716
	{
		cJSON_AddNullToObject(root,"cid");
		cJSON_AddNullToObject(root,"mtid");
	}
	else////by zl 0716
	{
		cJSON_AddNumberToObject(root,"cid",DevicePointsID.CompanyID);
		cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[0]);
	}		
	
	
	cJSON_AddItemToObject(root,"data", item=cJSON_CreateObject());		
	cJSON_AddItemToObject(item,"dido", dido=cJSON_CreateObject());
	
	if(SwitchType==1)//对于传统大开关 DI1输入为导通(低电平)即分闸状态(对应开关为0) 才可合闸 
	{
		if(DevicePointsID.LocationID[6]!=0)////by zl 0716
		{
			if(uDiState[0]==0)
				cJSON_AddStringToObject(dido,"switch1","00");
			else
				cJSON_AddStringToObject(dido,"switch1","11");	
			
			cJSON_AddNumberToObject(dido,"lid_switch1",DevicePointsID.LocationID[6]);
		}
		else //hzl 8.3
		{
			cJSON_AddNullToObject(dido,"switch1");
			cJSON_AddNullToObject(dido,"lid_switch1");
		}
	}
	else if(SwitchType==3)//对于双开关 输入导通 为合闸 低电平 输入断开 分闸 高电平
	{

		if((DevicePointsID.LocationID[6]!=0)&&(DevicePointsID.LocationID[7]!=0))////by zl 0716
		{
			if(uDiState[0]==0)//开关1输入为低电平	闭合
				cJSON_AddStringToObject(dido,"switch1","11");
			else
				cJSON_AddStringToObject(dido,"switch1","00");		
		
			cJSON_AddNumberToObject(dido,"lid_switch1",DevicePointsID.LocationID[6]);////by zl 0716
			
			if(uDiState[1]==0)//开关2输入为低电平 闭合
				cJSON_AddStringToObject(dido,"switch2","11");
			else
				cJSON_AddStringToObject(dido,"switch2","00");	

			cJSON_AddNumberToObject(dido,"lid",DevicePointsID.LocationID[7]);	//to test	
		}
		else
		{
			cJSON_AddNullToObject(dido,"switch1");
			cJSON_AddNullToObject(dido,"lid_switch1");
			cJSON_AddNullToObject(dido,"switch2");
			cJSON_AddNullToObject(dido,"lid_switch2");
		}			
	}

	else if(SwitchType==2)//对于同1对象的开关 根据记录状态判断分合闸
	{
		if(DevicePointsID.LocationID[6]!=0)////by zl 0716
		{
			if(SwitchState==0)
				cJSON_AddStringToObject(dido,"switch1","00");
			else
				cJSON_AddStringToObject(dido,"switch1","11");
			
			cJSON_AddNumberToObject(dido,"lid",DevicePointsID.LocationID[6]);
		}
		else
		{
			cJSON_AddNullToObject(dido,"switch1");////by zl 0716
			cJSON_AddNullToObject(dido,"lid_switch1");
		}
	}

	cJSON_AddItemToObject(item,"aiao", temperature=cJSON_CreateObject());
	if(DevicePointsID.LocationID[0]!=0)////by zl 0716
	{
		cJSON_AddNumberToObject(temperature,"temp1",fCurrentTemp[0]);
		cJSON_AddNumberToObject(temperature,"lid_temp1",DevicePointsID.LocationID[0]);
	}
	else
	{
		cJSON_AddNullToObject(temperature,"temp1");////by zl 0716
		cJSON_AddNullToObject(temperature,"lid_temp1");
	}
	if(DevicePointsID.LocationID[1]!=0)
	{
		cJSON_AddNumberToObject(temperature,"temp2",fCurrentTemp[1]);
		cJSON_AddNumberToObject(temperature,"lid_temp2",DevicePointsID.LocationID[1]);
	}
	else
	{
		cJSON_AddNullToObject(temperature,"temp2");
		cJSON_AddNullToObject(temperature,"lid_temp2");
	}
	if(DevicePointsID.LocationID[2]!=0)
	{
		cJSON_AddNumberToObject(temperature,"temp3",fCurrentTemp[2]);
		cJSON_AddNumberToObject(temperature,"lid_temp3",DevicePointsID.LocationID[2]);
	}
	else
	{
		cJSON_AddNullToObject(temperature,"temp3");
		cJSON_AddNullToObject(temperature,"lid_temp3");
	}
	
	if(DevicePointsID.LocationID[3]!=0)
	{
		cJSON_AddNumberToObject(temperature,"temp4",fCurrentTemp[3]);
		cJSON_AddNumberToObject(temperature,"lid_temp4",DevicePointsID.LocationID[3]);
	}
	else
	{
		cJSON_AddNullToObject(temperature,"temp4");
		cJSON_AddNullToObject(temperature,"lid_temp4");
	}
	
	if(DevicePointsID.LocationID[4]!=0)
	{
		cJSON_AddNumberToObject(temperature,"residual_current",fLeakCurrent);
		cJSON_AddNumberToObject(temperature,"lid_rc",DevicePointsID.LocationID[4]);	
	}
	else
	{
		cJSON_AddNullToObject(temperature,"residual_current");
		cJSON_AddNullToObject(temperature,"lid_rc");
	}
	cJSON_AddNullToObject(temperature,"humidity");
	cJSON_AddNullToObject(temperature,"lid_humidity");
	Getdata = cJSON_Print(root);
	
	for(trytime=0;trytime<10;trytime++)
	{
		if(WriteFileToNand(Getdata, strlen(Getdata)+1,MONITOR_DATA)==0)
			break;
	}
	if(trytime>=10)///by cph 0813
	{
	printf("SaveADIO file fail.\r\n");
	}
	cJSON_Delete(root);
	free(Getdata);

}



void Switch_StateInit(void)
{
	RTCDateTime RTCtime;
	RTC_GetDateTime(&RTCtime);
	if(DIDOCONTROLBUTTON[0]==1)
	{
		if(workatNight[0]==1)
		{
			if(((RTCtime.bHours==StartWorkTimeS1.hour) && (RTCtime.bMinutes>=StartWorkTimeS1.min))
			  ||((RTCtime.bHours==StopWorkTimeS1.hour) && (RTCtime.bMinutes<StopWorkTimeS1.min)))
			{////////by cph 0730
				UpdataDOONTime(1);
				DEBUGPRINT("Turn On switch1 Init \r\n");
				TurnOnFLag[0]=1;
			}
			else if(((RTCtime.bHours>StartWorkTimeS1.hour)&&(RTCtime.bHours<=23))||(RTCtime.bHours<StopWorkTimeS1.hour))
			{
				UpdataDOONTime(1);
				DEBUGPRINT("Turn On switch1 Init \r\n");
				TurnOnFLag[0]=1;	
			}
			else if(((RTCtime.bHours==StopWorkTimeS1.hour)&&(RTCtime.bMinutes>=StopWorkTimeS1.min))
				 ||((RTCtime.bHours==StartWorkTimeS1.hour) &&(RTCtime.bMinutes<StartWorkTimeS1.min)))
			{///////by cph 0730
				UpdataDOOFFTime(1);
				DEBUGPRINT("Turn Off switch1 Init \r\n");
				TurnOnFLag[0]=0;		
			}
			else if((RTCtime.bHours>StopWorkTimeS1.hour)&&(RTCtime.bHours<StartWorkTimeS1.hour))
			{
				UpdataDOOFFTime(1);
				DEBUGPRINT("Turn Off switch1 Init \r\n");
				TurnOnFLag[0]=0;
			}
		}
		else
		{
			if(((RTCtime.bHours==StartWorkTimeS1.hour)&&(RTCtime.bMinutes>=StartWorkTimeS1.min))
			  ||((RTCtime.bHours==StopWorkTimeS1.hour)&&(RTCtime.bMinutes<StopWorkTimeS1.min)))
			{//////by cph 0730
				UpdataDOONTime(1);
				DEBUGPRINT("Turn On switch1 Init \r\n");
				TurnOnFLag[0]=1;
			}
			else if((RTCtime.bHours>StartWorkTimeS1.hour)&&(RTCtime.bHours<StopWorkTimeS1.hour))
			{
				UpdataDOONTime(1);
				DEBUGPRINT("Turn On switch1 Init \r\n");
				TurnOnFLag[0]=1;	
			}
			else if(((RTCtime.bHours==StopWorkTimeS1.hour)&&(RTCtime.bMinutes>=StopWorkTimeS1.min))
				  ||((RTCtime.bHours==StartWorkTimeS1.hour)&&(RTCtime.bMinutes<StartWorkTimeS1.min)))
			{////by cph 0730
				UpdataDOOFFTime(1);
				DEBUGPRINT("Turn Off switch1 Init \r\n");
				TurnOnFLag[0]=0;		
			}
			else if((RTCtime.bHours<StartWorkTimeS1.hour)||(RTCtime.bHours>StopWorkTimeS1.hour))
			{
				UpdataDOOFFTime(1);
				DEBUGPRINT("Turn Off switch1 Init \r\n");
				TurnOnFLag[0]=0;
			}		
		}	
	}
	if(DIDOCONTROLBUTTON[1]==1)
	{
		if(workatNight[1]==1)
		{		
			if(((RTCtime.bHours==StartWorkTimeS2.hour)&&(RTCtime.bMinutes>=StartWorkTimeS2.min))
			  ||((RTCtime.bHours==StopWorkTimeS2.hour)&&(RTCtime.bMinutes<StopWorkTimeS2.min)))
			{//by cph 0730
				UpdataDOONTime(2);
				DEBUGPRINT("Turn On switch2 Init \r\n");
				TurnOnFLag[1]=1;
			}
			else if(((RTCtime.bHours>StartWorkTimeS2.hour)&&(RTCtime.bHours<=23))||(RTCtime.bHours<StopWorkTimeS2.hour))
			{
				UpdataDOONTime(2);
				DEBUGPRINT("Turn On switch2 Init \r\n");
				TurnOnFLag[1]=1;	
			}
			else if(((RTCtime.bHours==StopWorkTimeS2.hour)&&(RTCtime.bMinutes>=StopWorkTimeS2.min))
				  ||((RTCtime.bHours==StartWorkTimeS2.hour)&&(RTCtime.bMinutes<StartWorkTimeS2.min)))
			{//by cph 0730
				UpdataDOOFFTime(2);
				DEBUGPRINT("Turn Off switch2 Init \r\n");
				TurnOnFLag[1]=0;		
			}
			else if((RTCtime.bHours>StopWorkTimeS2.hour)&&(RTCtime.bHours<StartWorkTimeS2.hour))
			{
				UpdataDOOFFTime(2);
				DEBUGPRINT("Turn Off switch2 Init \r\n");
				TurnOnFLag[1]=0;
			}
		}
		else
		{
			if(((RTCtime.bHours==StartWorkTimeS2.hour)&&(RTCtime.bMinutes>=StartWorkTimeS2.min))
			  ||((RTCtime.bHours==StopWorkTimeS2.hour)&&(RTCtime.bMinutes<StopWorkTimeS2.min)))
			{//by cph 0730
				UpdataDOONTime(2);
				DEBUGPRINT("Turn On switch2 Init \r\n");
				TurnOnFLag[1]=1;
			}
			else if((RTCtime.bHours>StartWorkTimeS2.hour)&&(RTCtime.bHours<StopWorkTimeS2.hour))
			{
				UpdataDOONTime(2);
				DEBUGPRINT("Turn On switch2 Init \r\n");
				TurnOnFLag[1]=1;	
			}
			else if(((RTCtime.bHours==StopWorkTimeS2.hour)&&(RTCtime.bMinutes>=StopWorkTimeS2.min))
				||((RTCtime.bHours==StartWorkTimeS2.hour)&&(RTCtime.bMinutes<StartWorkTimeS2.min)))
			{//by cph 0730
				UpdataDOOFFTime(2);
				DEBUGPRINT("Turn Off switch2 Init \r\n");
				TurnOnFLag[1]=0;		
			}
			else if((RTCtime.bHours<StartWorkTimeS2.hour)&&(RTCtime.bHours>StopWorkTimeS2.hour))
			{
				UpdataDOOFFTime(2);
				DEBUGPRINT("Turn Off switch2 Init \r\n");
				TurnOnFLag[1]=0;
			}		
		}
	}		
}

void UpdataDOOFFTime(u8 whichS)
{
	
//	u32 waiteTime=0;
	
	if((SwitchType==2)&&(whichS==1))
	{
		ON_RELAY_B();
		delay_1ms(800);///by cph 0817
		SwitchState=0;	
		OFF_RELAY_B();
	}
	else if(SwitchType==3)
	{
		if(whichS==1)
			OFF_RELAY_C();
		else if(whichS==2)
			OFF_RELAY_B();
	}	
	
}

void UpdataDOONTime(u8 whichS)
{
//	u32 waiteTime=0;
	
	if((SwitchType==2)&&(whichS==1))
	{
		ON_RELAY_C();
		delay_1ms(800);///by cph 0817
		SwitchState=1;	
		OFF_RELAY_C();
	}
	else if(SwitchType==3)
	{
		if(whichS==1)
			ON_RELAY_C();
		else if(whichS==2)
			ON_RELAY_B();
	}		
	
}
