#include "TaskEventRecord.h"

#define CHECKTIME			15

#define CT5A_NO_COS_SOE     0.5f
#define CTBIG_NO_COS_SOE     10.0f

extern float fLoadRatio;////by zl 0716
cJSON*  TempObject;



float MaxWaveValue[3]={0};///by hzl 0708
float MinWaveValue[3]={0};
float AvgWaveValue[3]={0};

extern u8 WaveIndex;
extern u8 Tasks_priority[14];///by cph 0730
WAVECNTER_ELEIRON	WaveCnterStru;

extern EVENTTHTHRESHOLD EventThreshold;// hzl 8.20
EVENTRECORDCNTER EventRecordcnter;
LIMITVALUE	limitval;
int SoeMomentJudge(cJSON*Arritem,char * Phase);
int SoeLastTempJudge(cJSON*Arritem);
int OverUJudge(cJSON* ArrItem);
int UnderUJudge(cJSON* ArrItem);
int unbalanceUJudge(cJSON*Arritem);
int unbalanceIJudge(cJSON*Arritem);
int underPFJudge(cJSON*Arritem);
int SingUnderPFJudge(cJSON* ArrItem);

void WaveCnter(float* PointArr,u8 Phase);
int OverIJudge(cJSON* ArrItem,char * Phase);

extern PARAMS ParamsStruct;////by zl 0716
extern DEVICESTRUCTURE DevicePointsID;

cJSON* CheckOverUSoe(char cPhase,float fMaximum,float fThreshold,int duration);
cJSON* CheckOverISoe(char cPhase,float fMaximum,float fThreshold,int duration);
cJSON* CheckOverLoad(char cPhase,float fMaximum,float fThreshold,int duration);///by hzl 0708
cJSON* CheckUnderUSoe(char cPhase,float fMaximum,float fThreshold,int duration);
cJSON* CheckPFSoe(char cPhase,float* fMinimum,float fThreshold,int duration);

//持续温度
cJSON* TemperatureHandleLastOneMin(char* cLocation,float fTempGap);
cJSON* TemperatureHandleLastQuarter(char* cLocation,float fTempGap);


cJSON* ITHDHandle(float fCurrentValue,char* location);
cJSON* UnderPFSoeHandle(float fUnderPFRate,float  fUnderPFThreshold,int iDuration);
cJSON* SinglePFSoeHandle(char* cPhase,float fMinPF,float  fThreshold,int iDuration);
cJSON* UnbalanceUSoeHandle(float fUnbalanceURate,float  fThreshold,int iDuration);
cJSON* UnbalanceISoeHandle(float fUnbalanceURate,float  fThreshold,int iDuration);

void  IsUnbalance(void);//不平衡率
void	IsUnderVoltage(void);//检测欠压
void	IsOverUI(void);//检测过压  //检测过流  
void	PFeventRecord(void);//检测功率因素

void	IsOverI(void);//识电检测过流 

cJSON* LoadRateHandle(float fCurrentValue);
//电压谐波畸变率告警
cJSON* TemperatureHandle(char* cLocation,float fCurrentValue);
cJSON* LeakCurrentHandle(float fCurrentValue);
cJSON* UTHDHandle(float fCurrentValue,char* location);
cJSON* OverUSoeHandle(char* cPhase,float fMaxU,float  fThreshold,int iDuration);
cJSON* OverISoeHandle(char* cPhase,float fMaxI,float  fThreshold,int iDuration);
cJSON* OverISoeHandleRe(char* cPhase,float fMaxI,float  fThreshold,int iDuration);///by hzl 0708
cJSON* UnderUSoeHandle(char* cPhase,float fMinU,float  fThreshold,int iDuration);


static int SaveSOERecogU(char * Phase);////by zl 0716
static int Save_SOE_AnDian(void);///by cph 0810
//void CalMaxMinAvg(float* PointArr, float* Max, float* Min,float *Avg); hzl 8.27
static int SaveWaveCnterHandle(u8 Phase);///by cph 0810

void compareOneObjectGForR(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMaximumA);//判断大于 识电用
void compareOneObjectG(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMaximumA);//判断大于
void compareOneObjectL(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMinmumA);
static void Cal_RU_Power(void);////by cph 0729

__task void TaskEventRecord(void);
extern int g_iCal_fileNums ;///by cph 0707
extern int  Cal_FileNums(void);///by cph 0707


/*默认的最低值*/
/*
*********************************************************************************************************
*	函 数 名: TaskEventRecord()
*	功能说明: 采集DIAI,对满足条件的DO进行输出
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskEventRecord(void)
{
	u32 saveAIDOTime =0;
	static u8 saveSOEcnter=0;
	u8 ret[3]={0};

	saveAIDOTime = sysTickGetTick();	
	printf(">>>>>Start Task_EventRecord.[%d]\r\n",Tasks_priority[2]);
	
	while(1)
	{
	
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
	
		#if 0
		//间隔15s检测一次事件//
		//DEBUGPRINT("Thread. EventRecord.\r\n");
		if(sysTickGetTick()-saveAIDOTime>150)///15s
		{
			saveAIDOTime = sysTickGetTick();////by cph 0728
			/*
			os_mut_wait(&FileMutex, 1000);///by cph 0810
			tsk_lock();
			g_iCal_fileNums = Cal_FileNums();
			printf("Thread:TaskEventRecord...g_iCal_fileNums[%d]\r\n",g_iCal_fileNums);
			os_mut_release(&FileMutex);
			tsk_unlock();
			*/
			if((HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN)
			||(HWVersion ==G061_5A_ANDIAN_LCD)|| (HWVersion == G061_2_400A_ANDIAN_LCD))///by cph 0728
			{
				/*计算负载率=功率率/变压器容量*/	
				if(ParamsStruct.tca!=0)
				{
					fLoadRatio=atm90e36ElecValue.pttl * ParamsStruct.ctra * ParamsStruct.ptra/ParamsStruct.tca;		
				}
			}		
			
			if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
				||(HWVersion ==G060_5A_SHIDIAN_LCD )||(HWVersion ==G060_2_400A_SHIDIAN_LCD ))///by cph 0729
				IsOverI();
			else
			{
				//检测电压电流不平衡
				IsUnbalance();
				//检测欠压
				IsUnderVoltage();
				//检测过压  //检测过流 
				IsOverUI();
				//功率因素
				PFeventRecord();
			}				
			
			saveSOEcnter++;
			if(saveSOEcnter>=4)///60s
			{
				saveSOEcnter =0;
				if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
					||(HWVersion ==G060_5A_SHIDIAN_LCD )||(HWVersion ==G060_2_400A_SHIDIAN_LCD ))///by cph 0728
				{
					ret[0] = SaveSOERecogU("A");
					delay_1ms(1000);////by cph 0729
					ret[1] = SaveSOERecogU("B");
					delay_1ms(1000);				
					ret[2] = SaveSOERecogU("C");	
					if((ret[0]!=0)||(ret[1]!=0)||(ret[2]!=0))
					printf("Save_SOE_RecogU file is fail.or NO CID.\r\n");
					Cal_RU_Power();///by cph 0729
					
				}
				else////an  dian ....
				{
					ret[0] = Save_SOE_AnDian();	
					if(ret[0]!=0)
					printf("Save_SOE_AnDian file is fail.or NO CID.\r\n");
				}
				//清零漏电流最大值
				MaxLCRange1min = 0; 					
			}
		}

		#endif 
	//	os_dly_wait(1000);

	BACK:	
		Feeddogflag=Feeddogflag | TASK_BIT_7;	
		os_dly_wait(1000);
			
	}
}

static int SaveSOERecogU(char * Phase)
{
	cJSON *root;
	cJSON *Data	= NULL;
	cJSON *ArrItem = NULL;
	char *Getdata=NULL;
	int trytime=0;
	RTCDateTime RTCtime;
	char time[30]={0};
	u8 ret[2]={1,1};
	u8 Normalret[2]={1,1};
	u8 rett =0;
	
	rett = RTC_GetDateTime(&RTCtime);
	root = cJSON_CreateObject();
	if((root==NULL)|| (rett==1))
	{
		if(rett==1)
		{
		cJSON_Delete(root);
		}
		if(root==NULL)
		printf("SaveSOERecogU CJson Create Object fail\r\n");
		return 1;
	}
	
	if(RTCtime.bSeconds==59)
	{
		RTCtime.bSeconds= RTCtime.bSeconds-1;///by cph 0716
	}
	sprintf(time,"%04d-%02d-%02d %02d:%02d:%02d",RTCtime.bYears+2000,RTCtime.bMonths,RTCtime.bDays,
			RTCtime.bHours,RTCtime.bMinutes,RTCtime.bSeconds);
	//JSON格式化//
	root=cJSON_CreateObject();	
	cJSON_AddStringToObject(root,"eq_type","iotmtA");	
	cJSON_AddStringToObject(root,"data_topic", "soe");
	cJSON_AddStringToObject(root,"sid", SID);
	cJSON_AddStringToObject(root,"time", time);
	cJSON_AddStringToObject(root,"soft_hardware_version", TD_SOFT_VERSION);
	cJSON_AddStringToObject(root,"meter_sn", Phase);
	
	if(DevicePointsID.CompanyID==0)
	{
		if(root!=NULL)///by cph 0810
		cJSON_Delete(root);
		return 1;	
	}
	else
	{	
		cJSON_AddNumberToObject(root,"cid",DevicePointsID.CompanyID);
		if(*Phase=='A')
		{
			if(DevicePointsID.MonitorID[0]!=0)
			cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[0]);	
			else
			{
			cJSON_Delete(root);
			return 1;
			}

		}
		else if(*Phase=='B')
		{
			if(DevicePointsID.MonitorID[1]!=0)
			cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[1]);	
			else
			{///by cph 0810
			cJSON_Delete(root);
			return 1;
			}
		}		
		else if(*Phase=='C')
		{
			if(DevicePointsID.MonitorID[2]!=0)
			cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[2]);	
			else
			{///by cph 0810
			cJSON_Delete(root);
			return 1;
			}
		}	
	}		

	cJSON_AddItemToObject(root,"data", Data=cJSON_CreateObject());	
	
	ArrItem = cJSON_CreateArray();
	//检测瞬时的变化量的SOE
	ret[0]= SoeMomentJudge(ArrItem,Phase);	
	ret[1]= OverIJudge(ArrItem,Phase);
//保存传入进来的形参
	cJSON_AddItemToObject(Data, "events", ArrItem);///by cph 0810
	if(memcmp(ret,Normalret,sizeof(ret))!=0)
	{
		Getdata = cJSON_Print(root);	
		for(trytime=0;trytime<10;trytime++)
		{
			if(WriteFileToNand(Getdata, strlen(Getdata)+1,FILE_SOE)==0)				
			break;
		}
		if(Getdata!=NULL)
		free(Getdata);	////by cph 0816
	}
	cJSON_Delete(root);


	if(trytime>=10)///by cph 0810
	{
		printf("SaveSOERecogU file is fail.Phase[%c]\r\n",*Phase);//by cph 0816
		return 1;
	}
	
	return 0;////by zl 0716
}


static int Save_SOE_AnDian(void)////by zl 0716
{
	cJSON *root = NULL;
	cJSON *Data	= NULL;
	cJSON *ArrItem = NULL;
	char *Getdata=NULL;
	int trytime=0,i=0;///by cph 0816
	RTCDateTime RTCtime;
	char time[30]={0};
	u8 ret[9]={0};
	u8 rett=0;
	
  	memset(ret,1,sizeof(ret));
	rett= RTC_GetDateTime(&RTCtime);
	root = cJSON_CreateObject();
	if((root ==NULL)||( rett==1))///by cph 0810
	{
		if(rett==1)
		{
			printf("Save_SOE_AnDian _RTC Error.\r\n");
			cJSON_Delete(root);
		}
		if(root==NULL)
		printf("Save_SOE_AnDian cJSON_CreateObject fail.\r\n");
		return 1;
	}
	if(RTCtime.bSeconds==59)
	{
		RTCtime.bSeconds= RTCtime.bSeconds-1;///by cph 0716
	}
	sprintf(time,"%04d-%02d-%02d %02d:%02d:%02d",RTCtime.bYears+2000,RTCtime.bMonths,RTCtime.bDays,
				RTCtime.bHours,RTCtime.bMinutes,RTCtime.bSeconds);
	//JSON格式化//
	root=cJSON_CreateObject();	
	cJSON_AddStringToObject(root,"eq_type","iotmtA");	
	cJSON_AddStringToObject(root,"data_topic", "soe");
	cJSON_AddStringToObject(root,"sid", SID);
	cJSON_AddStringToObject(root,"time", time);
	cJSON_AddStringToObject(root,"soft_hardware_version", TD_SOFT_VERSION);
	cJSON_AddStringToObject(root,"meter_sn", SID);
	if((DevicePointsID.CompanyID==0)||(DevicePointsID.MonitorID[0]==0))
	{
		cJSON_Delete(root);////by cph 0810
		return 0;
	}
	else
	{	
		cJSON_AddNumberToObject(root,"cid",DevicePointsID.CompanyID);
		cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[0]);	//不分三相
	}	
	cJSON_AddItemToObject(root,"data", Data=cJSON_CreateObject());	
	ArrItem = cJSON_CreateArray();
	//检测瞬时的变化量的SOE
	ret[0]=SoeMomentJudge(ArrItem,"A");
	//检测1min和15min的温度变化预警--//有小板，就执行。无小板就不执行
	if((HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_2_400A_ANDIAN)
		||(HWVersion==G061_5A_ANDIAN_LCD)||(HWVersion==G061_2_400A_ANDIAN_LCD))///by cph 0728
	{
		ret[1]=SoeLastTempJudge(ArrItem);
	}
	//过压预警
	ret[2]=OverUJudge(ArrItem);
	//过流预警
	ret[3]=OverIJudge(ArrItem,"A");
	//欠压预警
	ret[4]=UnderUJudge(ArrItem);
	//电压不平平衡度预警
	ret[5]=unbalanceUJudge(ArrItem);
	//电流不平衡度预警
	ret[6]=unbalanceIJudge(ArrItem);
	//总功率因素越下线预警
	ret[7]=underPFJudge(ArrItem);
	//单相功率因素越下线预警
	ret[8]=SingUnderPFJudge(ArrItem);
	//保存传入进来的形参
	for(i=0;i<9;i++)
	{
		if(ret[i]==0)
		{
			cJSON_AddItemToObject(Data, "events", ArrItem);
			Getdata = cJSON_Print(root);	
			for(trytime=0;trytime<10;trytime++)
			{
				if(WriteFileToNand(Getdata, strlen(Getdata)+1,FILE_SOE)==0)				
				break;
			}
			break;
		}
  }  
	cJSON_Delete(root);
	if(Getdata!=NULL)///by cph 0816
	free(Getdata);
	
	if(trytime>=10)///by cph 0810
	{
		printf("Save_SOE_AnDian file is fail.\r\n");
		return 1;
	}
	
	return 0;
	
}

/*判断瞬时事件*/
int SoeMomentJudge(cJSON*Arritem,char * Phase)
{
	u8 result=1;
	if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
	||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///by hzl 0708
	{
		if((*Phase=='A')&&(atm90e36ElecValue.harmNumberUa[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUa[0]/100.0f>EventThreshold.UTHDaThrd)&&(EventThreshold.UTHDbEnable==1))
		{
			//harmNumberUa[0] 1000->10%
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUa[0]/100.0f,"A"));//tocheck 
			result=0;
		}
		
		if((*Phase=='B')&&(atm90e36ElecValue.harmNumberUb[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUb[0]/100.0f>EventThreshold.UTHDbThrd)&&(EventThreshold.UTHDbEnable==1))
		{
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUb[0]/100.0f,"B"));//!!!
			result=0;
		}

		if((*Phase=='C')&&(atm90e36ElecValue.harmNumberUc[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUc[0]/100.0f>EventThreshold.UTHDcThrd)&&(EventThreshold.UTHDcEnable==1))
		{
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUc[0]/100.0f,"C"));	//!!!
			result=0;
		}
	}
	else
	{
		if(fCurrentTemp[0]>EventThreshold.overTemp1TH[0]&&EventThreshold.overTemp1TH[1]==1)//todo //达到阈值且使能Enable==1
			{
				cJSON_AddItemToArray(Arritem, TemperatureHandle(LOCATION1,fCurrentTemp[0]));	
				result=0;
			}
			
			if(fCurrentTemp[1]>EventThreshold.overTemp2TH[0]&&EventThreshold.overTemp2TH[1]==1)
			{
				cJSON_AddItemToArray(Arritem, TemperatureHandle(LOCATION2,fCurrentTemp[1]));
				result=0;
			}
			
			if(fCurrentTemp[2]>EventThreshold.overTemp3TH[0]&&EventThreshold.overTemp3TH[1]==1)
			{
				cJSON_AddItemToArray(Arritem, TemperatureHandle(LOCATION3,fCurrentTemp[2]));	
				result=0;
			}
			
			if(fCurrentTemp[3]>EventThreshold.overTemp4TH[0]&&EventThreshold.overTemp4TH[1]==1)
			{
				cJSON_AddItemToArray(Arritem, TemperatureHandle(LOCATION4,fCurrentTemp[3]));
				result=0;
			}
			
			if(MaxLCRange1min>EventThreshold.leakCurrentThrd&&EventThreshold.leakCurrentEnable==1)
			{
				cJSON_AddItemToArray(Arritem, LeakCurrentHandle(MaxLCRange1min));
				result=0;
			}
		if((fLoadRatio>EventThreshold.loadRateThrd/100.0f)&&EventThreshold.loadRateEnable==1)
		{
			cJSON_AddItemToArray(Arritem, LoadRateHandle(fLoadRatio*100.0f));//后台范围 0-100 即0-1.0
			result=0;
		}
		
		if((atm90e36ElecValue.harmNumberUa[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUa[0]/100.0f>EventThreshold.UTHDaThrd)&&EventThreshold.UTHDaEnable==1)
		{
			//harmNumberUa[0] 1000->10%
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUa[0]/100.0f,"A"));//tocheck 

			result=0;
		}
		
		if((atm90e36ElecValue.harmNumberUb[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUb[0]/100.0f>EventThreshold.UTHDaThrd)&&EventThreshold.UTHDaEnable==1)
		{
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUb[0]/100.0f,"B"));//!!!
			result=0;
		}

		if((atm90e36ElecValue.harmNumberUc[0]/100.0f<120)&&(atm90e36ElecValue.harmNumberUc[0]/100.0f>EventThreshold.UTHDaThrd)&&EventThreshold.UTHDaEnable==1)
		{
			cJSON_AddItemToArray(Arritem, UTHDHandle(atm90e36ElecValue.harmNumberUc[0]/100.0f,"C"));	//!!!
			result=0;
		}
		//harmNumberIa[0] 1000->10%
		if((atm90e36ElecValue.harmNumberIa[0]/10000.0f* atm90e36ElecValue.ia/1000.0f* ParamsStruct.ctra)>EventThreshold.ITHDThrd&&EventThreshold.ITHDEnable==1)
		{
			cJSON_AddItemToArray(Arritem, ITHDHandle((atm90e36ElecValue.harmNumberIa[0]/10000.0f* atm90e36ElecValue.ia/1000.0f* ParamsStruct.ctra),"A"));//!!!
			result=0;
		}
		
		if((atm90e36ElecValue.harmNumberIb[0]/10000.0f* atm90e36ElecValue.ib/1000.0f* ParamsStruct.ctra)>EventThreshold.ITHDThrd&&EventThreshold.ITHDEnable==1)
		{
			cJSON_AddItemToArray(Arritem, ITHDHandle((atm90e36ElecValue.harmNumberIb[0]/10000.0f* atm90e36ElecValue.ib/1000.0f* ParamsStruct.ctra),"B"));//!!!
			result=0;
		}

		if((atm90e36ElecValue.harmNumberIc[0]/10000.0f* atm90e36ElecValue.ic/1000.0f* ParamsStruct.ctra)>EventThreshold.ITHDThrd&&EventThreshold.ITHDEnable==1)
		{
			cJSON_AddItemToArray(Arritem, ITHDHandle((atm90e36ElecValue.harmNumberIc[0]/10000.0f* atm90e36ElecValue.ic/1000.0f* ParamsStruct.ctra),"C"));//!!!
			result=0;
		}	
	}
  TempObject=NULL;
	return 	result;
}

/*电压谐波瞬时事件报文*/
cJSON* UTHDHandle(float fCurrentValue,char* location)
{
//	float fTHreshold;
//	char PhaseOrLine;
	TempObject=cJSON_CreateObject();

	if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))
	{
		cJSON_AddStringToObject(TempObject,"event_type",POWERQUALITY);
		cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);		
		if(* location=='A')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDaThrd);
			cJSON_AddStringToObject(TempObject, "phase", location);	
			cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);
		}
		else if(* location=='B')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDbThrd);
			cJSON_AddStringToObject(TempObject, "phase", location);
			cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[1]);	////by zl 0716		
		}
		else if(* location=='C')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDcThrd);
			cJSON_AddStringToObject(TempObject, "phase", location);	
			cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[2]);	////by zl 0716		
		}		
	}
	else//安电U
	{
		cJSON_AddStringToObject(TempObject,"event_type",OVERTHDU);
		cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);
		cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);		
		if(* location=='A')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDaThrd);
			cJSON_AddStringToObject(TempObject, "phase", location);	
		}
		else if(* location=='B')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDaThrd);//andian
			cJSON_AddStringToObject(TempObject, "phase", location);	
		}
		else if(* location=='C')
		{
			cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.UTHDaThrd);//andian
			cJSON_AddStringToObject(TempObject, "phase", location);	
		}			
	}
	return TempObject;
	
}




void IsOverI(void)//识电
{
	float fa,fb,fc,fThreshold[3];
	char ctnum;
	u16 *cnter;
  //过流
	fa=(float)atm90e36ElecValue.ia/1000.0f*ParamsStruct.ctra;
	fb=(float)atm90e36ElecValue.ib/1000.0f*ParamsStruct.ctrb;
	fc=(float)atm90e36ElecValue.ic/1000.0f*ParamsStruct.ctrc;
	ctnum =METER_THREE;	

	fThreshold[0] = EventThreshold.overIaThrd/100.f*ParamsStruct.imaxa;//下发范围 50-150 即0.5-1.5
	fThreshold[1] = EventThreshold.overIbThrd/100.f*ParamsStruct.imaxb;//下发范围 50-150 即0.5-1.5
	fThreshold[2] = EventThreshold.overIcThrd/100.f*ParamsStruct.imaxc;//下发范围 50-150 即0.5-1.5
	
	cnter = &EventRecordcnter.overIcnter[0];
	compareOneObjectGForR(&fa, &fb, &fc,  &ctnum, fThreshold, cnter,&limitval.MaxIA);
}


/**********计算三相电压电流不平衡率*********************************************/
//fa,fb,fc:输入电压电流；
//ctnum：2、3表法；
/******************************************************************************/
float CalUnbalanceRate(float fa, float fb, float fc,  char ctnum)
{
	float fUnbalanceRate = 0.0;
	if (ctnum == 3)
	{
		fUnbalanceRate = (MAX3(fa,fb,fc) - MIN3(fa,fb,fc))/(MAX3(fa,fb,fc)+0.0001f)*100.0f;
	}
	else if (ctnum == 2)
	{
		fUnbalanceRate = (MAX2(fa,fc) - MIN2(fa,fc))/(MAX2(fa,fc)+0.0001f)*100.0f;
	}
	return fUnbalanceRate;
}

/******************************不平衡事件判断***********************************************************************************/
/*
							fa,fb,fc:输入三相数据；
							ctnum：2/3表法；
							fCriticalValue:临界电压；
							fThreshold：不平衡率阈值；为0，表示功能不启用;
							fTimeThreshold：不平衡持续时间；
*/
/********************************************************************************************************************************/
void IsUnbalance(void)
{
  if(atm90e36ElecValue.ubl>(EventThreshold.unbalanceUThrd/100.0f))
	{
		limitval.MaxUnbalanceU=atm90e36ElecValue.ubl;
		EventRecordcnter.unbalanceUcnter ++;
	}
	else
		EventRecordcnter.unbalanceUcnter= 0;
	
  if(atm90e36ElecValue.ibl>(EventThreshold.unbalanceIThrd/100.0f))
	{
		limitval.MaxUnbalanceI=atm90e36ElecValue.ibl;
		EventRecordcnter.unbalanceIcnter ++;
	}
	else
		EventRecordcnter.unbalanceIcnter= 0;	
}


/******************************欠压事件判断***********************************************************************************/
//							fa,fb,fc:输入三相数据；
//							fThreshold：阈值；为0，表示功能不启用;
//							fTimeThreshold：不平衡持续时间；
/********************************************************************************************************************************/
void IsUnderVoltage(void)
{
	float fa,fb,fc,fThreshold;
	char ctnum;
	u16 *cnter;
	
	fa=(float)atm90e36ElecValue.ua/100.0f*ParamsStruct.ptra;
	fb=(float)atm90e36ElecValue.ub/100.0f*ParamsStruct.ptra;
	fc=(float)atm90e36ElecValue.uc/100.0f*ParamsStruct.ptra;	
	ctnum =CTNumber;
	fThreshold = EventThreshold.underUThrd/100.f*ParamsStruct.rva;////后台范围 78 即0.78
	cnter = &EventRecordcnter.underUcnter[0];
	compareOneObjectL(&fa, &fb, &fc,  &ctnum, &fThreshold, cnter,&limitval.MinUA);
}

/******************************过压过流事件判断***********************************************************************************/
//							fa,fb,fc:输入三相数据；
//							fThreshold：阈值；为0，表示功能不启用;
//							fTimeThreshold：不平衡持续时间；
/********************************************************************************************************************************/
void IsOverUI(void)
{
	float fa,fb,fc,fThreshold;
	char ctnum;
	u16 *cnter;

  //过压	
	fa=(float)atm90e36ElecValue.ua/100.0f*ParamsStruct.ptra;
	fb=(float)atm90e36ElecValue.ub/100.0f*ParamsStruct.ptra;
	fc=(float)atm90e36ElecValue.uc/100.0f*ParamsStruct.ptra;	
	ctnum =CTNumber;
	fThreshold = EventThreshold.overUThrd/100.f*ParamsStruct.rva;//下发范围 110-130 即1.1-1.3
	cnter = &EventRecordcnter.overUcnter[0];
	compareOneObjectG(&fa, &fb, &fc,  &ctnum, &fThreshold, cnter,&limitval.MaxUA);

  //过流
	fa=(float)atm90e36ElecValue.ia/1000.0f*ParamsStruct.ctra;
	fb=(float)atm90e36ElecValue.ib/1000.0f*ParamsStruct.ctra;
	fc=(float)atm90e36ElecValue.ic/1000.0f*ParamsStruct.ctra;		
	ctnum =CTNumber;
	fThreshold = EventThreshold.overIaThrd/100.f*ParamsStruct.imaxa;//下发范围 50-150 即0.5-1.5
	cnter = &EventRecordcnter.overIcnter[0];
	compareOneObjectG(&fa, &fb, &fc,  &ctnum, &fThreshold, cnter,&limitval.MaxIA);
}

//功率因数超下限， 总功率因数超下限
void PFeventRecord(void)
{
	float fa,fb,fc,fThreshold;
	char ctnum;
	u16 *cnter;

  //功率因数
	fa=(float)atm90e36ElecValue.cosa/1000.0f;
	fb=(float)atm90e36ElecValue.cosb/1000.0f;
	fc=(float)atm90e36ElecValue.cosc/1000.0f;	

	ctnum =CTNumber;
	fThreshold = EventThreshold.underPFThrd;
	cnter = &EventRecordcnter.underPFcnter[0];
	compareOneObjectL(&fa, &fb, &fc,  &ctnum, &fThreshold, cnter,&limitval.MinSinglePF[0]);
	
	//剔除小电流的功率因素告警
	//if(HWVersion==CT5A_I_ADIO||HWVersion==CT5A_NO_ADIO)////by cph 0728...
	if((HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_5A_ANDIAN_LCD))
	{
		if(atm90e36ElecValue.ia/1000.0f<CT5A_NO_COS_SOE)
			*cnter=0 ;
		if(atm90e36ElecValue.ib/1000.0f<CT5A_NO_COS_SOE)
			*(cnter+1)=0 ;
		if(atm90e36ElecValue.ic/1000.0f<CT5A_NO_COS_SOE)
			*(cnter+2)=0 ;
	}
	else //大电流场
	{
		if(atm90e36ElecValue.ia/1000.0f<CTBIG_NO_COS_SOE)
			*cnter=0 ;
		if(atm90e36ElecValue.ib/1000.0f<CTBIG_NO_COS_SOE)
			*(cnter+1)=0 ;
		if(atm90e36ElecValue.ic/1000.0f<CTBIG_NO_COS_SOE)
			*(cnter+2)=0 ;
	}		

  //总功率因数

	cnter = &EventRecordcnter.underPFTtlcnter[0];
	if((atm90e36ElecValue.costtl/1000.0f)<EventThreshold.underPFThrd)
	{
		*cnter +=1;
		if((atm90e36ElecValue.costtl/1000.0f)<limitval.MinPF)
				limitval.MinPF=(atm90e36ElecValue.costtl/1000.0f);
  }
	else 
		*cnter=0;
	
	//剔除小电流的功率因素告警
	///if(HWVersion==CT5A_I_ADIO)////by cph 0728
	if((HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_5A_ANDIAN_LCD))
	{
		if((atm90e36ElecValue.ia/1000.0f<CT5A_NO_COS_SOE)&&(atm90e36ElecValue.ib/1000.0f<CT5A_NO_COS_SOE)&&(atm90e36ElecValue.ic/1000.0f<CT5A_NO_COS_SOE))
			*cnter=0 ;
	}
	else //大电流场
	{
		if((atm90e36ElecValue.ia/1000.0f<CTBIG_NO_COS_SOE)&&(atm90e36ElecValue.ib/1000.0f<CTBIG_NO_COS_SOE)&&(atm90e36ElecValue.ic/1000.0f<CTBIG_NO_COS_SOE))
			*cnter=0 ;
	}	

}


/*判断持续温度事件*/
int SoeLastTempJudge(cJSON*Arritem)
{
	u8 result=1;
	if(fDelTempOneMin[0]>EventThreshold.overTemp1TH[2]&&EventThreshold.overTemp1TH[3]==1)//触发过温动作且1分钟温度 TEMP1 使能
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastOneMin(LOCATION1,fDelTempOneMin[0]));	
		result=0;
	}
	
	if(fDelTempOneMin[1]>EventThreshold.overTemp2TH[2]&&EventThreshold.overTemp2TH[3]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastOneMin(LOCATION2,fDelTempOneMin[1]));
		result=0;
	}
		
	if(fDelTempOneMin[2]>EventThreshold.overTemp3TH[2]&&EventThreshold.overTemp3TH[3]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastOneMin(LOCATION3,fDelTempOneMin[2]));
		result=0;
	}
			
	if(fDelTempOneMin[3]>EventThreshold.overTemp4TH[2]&&EventThreshold.overTemp4TH[3]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastOneMin(LOCATION4,fDelTempOneMin[3]));
		result=0;
	}
				
	if(fDelTempQuaMin[0]>EventThreshold.overTemp1TH[4]&&EventThreshold.overTemp1TH[5]==1)//触发过温动作且15分钟温度 TEMP1 使能
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastQuarter(LOCATION1,fDelTempQuaMin[0]));
		result=0;
	}
	
	if(fDelTempQuaMin[1]>EventThreshold.overTemp2TH[4]&&EventThreshold.overTemp2TH[5]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastQuarter(LOCATION2,fDelTempQuaMin[1]));
		result=0;
	}
		
	if(fDelTempQuaMin[2]>EventThreshold.overTemp3TH[4]&&EventThreshold.overTemp3TH[5]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastQuarter(LOCATION3,fDelTempQuaMin[2]));
		result=0;
	}
			
	if(fDelTempQuaMin[3]>EventThreshold.overTemp4TH[4]&&EventThreshold.overTemp4TH[5]==1)
	{
		cJSON_AddItemToArray(Arritem, TemperatureHandleLastQuarter(LOCATION4,fDelTempQuaMin[3]));
		result=0;
	}
	TempObject =NULL;
	return result;
}


/*判断三项过流*/
int OverIJudge(cJSON* ArrItem,char * Phase)
{

	char JudgePhase;
	u8 result=1;
	if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
	||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///by hzl 0708
	{
		if((* Phase=='A')&&(EventRecordcnter.overIcnter[0]>(EventThreshold.overIaTime/CHECKTIME))&&(EventThreshold.overIaEnable==1))
		{
			JudgePhase=PHASEA;///by hzl 0708
			cJSON_AddItemToArray(ArrItem, CheckOverLoad(JudgePhase,limitval.MaxIA,EventThreshold.overIaThrd,EventThreshold.overIaTime));
			limitval.MaxIA=0;//触发事件后清零极限值		
			result=0;
		}
		TempObject =NULL;
		if((* Phase=='B')&&(EventRecordcnter.overIcnter[1]>(EventThreshold.overIbTime/CHECKTIME))&&(EventThreshold.overIbEnable==1))
		{
			JudgePhase=PHASEB;
			cJSON_AddItemToArray(ArrItem, CheckOverLoad(JudgePhase,limitval.MaxIB,EventThreshold.overIbThrd,EventThreshold.overIbTime));
			limitval.MaxIB=0;//触发事件后清零极限值	
			result=0;	
		}
		TempObject =NULL;
		if((* Phase=='C')&&(EventRecordcnter.overIcnter[2]>(EventThreshold.overIcTime/CHECKTIME))&&(EventThreshold.overIcEnable==1))
		{
			JudgePhase=PHASEC;
			cJSON_AddItemToArray(ArrItem, CheckOverLoad(JudgePhase,limitval.MaxIC,EventThreshold.overIcThrd,EventThreshold.overIcTime));
			limitval.MaxIC=0;//触发事件后清零极限值	
			result=0;	
		}
	}
	else//安电U
	{
		if(EventRecordcnter.overIcnter[0]>(EventThreshold.overIaTime/CHECKTIME)&&EventThreshold.overIaEnable==1)
		{
			JudgePhase=PHASEA;
			cJSON_AddItemToArray(ArrItem, CheckOverISoe(JudgePhase,limitval.MaxIA,EventThreshold.overIaThrd,EventThreshold.overIaTime));
			limitval.MaxIA=0;//触发事件后清零极限值		
			result=0;
		}
		TempObject =NULL;
		if(EventRecordcnter.overIcnter[1]>(EventThreshold.overIaTime/CHECKTIME)&&EventThreshold.overIaEnable==1)
		{
			JudgePhase=PHASEB;
			cJSON_AddItemToArray(ArrItem, CheckOverISoe(JudgePhase,limitval.MaxIB,EventThreshold.overIaThrd,EventThreshold.overIaTime));
			limitval.MaxIB=0;//触发事件后清零极限值	
			result=0;	
		}
		TempObject =NULL;
		if(EventRecordcnter.overIcnter[2]>(EventThreshold.overIaTime/CHECKTIME)&&EventThreshold.overIaEnable==1)
		{
			JudgePhase=PHASEC;
			cJSON_AddItemToArray(ArrItem, CheckOverISoe(JudgePhase,limitval.MaxIC,EventThreshold.overIaThrd,EventThreshold.overIaTime));
			limitval.MaxIC=0;//触发事件后清零极限值	
			result=0;	
		}
	}
	TempObject =NULL;
	return result;
}

/*判断三项过压*/
int OverUJudge(cJSON* ArrItem)
{
	char JudgePhase;
	u8 result=1;
	if(EventRecordcnter.overUcnter[0]>(EventThreshold.overUTime/CHECKTIME)&&EventThreshold.overUEnable==1)
	{
		JudgePhase=PHASEA;
		cJSON_AddItemToArray(ArrItem, CheckOverUSoe(JudgePhase,limitval.MaxUA,EventThreshold.overUThrd,EventThreshold.overUTime));
		limitval.MaxUA=0;//触发事件后清零极限值
    result=0;		
	}
	TempObject =NULL;
	if(EventRecordcnter.overUcnter[1]>(EventThreshold.overUTime/CHECKTIME)&&EventThreshold.overUEnable==1)
	{
		JudgePhase=PHASEB;
		cJSON_AddItemToArray(ArrItem, CheckOverUSoe(JudgePhase,limitval.MaxUB,EventThreshold.overUThrd,EventThreshold.overUTime));
		limitval.MaxUB=0;//触发事件后清零极限值
		result=0;	
	}
	TempObject =NULL;
	if(EventRecordcnter.overUcnter[2]>(EventThreshold.overUTime/CHECKTIME)&&EventThreshold.overUEnable==1)
	{
		JudgePhase=PHASEC;
		cJSON_AddItemToArray(ArrItem, CheckOverUSoe(JudgePhase,limitval.MaxUC,EventThreshold.overUThrd,EventThreshold.overUTime));
		limitval.MaxUC=0;//触发事件后清零极限值
		result=0;	
	}
	TempObject =NULL;
	return result;
}

/*判断三项失压*/
int UnderUJudge(cJSON* ArrItem)
{
	char JudgePhase;
	u8 result=1;
	if(EventRecordcnter.underUcnter[0]>(EventThreshold.underUTime/CHECKTIME)&&EventThreshold.underUEnable==1)
	{
		JudgePhase=PHASEA;
		cJSON_AddItemToArray(ArrItem, CheckUnderUSoe(JudgePhase,limitval.MinUA,EventThreshold.underUThrd,EventThreshold.underUTime));	
		limitval.MinUA = (float)ParamsStruct.rva*0.78f;
		result=0;	
	}
	TempObject =NULL;
	if(EventRecordcnter.underUcnter[1]>(EventThreshold.underUTime/CHECKTIME)&&EventThreshold.underUEnable==1)
	{
		JudgePhase=PHASEB;
		cJSON_AddItemToArray(ArrItem, CheckUnderUSoe(JudgePhase,limitval.MinUB,EventThreshold.underUThrd,EventThreshold.underUTime));
		limitval.MinUB = (float)ParamsStruct.rva*0.78f;
		result=0;	
	}
	TempObject =NULL;
	if(EventRecordcnter.underUcnter[2]>(EventThreshold.underUTime/CHECKTIME)&&EventThreshold.underUEnable==1)
	{
		JudgePhase=PHASEC;
		cJSON_AddItemToArray(ArrItem, CheckUnderUSoe(JudgePhase,limitval.MinUC,EventThreshold.underUThrd,EventThreshold.underUTime));
		limitval.MinUC = (float)ParamsStruct.rva*0.78f;
		result=0;	
	}
	TempObject =NULL;
	return result;
}

/*判断总功率因数*/
int underPFJudge(cJSON*Arritem)
{
	u8 result=1;
	if((EventRecordcnter.underPFTtlcnter[0]>(EventThreshold.underPFTtlTime/CHECKTIME))&&EventThreshold.underPFEnable==1)
	{
		cJSON_AddItemToArray(Arritem,UnderPFSoeHandle((atm90e36ElecValue.costtl/1000.0f),EventThreshold.underPFTtlThrd,EventThreshold.underPFTtlTime));	
		limitval.MinPF=0.9;
		result=0;
	}
	TempObject =NULL;
	return result;

}


/*判断电压不平衡率*/
int unbalanceUJudge(cJSON*Arritem)
{
	u8 result=1;
	if(EventRecordcnter.unbalanceUcnter > (EventThreshold.unbalanceUTime/CHECKTIME)&&EventThreshold.unbalanceUEnable==1)
	{
		cJSON_AddItemToArray(Arritem,UnbalanceUSoeHandle(limitval.MaxUnbalanceU*100.0f,EventThreshold.unbalanceUThrd,EventThreshold.unbalanceUTime));	
		limitval.MaxUnbalanceU=0;//触发后清零
		result=0;
	}
	TempObject =NULL;
	return result;

}

/*判断电流不平衡率*/
int unbalanceIJudge(cJSON*Arritem)
{
	u8 result=1;
	if(EventRecordcnter.unbalanceIcnter > (EventThreshold.unbalanceITime/CHECKTIME)&&EventThreshold.unbalanceIEnable==1)
	{
		cJSON_AddItemToArray(Arritem,UnbalanceISoeHandle(limitval.MaxUnbalanceI*100.0f,EventThreshold.unbalanceIThrd,EventThreshold.unbalanceITime));
		limitval.MaxUnbalanceI=0;//触发后清零
		result =0;
	}
	TempObject =NULL;
	return result;

}

/*判断三项功率因数*/
int SingUnderPFJudge(cJSON* ArrItem)
{
	char JudgePhase;
	u8 result=1;
	if(CTNumber==METER_THREE)//只有三表法才可判断 两表法只有总功率因素
	{
		if((EventRecordcnter.underPFcnter[0]>(EventThreshold.underPFTime/CHECKTIME))&&EventThreshold.underPFTtlEnable)
		{
			JudgePhase=PHASEA;
			cJSON_AddItemToArray(ArrItem, CheckPFSoe(JudgePhase,&limitval.MinSinglePF[0],EventThreshold.underPFThrd,EventThreshold.underPFTime));	
			limitval.MinSinglePF[0]=0.9;
			result=0;
		}
		TempObject =NULL;
		if((EventRecordcnter.underPFcnter[1]>(EventThreshold.underPFTime/CHECKTIME))&&EventThreshold.underPFTtlEnable)
		{
			JudgePhase=PHASEB;
			cJSON_AddItemToArray(ArrItem, CheckPFSoe(JudgePhase,&limitval.MinSinglePF[1],EventThreshold.underPFThrd,EventThreshold.underPFTime));
			limitval.MinSinglePF[1]=0.9;
			result=0;		
		}
		TempObject =NULL;
		if((EventRecordcnter.underPFcnter[2]>(EventThreshold.underPFTime/CHECKTIME))&&EventThreshold.underPFTtlEnable)
		{
			JudgePhase=PHASEC;
			cJSON_AddItemToArray(ArrItem, CheckPFSoe(JudgePhase,&limitval.MinSinglePF[2],EventThreshold.underPFThrd,EventThreshold.underPFTime));
			limitval.MinSinglePF[2]=0.9;
			result =0;
		} 
	}
  TempObject =NULL;
	return result;
}



///子函数集
void compareOneObjectGForR(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMaximumA)
{
	if(*fThreshold!=0)
	{
		if((*fa>*fThreshold)&&(ParamsStruct.imaxa!=0))// hzl 9.2
		{
			*cnter +=1;
			if(*fa>*fMaximumA)
				*fMaximumA=*fa;
		}
		else
			*cnter = 0;
		
		if(*ctnum==3)
		{
			if((*fb>*(fThreshold+1))&&(ParamsStruct.imaxb!=0))
			{
				*(cnter+1) +=1;
				if(*fb>*(fMaximumA+1))
					*(fMaximumA+1)=*fb;
			}		
			else
				*(cnter+1) =0 ;
	  }
		
		if((*fc>*(fThreshold+2))&&(ParamsStruct.imaxc!=0))
		{
			*(cnter+2) +=1;
			if(*fc>*(fMaximumA+2))
				*(fMaximumA+2)=*fc;
		}
		else
			*(cnter+2) =0;
  }
	
}

void compareOneObjectG(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMaximumA)
{
	if(*fThreshold!=0)
	{
		if((*fa>*fThreshold)&&(ParamsStruct.imaxa!=0))// hzl 9.2
		{
			*cnter +=1;
			if(*fa>*fMaximumA)
				*fMaximumA=*fa;
		}
		else
			*cnter = 0;
		
		if(*ctnum==3)
		{
			if((*fb>*fThreshold)&&(ParamsStruct.imaxa!=0))
			{
				*(cnter+1) +=1;
				if(*fb>*(fMaximumA+1))
					*(fMaximumA+1)=*fb;
			}		
			else
				*(cnter+1) =0 ;
	  }
		
		if((*fc>*fThreshold)&&(ParamsStruct.imaxa!=0))
		{
			*(cnter+2) +=1;
			if(*fc>*(fMaximumA+2))
				*(fMaximumA+2)=*fc;
		}
		else
			*(cnter+2) =0;
  }
	
}

void compareOneObjectL(float* fa, float* fb, float* fc,  char *ctnum,float *fThreshold, U16* cnter,float *fMinmumA)
{
	if(*fThreshold!=0)
	{
		if(*fa<*fThreshold)
		{
			*cnter +=1;
			if(*fa<*fMinmumA)
				*fMinmumA=*fa;
		}
		else
			*cnter = 0;
		
		if(*ctnum==3)
		{
			if(*fb<*fThreshold)
			{
				*(cnter+1) +=1;
				if(*fb<*(fMinmumA+1))
					*(fMinmumA+1)=*fb;
			}		
			else
				*(cnter+1) =0 ;
	  }
		
		if(*fc<*fThreshold)
		{
			*(cnter+2) +=1;
			if(*fc<*(fMinmumA+2))
				*(fMinmumA+2)=*fc;
		}
		else
			*(cnter+2) =0;
  }
	
}

/* 过流Soe事件*/
cJSON* CheckOverISoe(char cPhase,float fMaximum,float fThreshold,int duration)
{
	switch(cPhase)
	{
			case PHASEA:
					TempObject=OverISoeHandle("A",fMaximum,fThreshold,duration);
		  return TempObject;
//			break;
			case PHASEB:
					TempObject=OverISoeHandle("B",fMaximum,fThreshold,duration);				
		  return TempObject;
//			break;
			case PHASEC:
					TempObject=OverISoeHandle("C",fMaximum,fThreshold,duration);
		  return TempObject;
//			break;
		  default:
			return NULL;
//			break;
	}
}

/* 过载Soe事件*////by hzl 0708
cJSON* CheckOverLoad(char cPhase,float fMaximum,float fThreshold,int duration)
{
	switch(cPhase)
	{
			case PHASEA:
					TempObject=OverISoeHandleRe("A",fMaximum,fThreshold,duration);
		  return TempObject;
//			break;
			case PHASEB:
					TempObject=OverISoeHandleRe("B",fMaximum,fThreshold,duration);				
		  return TempObject;
//			break;
			case PHASEC:
					TempObject=OverISoeHandleRe("C",fMaximum,fThreshold,duration);
		  return TempObject;
//			break;
		  default:
			return NULL;
//			break;
	}
}


/*温度瞬时事件报文*/
cJSON* TemperatureHandle(char* cLocation,float fCurrentValue)
{
	float  fThreshold;
	int locationID=0;	////by zl 0716
	TempObject=cJSON_CreateObject();
  if(strcmp(cLocation,"temp1")==0)
	{
		fThreshold = EventThreshold.overTemp1TH[0];
		locationID=DevicePointsID.LocationID[0];////by zl 0716
	}
	else if(strcmp(cLocation,"temp2")==0)
	{
		fThreshold = EventThreshold.overTemp2TH[0];
		locationID=DevicePointsID.LocationID[1];////by zl 0716
	}
	else if(strcmp(cLocation,"temp3")==0)
	{
		fThreshold = EventThreshold.overTemp3TH[0];
		locationID=DevicePointsID.LocationID[2];
	}
	else if(strcmp(cLocation,"temp4")==0)
	{
		fThreshold = EventThreshold.overTemp4TH[0];
		locationID=DevicePointsID.LocationID[3];////by zl 0716
	}
	if(fCurrentValue>fThreshold)
	{
		cJSON_AddStringToObject(TempObject,"event_type",OVERTEMP);
		cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);
		cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
		cJSON_AddStringToObject(TempObject,"field",cLocation);
		cJSON_AddNumberToObject(TempObject, "lid", locationID);////by zl 0716
		return TempObject;
	}
	else 
	{
		TempObject=NULL;
		return NULL;
	}
}

/*漏电流瞬时事件报文*/
cJSON* LeakCurrentHandle(float fCurrentValue)
{
	TempObject=cJSON_CreateObject();
	
	if(fCurrentValue>EventThreshold.leakCurrentThrd)
	{
		cJSON_AddStringToObject(TempObject,"event_type",LEAKCURRENT);
		cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);
		cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.leakCurrentThrd);	
		cJSON_AddNumberToObject(TempObject, "over_num", MaxLCnum);
		cJSON_AddNumberToObject(TempObject, "averageRC", averageRC);
		cJSON_AddNumberToObject(TempObject, "lid", DevicePointsID.LocationID[4]);////by zl 0727
		return TempObject;
	}
	else 
	{
		TempObject=NULL;

		return NULL;
	}

}
/*电流谐波瞬时事件报文*/
cJSON* ITHDHandle(float fCurrentValue,char* location)
{
	TempObject=cJSON_CreateObject();


	cJSON_AddStringToObject(TempObject,"event_type",OVERTHDI);
	cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);
	cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.ITHDThrd);
	if(CTNumber==METER_THREE)
	cJSON_AddStringToObject(TempObject, "phase", location);
	else if(CTNumber==METER_TWO)
	{
		if(* location=='A')
			cJSON_AddStringToObject(TempObject, "line", "AB");
		else if(* location=='C')
			cJSON_AddStringToObject(TempObject, "line", "CB");		
	}
	
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	
	return TempObject;
		

}

/*过压事件报文*/
cJSON* OverUSoeHandle(char* cPhase,float fMaxU,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();

	
	cJSON_AddStringToObject(TempObject,"event_type",OVERU);
	cJSON_AddStringToObject(TempObject,"phase",cPhase);
	cJSON_AddNumberToObject(TempObject, "max", fMaxU);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;

}

/*过流事件报文*/
cJSON* OverISoeHandle(char* cPhase,float fMaxI,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();

	
	cJSON_AddStringToObject(TempObject,"event_type",OVERI);
	cJSON_AddStringToObject(TempObject,"phase",cPhase);
	cJSON_AddNumberToObject(TempObject, "max", fMaxI);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;

}

/*过流事件报文*////by hzl 0708
cJSON* OverISoeHandleRe(char* cPhase,float fMaxI,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();

	
	cJSON_AddStringToObject(TempObject,"event_type",OVERLOADI);
	cJSON_AddStringToObject(TempObject,"phase",cPhase);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	if(* cPhase=='A')////by zl 0716
	{
		cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);//hzl 12.22
		cJSON_AddNumberToObject(TempObject, "max", (fMaxI/ParamsStruct.imaxa)*100);
	}
	else if(* cPhase=='B')
	{
		cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[1]);
		cJSON_AddNumberToObject(TempObject, "max", (fMaxI/ParamsStruct.imaxb)*100);
	}
	else if(* cPhase=='C')
	{
		cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[2]);	
		cJSON_AddNumberToObject(TempObject, "max", (fMaxI/ParamsStruct.imaxc)*100);
	}
	else 
	{
		cJSON_AddNullToObject(TempObject,"pid");
		cJSON_AddNullToObject(TempObject,"max");
	}
	return TempObject;

}


/*欠压事件报文*/
cJSON* UnderUSoeHandle(char* cPhase,float fMinU,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();
	
	cJSON_AddStringToObject(TempObject,"event_type",UNDERU);
	cJSON_AddStringToObject(TempObject,"phase",cPhase);
	cJSON_AddNumberToObject(TempObject, "min", fMinU);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;
}


/*总功率因数超下限事件报文*/
cJSON* UnderPFSoeHandle(float fUnderPFRate,float  fUnderPFThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();
	
	cJSON_AddStringToObject(TempObject,"event_type",UNDERTOTALPF);
	cJSON_AddNumberToObject(TempObject, "min",limitval.MinPF );
	cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.underPFThrd);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;
}

/*功率因数事件报文*/
cJSON* SinglePFSoeHandle(char* cPhase,float fMinPF,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();

	cJSON_AddStringToObject(TempObject,"event_type",UNDERPF);
	cJSON_AddStringToObject(TempObject,"phase",cPhase);
	cJSON_AddNumberToObject(TempObject, "min", fMinPF);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;
}

/*三相电压不平衡事件报文*/
cJSON* UnbalanceUSoeHandle(float fUnbalanceURate,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();

	
	cJSON_AddStringToObject(TempObject,"event_type",UNBALANCEU);
	cJSON_AddNumberToObject(TempObject, "max", fUnbalanceURate);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;
}
/*三相电流不平衡事件报文*/
cJSON* UnbalanceISoeHandle(float fUnbalanceIRate,float  fThreshold,int iDuration)
{
	TempObject=cJSON_CreateObject();
	
	cJSON_AddStringToObject(TempObject,"event_type",UNBALANCEI);
	cJSON_AddNumberToObject(TempObject, "max", fUnbalanceIRate);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddNumberToObject(TempObject, "duration", iDuration);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;
	
}

/*负载率瞬时事件报文*////by hzl 0708
cJSON* LoadRateHandle(float fCurrentValue)
{
	TempObject=cJSON_CreateObject();

	cJSON_AddStringToObject(TempObject,"event_type",LOADRATE);
	cJSON_AddNumberToObject(TempObject, "cur", fCurrentValue);
	cJSON_AddNumberToObject(TempObject, "threshold", EventThreshold.loadRateThrd);
	cJSON_AddNumberToObject(TempObject, "pid", DevicePointsID.PointID[0]);////by zl 0716
	return TempObject;

}

/*温度持续事件报文*/
cJSON* TemperatureHandleLastOneMin(char* cLocation,float fTempGap)
{
	float  fThreshold;
	int locationID=0;////by zl 0716
	TempObject=cJSON_CreateObject();

  if(strcmp(cLocation,"temp1")==0)
	{
		fThreshold = EventThreshold.overTemp1TH[2];
		locationID = DevicePointsID.LocationID[0];////by zl 0716
	}
	else if(strcmp(cLocation,"temp2")==0)
	{
		fThreshold = EventThreshold.overTemp2TH[2];
		locationID = DevicePointsID.LocationID[0];
	}
	else if(strcmp(cLocation,"temp3")==0)
	{
		fThreshold = EventThreshold.overTemp3TH[2];
		locationID = DevicePointsID.LocationID[0];////by zl 0716
	}
	else if(strcmp(cLocation,"temp4")==0)
	{
		fThreshold = EventThreshold.overTemp4TH[2];
		locationID = DevicePointsID.LocationID[0];////by zl 0716
	}	
	

	cJSON_AddStringToObject(TempObject,"event_type",OVERTEMPONEMIN);
	cJSON_AddNumberToObject(TempObject, "cur", fTempGap);
	cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
	cJSON_AddStringToObject(TempObject,"field",cLocation);
	cJSON_AddNumberToObject(TempObject, "lid", locationID);////by zl 0716
	return TempObject;

}


cJSON* TemperatureHandleLastQuarter(char* cLocation,float fTempGap)
{
	float  fThreshold;
	int locationID=0;////by zl 0716
	TempObject=cJSON_CreateObject();
	
  if(strcmp(cLocation,"temp1")==0)
	{
		fThreshold = EventThreshold.overTemp1TH[2];
		locationID = DevicePointsID.LocationID[0];////by zl 0716
	}
	else if(strcmp(cLocation,"temp2")==0)
	{
		fThreshold = EventThreshold.overTemp2TH[2];
		locationID = DevicePointsID.LocationID[1];
	}
	else if(strcmp(cLocation,"temp3")==0)
	{
		fThreshold = EventThreshold.overTemp3TH[2];
		locationID = DevicePointsID.LocationID[2];////by zl 0716
	}
	else if(strcmp(cLocation,"temp4")==0)
	{
		fThreshold = EventThreshold.overTemp4TH[2];
		locationID = DevicePointsID.LocationID[3];
	}	
	

		cJSON_AddStringToObject(TempObject,"event_type",OVERTEMPQUARTER);
		cJSON_AddNumberToObject(TempObject, "cur", fTempGap);
		cJSON_AddNumberToObject(TempObject, "threshold", fThreshold);
		cJSON_AddStringToObject(TempObject,"field",cLocation);
		cJSON_AddNumberToObject(TempObject, "lid", locationID);////by zl 0716
		return TempObject;
	
}

/* 过压Soe事件*/
cJSON* CheckOverUSoe(char cPhase,float fMaximum,float fThreshold,int duration)
{

		switch(cPhase)
		{
				case PHASEA:
					if(CTNumber==METER_THREE)
						TempObject=OverUSoeHandle("A",fMaximum,fThreshold,duration);
					else
						TempObject=OverUSoeHandle("AB",fMaximum,fThreshold,duration);
				return TempObject;
	//			break;
				case PHASEB:
					if(CTNumber==METER_THREE)
						TempObject=OverUSoeHandle("B",fMaximum,fThreshold,duration);
					else{}
				return TempObject;
	//			break;
				case PHASEC:
					if(CTNumber==METER_THREE)
						TempObject=OverUSoeHandle("C",fMaximum,fThreshold,duration);
					else
						TempObject=OverUSoeHandle("CB",fMaximum,fThreshold,duration);
				return TempObject;
	//			break;
				default:
				return NULL;
	//			break;

		}
 
		
}

/* 欠压Soe事件*/
cJSON* CheckUnderUSoe(char cPhase,float fMinimum,float fThreshold,int duration)
{
	switch(cPhase)
	{
			case PHASEA:
				if(CTNumber==METER_THREE)
					TempObject=UnderUSoeHandle("A",fMinimum,fThreshold,duration);
				else
					TempObject=UnderUSoeHandle("AB",fMinimum,fThreshold,duration);
		  return TempObject;
//			break;
			case PHASEB:
				if(CTNumber==METER_THREE)
					TempObject=UnderUSoeHandle("B",fMinimum,fThreshold,duration);
				else
					{}
		  return TempObject;
//			break;
			case PHASEC:
				if(CTNumber==METER_THREE)
					TempObject=UnderUSoeHandle("C",fMinimum,fThreshold,duration);	
				else
					TempObject=UnderUSoeHandle("CB",fMinimum,fThreshold,duration);	
		  return TempObject;
//			break;
		  default:
			return NULL;
//			break;
	}
}

cJSON* CheckPFSoe(char cPhase,float* fMinimum,float fThreshold,int duration)
{

	switch(cPhase)
	{
			case PHASEA:
					if(CTNumber==METER_THREE)
						TempObject=SinglePFSoeHandle("A",*fMinimum,fThreshold,duration);
					else
						TempObject=SinglePFSoeHandle("AB",*fMinimum,fThreshold,duration);
		  return TempObject;
//			break;
			case PHASEB:
					if(CTNumber==METER_THREE)
						TempObject=SinglePFSoeHandle("B",*fMinimum,fThreshold,duration);
					else{}
		  return TempObject;
//			break;
			case PHASEC:
					if(CTNumber==METER_THREE)
						TempObject=SinglePFSoeHandle("C",*fMinimum,fThreshold,duration);
					else
						TempObject=SinglePFSoeHandle("CB",*fMinimum,fThreshold,duration);
		  return TempObject;
//			break;
		  default:
			return NULL;
//			break;

	}

}


void WaveCnter(float* PointArr,u8 Phase)
{
	int Wave5to125=0,WaveMinus5to125=0;//hzl 8.27
	int Xi=0,XiPlus=1;
	
	for(Xi=0,XiPlus=1;XiPlus<180;XiPlus++)
	{
		if((PointArr[XiPlus]-PointArr[Xi]>=0.005f)&&(PointArr[XiPlus]-PointArr[Xi]<=0.125f))
			Wave5to125++;
		else if((PointArr[XiPlus]-PointArr[Xi]>=-0.125f)&&(PointArr[XiPlus]-PointArr[Xi]<=-0.005f))
			WaveMinus5to125++;

		if(XiPlus>=180)
			break;
		
		Xi=XiPlus;


	}
	
	WaveCnterStru.PCnter5to125W[Phase]=Wave5to125;
	WaveCnterStru.PCnterMinus5to125W[Phase]=WaveMinus5to125;

		
}




static int SaveWaveCnterHandle(u8 Phase)
{

	cJSON *data=NULL;
	cJSON *ArrItem=NULL;
	int trytime=0;
	RTCDateTime RTCtime;
	char time[30]={0};
	char *WaveCnterData=NULL;
	int Wave_cnt=0;
	float CntArr[29]={0};
	u8 ret=0;
	cJSON *root = cJSON_CreateObject();	
	
	if(root==NULL)///by cph 0813
	return 1;
	
	ret = RTC_GetDateTime(&RTCtime);
	if(ret==1)
	{
		if(root!=NULL)
		cJSON_Delete(root);
		return 1;
	}
	if(RTCtime.bSeconds==59)
	{
	RTCtime.bSeconds= RTCtime.bSeconds-1;///by cph 0716
	}
	sprintf(time,"%04d-%02d-%02d %02d:%02d:%02d",RTCtime.bYears+2000,RTCtime.bMonths,RTCtime.bDays,
			RTCtime.bHours,RTCtime.bMinutes,RTCtime.bSeconds);

	sprintf(Powerupdatetime,"%s",time);
	sprintf(Kwhupdatetime,"%s",time);
	//JSON格式化//
	cJSON_AddStringToObject(root,"eq_type", "iotmtA");	
	cJSON_AddStringToObject(root,"data_topic", "workshop");
	cJSON_AddStringToObject(root,"sid", SID);
	cJSON_AddStringToObject(root,"time", time);
	cJSON_AddStringToObject(root,"soft_hardware_version", TD_SOFT_VERSION);
	if((DevicePointsID.CompanyID==0)||
	((DevicePointsID.MonitorID[0]==0)&&(DevicePointsID.MonitorID[1]==0)&&(DevicePointsID.MonitorID[2]==0)))
	{
		if(root!=NULL)
		cJSON_Delete(root);///by cph 0810
		return 0;//没有ids不生产workshop报文
	}
	else
	{
		cJSON_AddNumberToObject(root,"cid",DevicePointsID.CompanyID);
	}		
	
	if(Phase==0)
	{
		cJSON_AddStringToObject(root,"meter_sn", "A");
		cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[0]);
		if(DevicePointsID.PointID[0]!=0)
			cJSON_AddNumberToObject(root, "pid", DevicePointsID.PointID[0]);
		else
			cJSON_AddNullToObject(root,"pid");
	}
	else if(Phase==1)
	{
		cJSON_AddStringToObject(root,"meter_sn", "B");
		cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[1]);
		if(DevicePointsID.PointID[1]!=0)
			cJSON_AddNumberToObject(root, "pid", DevicePointsID.PointID[1]);
		else
			cJSON_AddNullToObject(root, "pid");
	}
	else if(Phase==2)
	{
		cJSON_AddStringToObject(root,"meter_sn", "C");
		cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[2]);	
		if(DevicePointsID.PointID[2]!=0)
			cJSON_AddNumberToObject(root, "pid", DevicePointsID.PointID[2]);	////by zl 0716
		else
			cJSON_AddNullToObject(root, "pid");
	}
	
	cJSON_AddItemToObject(root,"data", data=cJSON_CreateObject());
	
	ArrItem=cJSON_CreateFloatArray(CalWaveArr[Phase],180);// hzl 8.27
	cJSON_AddItemToObject(data,"p_wave_range",ArrItem);

	cJSON_AddNullToObject(data,"wave_cnt");
	cJSON_AddNullToObject(data,"p_min");
	cJSON_AddNullToObject(data,"p_avg");
	cJSON_AddNullToObject(data,"p_max");


	WaveCnterData = cJSON_Print(root);
	//printf("%s\r\n",WaveCnterData);
	//保存文件//
	for(trytime=0;trytime<10;trytime++)
	{
		if(WriteFileToNand(WaveCnterData, strlen(WaveCnterData)+1,FILE_WORKSHOP)==0)
		break;
	}
	cJSON_Delete(root);
	free(WaveCnterData);
	
	if(trytime>=10)
	{
	printf("SaveWaveCnterHandle file fail.\r\n");
	return 1;
	}
	else
	return 0;	
}


/////////////////by cph 0729====
static void Cal_RU_Power(void)
{
	u8 i=0;
	u8 ret =0;///by cph 0810
	if(ArrFullFlag==1)	  //		  
	{
		DEBUGPRINT("Count_Workshop_Flag[2]=%d\r\n",CountWorkshopFlag[2]);
		if((CountWorkshopFlag[0]!=0)||(CountWorkshopFlag[1]!=0)||(CountWorkshopFlag[2]!=0))
		{
			for(i=0;i<3;i++)
			{
				if(CountWorkshopFlag[i]!=0)
				{						
					WaveCnter(CalWaveArr[i],i);
					
					printf("WaveCnterStru5~125=%d\r\n",WaveCnterStru.PCnter5to125W[i]);// hzl 8.27
					printf("WaveCnterStru-5~-125=%d\r\n",WaveCnterStru.PCnterMinus5to125W[i]);
					
					if((WaveCnterStru.PCnter5to125W[i]>10)&&(WaveCnterStru.PCnterMinus5to125W[i]>10))
					ret = SaveWaveCnterHandle(i);
					if(ret !=0)//by cph 0810
					printf("SaveWaveCnterHandle_phase[%d] file fail or NO CID PID MTID.\r\n",i);
				}				
			}
			memset(CountWorkshopFlag,0,sizeof(CountWorkshopFlag));	
		}
		memset(CalWaveArr,0,sizeof(CalWaveArr));
		ArrFullFlag=0;
		WaveIndex=0;
	}	

}

