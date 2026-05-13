#include "TaskRecognition.h"///by cph 0622

#define MAX_SAVE_ELEC_NUM  	30
#define COF_K     			1.0f

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

//#define MAX_LABSIZE	18
u8 WaveIndex=0;
u8 DeviceUnknow=0;
u8 saveEeltricAbraFlag[3]={0};
u8 CountWorkshopFlag[3]={0};
u8 ArrFullFlag=0;
MAX_MEDI_VAL readMaxMide;
S_ATM90E36_RECON_VALUE    ReconUelectric;
S_ATM90E36_RECON_VALUE		ReconUHistory;

float reconUresult[5][10];
u8  ReconDevName[3][5];
float ReconSsimValue[3][5];
float SvaluetNow[3];
float PvaluetNow[3];

float euclresult[100]={0};////

extern  u8 Tasks_priority[14];///by cph 0730
extern DEVICESTRUCTURE DevicePointsID;
extern int SaveHarmVal;

void  checkElectriScope(u8 *PhaseFlag);
void  calSSIMdev(u8 *PhaseFlag ,u8 abraIndex);
int saveElecScope(u8 PhaseFlag,u8 abraIndex);

float saveUvaluet[3][MAX_SAVE_ELEC_NUM];
float savePvaluet[3][MAX_SAVE_ELEC_NUM];
float saveQvaluet[3][MAX_SAVE_ELEC_NUM];
float saveSvaluet[3][MAX_SAVE_ELEC_NUM];
float saveFundI[3][MAX_SAVE_ELEC_NUM];
float saveTHDI[3][MAX_SAVE_ELEC_NUM];
float saveTHDU[3][MAX_SAVE_ELEC_NUM];
float saveHarmI2[3][MAX_SAVE_ELEC_NUM];
float saveHarmI3[3][MAX_SAVE_ELEC_NUM];
float saveHarmI5[3][MAX_SAVE_ELEC_NUM];
float saveHarmI7[3][MAX_SAVE_ELEC_NUM];
float saveHarmI9[3][MAX_SAVE_ELEC_NUM];

float calPvaluet[3][MAX_SAVE_ELEC_NUM];
float calQvaluet[3][MAX_SAVE_ELEC_NUM];
float calCOSvaluet[3][MAX_SAVE_ELEC_NUM];
float calFundI[3][MAX_SAVE_ELEC_NUM];
float calTHDI[3][MAX_SAVE_ELEC_NUM];
float calTHDU[3][MAX_SAVE_ELEC_NUM];
float calHarmI2[3][MAX_SAVE_ELEC_NUM];
float calHarmI3[3][MAX_SAVE_ELEC_NUM];
float calHarmI5[3][MAX_SAVE_ELEC_NUM];
float calHarmI7[3][MAX_SAVE_ELEC_NUM];
float calHarmI9[3][MAX_SAVE_ELEC_NUM];
float CalWaveArr[3][180];


__task void TaskDiDOAi_Temp(void);///by cph 0722
__task void Task_Recognition(void);///by cph 0728
void getMaxMide(u8 *PhaseFlag,u8 index);
void ReadEelcForReconU(void);
void euclideanCal(u8 *PhaseFlag);
void EuclResult(float *featureVec,u8 *PhaseFlag,u8 *indexNum,float *resultHighTh);
void Judge_Svalue_change(void);////by cph 0728
void  Judge_Pvalue_change(float *Pvalue);////by cph 0728



extern int ElementdataForRecogu(uint8_t saveharm,uint8_t startharm,uint8_t endharm,u8 Phase);
extern void meterHandle(void);
/*
*********************************************************************************************************

*********************************************************************************************************
*/
__task void Task_Recognition(void)
{	
	///u32 starttime;
	//u8 i=0;
	u8 Recogcnter=0;//
	float PvaluetNow[3]={0};///by cph 0728
	
	printf(">>>>>Start Task_Recognition.[%d]\r\n",Tasks_priority[8]);
	
	ReadEelcForReconU();
	
	while(1)
	{	
	
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
	
			
		Judge_Pvalue_change(PvaluetNow);///by cph 0728
		
		
		if(Recogcnter>1)
		{	
			Recogcnter=0;
			Judge_Svalue_change();
		}
		
		tsk_lock();
		ReadEelcForReconU();
		tsk_unlock();
		if(WaveIndex<180)
		{
			CalWaveArr[0][WaveIndex]=PvaluetNow[0];
			CalWaveArr[1][WaveIndex]=PvaluetNow[1];
			CalWaveArr[2][WaveIndex]=PvaluetNow[2];
			WaveIndex++;
		}
		else if(WaveIndex>=180)
			ArrFullFlag=1;
			
		Recogcnter++;

BACK:
		Feeddogflag=Feeddogflag | TASK_BIT_8;
		os_dly_wait(800);
		
	}
}




/*
*********************************************************************************************************
* ReadEelcForReconU
*********************************************************************************************************
*/
void ReadEelcForReconU(void)
{
	float *floatPointer;
	u8 i;
	
	memcpy(&ReconUHistory.ua,&ReconUelectric.ua,sizeof(ReconUHistory));
	ReconUelectric.ua			=		(ATM90e36a_Read_WithCheck(URMSA)	+	(ATM90e36a_Read(URMSALSB)/65536.0f));
	ReconUelectric.ub			=		(ATM90e36a_Read_WithCheck(URMSA+1)	+	(ATM90e36a_Read(URMSALSB+1)/65536.0f));
	ReconUelectric.uc			=		(ATM90e36a_Read_WithCheck(URMSA+2)	+	(ATM90e36a_Read(URMSALSB+2)/65536.0f));
	ReconUelectric.fundia= (u16)(ATM90e36a_Read_WithCheck(AI_FUND))* 3.2656/2.0*BigCTGain; 
	ReconUelectric.fundib= (u16)(ATM90e36a_Read_WithCheck(BI_FUND))* 3.2656/2.0*BigCTGain; 	
	ReconUelectric.fundic= (u16)(ATM90e36a_Read_WithCheck(CI_FUND))* 3.2656/2.0*BigCTGain; 
	floatPointer = &ReconUelectric.pttl;
	
	for(i=0;i<12;i++)
	{
		*floatPointer++	=(float)((s16)(ATM90e36a_Read_WithCheck(PMEANT+i))
		+(float)(ATM90e36a_Read(PMEANTLSB+i)/65536.0f)) * CONSTANT_1_1000*BigCTGain;
	}

	if(ReconUelectric.fundia/1000.0f>0.05f)
	{
		ReconUelectric.THD[0]=(u16)(ATM90e36a_Read_WithCheck(AI_THD))/163.84f *CONST_100_multiply; 
		ReconUelectric.hria2=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+1-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hria3=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+2-1))/163.84f *CONST_100_multiply;  
		ReconUelectric.hria5=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+4-1))/163.84f *CONST_100_multiply;
		ReconUelectric.hria7=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+6-1))/163.84f *CONST_100_multiply;  
		ReconUelectric.hria9=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+8-1))/163.84f *CONST_100_multiply;
	}
	else
	{
		ReconUelectric.THD[0] =0;
		ReconUelectric.hria2=0;
		ReconUelectric.hria3=0;
		ReconUelectric.hria5=0;
		ReconUelectric.hria7=0;
		ReconUelectric.hria9=0;
	}
	
	if(ReconUelectric.fundib/1000.0f>0.05f)
	{
		ReconUelectric.THD[1]=(u16)(ATM90e36a_Read_WithCheck(BI_THD))/163.84f *CONST_100_multiply;
		ReconUelectric.hrib2=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+1-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hrib3=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+2-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hrib5=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+4-1))/163.84f *CONST_100_multiply;		
		ReconUelectric.hrib7=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+6-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hrib9=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+8-1))/163.84f *CONST_100_multiply;
	}
  else
	{
   	ReconUelectric.THD[1] =0;
		ReconUelectric.hrib2=0;
		ReconUelectric.hrib3=0;
		ReconUelectric.hrib5=0;
		ReconUelectric.hrib7=0;
		ReconUelectric.hrib9=0;
	}

  if(ReconUelectric.fundic/1000.0f>0.05f)
	{
		ReconUelectric.THD[2]=(u16)(ATM90e36a_Read_WithCheck(CI_THD))/163.84f *CONST_100_multiply; 
		ReconUelectric.hric2=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+1-1))/163.84f *CONST_100_multiply;
		ReconUelectric.hric3=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+2-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hric5=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+4-1))/163.84f *CONST_100_multiply;		
		ReconUelectric.hric7=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+6-1))/163.84f *CONST_100_multiply; 
		ReconUelectric.hric9=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+8-1))/163.84f *CONST_100_multiply; 
	}
  else
	{
		ReconUelectric.THD[2] =0;	
		ReconUelectric.hric2=0;
		ReconUelectric.hric3=0;
		ReconUelectric.hric5=0;
		ReconUelectric.hric7=0;
		ReconUelectric.hric9=0;
		
	}
	
	ReconUelectric.THD[3]=(u16)(ATM90e36a_Read_WithCheck(AV_THD))/163.84f *CONST_100_multiply; 
	ReconUelectric.THD[4]=(u16)(ATM90e36a_Read_WithCheck(BV_THD))/163.84f *CONST_100_multiply; 	
	ReconUelectric.THD[5]=(u16)(ATM90e36a_Read_WithCheck(CV_THD))/163.84f *CONST_100_multiply; 
		
	enableHarmCal();	
	
	
}


void checkElectriScope(u8 *PhaseFlag)
{  
	float UvaluetTemp[3];
	float *pU;	
	float PvaluetTemp[3];
	float *pP;
	float QvaluetTemp[3];
	float *pQ;
	float SvaluetTemp[3];
	float *pS;	
	float FundItemp[3];
	float *pFundI;
	float THDItemp[3];
	float *pTHDI;
	float THDUtemp[3];
	float *pTHDU;
	float Hr2[3];
	float *pHr2=NULL;	
	float Hr3[3];
	float *pHr3=NULL;
	float Hr5[3];
	float *pHr5=NULL;	
	float Hr7[3];
	float *pHr7;
	float Hr9[3];
	float *pHr9;	
	u8 i,saveNumber;
	u32 delayTime;
	u8 steadyIndex[3]={0};
	u8 stopScopeIndex[3]={0};
	u8 AbraFlagCheck[3];
	//static u32 samePtime[3]={0};///by cph 0810
	
	memset(saveUvaluet,0,sizeof(saveUvaluet));
	memset(savePvaluet,0,sizeof(savePvaluet));
	memset(saveQvaluet,0,sizeof(saveQvaluet));	
	memset(saveSvaluet,0,sizeof(saveSvaluet));	
	memset(saveFundI,0,sizeof(saveFundI));	
	memset(saveTHDI,0,sizeof(saveTHDI));	
	memset(saveTHDU,0,sizeof(saveTHDU));
	memset(saveHarmI2,0,sizeof(saveHarmI2));
	memset(saveHarmI3,0,sizeof(saveHarmI3));
	memset(saveHarmI5,0,sizeof(saveHarmI5));
	memset(saveHarmI7,0,sizeof(saveHarmI7));
	memset(saveHarmI9,0,sizeof(saveHarmI9));	
	memset(stopScopeIndex,0,sizeof(stopScopeIndex));
	memset(steadyIndex,0,sizeof(steadyIndex));
	memcpy(AbraFlagCheck,PhaseFlag,3);
	
	for(saveNumber=1;saveNumber<MAX_SAVE_ELEC_NUM;saveNumber++)
	{
		for(i=0;i<3;i++)
		{
			 if(AbraFlagCheck[i]==1)
			 {
					UvaluetTemp	[i]=  (ATM90e36a_Read_WithCheck(URMSA+i)+(ATM90e36a_Read(URMSALSB)/65536.0f))/100.0f;
					PvaluetTemp [i]=	(float)	((s16)(ATM90e36a_Read_WithCheck(PMEANT+1+i))+(float)(ATM90e36a_Read(PMEANT+1+i)/65536.0f)) * CONSTANT_1_1000*BigCTGain;	
					QvaluetTemp [i]=	(float)	((s16)(ATM90e36a_Read_WithCheck(PMEANT+5+i))+(float)(ATM90e36a_Read(PMEANT+5+i)/65536.0f)) * CONSTANT_1_1000*BigCTGain;	
					SvaluetTemp [i]=	(float)	((s16)(ATM90e36a_Read_WithCheck(PMEANT+9+i))+(float)(ATM90e36a_Read(PMEANT+9+i)/65536.0f)) * CONSTANT_1_1000*BigCTGain;				
					FundItemp[i]= (u16)(ATM90e36a_Read_WithCheck(AI_FUND+i*2))* 3.2656/2.0*BigCTGain/1000.0f;	
					THDItemp[i]=(u16)(ATM90e36a_Read_WithCheck(AI_THD+0x20*i))/163.84f *CONST_100_multiply/10000.0f;		
					THDUtemp[i]=(u16)(ATM90e36a_Read_WithCheck(AV_THD+0x20*i))/163.84f *CONST_100_multiply/10000.0f;
					if(i==0)
					{
						Hr2[i]=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+1-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr3[i]=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+2-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr5[i]=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+4-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr7[i]=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+6-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr9[i]=(u16)(ATM90e36a_Read_WithCheck(AI_HR2+8-1))/163.84f *CONST_100_multiply/10000.0f; 
					}
					else if(i==1)
					{
						Hr2[i]=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+1-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr3[i]=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+2-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr5[i]=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+4-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr7[i]=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+6-1))/163.84f *CONST_100_multiply/10000.0f; 
						Hr9[i]=(u16)(ATM90e36a_Read_WithCheck(BI_HR2+8-1))/163.84f *CONST_100_multiply/10000.0f; 
					}
					else if(i==2)
					{
						Hr2[i]=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+1-1))/163.84f *CONST_100_multiply/10000.0f;
						Hr3[i]=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+2-1))/163.84f *CONST_100_multiply/10000.0f;
						Hr5[i]=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+4-1))/163.84f *CONST_100_multiply/10000.0f;	
						Hr7[i]=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+6-1))/163.84f *CONST_100_multiply/10000.0f;
						Hr9[i]=(u16)(ATM90e36a_Read_WithCheck(CI_HR2+8-1))/163.84f *CONST_100_multiply/10000.0f;
					}						
				 if(FundItemp[i]<0.05f)
				 {
						THDItemp[i] =0;	
				 }					 
			
				 saveUvaluet[i][saveNumber] = UvaluetTemp [i];
				 savePvaluet[i][saveNumber] = PvaluetTemp [i];
				 saveQvaluet[i][saveNumber] = QvaluetTemp [i];
				 saveSvaluet[i][saveNumber] = SvaluetTemp [i];
				 saveFundI[i][saveNumber]   = FundItemp[i];
				 saveTHDI[i][saveNumber]    = THDItemp[i];		
				 saveTHDU[i][saveNumber]    = THDUtemp[i];	
				 saveHarmI2[i][saveNumber]    = Hr2[i];	
				 saveHarmI3[i][saveNumber]    = Hr3[i];	
				 saveHarmI5[i][saveNumber]    = Hr5[i];					 
				 saveHarmI7[i][saveNumber]  = Hr7[i];	
				 saveHarmI9[i][saveNumber]  = Hr9[i];			 
				 
				 if(((saveNumber>2)&&\
					 (fabs(savePvaluet[i][saveNumber-1]-savePvaluet[i][saveNumber-2])<0.03f)&&\
					 (fabs(savePvaluet[i][saveNumber]-savePvaluet[i][saveNumber-1])<0.03f)&&\
					 (fabs(savePvaluet[i][saveNumber]-savePvaluet[i][saveNumber-2])<0.03f)))
				 {
						 AbraFlagCheck[i]=0;	
						 stopScopeIndex[i]=saveNumber;
						 DeviceUnknow=0;
						 break;
				 }
				 else if((savePvaluet[i][saveNumber]-savePvaluet[i][saveNumber-1]<-0.03f))
				 {
						 AbraFlagCheck[i]=0;
						 stopScopeIndex[i]=saveNumber;					 
						 DeviceUnknow=1;				 
						 break;
				 }
				 else
				 {		
					 if(saveNumber==MAX_SAVE_ELEC_NUM-1)
					 {
						 AbraFlagCheck[i]=0;	
						 stopScopeIndex[i]=saveNumber;					 
						 DeviceUnknow=1;
					 }
				 }			 
			 }		
		}

		enableHarmCal();	
		delayTime=sysTickGetTick();
		while(sysTickGetTick()-delayTime<6){} 			
	}

	pU = &ReconUHistory.ua;
	pP = &ReconUHistory.pa;
	pQ = &ReconUHistory.qa;
	pS = &ReconUHistory.sa;
	pFundI = &ReconUHistory.fundia;
	pTHDU = &ReconUHistory.THD[3];
	pTHDI = &ReconUHistory.THD[0];
	pHr2=		&ReconUHistory.hria2;
	pHr3=		&ReconUHistory.hria3;
	pHr5=		&ReconUHistory.hria5;	
	pHr7=	&ReconUHistory.hria7;
	pHr9=	&ReconUHistory.hria9;
	for(i=0;i<3;i++)
	{
		 saveUvaluet[i][0] = *(pU+i)/100.0f;
		 savePvaluet[i][0] = *(pP+i);
		 saveQvaluet[i][0] = *(pQ+i);
		 saveSvaluet[i][0] = *(pS+i);
		 saveFundI[i][0]   = *(pFundI+i)/1000.0f;
		 saveTHDI[i][0]    = *(pTHDI+i)/10000.0f;		
		 saveTHDU[i][0]    = *(pTHDU+i)/10000.0f;
		 saveHarmI2[i][0]	 = *(pHr2+i)/10000.0f;
		 saveHarmI3[i][0]	 = *(pHr3+i)/10000.0f;
		 saveHarmI5[i][0]	 = *(pHr5+i)/10000.0f;			
		 saveHarmI7[i][0]	 = *(pHr7+i)/10000.0f;
		 saveHarmI9[i][0]	 = *(pHr9+i)/10000.0f;
	}

	for(i=0;i<3;i++)
	{
		printf("steady_Index[%d]=%d\r\n",i,steadyIndex[i]);
		printf("stop_ScopeIndex[%d]=%d\r\n",i,stopScopeIndex[i]);
		if(*(PhaseFlag+i)==1)
		{		
			calSSIMdev(PhaseFlag,stopScopeIndex[i]);
			if(stopScopeIndex[i]>1)
			{
				saveElecScope(i,stopScopeIndex[i]);
				meterHandle();
				ElementdataForRecogu(1,1,SaveHarmVal,i);
			}			
		}	
	}
}

/*
*********************************************************************************************************
getMaxMide()
*********************************************************************************************************
*/
void getMaxMide(u8 *PhaseFlag,u8 index)
{
	u8 i,j;
	u8 AbraFlagGetmax[3];
	float tempValue;
	
	memcpy(AbraFlagGetmax,PhaseFlag,3);
	memset(&readMaxMide,0,sizeof(readMaxMide));
	for(i=0;i<3;i++)
	{
		if(AbraFlagGetmax[i]==1)
		{
			for(j=1;j<=index;j++)
			{
				if((calPvaluet[i][j]-readMaxMide.Pmax[i])>0)
					readMaxMide.Pmax[i]= calPvaluet[i][j];
				
				if((calQvaluet[i][j]>0)&&((calQvaluet[i][j]-readMaxMide.Qmax[i])>0))
					readMaxMide.Qmax[i]= calQvaluet[i][j];	
				else if ((calQvaluet[i][j]<0)&&((calQvaluet[i][j]-readMaxMide.Qmax[i])<0))
					readMaxMide.Qmax[i]= calQvaluet[i][j];
				
				if((calCOSvaluet[i][j]-readMaxMide.COSmax[i])>0)
					readMaxMide.COSmax[i]= calCOSvaluet[i][j];					
			
			}
			
			
			
			for(j=1;j<=index;j++)
			{			
				tempValue = calTHDI[i][j]/(readMaxMide.Pmax[i]/0.23f);
				tempValue -= saveTHDU[i][j];
				if(tempValue<0)
					tempValue = 0;
				
				if((tempValue- readMaxMide.THDImax[i])>0)
					readMaxMide.THDImax[i]= tempValue;///
				if(readMaxMide.THDImax[i]>2)
				  readMaxMide.THDImax[i]=2;    
				
			}
			if(index>3)
			{
				readMaxMide.Pmedi[i] = (calPvaluet[i][index-1]+calPvaluet[i][index-2])/2.0f;
				readMaxMide.Qmedi[i] = (calQvaluet[i][index-1]+calQvaluet[i][index-2])/2.0f;		
				readMaxMide.COSmedi[i] = (calCOSvaluet[i][index-1]+calCOSvaluet[i][index-2])/2.0f;		
				
				tempValue=((calTHDI[i][index-1]+calTHDI[i][index-2])/2.0f)/(readMaxMide.Pmax[i]/0.23f);
				tempValue -= ((saveTHDU[i][index-1])+(saveTHDU[i][index-2]))/2.0f;
				if(tempValue<0)
					tempValue = 0;
				readMaxMide.THDImedi[i]= tempValue;
				//readMaxMide.THDImedi[i] = ((calTHDI[i][index-1]+calTHDI[i][index-2])/2.0f)/(readMaxMide.Pmax[i]/0.23f);
				if(readMaxMide.THDImedi[i]>2)
				  readMaxMide.THDImedi[i]=2;  
			}
      else
			{
			
				readMaxMide.Pmedi[i] = readMaxMide.Pmax[i];
				readMaxMide.Qmedi[i] = readMaxMide.Qmax[i];		
				readMaxMide.COSmedi[i] = readMaxMide.COSmax[i];		
				readMaxMide.THDImedi[i] = readMaxMide.THDImax[i];
				if(readMaxMide.THDImedi[i]>2)
					readMaxMide.THDImedi[i]=2;  				
				
			}						
	 }
 }
}

 
/*
*********************************************************************************************************
 calSSIMdev()
*********************************************************************************************************
*/
	
void 	calSSIMdev(u8 *PhaseFlag,u8 abraIndex)
{
	u8 calAbraFlag[3];
	u8 i,j;
	bool flagX;
	bool flagX1;
	
	float calSvaluet[3][MAX_SAVE_ELEC_NUM];
	float calFundI[3][MAX_SAVE_ELEC_NUM];
	float readU[3];
	float fTempValue,fTempValue1;
	float MinHri7=0,MaxHri7=0;
	float MinHri9=0,MaxHri9=0;
	for(i=0;i<3;i++)
	{
	readU[i]=	(float)(ATM90e36a_Read_WithCheck(URMSA+i)	+	(ATM90e36a_Read_WithCheck(URMSALSB+i)/65536.0f))/100.0f;
	if(readU[i]<0.1f)
	readU[i] =0.1f;
	}
	
	memcpy(calAbraFlag,PhaseFlag,3);
	memset(calSvaluet,0,sizeof(calSvaluet));
	memset(calPvaluet,0,sizeof(calPvaluet));
	memset(calQvaluet,0,sizeof(calQvaluet));	
	memset(calFundI,0,sizeof(calFundI));	
	memset(calTHDI,0,sizeof(calTHDI));	
	memset(calTHDU,0,sizeof(calTHDU));
	memset(calCOSvaluet,0,sizeof(calCOSvaluet));
	memset(calHarmI7,0,sizeof(calHarmI7));
	memset(calHarmI9,0,sizeof(calHarmI9));

	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=0;j<=abraIndex;j++)
			{
					calTHDI[i][j] = saveTHDI[i][j];
					if (j>0 && calTHDI[i][j]==0)
						calTHDI[i][j] =calTHDI[i][j-1];
					if (calTHDI[i][j]<0)
						calTHDI[i][j] =0;
			}				
		}
	}
	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=0;j<=abraIndex;j++)
			{
				fTempValue = 230.0f/readU[i];
				
				calPvaluet[i][j]=savePvaluet[i][j]*powf(fTempValue,2);
				calQvaluet[i][j]=saveQvaluet[i][j]*powf(fTempValue,2);
				calSvaluet[i][j]=saveSvaluet[i][j]*powf(fTempValue,2);	
				calFundI[i][j]=saveFundI[i][j]*fTempValue;
				if (j>0 && calFundI[i][j]==0)
					calFundI[i][j] =calFundI[i][j-1];
				
				if(calFundI[i][j] > (calPvaluet[i][j]/0.23f))
					calFundI[i][j] = (calPvaluet[i][j]/0.23f);
				
				calHarmI7[i][j]=saveHarmI7[i][j]*calFundI[i][j];
				if (j>0 && calHarmI7[i][j]==0)
					calHarmI7[i][j] =calHarmI7[i][j-1];
				
				calHarmI9[i][j]=saveHarmI9[i][j]*calFundI[i][j];
				if (j>0 && calHarmI9[i][j]==0)
					calHarmI9[i][j] =calHarmI9[i][j-1];				
				
				
				
			}				
		}
	}	
		
	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=1;j<=abraIndex;j++)
			{
				if((calSvaluet[i][0]< calPvaluet[i][0]))
					calPvaluet[i][0] = calSvaluet[i][0];
				
				if((calSvaluet[i][j]< calPvaluet[i][j]))
					calPvaluet[i][j] = calSvaluet[i][j];			
				
				fTempValue = sqrtf(powf(calSvaluet[i][j],2)+powf(calSvaluet[i][0],2)-2*calPvaluet[i][j]* calPvaluet[i][0]\
				- 2*sqrtf(powf(calSvaluet[i][0],2)-powf(calPvaluet[i][0],2))*sqrtf(powf(calSvaluet[i][j],2)-powf(calPvaluet[i][j],2)));
				
				fTempValue1 = sqrtf(powf(calSvaluet[i][j],2)+powf(calSvaluet[i][0],2)-2*calPvaluet[i][j]* calPvaluet[i][0]\
				+ 2*sqrtf(powf(calSvaluet[i][0],2)-powf(calPvaluet[i][0],2))*sqrtf(powf(calSvaluet[i][j],2)-powf(calPvaluet[i][j],2)));

				if(fTempValue<0.001f)
					fTempValue=0.001f;
				
				if(fTempValue1<0.001f)
					fTempValue1=0.001f;
				
				flagX=(calPvaluet[i][j]-calPvaluet[i][0]>0.085f)&&(calPvaluet[i][j]-calPvaluet[i][0]<0.17f);
				flagX1=(calPvaluet[i][j]-calPvaluet[i][0]>0.21f)&&(calPvaluet[i][j]-calPvaluet[i][0]<0.3f);
				
				
				if(((calPvaluet[i][0]>0.5f)&&(flagX||flagX1))||((fTempValue/fTempValue1)<0.4f))
					calCOSvaluet[i][j] = (calPvaluet[i][j]- calPvaluet[i][0])/(1.15f*fTempValue);	
				else
					calCOSvaluet[i][j] = (calPvaluet[i][j]- calPvaluet[i][0])/fTempValue;
        
				if(calCOSvaluet[i][j]>1.0f)
						calCOSvaluet[i][j] =1.0f;
			}				
		}
	}	
	
	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=1;j<=abraIndex;j++)
			{
					calPvaluet[i][j]=calPvaluet[i][j]-calPvaluet[i][0];
					calQvaluet[i][j]=calQvaluet[i][j]-calQvaluet[i][0];
				  	
			}				
		}
	}		

	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=1;j<=abraIndex;j++)
			{
				calHarmI7[i][j]-=calHarmI7[i][0];
				
				calHarmI9[i][j]-=calHarmI9[i][0];
			}
			
			MinHri7=0;
			MinHri9=0;
			for(j=1;j<=abraIndex;j++)
			{
				if(calHarmI7[i][j]<MinHri7)
					MinHri7=calHarmI7[i][j];
				
				if(calHarmI7[i][j]>MaxHri7)
					MaxHri7=calHarmI7[i][j];
				
				if(calHarmI9[i][j]<MinHri9)
					MinHri9=calHarmI9[i][j];
				
				if(calHarmI9[i][j]>MaxHri9)
					MaxHri9=calHarmI9[i][j];								
			}
			printf("MinHri7=%f\r\n",MinHri7);
			printf("MinHri9=%f\r\n",MinHri9);
		}
	}			
	
	for(i=0;i<3;i++)
	{
		if(calAbraFlag[i]==1)
		{
			for(j=1;j<=abraIndex;j++)
			{                        
				//hzl 6.28
				fTempValue = calTHDI[i][j]*calFundI[i][j];		
				fTempValue1 = calTHDI[i][0]*calFundI[i][0];	
				if(fTempValue==0)
					fTempValue = fTempValue1;
				
				printf("fTempValue=%f\r\n ",fTempValue);
				printf("fTempValue1=%f\r\n ",fTempValue1);
				
				if(fTempValue1<0.05f)
					calTHDI[i][j] =fTempValue-fTempValue1;
				else if(fTempValue-fTempValue1>0.45f)
					calTHDI[i][j] =fTempValue-fTempValue1;
				else if(fTempValue-fTempValue1>0.2f)
				{
					if((MAX(fabs(MinHri7),fabs(MaxHri7))<0.07f)&&(MAX(fabs(MinHri9),fabs(MaxHri9))<0.07f))
					{
						calTHDI[i][j] =fTempValue-fTempValue1;		
					}
					else
					{
						calTHDI[i][j] =sqrtf(fTempValue-fTempValue1);
					}
				}
				else if(fTempValue-fTempValue1>0)
				{
					if((MAX(fabs(MinHri7),fabs(MaxHri7))<0.07f)&&(MAX(fabs(MinHri9),fabs(MaxHri9))<0.07f))
						calTHDI[i][j] =fTempValue-fTempValue1;
					else
						calTHDI[i][j] =sqrtf(pow(fTempValue,2)+pow(fTempValue1,2)-2*fTempValue1*fTempValue*0.75f);
				}
				else
				{
					if((MAX(fabs(MinHri7),fabs(MaxHri7))<0.07f)&&(MAX(fabs(MinHri9),fabs(MaxHri9))<0.07f))
						calTHDI[i][j] =fTempValue-fTempValue1;
					else
						calTHDI[i][j] =sqrtf(pow(fTempValue,2)+pow(fTempValue1,2)-2*fTempValue1*fTempValue*0.78f);
				}
				
				if (calTHDI[i][j]<0)
				{
					calTHDI[i][j] = 0;
				}
			
				printf("fTempValue=%f fTempValue1=%f rst=%f MinHri7=%f MaxHri7=%f  MinHri9=%f MaxHri9=%f Dt=%d\r\n",fTempValue,fTempValue1,calTHDI[i][j],MinHri7,MaxHri7,MinHri9,MaxHri9,DeviceUnknow);
			}				
		} 
	}

	getMaxMide(PhaseFlag,abraIndex);	
	euclideanCal(PhaseFlag);	
}

/*
*********************************************************************************************************
euclideanCal()
*********************************************************************************************************
*/
void euclideanCal(u8 *PhaseFlag)
{
	u8 i,j,u8temp,k;
	u8 AbraFlag[3];
//	float tempValue;
	float featureLib[9]={0};
	u8 devIndex[3]={0}; 
	float ssimValue[3];
		
	memcpy(AbraFlag,PhaseFlag,3);	
	
  memset(reconUresult,0,sizeof(reconUresult));	
	memset(ReconDevName,0,sizeof(ReconDevName));
	memset(ReconSsimValue,0,sizeof(ReconSsimValue));	
	memset(ssimValue,0,sizeof(ssimValue));
	memset(devIndex,0,sizeof(devIndex));
	
	for(i=0;i<3;i++)
	{
		j=0;
		memset(reconUresult,0,sizeof(reconUresult));
		if(AbraFlag[i]==1)
		{
			featureLib[j++] = readMaxMide.Pmedi[i];
			featureLib[j++] = readMaxMide.Pmax[i];
			featureLib[j++] = readMaxMide.Qmedi[i];
			featureLib[j++] = readMaxMide.Qmax[i];	
			featureLib[j++] = readMaxMide.COSmedi[i];
			featureLib[j++] = readMaxMide.COSmax[i];			
			featureLib[j++] = readMaxMide.THDImedi[i];
			featureLib[j++] = readMaxMide.THDImax[i];
			//TestPrintf
			printf("readMaxMide.Pmedi[%d]=%f\r\n",i,readMaxMide.Pmedi[i]);	
			printf("readMaxMide.Pmax[%d]=%f\r\n",i,readMaxMide.Pmax[i]);
			printf("readMaxMide.Qmedi[%d]=%f\r\n",i,readMaxMide.Qmedi[i]);
			printf("readMaxMide.Qmax[%d]=%f\r\n",i,readMaxMide.Qmax[i]);
			printf("readMaxMide.COSmedi[%d]=%f\r\n",i,readMaxMide.COSmedi[i]);
			printf("readMaxMide.COSmax[%d]=%f\r\n",i,readMaxMide.COSmax[i]);
			printf("readMaxMide.THDImedi[%d]=%f\r\n",i,readMaxMide.THDImedi[i]);
			printf("readMaxMide.THDImax[%d]=%f\r\n",i,readMaxMide.THDImax[i]);
			EuclResult(featureLib,AbraFlag,devIndex,ssimValue);		
			
			for(k=0;k<3;k++)
			{
				u8temp = devIndex[k];
				printf("the phase is %d, the name is %s,the ssim is %f the index is%d\r\n",i,DeviceType[u8temp],ssimValue[k],u8temp);
				ReconDevName[i][k]=u8temp;
				ReconSsimValue[i][k]=ssimValue[k];
			}	
		}
	}
}

/*
*********************************************************************************************************
 EuclResult()
*********************************************************************************************************
*/
void EuclResult(float *featureVec,u8 *PhaseFlag,u8 *indexNum,float *resultHighTh )
{
	u8 i,j;
//	u8 AbraFlag[3];	
	float sumValue=0;
//	memcpy(AbraFlag,PhaseFlag,3);	
	u8 temp[3]={0};
	float tempFloat;

	printf("LibArrLen=%d\r\n",LibArrLen);
	for(i=0;i<LibArrLen;i++)
	{
		sumValue =0 ;
		for(j=0;j<8;j++)
		{
			sumValue += powf((*(featureVec+j)-FeatureLab[i][j]),2);
		}
		
		euclresult[i] = 1/(1+COF_K*sqrtf(sumValue));
	}
  for(i=1;i<LibArrLen;i++)
	{
		if(euclresult[i]-euclresult[0]>0)
		{
			euclresult[0]=euclresult[i];	
      temp[0] = i;	
		}
	}

	if(temp[0]!=0)
		euclresult[temp[0]]= 0;
	
  for(i=2;i<LibArrLen;i++)
	{
		if(euclresult[i]-euclresult[1]>0)
		{
			euclresult[1]=euclresult[i];	
     temp[1] = i;			
		}	
	}	

	if(temp[1]!=0)
		euclresult[temp[1]]= 0;
	
  for(i=3;i<LibArrLen;i++)
	{
		if(euclresult[i]-euclresult[2]>0)
		{
			euclresult[2]=euclresult[i];	
			temp[2] = i;
      			
		}	
	}
//	for(i=0;i<MAX_LABSIZE;i++)
//		printf("result[%d]=%f\r\n",i,result[i]);
	for(i=0;i<3;i++)
	{
		tempFloat = FeatureLab[temp[i]][9];
		printf(" the index is %f\r\n",tempFloat);
		*(indexNum+i) = (u8)tempFloat;
		
	}
  

  for(i=0;i<3;i++)
    *(resultHighTh+i) = euclresult[i];
	
}

/*
*********************************************************************************************************
*saveElecScope()
*********************************************************************************************************
*/
int saveElecScope(u8 PhaseFlag,u8 abraIndex)
{


	cJSON *Event = NULL;
	cJSON *Device1=NULL;
	cJSON *Device2=NULL;
	cJSON *Device3=NULL;
	cJSON *Transilience=NULL;
	cJSON *Voltage=NULL;
	cJSON *Power=NULL;
	cJSON *Qpower=NULL;
	cJSON *Spower=NULL;
	cJSON *Thdi=NULL;
	cJSON *Thdu=NULL;
	cJSON *Fundi=NULL;
	cJSON *CJHri2=NULL;
	cJSON *CJHri3=NULL;
	cJSON *CJHri5=NULL;		
	cJSON *CJHri7=NULL;
	cJSON *CJHri9=NULL;
	char *Getdata=NULL;
	int trytime;
	RTCDateTime RTCtime;
	char time[30]={0};
	u8 TempFrist=0,TempSecond=0,TempThrid=0;
	u8 ret =0;
	cJSON *root = cJSON_CreateObject();
	if(root == NULL)///by cph 0813
	{
	 printf("saveElecScope cJSON_CreateObject fail.\r\n");
	 return 1;
	}
	ret = RTC_GetDateTime(&RTCtime);
	if(ret==1)
	{
		cJSON_Delete(root);///by cph 0810
		return 1;
	}
	if(RTCtime.bSeconds==59)
	{
		RTCtime.bSeconds= RTCtime.bSeconds-1;///by cph 0716
	}
	sprintf(time,"%04d-%02d-%02d %02d:%02d:%02d",RTCtime.bYears+2000,RTCtime.bMonths,RTCtime.bDays,
													  RTCtime.bHours,RTCtime.bMinutes,RTCtime.bSeconds);
	cJSON_AddStringToObject(root,"eq_type", "iotmtA");	
	cJSON_AddStringToObject(root,"data_topic", "appliance");
	cJSON_AddStringToObject(root,"sid", SID);
	cJSON_AddStringToObject(root,"time", time);	
	cJSON_AddStringToObject(root,"soft_hardware_version", TD_SOFT_VERSION);

	if((DevicePointsID.CompanyID==0)||////by cph 0730
		((DevicePointsID.MonitorID[0]==0)&&(DevicePointsID.MonitorID[1]==0)&&(DevicePointsID.MonitorID[2]==0)))
	{
		cJSON_Delete(root);///by cph 0810
		return 1;///
	}
	else
	{
		if(DevicePointsID.CompanyID!=0)
			cJSON_AddNumberToObject(root,"cid",DevicePointsID.CompanyID);
		else
			cJSON_AddNullToObject(root,"cid");
		
		if(PhaseFlag==0)
		{
			if(DevicePointsID.MonitorID[0]!=0)
				cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[0]);
			else
				cJSON_AddNullToObject(root,"mtid");
			
			if(DevicePointsID.PointID[0]!=0)
				cJSON_AddNumberToObject(root,"pid",DevicePointsID.PointID[0]);
			else
				cJSON_AddNullToObject(root,"pid");		
		}
		else if(PhaseFlag==1)
		{
			if(DevicePointsID.MonitorID[1]!=0)
				cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[1]);
			else
				cJSON_AddNullToObject(root,"mtid");
			
			if(DevicePointsID.PointID[1]!=0)
				cJSON_AddNumberToObject(root,"pid",DevicePointsID.PointID[1]);
			else
				cJSON_AddNullToObject(root,"pid");			
		}	
		else if(PhaseFlag==2)
		{
			if(DevicePointsID.MonitorID[2]!=0)
				cJSON_AddNumberToObject(root,"mtid",DevicePointsID.MonitorID[2]);
			else
				cJSON_AddNullToObject(root,"mtid");
			
			if(DevicePointsID.PointID[2]!=0)
				cJSON_AddNumberToObject(root,"pid",DevicePointsID.PointID[2]);
			else
				cJSON_AddNullToObject(root,"pid");					
		}
		
	}
	
	switch(PhaseFlag)
	{
		case 0 :
			cJSON_AddStringToObject(root,"meter_sn", "A");
			break;
		case 1 :
			cJSON_AddStringToObject(root,"meter_sn", "B");
			break;
		case 2 :
			cJSON_AddStringToObject(root,"meter_sn", "C");
			break;
		default:
			cJSON_AddStringToObject(root,"meter_sn", SID);
			break;			
	}
	Event=cJSON_CreateArray();
	Device1=cJSON_CreateObject();
	TempFrist=ReconDevName[PhaseFlag][0];
	
	
	if(TempFrist==5)
	{
		if((((readMaxMide.Pmedi[PhaseFlag]>0.085f)&&(readMaxMide.Pmax[PhaseFlag]<0.3f)))&&\
			(readMaxMide.Pmax[PhaseFlag]-readMaxMide.Pmedi[PhaseFlag]<0.04f)&&(readMaxMide.Qmax[PhaseFlag]<0.01f)&&(readMaxMide.THDImax[PhaseFlag]-readMaxMide.THDImedi[PhaseFlag]<0.45f)&&\
			((savePvaluet[PhaseFlag][abraIndex]-savePvaluet[PhaseFlag][abraIndex-1])+(savePvaluet[PhaseFlag][abraIndex-1]-savePvaluet[PhaseFlag][abraIndex-2]))<0.03f&&(DeviceUnknow!=1))
			{
				cJSON_AddNumberToObject(Device1,DeviceType[TempFrist],ReconSsimValue[PhaseFlag][0]);
			}
			else
			{
				cJSON_AddNumberToObject(Device1,"Unknow",ReconSsimValue[PhaseFlag][0]);
				printf("the phase is %d, the name is Unknow,the ssim is %f\r\n",PhaseFlag,ReconSsimValue[PhaseFlag][1]);
				printf("savePvaluet[C][abraIndex]=%f\r\n",savePvaluet[PhaseFlag][abraIndex]);
				printf("savePvaluet[C][abraIndex-1]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-1]);
				printf("savePvaluet[C][abraIndex-2]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-2]);
			}

	}	
	else
		cJSON_AddNumberToObject(Device1,DeviceType[TempFrist],ReconSsimValue[PhaseFlag][0]);

	cJSON_AddItemToArray(Event,Device1);
	Device2=cJSON_CreateObject();
	TempSecond=ReconDevName[PhaseFlag][1];
	if(TempSecond==5)
	{
		if((((readMaxMide.Pmedi[PhaseFlag]>0.085f)&&(readMaxMide.Pmax[PhaseFlag]<0.3f)))&&\
			(readMaxMide.Pmax[PhaseFlag]-readMaxMide.Pmedi[PhaseFlag]<0.04f)&&(readMaxMide.Qmax[PhaseFlag]<0.01f)&&(readMaxMide.THDImax[PhaseFlag]-readMaxMide.THDImedi[PhaseFlag]<0.45f)&&\
			((savePvaluet[PhaseFlag][abraIndex]-savePvaluet[PhaseFlag][abraIndex-1])+(savePvaluet[PhaseFlag][abraIndex-1]-savePvaluet[PhaseFlag][abraIndex-2]))<0.03f&&(DeviceUnknow!=1))
			{
				cJSON_AddNumberToObject(Device2,DeviceType[TempSecond],ReconSsimValue[PhaseFlag][1]);
			}
		else
		{
				cJSON_AddNumberToObject(Device2,"Unknow",ReconSsimValue[PhaseFlag][1]);
				printf("the phase is %d, the name is Unknow,the ssim is %f\r\n",PhaseFlag,ReconSsimValue[PhaseFlag][1]);
				printf("savePvaluet[C][abraIndex]=%f\r\n",savePvaluet[PhaseFlag][abraIndex]);
				printf("savePvaluet[C][abraIndex-1]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-1]);
				printf("savePvaluet[C][abraIndex-2]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-2]);
		}

	}	
	else
		cJSON_AddNumberToObject(Device2,DeviceType[TempSecond],ReconSsimValue[PhaseFlag][1]);

	cJSON_AddItemToArray(Event,Device2);
	
	Device3=cJSON_CreateObject();
	TempThrid=ReconDevName[PhaseFlag][2];
	if(TempThrid==5)
	{
		if((((readMaxMide.Pmedi[PhaseFlag]>0.085f)&&(readMaxMide.Pmax[PhaseFlag]<0.3f)))&&\
			(readMaxMide.Pmax[PhaseFlag]-readMaxMide.Pmedi[PhaseFlag]<0.04f)&&(readMaxMide.Qmax[PhaseFlag]<0.01f)&&(readMaxMide.THDImax[PhaseFlag]-readMaxMide.THDImedi[PhaseFlag]<0.45f)&&\
			((savePvaluet[PhaseFlag][abraIndex]-savePvaluet[PhaseFlag][abraIndex-1])+(savePvaluet[PhaseFlag][abraIndex-1]-savePvaluet[PhaseFlag][abraIndex-2]))<0.03f&&(DeviceUnknow!=1))
			{
				cJSON_AddNumberToObject(Device3,DeviceType[TempThrid],ReconSsimValue[PhaseFlag][2]);
			}
			else
			{
				cJSON_AddNumberToObject(Device3,"Unknow",ReconSsimValue[PhaseFlag][2]);
				printf("the phase is %d, the name is Unknow,the ssim is %f\r\n",PhaseFlag,ReconSsimValue[PhaseFlag][1]);
				printf("savePvaluet[C][abraIndex]=%f\r\n",savePvaluet[PhaseFlag][abraIndex]);
				printf("savePvaluet[C][abraIndex-1]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-1]);
				printf("savePvaluet[C][abraIndex-2]=%f\r\n",savePvaluet[PhaseFlag][abraIndex-2]);				
			}
	}
	else
		cJSON_AddNumberToObject(Device3,DeviceType[TempThrid],ReconSsimValue[PhaseFlag][2]);

	cJSON_AddItemToArray(Event,Device3);		
	cJSON_AddItemToObject(root,"appliance", Event);
	Voltage=cJSON_CreateFloatArray(saveUvaluet[PhaseFlag],MAX_SAVE_ELEC_NUM);	
	Power=cJSON_CreateFloatArray(savePvaluet[PhaseFlag],MAX_SAVE_ELEC_NUM);
	Qpower=cJSON_CreateFloatArray(saveQvaluet[PhaseFlag],MAX_SAVE_ELEC_NUM);
	Spower=cJSON_CreateFloatArray(saveSvaluet[PhaseFlag],MAX_SAVE_ELEC_NUM);
	Fundi=cJSON_CreateFloatArray(saveFundI[PhaseFlag],MAX_SAVE_ELEC_NUM);
	Thdi=cJSON_CreateFloatArray(saveTHDI[PhaseFlag],MAX_SAVE_ELEC_NUM);
	Thdu=cJSON_CreateFloatArray(saveTHDU[PhaseFlag],MAX_SAVE_ELEC_NUM);
	CJHri2=cJSON_CreateFloatArray(saveHarmI2[PhaseFlag],MAX_SAVE_ELEC_NUM);
	CJHri3=cJSON_CreateFloatArray(saveHarmI3[PhaseFlag],MAX_SAVE_ELEC_NUM);
	CJHri5=cJSON_CreateFloatArray(saveHarmI5[PhaseFlag],MAX_SAVE_ELEC_NUM);	
	CJHri7=cJSON_CreateFloatArray(saveHarmI7[PhaseFlag],MAX_SAVE_ELEC_NUM);
	CJHri9=cJSON_CreateFloatArray(saveHarmI9[PhaseFlag],MAX_SAVE_ELEC_NUM);
	
	cJSON_AddItemToObject(root,"transilience", Transilience=cJSON_CreateObject());
	cJSON_AddItemToObject(Transilience,"u", Voltage);
	cJSON_AddItemToObject(Transilience,"p", Power);
	cJSON_AddItemToObject(Transilience,"q", Qpower);
	cJSON_AddItemToObject(Transilience,"s", Spower);
	cJSON_AddItemToObject(Transilience,"fundi", Fundi);
	cJSON_AddItemToObject(Transilience,"thdi", Thdi);
	cJSON_AddItemToObject(Transilience,"thdu", Thdu);
	cJSON_AddItemToObject(Transilience,"hri2", CJHri2);
	cJSON_AddItemToObject(Transilience,"hri3", CJHri3);
	cJSON_AddItemToObject(Transilience,"hri5", CJHri5);	
	cJSON_AddItemToObject(Transilience,"hri7", CJHri7);
	cJSON_AddItemToObject(Transilience,"hri9", CJHri9);
	cJSON_AddNumberToObject(Transilience,"dt",DeviceUnknow);

	Getdata = cJSON_Print(root);
	for(trytime=0;trytime<10;trytime++)
	{
		if(TempFrist==5)
		{
			if(WriteFileToNand(Getdata, strlen(Getdata)+1,FILE_TENMINDEV)==0)
				break;
		}
		else if(TempFrist==2)
		{
			if(WriteFileToNand(Getdata, strlen(Getdata)+1,FILE_FIVEMINDEV)==0)
				break;		
		}
		else
		{
			if(WriteFileToNand(Getdata, strlen(Getdata)+1,FILE_RECOGU)==0)
				break;			
		}
		
	}
	
	DeviceUnknow=0;
	cJSON_Delete(root);
	free(Getdata);	
	return 0;
}




void  Judge_Pvalue_change(float *Pvalue)////by cph 0728
{
	u8 i=0;
	float PvaluetNow[3]={0};
	
	for(i=0;i<3;i++)
	{
		PvaluetNow[i] = (float)((s16)(ATM90e36a_Read_WithCheck(PMEANT+i+1))
		+(float)(ATM90e36a_Read(PMEANTLSB+i+1)/65536.0f)) * CONSTANT_1_1000*BigCTGain;
		if(((PvaluetNow[i]-*(&ReconUelectric.pa+i))>0.02f)&&((PvaluetNow[i]-*(&ReconUelectric.pa+i))<0.15f))///
		CountWorkshopFlag[i]=1; 
	}

	for(i=0;i<3;i++)
	Pvalue[i] =PvaluetNow[i];

}


void Judge_Svalue_change(void)////by cph 0728
{
	u8 i=0;
	float S_valuetNow[3]={0};

	for(i=0;i<3;i++)
	{			
		S_valuetNow[i] = (float)((s16)(ATM90e36a_Read_WithCheck(SAMEANT+1+i))
		+(float)(ATM90e36a_Read_WithCheck(SAMEANTLSB+1+i)/65536.0f)) * CONSTANT_1_1000*BigCTGain;	
	}					
	for(i=0;i<3;i++)
	{
		if(((S_valuetNow[i]-*(&ReconUHistory.sa+i))>DeltaS))
		{
		saveEeltricAbraFlag[i] = 1;
		}
	}	
	if((saveEeltricAbraFlag[0] != 0) || (saveEeltricAbraFlag[1] != 0) || (saveEeltricAbraFlag[2] != 0))
	{
		printf("DeltaS>50w! check scope please wait\r\n");
		tsk_lock();
		checkElectriScope(saveEeltricAbraFlag);
		tsk_unlock();
		memset(saveEeltricAbraFlag,0,sizeof(saveEeltricAbraFlag));			
	}

}

