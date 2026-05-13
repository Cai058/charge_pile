#include "TaskADScope.h"
#include "TaskEventRecord.h"
#include "poolchunk.h"


static u16 ADsampledatabuff50[MAXWAVE][480] SDRAM;		//ADsampledataUa/Ub/Uc/Ia/Ib/Ic -> Ua/Ub/Uc/Ia/Ib/Ic.......
static u16 AD_SampleData_cpy[MAXWAVE][480] SDRAM;//ADsampledataUa/Ub/Uc/Ia/Ib/Ic -> Ua/Ub/Uc/Ia/Ib/Ic.......
////by cph 0826

//static u16 ADsampledatabuff60[MAXWAVE][402] SDRAM;
static s16 Sortdata[6][80] SDRAM;		//Sortdata[Ua/Ub/Uc/Ia/Ib/Ic
//static int Checkdata[6][20] SDRAM;		//Checkdata[Ua/Ub/Uc/Ia/Ib/Ic///by cph 0807
	   u16 Scopevalue[6][48000] SDRAM;
//static u16 ADsampledatabuff[480] SDRAM;///by cph 0807

//static uint8_t Overphase=0;///by cph 0824
int testcnter=0;
float fleakCurrentMax=0;
float fLeakCurrent=0;//by cph 0611
char faultType[10]={0};
char faultTypeHis[10]={0};
char phaseScope[10]={0};
char phaseScopeHis[10]={0};
u8 RMScnter=0;
u8 Wave_ErrorType=0;////by cph 0823
u8 Errortype[6][3]={0};
//u32 Scopestarttime=0;///by cph 0806
u8 Err_Wave_count=0;///by cph 0823
u8 First_Scope_Over=1;
u32 LeakCurrentCnter=0;
u16 hisLCwaveCnter=0;
u16 overLCnumber=0;
float UIrmsOneWave[6];

//volatile u16 ADgroupIndex=0;
volatile u8 ADsampleok=0;
volatile u8 Bufgrounp=0;
volatile u16 Wave_280cnter=0;///by cph 0806		
volatile u32 Now_Wave_Num;///by cph 0821
//volatile int Pointcnter=0;	
static u16 StartWave_20Index = 0;///by cph 0820
u8 g_LC30ms_log=0;///by cph 0824

/*
 *******************************************
 * lowpass 【FIR】
 *******************************************
 */

// fs = 4000  # 采样频率 (Hz)
// nyquist_freq = fs / 2  # 奈奎斯特频率
// cutoff_freq = 80  # 截止频率 (Hz)，这里以50Hz为例
// trans_width = 5  # 过渡带宽 (Hz)，控制滤波器的陡峭程度
// numtaps = 21  # 滤波器的 taps 数（奇数）

//#define NUM_TAPS 21

// float firCoeffs[NUM_TAPS] = {
//	0.039675, 0.041940, 0.044028, 0.045919, 0.047595, 0.049041, 
//	0.050243, 0.051190, 0.051873, 0.052285, 0.052423, 0.052285, 
//	0.051873, 0.051190, 0.050243, 0.049041, 0.047595, 0.045919, 
//	0.044028, 0.041940, 0.039675
//};

//extern u16 RefBValueRC[getAIpointNumber]SDRAM;///by cph 0807
extern float Maxscopevalue[6];
extern float Minscopevalue[3];
extern float Scopegapvalue[6];
extern int Scope_file_count;
extern EVENTTHTHRESHOLD EventThreshold;
extern u8 Tasks_priority[14];////by cph 0730

extern float getRMSvalue(void);///by cph 0807
extern void get_RMS_value_LC(u16 nowCnter,u16 *overLCnumber,float* leakCurrentThrd,float * OverLCttl);
extern void SaveScopedata(uint8_t type,uint8_t buffcount,uint8_t wavecount);////by cph 0719

__task void TaskADScope(void);
__task void TaskADScopeSaveFile(void);
void ADC_sample(void);
//void SortScopePoint(int wave);
static int IsADOverValue_from_ADC(void);///by cph 0817
static int IsAD_Aberration(u16 wave_index);///by cph 0820
static void AD_ScopeHandle(u16 wave_index,uint8_t offset,uint8_t errortype);
static u8 IsUIStill_OverValue_AT90E(void);///by cph 0817
void sortLeakCurrentRMS(float *sort, u16 len);
static void getUIrms_from_ADC(u16 wave_index,float * UIrms);
static void ADC_3U3I_Check(void);///by cph 0820

void  Read_LeakCurrent_value(void);
static void Transfer_AD_20_Scope(u16 start_wave_num);////by cph 0821
void Jude_3U3I_Fault(void);///void  by cph 0824
void Read_3U3I_FromAT90E(void);//by cph 0826
void Cpy_ScopeFaultType(void);///by cph 0826



/*
*********************************************************************************************************
* TaskADScope()
*********************************************************************************************************
*/
__task void TaskADScope(void)
{
	u32 scopetime;
	int maxgrounp;
	static u32 Scope_start_time=0;///by cph 0806
	static u32 Lc_start_time=0;///by cph 0824
	
	printf(">>>>>Start TaskADScope.[%d]\r\n",Tasks_priority[9]);
	//////by cph 0722
	maxgrounp=MAXWAVE/20;
	Scope_start_time=sysTickGetTick();///by cph 0806
	scopetime = Scope_start_time;	

	while(1)
	{
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
	
		if(adscopePara.en_timingscope==1)
		{
			if(sysTickGetTick()-scopetime>=36000)
			{
				memcpy(&Scopevalue[Wave_ErrorType][0], &ADsampledatabuff50[(Bufgrounp+maxgrounp-1)%maxgrounp*20][0], 9600);
				Errortype[Wave_ErrorType][1]=NORMAL_SCOPE;
				Errortype[Wave_ErrorType][0]=1;
				Errortype[Wave_ErrorType][2]=1;
				Wave_ErrorType++;
				if(Wave_ErrorType>=6)
				Wave_ErrorType = 0;
				scopetime = sysTickGetTick();
			}
		}
		
		if(sysTickGetTick()-Scope_start_time>=108000)///3hours..
		{
			Scope_start_time = sysTickGetTick();
			Scope_file_count=0;
		}
		
		if(sysTickGetTick()-Lc_start_time>=36000)///1hours..
		{
			Lc_start_time = sysTickGetTick();
			if(g_LC30ms_log==1)
			g_LC30ms_log = 0;////by cph 0824
		}

BACK:
		Feeddogflag=Feeddogflag | TASK_BIT_4;
		os_dly_wait(4010);
		
	}	

}

/*
*********************************************************************************************************
*ADScopeSaveFile()
*********************************************************************************************************
*/
__task void TaskADScopeSaveFile(void)
{
	int i=0;

	printf(">>>>>Start TaskADScopeSaveFile.[%d]\r\n",Tasks_priority[10]);
	while(1)
	{
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
		
		for(i=0;i<6;i++)
		{
			if(Errortype[i][0]==1)
			{
				SaveScopedata(Errortype[i][1],i,Errortype[i][2]*4);
				Errortype[i][0]=0;
				Errortype[i][1]=0;
				Errortype[i][2]=0;
			}
		}

		BACK:
		Feeddogflag=Feeddogflag | TASK_BIT_5;
		os_dly_wait(100);
	}
}




/**********************************************************************************************************
*ADC_sample()
*********************************************************************************************************
*/
void ADC_sample(void)///250us
{
	volatile unsigned int i;
	static volatile int Pointcnter=0;
	volatile u16 ADgroupIndex=0;
	
	ADCFilter();
	ADgroupIndex = Wave_280cnter%MAXWAVE; //0---279
		
	for(i=0; i<6; i++)
		ADsampledatabuff50[ADgroupIndex][Pointcnter+i] = ADCGetChannelVal(i);	

	Pointcnter = Pointcnter + 6;
	if(Pointcnter >= Wavepoints) //480  
	{
		Pointcnter = 0;
		Wave_280cnter++; ///0--279...
		if((Wave_280cnter%20) == 0) //20===250us*80*20=400ms
		{
			ADsampleok=1;
			Bufgrounp++; ///0---13
			if(Bufgrounp>=(MAXWAVE/20)) //14
			{
				Wave_280cnter=0; ///by cph 0805
				Bufgrounp=0;
			}
		}
	}
}

/*
*********************************************************************************************************
* InsertionSortDichotomy()
*********************************************************************************************************
*/
void InsertionSortDichotomy(u16 *sort, u16 len)
{
	int i,left,right,j;
	u16 get;
    for (i = 1; i < len; i++)
    {
        get = sort[i];                   
        left = 0;                    
        right = i - 1;                
        while (left <= right)            
        {
            int mid = (left + right) / 2;
            if (sort[mid] > get)
                right = mid - 1;
            else
                left = mid + 1;
        }
        for ( j = i - 1; j >= left; j--)    
        {
            sort[j + 1] = sort[j];
        }
        sort[left] = get;                    
    }
}


void sortLeakCurrentRMS(float *sort, u16 len)
{
	int i,left,right,j;
	float get;
    for (i = 1; i < len; i++)
    {
        get = sort[i];                   
        left = 0;                    
        right = i - 1;                
        while (left <= right)            
        {
            int mid = (left + right) / 2;
            if (sort[mid] > get)
                right = mid - 1;
            else
                left = mid + 1;
        }
        for ( j = i - 1; j >= left; j--)    
        {
            sort[j + 1] = sort[j];
        }
        sort[left] = get;                    
    }
}

/*
*********************************************************************************************************
* SortScopePoint()

*********************************************************************************************************
*/
//void SortScopePoint(int wave)
//{
//	int i,j;
//	unsigned int points;
//	
//	if(Freq==50)
//		points=80;
//	else
//		points=67;
//	
//	for(i=0;i<6;i++)
//		for(j=0;j<points;j++)
//		{
//				Sortdata[i][j]=ADsampledatabuff50[wave][j*6+i];
//		}
//		
//	for(i=0;i<6;i++)
//		InsertionSortDichotomy(Sortdata[i],points);
//}

/*
*********************************************************************************************************
 IsADOverValue_from_ADC()

*********************************************************************************************************
*/
static int IsADOverValue_from_ADC(void)///by cph 0817
{

	if((UIrmsOneWave[0]>Maxscopevalue[0]) || (UIrmsOneWave[0]< Minscopevalue[0]))
	{
	
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));
		strcpy(phaseScope,"ua");
		if(UIrmsOneWave[0]>(u16)Maxscopevalue[0])
			strcpy(faultType,"over_rms");
		else
			strcpy(faultType,"under_rms");
		
//		DEBUGPRINT("UIrmsOneWave[0]= %f",UIrmsOneWave[0]);
		return VOL_OVER_VALUE;
	}
		
	if(CTNumber==METER_THREE)
	{
		if((UIrmsOneWave[1]>Maxscopevalue[1] )|| (UIrmsOneWave[1]<Minscopevalue[1]))
		{
			memset(phaseScope,0,sizeof(phaseScope));
			memset(faultType,0,sizeof(faultType));			
			strcpy(phaseScope,"ub");
			if(UIrmsOneWave[1] >(u16)Maxscopevalue[1])
				strcpy(faultType,"over_rms");
			else
				strcpy(faultType,"under_rms");			
			
			return VOL_OVER_VALUE;
		}
	}
		
	if((UIrmsOneWave[2]>Maxscopevalue[2]) || (UIrmsOneWave[2]<Minscopevalue[2]))
	{

		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));		
		strcpy(phaseScope,"uc");
		if(UIrmsOneWave[2] >(u16)Maxscopevalue[2])
			strcpy(faultType,"over_rms");
		else
			strcpy(faultType,"under_rms");		
		
//		DEBUGPRINT("UIrmsOneWave[2]= %f",UIrmsOneWave[2]);
		return VOL_OVER_VALUE;
	}
	
	if(UIrmsOneWave[3]>Maxscopevalue[3])
	{
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));		
		strcpy(phaseScope,"ia");
		strcpy(faultType,"over_rms");

//		DEBUGPRINT("UIrmsOneWave[3]= %f",UIrmsOneWave[3]);
		return CUR_OVER_VALUE;
	}
	
	if(UIrmsOneWave[4]>Maxscopevalue[4])
	{	
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));		
		strcpy(phaseScope,"ib");
		strcpy(faultType,"over_rms");
//		DEBUGPRINT("UIrmsOneWave[4]= %f",UIrmsOneWave[4]);
		return CUR_OVER_VALUE;
	}
	
	if(UIrmsOneWave[5]>Maxscopevalue[5])
	{	
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));		
		strcpy(phaseScope,"ic");
		strcpy(faultType,"over_rms");
//		DEBUGPRINT("UIrmsOneWave[5]= %f",UIrmsOneWave[5]);
		return CUR_OVER_VALUE;
	}
	return 0;
	
}

/*
*********************************************************************************************************
*IsAD_Aberration()
 VOLCHANGE-
 CURCHANGE-
*********************************************************************************************************
*/
static int IsAD_Aberration(u16 wave_index)///by cph 0817
{
	u8 i=0;
	float nextUIrms[6]={0};
	
	getUIrms_from_ADC(wave_index+1,nextUIrms);///by cph 0817
	
	for(i=0;i<6;i++)
	{		
		
		if(fabs(nextUIrms[i]-UIrmsOneWave[i])>Scopegapvalue[i])
		{	
			
			memset(phaseScope,0,sizeof(phaseScope));
			memset(faultType,0,sizeof(faultType));
			strcpy(faultType,"over_gap");
			if(i<3)
			{
				if(i==0)
					strcpy(phaseScope,"ua");					
				else if (i==1)
					strcpy(phaseScope,"ub");
				else if (i==2)
					strcpy(phaseScope,"uc");
				return VOL_CHANGE;
			}
			else
			{
				if(i==3)
					strcpy(phaseScope,"ia");					
				else if (i==4)
					strcpy(phaseScope,"ib");
				else if(i==5)
					strcpy(phaseScope,"ic");
				return CUR_CHANGE;
			}
			
		}	
	}
	return 0;		
}


/*
*********************************************************************************************************
*AD_ScopeHandle()
*********************************************************************************************************
*/
static void AD_ScopeHandle(u16 wave_index,uint8_t offset,uint8_t errortype)
{
	
	//printf("wavecount:%d\r\n",wavecount+offset);
	if((errortype==VOL_OVER_VALUE) || (errortype==CUR_OVER_VALUE))
	{
		scopeIndex = offset + 10*80;///by cph 0821
		Transfer_AD_20_Scope((wave_index+offset+MAXWAVE-10)%MAXWAVE);
		Errortype[Wave_ErrorType][0]=1;
		Errortype[Wave_ErrorType][1]= errortype;
		Errortype[Wave_ErrorType][2]= LONGSCOPECOUNT/20;
		Wave_ErrorType++;
		if(Wave_ErrorType>=6)
		Wave_ErrorType=0;
	}
	else///vol - cur- gap..
	{
		if(First_Scope_Over ==1)
		{
			scopeIndex = offset + 3*80;///by cph 0821
			Transfer_AD_20_Scope((wave_index+offset+MAXWAVE-3)%MAXWAVE);
			Err_Wave_count++;
			Errortype[Wave_ErrorType][1]=errortype;
		}
		else
		{

			if(errortype==Errortype[Wave_ErrorType][1])
			{
				Transfer_AD_20_Scope(wave_index+offset);
				Err_Wave_count++;
				if(Err_Wave_count>=5)
				{
					Errortype[Wave_ErrorType][0]= 1;
					Errortype[Wave_ErrorType][2]= Err_Wave_count;
					Err_Wave_count = 0;
					Wave_ErrorType++;
					if(Wave_ErrorType>=6)
						Wave_ErrorType=0;
					Errortype[Wave_ErrorType][1]= errortype;
					
				}
			}
			else
			{
				Errortype[Wave_ErrorType][0]= 1;
				Errortype[Wave_ErrorType][2]= Err_Wave_count;
				Err_Wave_count = 0;
				Wave_ErrorType++;
				Transfer_AD_20_Scope((wave_index+offset+MAXWAVE-3)%MAXWAVE);
				Err_Wave_count++;
				Errortype[Wave_ErrorType][1]= errortype;
				if(Wave_ErrorType>=6)
				Wave_ErrorType = 0;
			}
		}
	}
}

/*
*********************************************************************************************************
* CalibrationADscope()
*********************************************************************************************************
*/
void CalibrationADscope(float *calvalue)
{
	int i,j,k,maxgrounp;
	u32 startwave;
	u32 average,sum;
	float calibCurrent;
	
	maxgrounp=MAXWAVE/20;
	while(ADsampleok!=1){}
	ADsampleok=0;
	
	startwave=(Bufgrounp+maxgrounp-1)%maxgrounp*20;
	if(startwave<(MAXWAVE-100))
	{
		while((Wave_280cnter%MAXWAVE)<(startwave+100)){}
		memcpy(&Scopevalue[0][0],&ADsampledatabuff50[startwave][0],96000);
	}
	else if(startwave==(MAXWAVE-100))
	{
		while((Wave_280cnter%MAXWAVE)!=0){}
		memcpy(&Scopevalue[0][0],&ADsampledatabuff50[startwave][0],96000);
	}
	else
	{
		while((Wave_280cnter%MAXWAVE)!=(startwave+100)%MAXWAVE){}
		memcpy(&Scopevalue[0][0],&ADsampledatabuff50[startwave][0],(MAXWAVE-startwave)*960);
		memcpy(&Scopevalue[0][(MAXWAVE-startwave)*480],&ADsampledatabuff50[0][0],(startwave-MAXWAVE+100)*960);
	}	
		
	average=0;
	for(j=0;j<6;j++)
	{
		for(i=0;i<48000;i=i+6)
		{
			average+=Scopevalue[0][i+j];
		}
		calvalue[j*2+1]=average/8000.0f;
		average=0;
	}
	
	sum=0;
	average=0;
	for(j=0;j<6;j++)
	{
		for(i=0;i<100;i++)
		{
			for(k=0;k<480;k=k+6)
			{
				sum+=pow((Scopevalue[0][i*480+k+j]-calvalue[j*2+1]),2);
			}
			sum=(float)sum/80.0f;
			average+=(float)sqrt(sum);
			sum=0;
		}
		if(j<3)
			calvalue[j*2]=(float)average/22000.0f;
		else
		{
			////by cph 0728...
			 if((HWVersion == G060_2_400A_SHIDIAN)||(HWVersion == G061_2_400A_ANDIAN)
			 ||(HWVersion == G060_2_400A_SHIDIAN_LCD)||(HWVersion == G061_2_400A_ANDIAN_LCD))	///by cph 0609
			{
				calibCurrent = 110.0f;
			}	
			//else if	(HWVersion==CT5A_I_ADIO||HWVersion==CT5A_NO_ADIO)
			else if((HWVersion == G060_5A_SHIDIAN)||(HWVersion == G061_5A_ANDIAN)
				||(HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G061_5A_ANDIAN_LCD))	///by cph 0609
			{
				calibCurrent = 2.0f;
			}
			calvalue[j*2]=(float)average/(calibCurrent*100.0f);
		}
		average=0;
	}
}

/*
*********************************************************************************************************
* IsUIStill_OverValue_AT90E()
*********************************************************************************************************
*/
static u8 IsUIStill_OverValue_AT90E(void)///by cph 0817
{	
	u8 overFlag=0;

	if(CTNumber==METER_THREE)
	{				
		if((atm90e36ElecValue.ua/100.0f>adscopePara.umax) || (atm90e36ElecValue.ua/100.0f<adscopePara.umin))
			overFlag=1;
		
		if((atm90e36ElecValue.ub/100.0f>adscopePara.umax) || (atm90e36ElecValue.ub/100.0f<adscopePara.umin))
			overFlag=1;
		
		if((atm90e36ElecValue.uc/100.0f>adscopePara.umax) || (atm90e36ElecValue.uc/100.0f<adscopePara.umin))
			overFlag=1;
		
		if(atm90e36ElecValue.ia/1000.0f>adscopePara.imax)
			overFlag=1;	
		
		if(atm90e36ElecValue.ib/1000.0f>adscopePara.imax)
			overFlag=1;	
		
		if(atm90e36ElecValue.ic/1000.0f>adscopePara.imax)
			overFlag=1;				
			
	}
	else
	{
		if((atm90e36ElecValue.ua/100.0f>adscopePara.umax) || (atm90e36ElecValue.ua/100.0f<adscopePara.umin))
			overFlag=1;
		
		if((atm90e36ElecValue.uc/100.0f>adscopePara.umax) || (atm90e36ElecValue.uc/100.0f<adscopePara.umin))
			overFlag=1;
		
		if(atm90e36ElecValue.ia/1000.0f>adscopePara.imax)
			overFlag=1;	
				
		if(atm90e36ElecValue.ic/1000.0f>adscopePara.imax)
			overFlag=1;			

	}
	if(overFlag==0)
	{
		memset(phaseScopeHis,0,sizeof(phaseScopeHis));
		memset(faultTypeHis,0,sizeof(faultTypeHis));
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));		
		return  0;		
	}
	else 
		return  overFlag;
		
}


/*
*********************************************************************************************************
*currentOverValue()
*********************************************************************************************************
*/
int currentOverValue()
{	

	if(atm90e36ElecValue.ia/1000.0f>adscopePara.imax)
	{
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));
		strcpy(phaseScope,"ia");
		strcpy(faultType,"over_rms");
		return 100;
	}


	if(atm90e36ElecValue.ib/1000.0f>adscopePara.imax)
	{
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));
		strcpy(phaseScope,"ib");
		strcpy(faultType,"over_rms");		
		return 100;
	}

	if(atm90e36ElecValue.ic/1000.0f>adscopePara.imax)
	{
		memset(phaseScope,0,sizeof(phaseScope));
		memset(faultType,0,sizeof(faultType));
		strcpy(phaseScope,"ic");
		strcpy(faultType,"over_rms");		
	    return 100;
	}
	return 0;
	
}


/*
*********************************************************************************************************
*getUIrms_from_ADC(u16 startWave,float *UIrms)
*********************************************************************************************************
*/

static void getUIrms_from_ADC(u16 wave_index, float * UIrms)///by cph 0817
{
	u16 i,j;
	u32 allSum[6]={0};
	float bValue[6]={0}; 
	float kValue[6]={0};

	if(wave_index>=280)////by cph 0826
	{
		wave_index = wave_index - MAXWAVE;
	}
	for(i=0;i<6;i++)
		kValue[i]= SaveCabliData[i*2];
	
	for(i=0;i<6;i++)
		bValue[i]= SaveCabliData[i*2+1];	
	
	memset(allSum,0,sizeof(allSum));  // ？ 

	for (i=0;i<6;i++)
	{
		for(j=0;j<80;j++) 
		{
			Sortdata[i][j] = AD_SampleData_cpy[wave_index][j*6+i] - bValue[i]; ///by cph 0826
			allSum[i] += pow(Sortdata[i][j],2);
		}
	}

	for (i=0;i<6;i++)
	{
		*(UIrms+i) = (float)(sqrt(allSum[i]/80)/kValue[i]);
	}
}



/*
*********************************************************************************************************
 Read_LeakCurrent_value()///by cph 0820
*********************************************************************************************************
*/
 void  Read_LeakCurrent_value(void)
{

	u16    NowLCwaveCnter;
	float  overLCttl=0;
	static u16 Over_LC_number=0;///by cph 0820
  	
  NowLCwaveCnter = aiWaveCnter/80;
 // printf("NowLCwaveCnter %d \r\n",NowLCwaveCnter);
 
  if(EventThreshold.leakCurrentEnable==1)///200ms
  {
  		//printf("NowLCwaveCnter=%d \r\n",NowLCwaveCnter);
		if((hisLCwaveCnter>=189)&& (NowLCwaveCnter<=10))
			hisLCwaveCnter =0;
		
	  	if((NowLCwaveCnter-hisLCwaveCnter)>=10)///20*10==200
	  	{
			//printf("NowLC=%d his:%d\r\n",NowLCwaveCnter,hisLCwaveCnter);
	  		hisLCwaveCnter = NowLCwaveCnter;
			if(hisLCwaveCnter>=189)
			hisLCwaveCnter = 189;
			get_RMS_value_LC(NowLCwaveCnter,&Over_LC_number,&EventThreshold.leakCurrentThrd,&overLCttl);
	  	}
	 	//hisLCwaveCnter = NowLCwaveCnter;	//77
		Over_LC_number =0;
  }

	
}


static void Transfer_AD_20_Scope(u16 start_wave_num)////by cph 0821
{
	uint8_t Wave_counts=0;
	Wave_counts = SHORTSCOPECOUNT;

	if(start_wave_num<=(MAXWAVE-Wave_counts)&& (start_wave_num>=0)) 
	{

		memcpy(&Scopevalue[Wave_ErrorType][Err_Wave_count*9600],&AD_SampleData_cpy[start_wave_num][0],Wave_counts*960);///by cph 0826
	}	
	else if(start_wave_num>(MAXWAVE-Wave_counts))
	{
		///by cph 0826
		memcpy(&Scopevalue[Wave_ErrorType][Err_Wave_count*9600],&AD_SampleData_cpy[start_wave_num][0],(MAXWAVE-start_wave_num)*960);
		memcpy(&Scopevalue[Wave_ErrorType][Err_Wave_count*9600+(MAXWAVE-start_wave_num)*480],&AD_SampleData_cpy[0][0],(start_wave_num-MAXWAVE+Wave_counts)*960);
	}

}


void Jude_3U3I_Fault(void)///void  by cph 0824
{
	if(adscopePara.en_scope==1)
	{					
		if(ADsampleok==1)//20waves=400ms
		{
			ADsampleok=0;
			ADC_3U3I_Check();
		}
	}

}


void Read_3U3I_FromAT90E(void)///by cph 0826
{

	atm90e36ElecValue.ua=ATM90e36a_Read_WithCheck(URMSA)+(ATM90e36a_Read(URMSALSB)/65536.0f);
	atm90e36ElecValue.ub=ATM90e36a_Read_WithCheck(URMSA+1)+(ATM90e36a_Read(URMSALSB+1)/65536.0f);
	atm90e36ElecValue.uc=ATM90e36a_Read_WithCheck(URMSA+2)+(ATM90e36a_Read(URMSALSB+2)/65536.0f);	
	atm90e36ElecValue.ia=ATM90e36a_Read_WithCheck(IRMSA+0)+(ATM90e36a_Read(IRMSALSB+0)/65536.0f);
	atm90e36ElecValue.ib=ATM90e36a_Read_WithCheck(IRMSA+1)+(ATM90e36a_Read(IRMSALSB+1)/65536.0f);
	atm90e36ElecValue.ic=ATM90e36a_Read_WithCheck(IRMSA+2)+(ATM90e36a_Read(IRMSALSB+2)/65536.0f);
	atm90e36ElecValue.ia *= BigCTGain;
	atm90e36ElecValue.ib *= BigCTGain;
	atm90e36ElecValue.ic *= BigCTGain;	
}


void Cpy_ScopeFaultType(void)///by cph 0826
{
	memcpy(faultTypeHis,faultType,sizeof(faultType));
	memcpy(phaseScopeHis,phaseScope,sizeof(phaseScope));	
	memcpy(faultTypeCpy,faultType,sizeof(faultType));
	memcpy(phaseScopeCpy,phaseScope,sizeof(phaseScope));

}



void ADC_3U3I_Check(void)///by cph 0820
{
	u8 overFlag=0;
	int i=0,Error_Type_ret=0;
	
	memcpy(&AD_SampleData_cpy[0][0],&ADsampledatabuff50[0][0],960*MAXWAVE); ///by  cph 0826
	StartWave_20Index = ( ( Wave_280cnter + MAXWAVE - 20 ) % MAXWAVE );
	//printf("idx:%d,%d,%d\r\n",StartWave_20Index,Wave_280cnter,Scope_file_count);

	overFlag = IsUIStill_OverValue_AT90E(); ///by cph 0817 
	for(i=0;i<20;i++)
	{
		getUIrms_from_ADC(StartWave_20Index+i, UIrmsOneWave); //StartWave_Index==0-20.40.60.80.-100.120.140.160.260
		Error_Type_ret = IsADOverValue_from_ADC();
		if(	   (Error_Type_ret!=0)
			&& ((0!=strcmp(phaseScopeHis, phaseScope))||(0!=strcmp(faultTypeHis, faultType)))
			&& (Scope_file_count < adscopePara.scop_limit))
		{												
			tsk_lock();
			Read_3U3I_FromAT90E();
			tsk_unlock();
			if(IsUIStill_OverValue_AT90E()!=0)
			{								
				DEBUGPRINT("wv_idx:%d,i:%d\r\n",StartWave_20Index,i); 
				DEBUGPRINT("p_type.His: %s,new: %s\r\n",phaseScopeHis,phaseScope); 
				DEBUGPRINT("f_type.His: %s,new: %s\r\n",faultTypeHis,faultType);
				Cpy_ScopeFaultType();						
				AD_ScopeHandle(StartWave_20Index,i,Error_Type_ret); ///by cph 0817				
				First_Scope_Over = 1;
				Err_Wave_count=0;
				Error_Type_ret = 0;
				break;
			}
		}
		else if(Scope_file_count<adscopePara.scop_limit)///gap...
		{
			if(i<18)
			{
				Error_Type_ret=IsAD_Aberration(StartWave_20Index+i);
				if(Error_Type_ret!=0)
				{
					AD_ScopeHandle(StartWave_20Index,i,Error_Type_ret);
					Cpy_ScopeFaultType();						
					DEBUGPRINT("wv_idx:%d,i:%d\r\n",StartWave_20Index,i); 
					DEBUGPRINT("p_type.His: %s,new: %s\r\n",phaseScopeHis,phaseScope); 
					DEBUGPRINT("f_type.His: %s,new: %s\r\n",faultTypeHis,faultType);
					if(First_Scope_Over == 1)
					{
						First_Scope_Over = 0;
					}
					else
						;
					break;
				}
			}
		}
	}
	
	if(Error_Type_ret==0)
	{
		if(First_Scope_Over == 0)
		{
			Errortype[Wave_ErrorType][0]= 1;
			Errortype[Wave_ErrorType][2]= Err_Wave_count;
			Wave_ErrorType++;
			if(Wave_ErrorType>=6)
			Wave_ErrorType = 0;
		}
		First_Scope_Over = 1;
		Err_Wave_count=0;
	}
}



