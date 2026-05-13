#include "TaskDebugUART.h"
#include "GlobalDefine.h"/////by cph 0830

#define ABS(a)	((a)>0?(a):(-a))
#define AD_MAX_B   2150
#define AD_MIN_B   1848
#define AD_MAX_KU  3.5f
#define AD_MIN_KU  1.8f
#define AD_MAX_KI  500.0f//400A 15 倍电压型 大约6 200A 12
#define AD_MIN_KI  5.0f
#define AD_MIN_KI_400A  3.5f////by hzl 0728///3.5f

#define ATM90E36_MAX_U 38000
#define ATM90E36_MIN_U 35000

#define ATM90E36_MAX_I 60000	//400A 15 倍电压型 大约 56700 200A	28384
#define ATM90E36_MIN_I 1000

#define ATM90E36_MAX_ANGLE 30000
#define ATM90E36_MIN_ANGLE (30000 * -1)



extern uint8_t volatile _485Revflag;
extern S_ATM_CAL_PARA		   		atm90E36CalPara;
extern u8 Tasks_priority[14];////by cph 0730

extern int uart5TxData(void* data,int len);
extern uint8_t Test_EXMC_Sdram(void);///by cph 0527
extern u8 Test_adc_fun(void);///by cph 0604
extern u8 Test_DIDO_fun(void);
extern void Get_NumFromString(char* p_in,u8 *q_out);///by  cph 0622
extern void PowerOFF_4GModule_AT(void);///by cph 0830

/*变量声明*/
unsigned char Printfresult[15][30]=
{
	"NANDFlash Test  ",//0
	"Exmc_SDRAM Test ",//
	"4G Module Test  ",	
	"eeprom Test     ",	
	"RTC  Test       ",
	"USB dick Test   ",//5
	"Enth Test       ",
	"485  Test       ",	
	"M90E36 Chip Test",	
	"ADIO Module Test",		//9	
	"ADC Test        ",///10  by cph 0604
	"2DIDO Test      ",///11  by cph 0622
	"Lcd Module com  ",///12
	
};

unsigned char Cmd[12][30]=////by cph 0721
{
	"Commit DATA",
	"Cal_UI",
	"Cal_UI",
	"Config SID&MCTD",
	"Delete SID&MCTD",
	"Config CalPara",
	"Commit Cal_Para",
	"Board Test",
	"ReadOut Verson",
	"Delete Cal_Para",
	"Cal_Para to deflaut",
	"Reboot Systerm"
};

uint8_t Elecdata[80];
u8 Boardtest[13]={0};///by cph 0604
u8  Pb820MCTD[12];
u8 SFVersion[3];
u8 hardWareVersion;
float ADscopecal[12]={0};		//AD录波校准参数，顺序：KUa，BUa，KUb，BUb，KUc，BUc，KIa，BIa，KIb，BIb，KIc，BIc
float StandardU[3]={0};
float StandardI[3]= {0};

/*函数声明*/
int CommandAnalysis(void);
void replayGUI(u8 type,u8 len,u8 ret);
void ModuleTest(u8 *testresult,u8 type);
int EepromTest(void);
int NANDFlashTest(void);
int SDRAMTest(void);
int _4GModuleTest(void);
int USBTest(void);
int RTCTest(void);
int TestSDRAM(void);
int NandFlash_format(void);///by cph 0723
int Test485(void);
int CheckMCTD(void);
int MCTDOperation(uint8_t mode,char *writemctd);
int ResetCalPara(void);
int SaveCalPara(u8 *savepara);
int SaveADCalPara(u8 *savepara);
void SendElecPara(void);
u8 CheckUI(float *standard_u,float *standard_i);
u8 CalibrationKwh_ABC(void);
u8 calibrationKwh(void);
u8 CalibrationAngle_ABC(void);
u8 calibrationAngle(void);
u8 CheckEnger(u16 phNumber, float errValue);
u8 CheckAngle(u16 phNumber,float errValue);
void CalAtm90e36Int(void);
int WriteUIKwhCalValue(void);
int checkUIvalue(void);
int checkPvalue(void);
u8 ADIOTest(void);
int WriteHardWare_version(u8* Version);//by cph 0609

//extern u16 backLeakCurrentBvalue(void);
extern u16 calLeakCurrentBvalue(void);
extern float ReadTempx(u8 tempx);
///extern float getRMSvalue(u8 channel);//by cph 0807


/*
*********************************************************************************************************
*	函 数 名: TaskDebugUART()
*	功能说明: GUI调试任务
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskDebugUART(void)
{	

	printf(">>>>>Start TaskDebugUART.[%d]\r\n",Tasks_priority[1]);
	while(1)
	{
		/*如果收到GUI命令*/
		if(g_GUIReceiveState==1)
		{
			g_GUIReceiveState=0;
			CommandAnalysis();
		}
		os_dly_wait(50);
	}	
}



/*
*********************************************************************************************************
*	函 数 名: CommandAnalysis()
*	功能说明: GUI命令解析
*	形    参：无
*	返 回 值: 0-成功
			  1-CRC校验错误
			  2-报头错误
			  4-错误的命令
*********************************************************************************************************
*/
int CommandAnalysis()
{
	u8 calParaMeter[30],temp[4]={0xFA,0xFB,0xFA,0xFB};
	u8 ret = 0;	
	u16 revlen,revcrc,calcrc;
	u8 Comm1Cmd=0;
	u32 starttime;
	u8 i;
	StandardU[0] =220.0;
	StandardU[1] =220.0;
	StandardU[2] =220.0;	

	if((HWVersion ==G061_2_400A_ANDIAN)||(HWVersion ==G061_2_400A_ANDIAN_LCD))////by cph 0724
	{
		StandardI[0] =10.0;			
		StandardI[1] =10.0;				
		StandardI[2] =10.0;
	}
	//5A,0.5L,400A--电压型无小板(22匝,110A校准，缩小11倍，变成10A)
	//else if	(HWVersion==CT400A_U_NO_ADIO)
	else if((HWVersion ==G060_2_400A_SHIDIAN)||(HWVersion ==G060_2_400A_SHIDIAN_LCD))///by cph 0609
	{
		StandardI[0] =10.0;			
		StandardI[1] =10.0;				
		StandardI[2] =10.0;
	}	
	else 
	{
		StandardI[0] =2.0;			
		StandardI[1] =2.0;				
		StandardI[2] =2.0;
	}
	
	if(memcmp(g_GUIRxBuffer,temp,4)!=0)
	{
		ResetGUICOMData();
		return 2;
	}
	
	revlen=g_GUIRxBuffer[4];
	revcrc=((*(g_GUIRxBuffer+revlen+3)<<8) & 0xff00) | (*(g_GUIRxBuffer+revlen+4) & 0x00ff);
	calcrc=GetCRC16((unsigned char *)(g_GUIRxBuffer+5),revlen-2);
	
	/*CRC校验不符*/
	if(calcrc!=revcrc)
	{
		ResetGUICOMData();
		return 1;
	}
	
	/*根据报文标识符执行相应操作*/
	Comm1Cmd = g_GUIRxBuffer[5];
	
	if(Workmode==TESTMODE)
	{
		switch(Comm1Cmd)
		{
			case UART_REPLY:			//上传UI 数据d6
				GUIPRINTF("%s\r\n",Cmd[0]);
				ReadCommElectricCalib();	
				SendElecPara();
				replayGUI(UART_REPLY,68,1);
				break;
			
			case CALIBRATION_UI:		//校准U/I	d7	校准电度值(经验值直接写死) ,校准角差
				GUIPRINTF("%s\r\n",Cmd[1]);
			  for(i=0;i<3;i++)
			  {
					CalAtm90e36Int();
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<30){}
					ReadCommElectricCalib();	
					ret = CheckUI(&StandardU[0],&StandardI[0]);			
					replayGUI(CALIBRATION_UI,1,ret);
					ret = CalibrationKwh_ABC();		
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<10){}						
					ReadCommElectricCalib();	
					//检测UI是否满足标准
					if(checkUIvalue()==0)
					{
						break;
					}
				}					
				break;
			
			case CALIBRATION_KWH_ABC:		//校准电度
				starttime=sysTickGetTick();
				while(sysTickGetTick()-starttime<30){}
				ReadCommElectricCalib();
				ret = CalibrationKwh_ABC();
				replayGUI(CALIBRATION_KWH_ABC,1,ret);									
				break;
			
			case CALIBRATION_ANGLE_ABC:	////校准U/I	-d9	校准电度值(经验值直接写死) ,校准角差	
				//校准UI KWH
			  for(i=0;i<3;i++)
			  {
					CalAtm90e36Int();
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<30){}
					ReadCommElectricCalib();	
					ret = CheckUI(&StandardU[0],&StandardI[0]);		
          		//若CT扣不稳，马上返回
					if(ret==0)
						replayGUI(CALIBRATION_ANGLE_ABC,1,ret);
					
					ret = CalibrationKwh_ABC();			
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<10){}						
					ReadCommElectricCalib();	
					//检测UI是否满足标准
					if(checkUIvalue()==0)
					{
						i=3;
						break;
					}
				}	
					
				starttime=sysTickGetTick();
				while(sysTickGetTick()-starttime<30){}
				ReadCommElectricCalib();
				ret = CalibrationKwh_ABC();
					
		        //校准电度		
		     for(i=0;i<3;i++)
				{
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<10){}
					ReadCommElectricCalib();		
					ret = CalibrationAngle_ABC();
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<30){}						
					ReadCommElectricCalib();	
					//检测pttl是否满足标准
					if(checkPvalue()==0)
					{
						i=3;
						break;
					}					
				}	
				replayGUI(CALIBRATION_ANGLE_ABC,1,ret);
				
					
				GUIPRINTF("\r\n");
				GUIPRINTF("UaGain:%d\r\n",atm90E36CalPara.uaGrain);
				GUIPRINTF("UbGain:%d\r\n",atm90E36CalPara.ubGrain);
				GUIPRINTF("UcGain:%d\r\n",atm90E36CalPara.ucGrain);
				GUIPRINTF("IaGain:%d\r\n",atm90E36CalPara.iaGrain);
				GUIPRINTF("IbGain:%d\r\n",atm90E36CalPara.ibGrain);
				GUIPRINTF("IcGain:%d\r\n",atm90E36CalPara.icGrain);
				GUIPRINTF("kwhGainA:%d\r\n",atm90E36CalPara.kwhaGrain);
				GUIPRINTF("kwhGainB:%d\r\n",atm90E36CalPara.kwhbGrain);
				GUIPRINTF("kwhGainC:%d\r\n",atm90E36CalPara.kwhcGrain);
				GUIPRINTF("angleaGrain:%d\r\n",atm90E36CalPara.angleaGrain);
				GUIPRINTF("anglebGrain:%d\r\n",atm90E36CalPara.anglebGrain);
				GUIPRINTF("anglecGrain:%d\r\n",atm90E36CalPara.anglecGrain);
				GUIPRINTF("\r\n");	
				GUIPRINTF("\r\n");
				GUIPRINTF("ua:%.3f, ",(float)atm90e36ElecValue.ua/100.0f);	
				GUIPRINTF("ub:%.3f, ",(float)atm90e36ElecValue.ub/100.0f);		
				GUIPRINTF("uc:%.3f, ",(float)atm90e36ElecValue.uc/100.0f);	
				GUIPRINTF("ia:%.3f, ",(float)atm90e36ElecValue.ia/1000.0f);	
				GUIPRINTF("ib:%.3f, ",(float)atm90e36ElecValue.ib/1000.0f);		
				GUIPRINTF("ic:%.3f, ",(float)atm90e36ElecValue.ic/1000.0f);	
				GUIPRINTF("freq:%.3f, ",(float)atm90e36ElecValue.freq/100.0f);	
				GUIPRINTF("pttl:%.3f, ",(float)atm90e36ElecValue.pttl);	
				GUIPRINTF("pa:%.3f, ",(float)atm90e36ElecValue.pa);
				GUIPRINTF("pb:%.3f, ",(float)atm90e36ElecValue.pb);		
				GUIPRINTF("pc:%.3f, ",(float)atm90e36ElecValue.pc);
				GUIPRINTF("costtl:%.3f, ",(float)atm90e36ElecValue.costtl/1000.0f);	
				GUIPRINTF("cosa:%.3f, ",(float)atm90e36ElecValue.cosa/1000.0f);	
				GUIPRINTF("cosb:%.3f, ",(float)atm90e36ElecValue.cosb/1000.0f);		
				GUIPRINTF("cosc:%.3f, ",(float)atm90e36ElecValue.cosc/1000.0f);					
				break;		
			
			case CALIBRATION_ADSCOPE:	//AD录波校准9b
				CalibrationADscope(ADscopecal);
				GUIPRINTF("KUa:%.3f\r\n",ADscopecal[0]);
				GUIPRINTF("BUa:%.3f\r\n",ADscopecal[1]);
				GUIPRINTF("KUb:%.3f\r\n",ADscopecal[2]);
				GUIPRINTF("BUb:%.3f\r\n",ADscopecal[3]);
				GUIPRINTF("KUc:%.3f\r\n",ADscopecal[4]);
				GUIPRINTF("BUc:%.3f\r\n",ADscopecal[5]);
				GUIPRINTF("KIa:%.3f\r\n",ADscopecal[6]);
				GUIPRINTF("BIa:%.3f\r\n",ADscopecal[7]);
				GUIPRINTF("KIb:%.3f\r\n",ADscopecal[8]);
				GUIPRINTF("BIb:%.3f\r\n",ADscopecal[9]);
				GUIPRINTF("KIc:%.3f\r\n",ADscopecal[10]);
				GUIPRINTF("BIc:%.3f\r\n",ADscopecal[11]);			
				ret=SaveADCalPara((u8 *)&ADscopecal);
			  	printf("\r\nthe ad result is %d\r\n",ret);
				replayGUI(CALIBRATION_ADSCOPE,1,ret);
				break;
			
			case SET_MCTD:				//下发MCTD--da
				GUIPRINTF("%s\r\n",Cmd[3]);
				memcpy(Pb820MCTD,&g_GUIRxBuffer[6],SID_ADDRESS_LEN);
				ret=MCTDOperation(MCTDWRITE,Pb820MCTD);
				replayGUI(SET_MCTD,1,ret);
				break;
			
			case DELETE_MCTD:				//删除MCTD
				GUIPRINTF("%s\r\n",Cmd[4]);
				ret=MCTDOperation(MCTDDELETE,NULL);
				replayGUI(DELETE_MCTD,1,ret);
				break;
			
			case SAVE_CAL_PARA:			//下发校准参数
				GUIPRINTF("%s\r\n",Cmd[5]);
				memcpy(calParaMeter,&g_GUIRxBuffer[6],ATM_CAL_PARA_LEN);
				ret=SaveCalPara(calParaMeter);
				replayGUI(SAVE_CAL_PARA,1,ret);	
				break;
			
			case COMMIT_CAL_PARA:		//上传校准参数
				GUIPRINTF("%s\r\n",Cmd[6]);
				replayGUI(COMMIT_CAL_PARA,24,0x01);
				break;
			
			case START_TEST_BARE_BOARD:	//单板检测
				GUIPRINTF("%s\r\n",Cmd[7]);
				ModuleTest(Boardtest,g_GUIRxBuffer[6]);
				replayGUI(START_TEST_BARE_BOARD,sizeof(Boardtest),0x01);///13module 
				break;
			
			case COMMIT_VERSON:			//GUI请求读取版本号
				GUIPRINTF("%s\r\n",Cmd[8]);
				replayGUI(COMMIT_VERSON,3,0x01);
				break;
			
			case CLEAN_CAL_PATAMTER:	//GUI请求删除eeprom中保存的校准参数
				GUIPRINTF("%s\r\n",Cmd[9]);
				memset((u8*)&atm90E36CalPara.uaGrain,0,ATM_CAL_PARA_LEN);
				ret=saveCalibrationToEeprom();
				replayGUI(CLEAN_CAL_PATAMTER,1,ret);
				break;
			
			case GET_ATM_CAL_PATAMTER:	//下发电能芯片的校准阈值
				break;
			
			case GET_AD_CAL_PATAMTER:	//保存AD录波校准参数
				memcpy(&SaveCabliData,&g_GUIRxBuffer[6],CABLI_PARA_AD_LEN);
				ret=SaveADCalPara((u8 *)&SaveCabliData);
				replayGUI(GET_AD_CAL_PATAMTER,1,ret);	
				break;
			
			case COMMIT_ADCALPARA:
				replayGUI(COMMIT_ADCALPARA,48,0x01);		//上传AD录波校准参数
				break;
			
			case DEFAULT_ATM_CAL_VALUE:	//恢复校准参数为默认值
				GUIPRINTF("%s\r\n",Cmd[10]);
				ret=ResetCalPara();
				if(ret==1)
					ret=saveCalibrationToEeprom();
				
				replayGUI(DEFAULT_ATM_CAL_VALUE,1,ret);
				break;
			
			case REBOOT_ST:
				GUIPRINTF("%s\r\n",Cmd[11]);
				replayGUI(REBOOT_ST,1,1);
				__set_FAULTMASK(1);      
				NVIC_SystemReset();
				break;
			
			case CALIBRATION_LEAKCURRENT:
				ret =calLeakCurrentBvalue();
				replayGUI(CALIBRATION_LEAKCURRENT,1,ret);
				break;		
			case DEBUG_HARDWARE://硬件型号配置
				ret = WriteHardWare_version(&g_GUIRxBuffer[6]);
				replayGUI(DEBUG_HARDWARE,1,ret);
				break;
			
			
			default:
				Comm1Cmd = 0;
				ResetGUICOMData();
				return 4;	//报文标识符错误,返回4
		}
	}
	else
	{
		switch(Comm1Cmd)
		{
			
			case DELETE_MCTD:				//删除MCTD
				GUIPRINTF("%s\r\n",Cmd[4]);
				ret=MCTDOperation(MCTDDELETE,NULL);
				replayGUI(DELETE_MCTD,1,ret);
				break;
			
			case REBOOT_ST:
				GUIPRINTF("%s\r\n",Cmd[11]);
				replayGUI(REBOOT_ST,1,1);
				__set_FAULTMASK(1);      
				NVIC_SystemReset();
				break;
			case CALIBRATION_ADSCOPE:	//AD录波校准
				CalibrationADscope(ADscopecal);
				ret=SaveADCalPara((u8 *)&ADscopecal);
				printf("KUa:%.3f\r\n",ADscopecal[0]);
				printf("BUa:%.3f\r\n",ADscopecal[1]);
				printf("KUb:%.3f\r\n",ADscopecal[2]);
				printf("BUb:%.3f\r\n",ADscopecal[3]);
				printf("KUc:%.3f\r\n",ADscopecal[4]);
				printf("BUc:%.3f\r\n",ADscopecal[5]);
				printf("KIa:%.3f\r\n",ADscopecal[6]);
				printf("BIa:%.3f\r\n",ADscopecal[7]);
				printf("KIb:%.3f\r\n",ADscopecal[8]);
				printf("BIb:%.3f\r\n",ADscopecal[9]);
				printf("KIc:%.3f\r\n",ADscopecal[10]);
				printf("BIc:%.3f\r\n",ADscopecal[11]);
				replayGUI(CALIBRATION_ADSCOPE,1,ret);
				break;		
			case CALIBRATION_ANGLE_ABC:	////校准U/I		校准电度值(经验值直接写死) ,校准角差	
				//校准UI KWH
			  for(i=0;i<3;i++)
			  {
					CalAtm90e36Int();
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<30){}
					ReadCommElectricCalib();	
					ret = CheckUI(&StandardU[0],&StandardI[0]);		
          //若CT扣不稳，马上返回
					if(ret==0)
						replayGUI(CALIBRATION_ANGLE_ABC,1,ret);
					
					ret = CalibrationKwh_ABC();			
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<10){}						
					ReadCommElectricCalib();	
					//检测UI是否满足标准
					if(checkUIvalue()==0)
					{
						i=3;
						break;
					}
				}	
				//replayGUI(CALIBRATION_UI,1,ret);
					
				starttime=sysTickGetTick();
				while(sysTickGetTick()-starttime<30){}
				ReadCommElectricCalib();
				ret = CalibrationKwh_ABC();
					
				//校准电度		
		    for(i=0;i<3;i++)
				{
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<10){}
					ReadCommElectricCalib();		
					ret = CalibrationAngle_ABC();
					starttime=sysTickGetTick();
					while(sysTickGetTick()-starttime<30){}						
					ReadCommElectricCalib();	
					//检测pttl是否满足标准
					if(checkPvalue()==0)
					{
						i=3;
						break;
					}					
				}	
				replayGUI(CALIBRATION_ANGLE_ABC,1,ret);
				
					
				GUIPRINTF("\r\n");
				GUIPRINTF("UaGain:%d\r\n",atm90E36CalPara.uaGrain);
				GUIPRINTF("UbGain:%d\r\n",atm90E36CalPara.ubGrain);
				GUIPRINTF("UcGain:%d\r\n",atm90E36CalPara.ucGrain);
				GUIPRINTF("IaGain:%d\r\n",atm90E36CalPara.iaGrain);
				GUIPRINTF("IbGain:%d\r\n",atm90E36CalPara.ibGrain);
				GUIPRINTF("IcGain:%d\r\n",atm90E36CalPara.icGrain);
				GUIPRINTF("kwhGainA:%d\r\n",atm90E36CalPara.kwhaGrain);
				GUIPRINTF("kwhGainB:%d\r\n",atm90E36CalPara.kwhbGrain);
				GUIPRINTF("kwhGainC:%d\r\n",atm90E36CalPara.kwhcGrain);
				GUIPRINTF("angleaGrain:%d\r\n",atm90E36CalPara.angleaGrain);
				GUIPRINTF("anglebGrain:%d\r\n",atm90E36CalPara.anglebGrain);
				GUIPRINTF("anglecGrain:%d\r\n",atm90E36CalPara.anglecGrain);
				GUIPRINTF("\r\n");	
				break;			
			case CALIBRATION_LEAKCURRENT:
				ret =calLeakCurrentBvalue();
				//printf("------- the leakage current B value is %d----\r\n",leakCurrenRefVol);
				replayGUI(CALIBRATION_LEAKCURRENT,1,ret);
				break;
			
			case DEBUG_HARDWARE:
				ret = WriteHardWare_version(&g_GUIRxBuffer[6]);
				replayGUI(DEBUG_HARDWARE,1,ret);
				break;	
			case FORMAT_NANDFLASH:
				ret = NandFlash_format();	
				replayGUI(FORMAT_NANDFLASH,1,ret);
				break;			
			
			default:
				Comm1Cmd = 0;
				ResetGUICOMData();
				return 4;	//报文标识符错误,返回4
		}
	}
	
	//clean 0
	Comm1Cmd = 0;
	ResetGUICOMData();
	return 0;
}


/*
*********************************************************************************************************
*	函 数 名: checkUIvalue()
*	功能说明: 检测UI是否可以满足标准
*	形    参：无
*	返 回 值: 0-成功
			  1-错误

*********************************************************************************************************/
int checkUIvalue(void)
{
	
	if(fabs((float)atm90e36ElecValue.ua/100-StandardU[0])>1.5)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.ub/100-StandardU[0])>1.5)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.uc/100-StandardU[0])>1.5)
		return 1;	
	
	if(fabs((float)atm90e36ElecValue.ia/1000-StandardI[0])>0.02)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.ib/1000-StandardI[0])>0.02)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.ic/1000-StandardI[0])>0.02)
		return 1;		
	return 0;	
		
}

/*
*********************************************************************************************************
*	函 数 名: checkPvalue()
*	功能说明: 检测UI是否可以满足标准
*	形    参：无
*	返 回 值: 0-成功
			  1-错误

*********************************************************************************************************/
int checkPvalue(void)
{
	float pCalValue;

	pCalValue = StandardU[0]*StandardI[0]*0.5f/1000.0f;
	
	if(fabs((float)atm90e36ElecValue.pa-pCalValue)>pCalValue*0.005f)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.pb-pCalValue)>pCalValue*0.005f)
		return 1;
	
	if(fabs((float)atm90e36ElecValue.pc-pCalValue)>pCalValue*0.005f)
		return 1;	
	
	if(fabs((float)atm90e36ElecValue.pttl-3*pCalValue)>pCalValue*0.005f)
		return 1;		
	
	return 0;	
		
}




/*
*********************************************************************************************************
*	函 数 名: replayGUI()
*	功能说明: 回复GUI
*	形    参：type-指令类型
			  len-回复数据包长度(不包括CRC校验位)
			  ret-指令执行结果(1执行正常,0电能芯片读写出错)
*	返 回 值: 无
*********************************************************************************************************
*/
void replayGUI(u8 type,u8 len,u8 ret)
{
	u8 txbuffer[120]={0xfa,0xfb,0xfa,0xfb};
	u16 crc=0;
	u16 sendlen=0;
	u8 senddata[30]={0};
	
	switch(type)
	{
		case UART_REPLY:			//上传数据(U、I、P、Q、Angua、Angub、Anguc)
			txbuffer[4]=len+3;
			txbuffer[5]=UART_REPLY;
			memcpy(txbuffer+6,Elecdata,len);
			sendlen=txbuffer[4];
			break;
		
		case CALIBRATION_UI:		//校准U/I
			txbuffer[4]=len+3;
			txbuffer[5]=CALIBRATION_UI;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case CALIBRATION_KWH_ABC:	//校准电度
			txbuffer[4]=len+3;
			txbuffer[5]=CALIBRATION_KWH_ABC;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case CALIBRATION_ANGLE_ABC:	//校准角差	
			txbuffer[4]=len+3;
			txbuffer[5]=CALIBRATION_ANGLE_ABC;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;	
		

		case CALIBRATION_ADSCOPE:	//AD录波校准
			txbuffer[4]=len+3;
			txbuffer[5]=CALIBRATION_ADSCOPE;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;

		case SET_MCTD:				//下发MCTD
			txbuffer[4]=len+3;
			txbuffer[5]=SET_MCTD;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case DELETE_MCTD:				//删除MCTD
			txbuffer[4]=len+3;
			txbuffer[5]=DELETE_MCTD;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case SAVE_CAL_PARA:			//下发校验参数
			txbuffer[4]=len+3;
			txbuffer[5]=SAVE_CAL_PARA;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case COMMIT_CAL_PARA:		//上传校验参数
			txbuffer[4]=len+3;
			txbuffer[5]=COMMIT_CAL_PARA;
			sendlen=txbuffer[4];
		
			readE2promData(ATM90E36_CAL_PARA_ADDRESS,senddata,ATM_CAL_PARA_LEN);
			memcpy(txbuffer+6,senddata,ATM_CAL_PARA_LEN);
			break;
		
		case START_TEST_BARE_BOARD:	//开始进行单板检测
			txbuffer[4]=len+3;
			txbuffer[5]=START_TEST_BARE_BOARD;
			sendlen=txbuffer[4];
			memcpy(txbuffer+6,Boardtest,len);
			break;
		
		case COMMIT_VERSON:			//GUI请求读取版本号
			///by cph 0609///	
			Get_NumFromString(TD_SOFT_VERSION,SFVersion);
			txbuffer[4]=len+4;
			txbuffer[5]=COMMIT_VERSON;	
			sendlen=txbuffer[4];		
			txbuffer[6]=SFVersion[0];
			txbuffer[7]=SFVersion[1];
			txbuffer[8]=SFVersion[2];	
			txbuffer[9]=HWVersion;///by cph 0609///	
			break;
		
		case CLEAN_CAL_PATAMTER:	//GUI请求删除eeprom中保存的校准参数
			txbuffer[4]=len+3;
			txbuffer[5]=CLEAN_CAL_PATAMTER;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		/*这两条关于阈值下发的暂时未作处理*/
		case GET_ATM_CAL_PATAMTER:	//下发电能芯片的校准阈值
			break;
		case GET_AD_CAL_PATAMTER:	//下发AD录波的校准阈值
			txbuffer[4]=len+3;
			txbuffer[5]=GET_AD_CAL_PATAMTER;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case COMMIT_ADCALPARA:		//上传AD录波校准参数
			txbuffer[4]=len+3;
			txbuffer[5]=COMMIT_ADCALPARA;
			readE2promData(CABLI_PARA_ADDR,(u8*)&SaveCabliData,CABLI_PARA_AD_LEN);
			memcpy(&txbuffer[6],(u8*)&SaveCabliData,CABLI_PARA_AD_LEN);
			sendlen=txbuffer[4];
			break;
		
		case DEFAULT_ATM_CAL_VALUE:	//恢复校准参数为默认值
			txbuffer[4]=len+3;
			txbuffer[5]=DEFAULT_ATM_CAL_VALUE;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;

		case REBOOT_ST:
			txbuffer[4]=len+3;
			txbuffer[5]=REBOOT_ST;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		
		case DEBUG_HARDWARE:
			txbuffer[4]=len+3;
			txbuffer[5]=DEBUG_HARDWARE;
			txbuffer[6]=ret;
			sendlen=txbuffer[4];
			break;
		default:
			return;		
	}

//	GUIPRINTF("---------------------\r\n");
	crc=GetCRC16(&txbuffer[5],sendlen-2);
//	memcpy(txbuffer+sendlen+3,&crc,2);
	txbuffer[sendlen+4] =(char) (crc &0x00ff);
	txbuffer[sendlen+3] = (char)((crc &0xff00)>>8);
	SendToGUI(txbuffer,sendlen+5);
	memset(txbuffer,0,120);
}

/*
*********************************************************************************************************
*	函 数 名: ModuleTest()
*	功能说明: 测试相应模块
*	形    参：testresult-用于保存测试结果
			  type-测试类型（小板测试、单板测试）
*	返 回 值: 无
*********************************************************************************************************
*/
void ModuleTest(u8 *testresult,u8 type)
{
	uint8_t i;
	int trytime;

	u8 sendbuf[10]={0xFA,0xFB,0xFA,0xFB,0x04,0xdd,0x20,0x59,0x38};
	GUIPRINTF("Start Board&Module interface Test\r\n");
	//返回原样报文，表面已经收到报文，在进行检测
		SendToGUI(sendbuf,9);	
		//flash
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[0]=NANDFlashTest();
			if(testresult[0]==0)
			{
				break;
			}
		}
		//sdram
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[1]=SDRAMTest();
			if(testresult[1]==0)
			{
				break;
			}
		}
		//4G///by cph 0728
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[2]=_4GModuleTest();
			if(testresult[2]==0)
			{
				break;
			}
		}
		//eeprom
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[3]=EepromTest();
			if(testresult[3]==0)
			{
				break;
			}
		}		
   		 //rtc
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[4]=RTCTest();
			if(testresult[4]==0)
			{
				break;
			}
		}
		//usb
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[5]=USBTest();
			if(testresult[5]==0)
			{
				break;
			}
		}
		//测试
		//testresult[5] =0;
		
		//wanETH
		testresult[6] = 0;
		//485
		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
			(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
		{		
			for(trytime=0;trytime<5;trytime++)
			{
				testresult[7]=Test485();
				if(testresult[7]==0)
				{
					break;
				}
			}
		}
		else
			testresult[7]=0;
		
		testresult[8]=WriteUIKwhCalValue();////by cph 0728...

		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
		(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
			testresult[9]  = 0;///adio 
		else
			testresult[9]  = ADIOTest();///adio 
		
		
		
		testresult[10] = Test_adc_fun();///by cph 0604

		
		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
			(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
		{
			#if(SHIDIAN_SPI==1)/////stm32 board  no  2dido...PB4 ERROR...
			testresult[11]= 0;////by cph 0830
			#else
			testresult[11] = Test_DIDO_fun();
			#endif 
		}
		else
		testresult[11]= 0;////by cph 0723

		
		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
			(HWVersion == G061_5A_ANDIAN_LCD)||(HWVersion == G061_2_400A_ANDIAN_LCD))
		testresult[12] = 0;///lcd 
		else
		testresult[12] = 0;///lcd 
		
		GUIPRINTF("Hw_bsp Test Result：\r\n");
		for(i=0;i<13;i++)
		{
			if(testresult[i]==0)
				GUIPRINTF("%s：success\r\n",Printfresult[i]);
			else
				GUIPRINTF("%s：Failed\r\n",Printfresult[i]);
		}
}


/*
*********************************************************************************************************
*	函 数 名: Board_ModuleTest()
*	功能说明: 测试相应模块
*	形    参：testresult-用于保存测试结果
			  type-测试类型（小板测试、单板测试）
*	返 回 值: 无
*********************************************************************************************************
*/
void Board_ModuleTest(void)///by cph 0527
{
		uint8_t i;
		uint8_t trytime =0;
		u8 testresult[15]={0};
		memset(testresult,1,15);
		
		printf("\r\n********************************************************\r\n");
		printf("*****Start Board & Module Hardware Interface Test *******\r\n");
		printf("********************************************************\r\n");
		
		//nandflash
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[0]=NANDFlashTest();
			if(testresult[0]==0)
			{
				break;
			}
		}
		
		//exmc_sdram
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[1]=SDRAMTest();
			if(testresult[1]==0)
			{
				break;
			}
		}

		//4G
			for(trytime=0;trytime<3;trytime++)
			{
				testresult[2]=_4GModuleTest();
				if(testresult[2]==0)
				{
					break;
				}
			}
		//eeprom
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[3]=EepromTest();
			if(testresult[3]==0)
			{
				break;
			}
		}		
    //rtc
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[4]=RTCTest();
			if(testresult[4]==0)
			{
				break;
			}
		}
		//usb
		for(trytime=0;trytime<3;trytime++)
		{
			testresult[5]=USBTest();
			if(testresult[5]==0)
			{
				break;
			}
		}
		//测试
		//testresult[5] =0;
		
		//wanETH
		testresult[6] = 0;
		//485
		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
			(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
		{		
			for(trytime=0;trytime<5;trytime++)
			{
				testresult[7]=Test485();
				if(testresult[7]==0)
				{
					break;
				}
			}
		}
		else
			testresult[7]=0;		
		
	//直接写入平均值,返回0，代表电能芯片OK， -1 电能芯片异常
		testresult[8]= WriteUIKwhCalValue();	
		
		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
		(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
			testresult[9]  = 0;///adio 
		else
			testresult[9]  = ADIOTest();///adio 

		testresult[10] = Test_adc_fun();///by cph 0604

		if((HWVersion == G060_5A_SHIDIAN_LCD)||(HWVersion == G060_2_400A_SHIDIAN_LCD)||
			(HWVersion == G060_5A_SHIDIAN)||(HWVersion == G060_2_400A_SHIDIAN))
		{
			#if(SHIDIAN_SPI==1)/////stm32 board  no  2dido...PB4 ERROR...
			testresult[11]= 0;////by cph 0830
			#else
			testresult[11] = Test_DIDO_fun();
			#endif 
		}
		else
		testresult[11]= 0;////by cph 0723
		
		testresult[12] = 0;///lcd 
		
	DEBUGPRINT("Hw_bsp Module Test Result：\r\n");
	for(i=0;i<13;i++)
	{
		if(testresult[i]==0)
			DEBUGPRINT("%s：success\r\n",Printfresult[i]);
		else
			DEBUGPRINT("%s：Failed\r\n",Printfresult[i]);
	}
}

/*
*********************************************************************************************************
*	函 数 名: EepromTest()
*	功能说明: 测试eeprom
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int EepromTest(void)//by cph 0527
{
	int i,j;
	int failtime=0;
	uint8_t Eepromwritedata[64]={0};
	uint8_t Eepromreaddata[64]={0};
	
	GUIPRINTF("Enter E2Prom Test...\r\n");
	for(i=0;i<64;i++)
		Eepromwritedata[i]=i;
	
	/*测试方法：
	  每页写入64字节数据，共写入256页，总共64*256=16384字节（16KB）；
	  读出每页数据，与写入数据进行比较*/
	for(i=0;i<256;i=i+20)
		writeE2promData(EE_PAGE_SIZE*i,Eepromwritedata,64);
	
	for(i=0;i<256;i=i+20)
	{
		readE2promData(EE_PAGE_SIZE*i,Eepromreaddata,64);
		GUIPRINTF("PageNum:%d\r\n",i);
		for(j=0;j<64;j++)
		{
			GUIPRINTF("%5d",Eepromreaddata[j]);
			if((j+1)%8==0)
				GUIPRINTF("\r\n");
		}
		GUIPRINTF("\r\n");
		if(memcmp(Eepromwritedata,Eepromreaddata,64)!=0)
		{
			failtime++;
			//GUIPRINTF("第%d页读写测试失败!\r\n",i);
			GUIPRINTF("PageNum:%d  write\read failed.\r\n",i);
		}
		if(failtime>1)
		{
			//GUIPRINTF("eeprom测试失败！\r\n");
			GUIPRINTF("E2prom Test failed.?\r\n");
			memset(Eepromwritedata,0,64);
			for(i=0;i<256;i++)
				writeE2promData(EE_PAGE_SIZE*i,Eepromwritedata,64);
			return 1;
		}
			
	}
	
	/*eeprom清零*/
	memset(Eepromwritedata,0,64);
	for(i=0;i<256;i++)
		writeE2promData(EE_PAGE_SIZE*i,Eepromwritedata,64);
	GUIPRINTF("E2prom Test success.?\\r\n");
	return 0;	
}

/*
*********************************************************************************************************
*	函 数 名: NANDFlashTest()
*	功能说明: 测试NANDFlash
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int NANDFlashTest(void)
{
	if(NandFlash_format()!=0)
	{
		GUIPRINTF("NANDFlash Test failed.?\r\n");
		return 1;
	}
	return 0;
}

/*
*********************************************************************************************************
*	函 数 名: SDRAMTest()
*	功能说明: 测试SDRAM
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int SDRAMTest(void)
{
	//if(TestSDRAM()!=0)////by cph 0527
	if(Test_EXMC_Sdram() !=0)
	{
		GUIPRINTF("EXMC_SDRAM  Test failed.\r\n");
		return 1;
	}
	
	return 0;
}

/*
*********************************************************************************************************
*	函 数 名: _4GModuleTest()
*	功能说明: 测试4G模块
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int _4GModuleTest(void)
{
	int trytime=0;
	int ret;
	/*测试方法：
	  依次发送AT、AT+CCID、AT+CPIN?指令*/
	
	GUIPRINTF("Enter 4G Module Test... \r\n");
	GPRS_shotDown();////shot down....0706//////>>>hardware reset...0830
	delay_1ms(50);///by cph 0707
	for(trytime=0;trytime<2;trytime++)
	{	
		SendATCommand("AT+CCID");
		ret=Wait4GModuleAck("OK");//by cph 0628
		if(ret==0)
		{
			DEBUGPRINT("4G Module Test.failed. \r\n");////by cph 0706
			////AT-Reset....by cph 0830...
			if(trytime<=1)
			{
			printf("AT-soft power off 4G module.\r\n");
			PowerOFF_4GModule_AT();///by cph 0830
			}
			else
			return 1;
		}
		else
		continue;
	}
	//--------------------------------------------
	if(trytime>= 2)///by cph 0728
	{
		Reboot4GModule();
		_4GModule_SIM_test();//by cph 0707
		//delay_1ms(8000);///by cph 0707
		for(trytime=0;trytime<10;trytime++)
		{		
			SendATCommand("AT+CCID");
			ret=Wait4GModuleAck("OK");//by cph 0628
			if(ret==-1)
			{
				trytime=21;
				break;
			}
			else if(ret!=0)
				continue;
			
			SendATCommand("AT+CPIN?");
			ret=Wait4GModuleAck("+CPIN: READY");//by cph 0628
			if(ret==-1)
			{
				trytime=21;
				break;
			}
			else if(ret==0)
				break;		
		}
		
		if(trytime>=10)
		{
			GUIPRINTF("4G Module Test.failed. \r\n");////by cph 0527
			return 1;
		}
		else
		{
			GUIPRINTF("4G Module Test.success. \r\n");
			return 0;
		}
   }
	else 
		return 1;
}

/*
*********************************************************************************************************
*	函 数 名: USBTest()
*	功能说明: 测试USB
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int USBTest(void)
{
	u32 starttime=0;
	
	/*测试方法：
	  检测USB是否插入，检测1S*/
	GUIPRINTF("Enter USB-dick Test...\r\n");
	starttime=sysTickGetTick();
	while (sysTickGetTick()-starttime<10) 
	{	
		USBH_Process(&USB_OTG_Core, &USB_Host);
		if(USBConnectFlag==1)	
		{
			USBConnectFlag=0;
			GUIPRINTF("Found Out USB-dick Success.\r\n");
			return 0;
		}
	}
	
	GUIPRINTF("USB-dick Test failed. Or no find out any U dick.\r\n");
	return 1;
}

/*
*********************************************************************************************************
*	函 数 名: RTCTest()
*	功能说明: 测试RTC
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int RTCTest(void)
{
	RTCDateTime settime;
	RTCDateTime gettime;
	
	GUIPRINTF("Enter RTC module Test...\r\n");
	/*测试方法：
	设定时间等于读取时间，设定时间：2018年1月1日 星期1 23：59：55*/
	settime.bYears=18;
	settime.bMonths=1;
	settime.bDays=1;
	settime.bWeekdays=1;
	settime.bHours=23;
	settime.bMinutes=59;
	settime.bSeconds=55;
	
	RTC_SetDateTime(&settime);
	RTC_GetDateTime(&gettime);
	
	GUIPRINTF("ReadOut RTC：%04d-%02d-%02d %02d:%02d:%02d\r\n",
			gettime.bYears+2000,gettime.bMonths,gettime.bDays,gettime.bHours,gettime.bMinutes,gettime.bSeconds);
	////by cph 0527
	if((settime.bYears != gettime.bYears)|| (settime.bMonths != gettime.bMonths)||(settime.bDays != gettime.bDays)||(settime.bWeekdays != gettime.bWeekdays)
		 ||(settime.bHours != gettime.bHours)||(settime.bMinutes != gettime.bMinutes))
		{
			GUIPRINTF("RTC module Test failed.\r\n");
			return 1;
		}

	if((settime.bSeconds != gettime.bSeconds) && (settime.bSeconds+1 != gettime.bSeconds))
	{
		GUIPRINTF("RTC module Test failed.\r\n");
		return 1;
	}
	GUIPRINTF("RTC module Test success.\r\n");
	return 0;
}

/*
*********************************************************************************************************
*	函 数 名: NandFlash_format()
*	功能说明: 测试NANDFlash
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
#define BUFFER_SIZE 2048
char Context[BUFFER_SIZE]={0};



int NandFlash_format(void)///by cph 0723
{
	//Drive_INFO *drv_info;
	uint8_t result;

	printf("Enter nandflash Format funs.\r\n");
	NAND_Init();
	result = NAND_Format();
	if(result!=0)
	{
		printf("Nandflash format fail.\r\n");
		return 1;///by cph 0729
	}
	//DEBUGPRINT("NandFlash_bsp format result [%d]\r\n",result);
	result = finit("N0:");
	if(result != NULL)
	{
		GUIPRINTF("Mount NandFlash RL_FS fail.[%0x]\r\n",result);
		//return -1;
	}
	else
	GUIPRINTF("Mount NandFlash FS success.[%0x] \r\n",result);
	
	if ((result =fformat("N0:")) != 0)  
	{            
		printf("Nandflash FS format fail.result[%0x]\r\n",result);
		funinit("N0:");
		return 1;///by cph 0723
	}
	else
	{
	printf("Nandflash  FS format success.result[%0x] \r\n",result);
	//printf("CPU must be restart...\r\n");
	return 0;
	}
	//----------------------------------------------------------
}

/*
*********************************************************************************************************
*	函 数 名: TestSDRAM()
*	功能说明: 测试SDRAM
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int TestSDRAM(void)
{
	char *Malloc[6];
	int i = 0, j, MemSize = 3;//单位： M
	
	
	for(i = 0; i < MemSize; i++){
		Malloc[i] = (char *)malloc(900*1024);
		if(Malloc[i] == NULL){
			for(j = 0; j < i; j++){
				free(Malloc[j]);
			}
			return -1;
		}
	}

	for(i = 0; i < MemSize; i++){
		*(Malloc[i] + i*30) = '0';
	}

	for(i = 0; i < MemSize; i++){
		*(Malloc[i] + i*30) = 'a';
	}


	for(i = 0; i < MemSize; i++){
		if(*(Malloc[i] + i*30) != 'a'){
			for(j = 0; j < MemSize; j++){
				free(Malloc[j]);
			}
			return -1;
		}
	}

	for(i = 0; i < MemSize; i++){
		free(Malloc[i]);
	}

	return 0;
}
/*
*********************************************************************************************************
*	函 数 名: Test485()
*	功能说明: 测试485
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
int Test485(void)
{
	char TestArr[12]={1,2,3,4,5,6,7,8,9,10};
	char RecArr485[12]={0}; 	 
	char RecArr232[12]={0};		
	u8 ret=1; 	  
	u32 delay485time=0;	
//	u8 i=0;
	
	uart5TxData(TestArr,strlen(TestArr));
	//Uart3TxData(TestArr,10);
	//uart6TxData(TestArr,10);
	delay485time=sysTickGetTick();	
	while(sysTickGetTick()-delay485time<5){}
	if(_485Revflag==1) 	   
	{
		GUIPRINTF("uart6_485 rev OK.\r\n");
		_485Revflag=0;				 
		memcpy(RecArr485,g_t485Buff.RxBuf,strlen(g_t485Buff.RxBuf));	
		uart6TxData(RecArr485,strlen(g_t485Buff.RxBuf));	
		
		delay485time=sysTickGetTick();
		while(sysTickGetTick()-delay485time<5){}

		if(_232Revflag==1) 	
		{	
			_232Revflag=0;	
			memcpy(RecArr232,g_t232Buff.RxBuf,strlen(g_t232Buff.RxBuf));////by cph 0709
			ret=memcmp(RecArr485,RecArr232,strlen(g_t232Buff.RxBuf)); 
			if(ret==0)	
			{	
			ret =0;
			}
			else
			GUIPRINTF("revBuff is not same . failed.\r\n");
		 }  
		else 
		{	
			GUIPRINTF("uart5/uart3 rev failed.\r\n");
			ret =1;
 			  
		}		
	}
	else
	{
		GUIPRINTF("uart6_485 rev failed.\r\n");

		ret =1;
	}

	memset(g_t485Buff.RxBuf,0,RS485_RX_BUFSIZE);
	memset(g_t232Buff.RxBuf,0,RS485_RX_BUFSIZE);
	g_t485Buff.RxCount=0;
	g_t232Buff.RxCount=0; 
	return ret ;
	

}


/*
*********************************************************************************************************
*	函 数 名: CheckMCTD()
*	功能说明: 检测MCTD是否存在
*	形    参：无
*	返 回 值: 0-存在
			  1-不存在
*********************************************************************************************************
*/
int CheckMCTD()
{
	readE2promData(SID_ADDRESS,SID,SID_ADDRESS_LEN);
	if(memcmp(SID,"00000000000",SID_ADDRESS_LEN)==0)
		return 1;
	else
		return 0;
}

/*
*********************************************************************************************************
*	函 数 名: MCTDOperation()
*	功能说明: MCTD操作
*	形    参：mode-写入 or 删除
			  writemctd-要写入的mctd号
*	返 回 值: 0-失败
			  1-成功
*********************************************************************************************************
*/
int MCTDOperation(uint8_t mode,char *writemctd)
{
	u8 mctd[15]={0};
	int readEerrCnter=0;
	
	switch(mode)
	{
		case MCTDWRITE:
			writeE2promData(SID_ADDRESS,writemctd,SID_ADDRESS_LEN);
			readE2promData(SID_ADDRESS,mctd,SID_ADDRESS_LEN);
			while(memcmp(mctd,writemctd,SID_ADDRESS_LEN)!=0)
			{
				readEerrCnter++;
				
				if(readEerrCnter>500)
				{
					GUIPRINTF(" write and read MCTD err");
					return 0;
				}
				
				writeE2promData(SID_ADDRESS,writemctd,SID_ADDRESS_LEN);
				readE2promData(SID_ADDRESS,mctd,SID_ADDRESS_LEN);
			}
			GUIPRINTF("MCTD:%s\r\n",mctd);
			break;
			
		case MCTDDELETE:
			writeE2promData(SID_ADDRESS,"00000000000000",SID_ADDRESS_LEN);
			readE2promData(SID_ADDRESS,mctd,SID_ADDRESS_LEN);
			while(memcmp(mctd,"00000000000000",SID_ADDRESS_LEN)!=0)
			{
				readEerrCnter++;
				
				if(readEerrCnter>500)
				{
					GUIPRINTF(" write and read MCTD err");
					return 0;
				}
				
				writeE2promData(SID_ADDRESS,"00000000000000",SID_ADDRESS_LEN);
				readE2promData(SID_ADDRESS,mctd,SID_ADDRESS_LEN);
			}
			GUIPRINTF("MCTD:%s\r\n",mctd);
			break;
			
		default:
			return 0;
	}
		
	return 1;
	
}

/*
*********************************************************************************************************
*	函 数 名: ResetCalPara()
*	功能说明: 恢复默认校准参数
*	形    参：无
*	返 回 值: 0-失败
			  1-成功
*********************************************************************************************************
*/
int ResetCalPara()
{
	u8 errCnter=0;
	u32 starttime;
	
	//set the default grain
	atm90E36CalPara.uaGrain = 36637;
	atm90E36CalPara.iaGrain = 2050;
	atm90E36CalPara.kwhaGrain = 259;
	atm90E36CalPara.angleaGrain = 96;
	
	atm90E36CalPara.ubGrain = atm90E36CalPara.uaGrain;
	atm90E36CalPara.ucGrain = atm90E36CalPara.uaGrain;	
	
	atm90E36CalPara.ibGrain = atm90E36CalPara.iaGrain;
	atm90E36CalPara.icGrain = atm90E36CalPara.iaGrain;	
	
	 
	atm90E36CalPara.kwhbGrain = atm90E36CalPara.kwhaGrain;
	atm90E36CalPara.kwhcGrain = atm90E36CalPara.kwhaGrain;	

	
	atm90E36CalPara.anglebGrain = atm90E36CalPara.angleaGrain;
	atm90E36CalPara.anglecGrain = atm90E36CalPara.angleaGrain;	

	ATM90e36a_Write(atm90E36CalPara.uaGrain,UGAINA);
	errCnter = 0;
	while(atm90E36CalPara.uaGrain!=ATM90e36a_Read(UGAINA))
	{
		ATM90e36a_Write(atm90E36CalPara.uaGrain,UGAINA);
		errCnter++;
		if(errCnter>100)
			return 0;	
	}	
	ATM90e36a_Write(atm90E36CalPara.ubGrain,UGAINB);
	errCnter = 0;
	while(atm90E36CalPara.ubGrain!=ATM90e36a_Read(UGAINB))
	{
		ATM90e36a_Write(atm90E36CalPara.ubGrain,UGAINB);
		errCnter++;
		if(errCnter>100)
			return 0;	
	}
	ATM90e36a_Write(atm90E36CalPara.ucGrain,UGAINC);
	errCnter = 0;	
	while(atm90E36CalPara.ucGrain!=ATM90e36a_Read(UGAINC))
	{
		ATM90e36a_Write(atm90E36CalPara.ucGrain,UGAINC);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	
	
	//I
	ATM90e36a_Write(atm90E36CalPara.iaGrain,IGAINA);
	errCnter = 0;	
	while(atm90E36CalPara.iaGrain!=ATM90e36a_Read(IGAINA))
	{
		ATM90e36a_Write(atm90E36CalPara.iaGrain,IGAINA);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	
	ATM90e36a_Write(atm90E36CalPara.ibGrain,IGAINB);
	errCnter = 0;	
	while(atm90E36CalPara.ibGrain!=ATM90e36a_Read(IGAINB))
	{
		ATM90e36a_Write(atm90E36CalPara.ibGrain,IGAINB);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	ATM90e36a_Write(atm90E36CalPara.icGrain,IGAINC);
	errCnter = 0;		
	while(atm90E36CalPara.icGrain!=ATM90e36a_Read(IGAINC))
	{
		ATM90e36a_Write(atm90E36CalPara.icGrain,IGAINC);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	

	//增益
	ATM90e36a_Write(atm90E36CalPara.kwhaGrain,GAINA);
	errCnter = 0;
	while(atm90E36CalPara.kwhaGrain!=ATM90e36a_Read(GAINA))
	{
		ATM90e36a_Write(atm90E36CalPara.kwhaGrain,GAINA);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	
	ATM90e36a_Write(atm90E36CalPara.kwhbGrain,GAINB);
	errCnter = 0;
	while(atm90E36CalPara.kwhbGrain!=ATM90e36a_Read(GAINB))
	{
		ATM90e36a_Write(atm90E36CalPara.kwhbGrain,GAINB);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	ATM90e36a_Write(atm90E36CalPara.kwhcGrain,GAINC);
	errCnter = 0;	
	while(atm90E36CalPara.kwhcGrain!=ATM90e36a_Read(GAINC))
	{
		ATM90e36a_Write(atm90E36CalPara.kwhcGrain,GAINC);
		errCnter++;
		if(errCnter>100)
			return 0;
	}		
	
	
	//角差	
	errCnter = 0;		
	while(atm90E36CalPara.angleaGrain!=(INT16S)ATM90e36a_Read(PHIA))
	{
		ATM90e36a_Write(atm90E36CalPara.angleaGrain,PHIA);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	
	errCnter = 0;
	while(atm90E36CalPara.anglebGrain!=(INT16S)ATM90e36a_Read(PHIB))
	{
		ATM90e36a_Write(atm90E36CalPara.anglebGrain,PHIB);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	errCnter = 0;	
	while(atm90E36CalPara.anglecGrain!=(INT16S)ATM90e36a_Read(PHIC))
	{
		ATM90e36a_Write(atm90E36CalPara.anglecGrain,PHIC);
		errCnter++;
		if(errCnter>100)
			return 0;
	}	
	
	starttime=sysTickGetTick();
	while(sysTickGetTick()-starttime<5);
	
	return 1;
}

/*
*********************************************************************************************************
*	函 数 名: SaveCalPara()
*	功能说明: 保存校准参数
*	形    参：savepara-要保存的数据
*	返 回 值: 0-失败
			  1-成功
*********************************************************************************************************
*/
int SaveCalPara(u8 *savepara)
{	
	u8 tempParaMeter[30]={0};
	u16 writeValue=0;
	int errCnter=0;
	int i;
	
	writeE2promData(ATM90E36_CAL_PARA_ADDRESS,savepara,ATM_CAL_PARA_LEN);	
	readE2promData(ATM90E36_CAL_PARA_ADDRESS,tempParaMeter,ATM_CAL_PARA_LEN);		
	while(memcmp(savepara,tempParaMeter,ATM_CAL_PARA_LEN)!=0)
	{	
		errCnter++;
		if(errCnter>200)
		{
			GUIPRINTF("wtrtie the cal parameter err ");
			return 0;
		}
		
		writeE2promData(ATM90E36_CAL_PARA_ADDRESS,savepara,ATM_CAL_PARA_LEN);	
		readE2promData(ATM90E36_CAL_PARA_ADDRESS,tempParaMeter,ATM_CAL_PARA_LEN);
	}

	for(i=0;i<3;i++)
	{
		memcpy(&writeValue,savepara+i*2,2);
		ATM90e36a_Write(writeValue,UGAINA+i*4);
		while(ATM90e36a_Read(UGAINA+i*4)!=writeValue)
		{
			errCnter++;
			if(errCnter>20)		
			{
				GUIPRINTF("write the gain u is err");
				return 0;
			}		
			ATM90e36a_Write(writeValue,UGAINA+i*4);
		}
	}
	
	for(i=0;i<3;i++)
	{
		memcpy(&writeValue,savepara+6+i*2,2);
		ATM90e36a_Write(writeValue,IGAINA+i*4);
		while(ATM90e36a_Read(IGAINA+i*4)!=writeValue)
		{
			errCnter++;
			if(errCnter>20)		
			{
				GUIPRINTF("write the gain i is err");
				return 0;
			}		
			ATM90e36a_Write(writeValue,IGAINA+i*4);
		}
	}
	
	for(i=0;i<3;i++)
	{
		memcpy(&writeValue,savepara+12+i*2,2);
		ATM90e36a_Write(writeValue,GAINA+i*2);
		while(ATM90e36a_Read(GAINA+i*2)!=writeValue)
		{
			errCnter++;
			if(errCnter>20)		
			{
				GUIPRINTF("write the gain kwh is err");
				return 0;
			}		
			ATM90e36a_Write(writeValue,GAINA+i*2);
		}
	}
	
	for(i=0;i<3;i++)
	{
		memcpy(&writeValue,savepara+18+i*2,2);
		ATM90e36a_Write(writeValue,PHIA+i*2);
		while(ATM90e36a_Read(PHIA+i*2)!=writeValue)
		{
			errCnter++;
			if(errCnter>20)		
			{
				GUIPRINTF("write the gain angle is err");
				return 0;
			}		
			ATM90e36a_Write(writeValue,PHIA+i*2);
		}
	}

	return 1;
}

/*
*********************************************************************************************************
*	函 数 名: SaveADCalPara()
*	功能说明: 保存AD录波校准参数
*	形    参：savepara-要保存的数据
*	返 回 值: 0-失败
			  1-成功
*********************************************************************************************************
*/
int SaveADCalPara(u8 *savepara)
{
	u8 tempParaMeter[48]={0};
	int errCnter=0;
//	u8 refADV=0;
//	u8 kValueU=0;
//	u8 kValueI=0;	
	
	writeE2promData(CABLI_PARA_ADDR,savepara,CABLI_PARA_AD_LEN);	
	readE2promData(CABLI_PARA_ADDR,tempParaMeter,CABLI_PARA_AD_LEN);		
	while(memcmp(savepara,tempParaMeter,CABLI_PARA_AD_LEN)!=0)
	{	
		errCnter++;
		if(errCnter>200)
		{
			GUIPRINTF("wtrtie the adcal parameter err.\r\n");
			return 0;
		}
		
		writeE2promData(CABLI_PARA_ADDR,savepara,CABLI_PARA_AD_LEN);	
		readE2promData(CABLI_PARA_ADDR,tempParaMeter,CABLI_PARA_AD_LEN);
	}
	
	
	//判断AD录波的参数是否合理 ---参考电压
	if((ADscopecal[1]<AD_MAX_B)&&(ADscopecal[3]<AD_MAX_B)&&(ADscopecal[5]<AD_MAX_B)&&(ADscopecal[7]<AD_MAX_B)\
		&&(ADscopecal[9]<AD_MAX_B)&&(ADscopecal[11]<AD_MAX_B))
	{
		
		if((ADscopecal[1]>AD_MIN_B)&&(ADscopecal[3]>AD_MIN_B)&&(ADscopecal[5]>AD_MIN_B)&&(ADscopecal[7]>AD_MIN_B)\
		&&(ADscopecal[9]>AD_MIN_B)&&(ADscopecal[11]>AD_MIN_B))
		{
//			refADV=1;
		}
		else
		{
	    return 0;
		}
				
	}
	else
	{
		return 0;
	}
	
	
	//判断AD录波的参数是否合理 ---电压系数的K值
	if((ADscopecal[0]<AD_MAX_KU)&&(ADscopecal[2]<AD_MAX_KU)&&(ADscopecal[4]<AD_MAX_KU))
	{	
		if((ADscopecal[0]>AD_MIN_KU)&&(ADscopecal[2]>AD_MIN_KU)&&(ADscopecal[4]>AD_MIN_KU))
		{
//			kValueU=1;
		}
		else
		{
	    return 0;
		}
				
	}
	else
	{
		return 0;	
	}
	
	//判断AD录波的参数是否合理 ---电流系数的K值
	if((ADscopecal[6]<AD_MAX_KI)&&(ADscopecal[8]<AD_MAX_KI)&&(ADscopecal[10]<AD_MAX_KI))
	{	
		if((HWVersion==G060_2_400A_SHIDIAN_LCD)||(HWVersion==G060_2_400A_SHIDIAN)
			||(HWVersion==G061_2_400A_ANDIAN)||(HWVersion==G061_2_400A_ANDIAN_LCD))
		{
			if((ADscopecal[6]>AD_MIN_KI_400A)&&(ADscopecal[8]>AD_MIN_KI_400A)&&(ADscopecal[10]>AD_MIN_KI_400A))
			{
	//			kValueI=1;
			}
			else
			{
				return 0;
			}			
		}
		else
		{
			if((ADscopecal[6]>AD_MIN_KI)&&(ADscopecal[8]>AD_MIN_KI)&&(ADscopecal[10]>AD_MIN_KI))
			{
	//			kValueI=1;
			}
			else
			{
				return 0;
			}
		}
				
	}
	else
	{
		return 0;		
	}
	
	//程序运行到这个地方，就证明所有都条件都满足了。
	return 1;
}

/*
*********************************************************************************************************
*	函 数 名: SendElecPara()
*	功能说明: 发送电气参数
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
void SendElecPara()
{
	float *floatPointer;
	int i;
	S_ATM90E36_COMM_VALUE ElecPara;
	
	ElecPara.ua	= ATM90e36a_Read(URMSA) + (ATM90e36a_Read(URMSALSB)/65536.0f);
	ElecPara.ub	= ATM90e36a_Read(URMSA+1) + (ATM90e36a_Read(URMSALSB+1)/65536.0f);
	ElecPara.uc	= ATM90e36a_Read(URMSA+2) + (ATM90e36a_Read(URMSALSB+2)/65536.0f);	
	ElecPara.ia	= ATM90e36a_Read(IRMSA+0) + (ATM90e36a_Read(IRMSALSB+0)/65536.0f);
	ElecPara.ib	= ATM90e36a_Read(IRMSA+1) + (ATM90e36a_Read(IRMSALSB+1)/65536.0f);
	ElecPara.ic	= ATM90e36a_Read(IRMSA+2) + (ATM90e36a_Read(IRMSALSB+2)/65536.0f);	
	
	floatPointer = &ElecPara.pttl;
	for(i=0;i<8;i++)
	{
		*floatPointer++ = (float)((s16)(ATM90e36a_Read(PMEANT+i))+(float)(ATM90e36a_Read(PMEANTLSB+i)/65536.0f)) * CONSTANT_1_1000;
	}
	ElecPara.pttl *= 4;
	ElecPara.qttl *= 4;
	
	ElecPara.cosa = (s16)ATM90e36a_Read(PFMEANA);
	ElecPara.cosb = (s16)ATM90e36a_Read(PFMEANB);
	ElecPara.cosc = (s16)ATM90e36a_Read(PFMEANC);
#if 1
	ElecPara.ua	= ElecPara.ua/100.0f;
	ElecPara.ub	= ElecPara.ub/100.0f;
	ElecPara.uc	= ElecPara.uc/100.0f;
	ElecPara.ia	= ElecPara.ia/1000.0f;
	ElecPara.ib	= ElecPara.ib/1000.0f;
	ElecPara.ic	= ElecPara.ic/1000.0f;
	
	ElecPara.pttl = ElecPara.pttl;
	ElecPara.pa   = ElecPara.pa;
	ElecPara.pb   = ElecPara.pb;
	ElecPara.pc   = ElecPara.pc;
	
	ElecPara.qttl = ElecPara.qttl;
	ElecPara.qa   = ElecPara.qa;
	ElecPara.qb   = ElecPara.qb;
	ElecPara.qc   = ElecPara.qc;
	
	ElecPara.cosa = ElecPara.cosa/1000.0f;
	ElecPara.cosb = ElecPara.cosb/1000.0f;
	ElecPara.cosc = ElecPara.cosc/1000.0f;
#endif
//	ElecPara.ua	= 220.0;
//	ElecPara.ub	= 220.0;
//	ElecPara.uc	= 220.0;
//	ElecPara.ia	= 2.0;
//	ElecPara.ib	= 2.0;
//	ElecPara.ic	= 2.0;
//	
//	ElecPara.pttl = 0.661;
//	ElecPara.pa   = 0.22;
//	ElecPara.pb   = 0.22;
//	ElecPara.pc   = 0.22;
//	
//	ElecPara.qttl = 1.143;
//	ElecPara.qa   = 0.381;
//	ElecPara.qb   = 0.381;
//	ElecPara.qc   = 0.381;
//	
//	ElecPara.cosa = 0.5;
//	ElecPara.cosb = 0.5;
//	ElecPara.cosc = 0.5;
	memcpy(Elecdata,&ElecPara.ua,12);
	memcpy(Elecdata+12,&ElecPara.ia,12);
	memcpy(Elecdata+24,&ElecPara.pttl,16);
	memcpy(Elecdata+40,&ElecPara.qttl,16);
	memcpy(Elecdata+56,&ElecPara.cosa,12);
}

/*
*********************************************************************************************************
*	函 数 名: CheckUI()
*	功能说明: 计算电压电流增益并写入相关寄存器
*	形    参：standard_u-标准表电压值数组
			  standard_i-标准表电流值数组
*	返 回 值: 0-写入校准值失败
              1-写入校准值成功
*********************************************************************************************************
*/
u8 CheckUI(float *standard_u,float *standard_i)
{
	u8 errFlag=0;
	u16 writeRegisterValue = 0;
	u16 tempValue;
	
	/*校正A相电压*/
	tempValue = ATM90e36a_Read(0x61);
	writeRegisterValue=(u16)((standard_u[0] /(atm90e36ElecValue.ua * CONST_1_100)) * tempValue);//ATM90e36a_Read(0x61);
	while(writeRegisterValue!=ATM90e36a_Read(0x61))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ua is err");
				return 0;
			}		
		ATM90e36a_Write(writeRegisterValue,0x61);
	}	
	atm90E36CalPara.uaGrain = writeRegisterValue;
	if((atm90E36CalPara.uaGrain> ATM90E36_MAX_U)||(atm90E36CalPara.uaGrain < ATM90E36_MIN_U))
		return 0;
	
	/*校正B相电压*/
	errFlag=0;
	tempValue = ATM90e36a_Read(0x65);
	writeRegisterValue  =(u16)((standard_u[1] /(atm90e36ElecValue.ub * CONST_1_100))*tempValue);	
	while(writeRegisterValue!=ATM90e36a_Read(0x65))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ub is err");
				return 0;
			}				
		ATM90e36a_Write(writeRegisterValue,0x65);
	}	
	atm90E36CalPara.ubGrain = writeRegisterValue;
	if((atm90E36CalPara.ubGrain> ATM90E36_MAX_U)||(atm90E36CalPara.ubGrain < ATM90E36_MIN_U))
		return 0;	
	
	/*校正C相电压*/
	errFlag=0;
	tempValue = ATM90e36a_Read(0x69);	
	writeRegisterValue=(u16)((standard_u[2] / (atm90e36ElecValue.uc * CONST_1_100)) * tempValue);	
	while(writeRegisterValue!=ATM90e36a_Read(0x69))	
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain uc is err");
				return 0;
			}				
		ATM90e36a_Write(writeRegisterValue,0x69);
	}	
	atm90E36CalPara.ucGrain = writeRegisterValue;
	
//	if((atm90E36CalPara.ucGrain> ATM90E36_MAX_U)||(atm90E36CalPara.ucGrain < ATM90E36_MIN_U))
//		return 0;	
	/*校正A相电流*/
	errFlag=0;
	tempValue = ATM90e36a_Read(0x62);
	writeRegisterValue=(u16)(( standard_i[0]/ (atm90e36ElecValue.ia * CONST_1_1000)) * tempValue);	
	while(writeRegisterValue!=ATM90e36a_Read(0x62))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ia is err");
				return 0;
			}				 
		ATM90e36a_Write(writeRegisterValue,0x62);
	}	
	atm90E36CalPara.iaGrain = writeRegisterValue;
//	if((atm90E36CalPara.iaGrain> ATM90E36_MAX_I)||(atm90E36CalPara.iaGrain < ATM90E36_MIN_I))
//		return 0;	
	
	/*校正B相电流*/
	errFlag=0;
	tempValue = ATM90e36a_Read(0x66);
	writeRegisterValue=(u16)((standard_i[1] / (atm90e36ElecValue.ib*CONST_1_1000)) * tempValue);		
	while(writeRegisterValue!=ATM90e36a_Read(0x66))
	{
		errFlag++;
		if(errFlag>20)		
		{
			GUIPRINTF("write the grain ib is err");
			return 0;
		}		
		ATM90e36a_Write(writeRegisterValue,0x66);
	}	
	atm90E36CalPara.ibGrain = writeRegisterValue;
//	if((atm90E36CalPara.ibGrain> ATM90E36_MAX_I)||(atm90E36CalPara.ibGrain < ATM90E36_MIN_I))
//		return 0;		
	
	/*校正C相电流*/
	errFlag=0;	
	tempValue = ATM90e36a_Read(0x6a);
	writeRegisterValue=(u16)((standard_i[2] / (atm90e36ElecValue.ic * CONST_1_1000)) * tempValue);		
	while(writeRegisterValue!=ATM90e36a_Read(0x6a))
	{
		errFlag++;
		if(errFlag>20)		
		{
			GUIPRINTF("write the grain ic is err");
			return 0;
		}				
		ATM90e36a_Write(writeRegisterValue,0x6a);
	}	
	atm90E36CalPara.icGrain = writeRegisterValue;
//	if((atm90E36CalPara.icGrain> ATM90E36_MAX_I)||(atm90E36CalPara.icGrain < ATM90E36_MIN_I))
//		return 0;			
	/*保存校准参数到eeprom*/
	saveCalibrationToEeprom();	
	
	return 1;
	
}

/*
*********************************************************************************************************
*	函 数 名: CalibrationKwh_ABC()
*	功能说明: 校准电度函数，先清零电能芯片上电度相关寄存器,再进行校准
*	形    参：无
*	返 回 值: 1-正常
			  0-电能芯片读写错误
*********************************************************************************************************
*/
u8 CalibrationKwh_ABC(void)
{
	u8  errCnter=0;
	u8 ret = 0;
	//errCnter = 0;
	uint32_t starttime=0;

	atm90E36CalPara.kwhaGrain=PQGAIN;
	atm90E36CalPara.kwhbGrain=PQGAIN;
	atm90E36CalPara.kwhcGrain=PQGAIN;	
	atm90E36CalPara.angleaGrain=0;
	atm90E36CalPara.anglebGrain=0;
	atm90E36CalPara.anglecGrain=0;

	/*写入电能增益*/
	errCnter = 0;
	ATM90e36a_Write(atm90E36CalPara.kwhaGrain,GAINA);
	while(atm90E36CalPara.kwhaGrain!=ATM90e36a_Read(GAINA))
	{
		if(errCnter++ > 20)
			return 0;
		ATM90e36a_Write(atm90E36CalPara.kwhaGrain,GAINA);
	}	
	
	errCnter = 0;
	ATM90e36a_Write(atm90E36CalPara.kwhbGrain,GAINB);
	while(atm90E36CalPara.kwhbGrain!=ATM90e36a_Read(GAINB))
	{
		if(errCnter++ > 20)
			return 0;
		ATM90e36a_Write(atm90E36CalPara.kwhbGrain,GAINB);
	}	
	
	errCnter = 0;
	ATM90e36a_Write(atm90E36CalPara.kwhcGrain,GAINC);
	while(atm90E36CalPara.kwhcGrain!=ATM90e36a_Read(GAINC))
	{
		if(errCnter++ > 20)
			return 0;
		ATM90e36a_Write(atm90E36CalPara.kwhcGrain,GAINC);
	}		
	
	starttime=sysTickGetTick();
	while(sysTickGetTick()-starttime<20){}

	/*calibration the kwha */
	ret = calibrationKwh();
	return ret;
}

/*
*********************************************************************************************************
*	函 数 名: calibrationKwh()
*	功能说明: 校准电能增益
*	形    参：无
*	返 回 值: 1-正常
			  0-电能芯片读写错误
*********************************************************************************************************
*/
u8 calibrationKwh()
{
//	float kWHA[2];
//	float kWHB[2];
//	float kWHC[2];
//	float  errValueA;
//	float  errValueB;
//	float  errValueC;
	
	ReadCommElectricCalib();
//	kWHA[1] = atm90e36ElecValue.pa;
//	kWHB[1] = atm90e36ElecValue.pb;
//	kWHC[1] = atm90e36ElecValue.pc;   	

//	errValueA = (kWHA[1]-(StandardU[0] * StandardI[0] * CONST_1_1000)) / (StandardU[0] * StandardI[0] * CONST_1_1000);
//	errValueB = (kWHB[1]-(StandardU[1] * StandardI[1] * CONST_1_1000)) / (StandardU[1] * StandardI[1] * CONST_1_1000);			
//	errValueC = (kWHC[1]-(StandardU[2] * StandardI[2] * CONST_1_1000)) / (StandardU[2] * StandardI[2] * CONST_1_1000);	
	
	/*保存校准参数到eeprom*/
	atm90E36CalPara.angleaGrain = 0;
	atm90E36CalPara.anglebGrain = 0;
	atm90E36CalPara.anglecGrain = 0;
	saveCalibrationToEeprom();	

	return 1;
}

/*
*********************************************************************************************************
*	函 数 名: CalibrationAngle_ABC()
*	功能说明: 校准角差函数,先清零电能芯片角差相关寄存器,然后执行校准
*	形    参：无
*	返 回 值: 1-正常
			  0-电能芯片读写错误
*********************************************************************************************************
*/
u8 CalibrationAngle_ABC(void)
{
	u8  errCnter=0;
	u8 ret = 0;
	u32 starttime=0;
	
	//角差
	errCnter = 0;
	ATM90e36a_Write(0,0x48);
	while(0!=ATM90e36a_Read(0x48))
	{
		ATM90e36a_Write(0,0x48);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	errCnter = 0;			
	ATM90e36a_Write(0,0x4A);
	while(0!=ATM90e36a_Read(0x4A))
	{
		ATM90e36a_Write(0,0x4A);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	errCnter = 0;	
	ATM90e36a_Write(0,0x4C);			
	while(0!=ATM90e36a_Read(0x4C))
	{
		ATM90e36a_Write(0,0x4C);
		errCnter++;
		if(errCnter>100)
			return 0;
	}
	atm90E36CalPara.angleaGrain=0;
	atm90E36CalPara.anglebGrain=0;
	atm90E36CalPara.anglecGrain=0;
	
	starttime=sysTickGetTick();
	while(sysTickGetTick()-starttime<30){}
	ret = calibrationAngle();
	return ret;
}

/*
*********************************************************************************************************
*	函 数 名: calibrationAngle()
*	功能说明: 校准角差
*	形    参：无
*	返 回 值: 1-正常
			  0-电能芯片读写错误
*********************************************************************************************************
*/
u8 calibrationAngle()
{
	u8  errcnter=0;
	float resultAcos =0.0;
	INT16S writeRegisterValue;
	
	ReadCommElectricCalib();
	
	//计算A相的角差范围
	resultAcos = acos((double)(atm90e36ElecValue.pa/atm90e36ElecValue.sa))*180/3.1415926;
	writeRegisterValue = (int)((resultAcos-60.0f)* ANGLE_REGULAR_VALUE*-1.0f);
	if(writeRegisterValue<0)
		 writeRegisterValue = writeRegisterValue*-1 +0x8000;	
	
	errcnter=0;
	while(writeRegisterValue!=(INT16S)ATM90e36a_Read(0x48))
	{
		errcnter++;
		if(errcnter>20)		
		{
			GUIPRINTF("write the angle ua is err");
			break;
		}		
		ATM90e36a_Write(writeRegisterValue,0x48);
	}	
//	if((writeRegisterValue>ATM90E36_MAX_ANGLE)||(writeRegisterValue<ATM90E36_MIN_ANGLE))
//		return 0;
	atm90E36CalPara.angleaGrain = writeRegisterValue;	
	
	
	//计算B相的角差范围
	resultAcos = acos((double)(atm90e36ElecValue.pb/atm90e36ElecValue.sb))*180/3.1415926;
	writeRegisterValue = (int)((resultAcos-60.0f)* ANGLE_REGULAR_VALUE*-1.0f);
	if(writeRegisterValue<0)
		 writeRegisterValue = writeRegisterValue*-1 +0x8000;	
	
	errcnter=0;
	while(writeRegisterValue!=(INT16S)ATM90e36a_Read(0x4a))
	{
		errcnter++;
		if(errcnter>20)		
		{
			GUIPRINTF("write the angle ub is err");
			break;
		}		
		ATM90e36a_Write(writeRegisterValue,0x4a);
	}	
//	if((writeRegisterValue>ATM90E36_MAX_ANGLE)||(writeRegisterValue<ATM90E36_MIN_ANGLE))
//			return 0;
	atm90E36CalPara.anglebGrain = writeRegisterValue;		
	
	
	//计算C相的角差范围
	resultAcos = acos((double)(atm90e36ElecValue.pc/atm90e36ElecValue.sc))*180/3.1415926;
	writeRegisterValue = (int)((resultAcos-60.0f)* ANGLE_REGULAR_VALUE*-1.0f);
	if(writeRegisterValue<0)
		 writeRegisterValue = writeRegisterValue*-1 +0x8000;
	
	errcnter=0;
	while(writeRegisterValue!=(INT16S)ATM90e36a_Read(0x4c))
	{
		errcnter++;
		if(errcnter>20)		
		{
			GUIPRINTF("write the angle uc is err");
			break;
		}		
		ATM90e36a_Write(writeRegisterValue,0x4c);
	}	
//	if((writeRegisterValue>ATM90E36_MAX_ANGLE)||(writeRegisterValue<ATM90E36_MIN_ANGLE))
//			return 0;	
	atm90E36CalPara.anglecGrain = writeRegisterValue;			

	saveCalibrationToEeprom();
	
	return 1;
}

/************************************************************************************************************
** 函数名:    CheckEnger
** 函数描述:  计算电能增益并写入相关寄存器
** 形参:	  phNumber- 0: A相, 1: B相, 2: C相
**			  errValue-电能表误差
** 返回值:    0-校准值写入失败
**      	  1-校准值写入成功
** 备注:
************************************************************************************************************/
u8 CheckEnger(u16 phNumber, float errValue)
{
	 u8 errFlag=0;
	 u16  benchMark=32768;
	 u16  tempValue=0;
	 u16  writeRegisterValue=0;
	 float writeValue = 0;
	
	 writeRegisterValue=((-errValue/(1+errValue))*benchMark);
	
	/*如果误差小于0, 计算方式不同*/
#if 1
	writeValue = ((-errValue/(1+errValue))*benchMark);
	// writeValue 为正
	if(writeValue > 0 )
	{
		writeRegisterValue = (u16) writeValue;	
	}
	
	// writeValue 为负
	else
	{	
		tempValue = (u16) (writeValue * -1);
		writeRegisterValue = ~tempValue + 1;		
	}
	
#endif  
	/*电能增益值错误*/
	if(writeRegisterValue>10000)
		writeRegisterValue = 0;
	
	/*电能增益值正确*/
	writeRegisterValue = CORRECTED_PARAMTER * writeRegisterValue;
	
	if(phNumber==0)
	{

		while(writeRegisterValue!=ATM90e36a_Read(0x47))
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the grain ua is err");
					return 0;
				}		
			ATM90e36a_Write(writeRegisterValue,0x47);
		}
		atm90E36CalPara.kwhaGrain = writeRegisterValue;	
	}
	else if(phNumber==1)
	{
		
		while(writeRegisterValue!=ATM90e36a_Read(0x49))
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the grain ub is err");
					return 0;
				}				
			ATM90e36a_Write(writeRegisterValue,0x49);
		}
		atm90E36CalPara.kwhbGrain = writeRegisterValue;		
	}
	else
	{

		while(writeRegisterValue!=ATM90e36a_Read(0x4b))	
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the grain uc enger is err");
					return 0;
				}				
			ATM90e36a_Write(writeRegisterValue,0x4b);
		}	
		atm90E36CalPara.kwhcGrain = writeRegisterValue;	
	}		
	return 1;	
}

/************************************************************************************************************
** 函数名:    Checkangle
** 函数描述:  计算角差并写入相关寄存器
** 形参:	  phNumber- 0: A相, 1: B相, 2: C相
**			  errValue-电能表误差
** 返回值:    0-校准值写入失败
**      	  1-校准值写入成功
************************************************************************************************************/
u8 CheckAngle(u16 phNumber,float errValue)
{
	 u8 errFlag=0;
	 s16  tempValue=0;
	 u16  writeRegisterValue=0;
	 float writeValue = 0;
	
	 writeValue=errValue*3763.739f;	
// 如果误差小于0，计算方式不同

	writeValue = errValue*3763.739f;
	// writeValue 值为正
	if(writeValue > 0 )
	{
		writeRegisterValue = (u16) writeValue;	
	}	
	// writeValue 值为负
	else
	{	
		tempValue = (s16) (writeValue);
		memcpy((u8*)&writeRegisterValue,(u8*)&tempValue,2);		
	}
	
  
	
//	if(writeRegisterValue>10000)
//		writeRegisterValue = 0;	
	
	writeRegisterValue = CORRECTED_PARAMTER * writeRegisterValue;
	
	errFlag=0;
	if(phNumber==0)
	{
		while(writeRegisterValue!=ATM90e36a_Read(0x48))
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the angle ua is err");
					return 0;
				}		
			ATM90e36a_Write(writeRegisterValue,0x48);
		}	
		atm90E36CalPara.angleaGrain = writeRegisterValue;	
	}
	else if(phNumber==1)
	{
		while(writeRegisterValue!=ATM90e36a_Read(0x4a))
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the angle ub is err");
					return 0;
				}				
			ATM90e36a_Write(writeRegisterValue,0x4a);
		}	
		atm90E36CalPara.anglebGrain = writeRegisterValue;	
	}
	else
	{
		while(writeRegisterValue!=ATM90e36a_Read(0x4c))	
		{
				errFlag++;
				if(errFlag>20)		
				{
					GUIPRINTF("write the angle uc is err");
					return 0;
				}				
			ATM90e36a_Write(writeRegisterValue,0x4c);
		}	
		atm90E36CalPara.anglecGrain = writeRegisterValue;	
				
	}		
	return 1;
	
}

/*
*********************************************************************************************************
*	函 数 名: CalAtm90e36Int()
*	功能说明: 电能芯片校准初始化
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
void CalAtm90e36Int(void)
{
	u16 errcnter;
//	u16 tempValue;
	
	M90e36_setCalMode();	
	
	/*设置高频常数*/
	ATM90e36a_Write(0x0157,0x31);
	while(0x0157 != ATM90e36a_Read(0x31))
	{
		errcnter++;
		if(errcnter>=20)
			return;
		ATM90e36a_Write(0x0157,0x31);
	}
	
	errcnter=0;
	ATM90e36a_Write(0x52A0,0x32);
	while(0x52A0 != ATM90e36a_Read(0x32))
	{
		errcnter++;
		if(errcnter>=20)
			return;
		ATM90e36a_Write(0x52A0,0x32);
	}
	
	errcnter=0;
	ATM90e36a_Write(0x0000,0x02);
	while(0x0000 != ATM90e36a_Read(0x02))
	{
		errcnter++;
		if(errcnter>=20)
			return;
		ATM90e36a_Write(0x0000,0x02);
	}
	errcnter=0;
	
/*/////by cph 0728....
	*/
	//5A/5ma, 400A/100mV(电压型)
///	else
	{
		ATM90e36a_Write(0x2A55,0x34);
		while(0x2A55 != ATM90e36a_Read(0x34))
		{
			errcnter++;
				if(errcnter>=20)
					return;
			ATM90e36a_Write(0x2A55,0x34);
		}	
	}
}


/*
*********************************************************************************************************
*	函 数 名: WriteUIKwhCalValue()
*	功能说明: 写入平均值
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************/
int WriteUIKwhCalValue(void)
{
	
	u8 errFlag=0;
	u16 writeRegisterValue = 0;
//	u16 tempValue;
	
	/*校正A相电压*/
	GUIPRINTF("Enter Am90E36 chip Test...\r\n");
	writeRegisterValue=36661;
	while(writeRegisterValue!=ATM90e36a_Read(0x61))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ua is err.\r\n");
				return -1;
			}		
		ATM90e36a_Write(writeRegisterValue,0x61);
	}	
	atm90E36CalPara.uaGrain = writeRegisterValue;
	
	/*校正B相电压*/
	errFlag=0;
	writeRegisterValue=36654;
	while(writeRegisterValue!=ATM90e36a_Read(0x65))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ub is err.\r\n");
				return -1;
			}				
		ATM90e36a_Write(writeRegisterValue,0x65);
	}	
	atm90E36CalPara.ubGrain = writeRegisterValue;
	
	/*校正C相电压*/
	errFlag=0;
	writeRegisterValue=36561;
	while(writeRegisterValue!=ATM90e36a_Read(0x69))	
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain uc is err.\r\n");
				return -1;
			}				
		ATM90e36a_Write(writeRegisterValue,0x69);
	}	
	atm90E36CalPara.ucGrain = writeRegisterValue;
	
	/*校正A相电流*/
	errFlag=0;
	writeRegisterValue=15805;
	while(writeRegisterValue!=ATM90e36a_Read(0x62))
	{
			errFlag++;
			if(errFlag>20)		
			{
				GUIPRINTF("write the grain ia is err.\r\n");
				return -1;
			}				
		ATM90e36a_Write(writeRegisterValue,0x62);
	}	
	atm90E36CalPara.iaGrain = writeRegisterValue;
	
	/*校正B相电流*/
	errFlag=0;
	writeRegisterValue=15787;		
	while(writeRegisterValue!=ATM90e36a_Read(0x66))
	{
		errFlag++;
		if(errFlag>20)		
		{
			GUIPRINTF("write the grain ib is err.\r\n");
			return -1;
		}		
		ATM90e36a_Write(writeRegisterValue,0x66);
	}	
	atm90E36CalPara.ibGrain = writeRegisterValue;
	
	/*校正C相电流*/
	errFlag=0;	
	writeRegisterValue=15763;	
	while(writeRegisterValue!=ATM90e36a_Read(0x6a))
	{
		errFlag++;
		if(errFlag>20)		
		{
			GUIPRINTF("write the grain ic is err.\r\n");
			return -1;
		}				
		ATM90e36a_Write(writeRegisterValue,0x6a);
	}	
	atm90E36CalPara.icGrain = writeRegisterValue;
	
	//直接写入校准电度的校准参数
	if(CalibrationKwh_ABC()==0)
	{
		GUIPRINTF("CalibrationKwh_ABC err.\r\n");
		return -1;
	}
	GUIPRINTF("Am90E36 chip Test success.\r\n");
	return 0;
		
}



/*********************************************************************************************************
*	函 数 名: WriteHardWare_version()
*	功能说明: 解析写入硬件版本和参数
*	形    参：无
*	返 回 值: 1:成功 0：失败
*********************************************************************************************************/
int WriteHardWare_version(u8* Version)
{
	u8 ret=0;
	u8 hardWareVersion=0;//by cph 0726

	if(*Version== 0)  return ret;////by cph 0726
	
	writeE2promData(HAREWARE_ARRD,Version,1);//解析报文的型号版本 并且写入E2perom
	readE2promData(HAREWARE_ARRD,&hardWareVersion,1);
	ret=memcmp(Version,&hardWareVersion,1);
	
	if(ret==0)
	{
		HWVersion = hardWareVersion;	
		switch(hardWareVersion)
		{
			case G060_5A_SHIDIAN:
				MaxCurthreshold=5.0f;
				ret=0x11;
				break;
			case G060_2_400A_SHIDIAN:
				MaxCurthreshold=300.0f;
				ret=0x12;
				break;
			case G061_5A_ANDIAN:
				MaxCurthreshold=5.0f;
				ret=0x13;
				break;
			case G061_2_400A_ANDIAN:
				MaxCurthreshold=300.0f;
				ret=0x14;
				break;
			default:
				break;
		}
	}
	
		return ret;//写入成功为非零
}
/*********************************************************************************************************
*	函 数 名: ADIOTest()
*	功能说明: 测试ADIO
*	形    参：无
*	返 回 值: 0-成功
			  1-失败
*********************************************************************************************************
*/
u8 ADIOTest(void)
{
	u8 trytime;
	u8 ReturnByte=0;
	u16 BvalueBuf[10]={0};
	float Temp_Value=0;
	DEBUGPRINT("Enter ADIO_Temp test...\r\n");
	
	Temp_Value = ReadTempx(1);
	delay_1ms(20);
	GUIPRINTF("Temp_Value_1[%f]\r\n",Temp_Value);
	if((Temp_Value<=23.0f)||(Temp_Value>=27.0f)) //校验四路温度 接入10K电阻 模拟热电阻NTC在25度下的阻值
	{	
		ReturnByte|=0x01;
	}
	
	Temp_Value = ReadTempx(2);
	delay_1ms(20);
	 GUIPRINTF("Temp_Value_2[%f]\r\n",Temp_Value);
	if((Temp_Value<=23.0f)||(Temp_Value>=27.0f)) 
	{
	  ReturnByte|=0x02;
	}
	Temp_Value = ReadTempx(3);
	delay_1ms(20);
	 GUIPRINTF("Temp_Value_3[%f]\r\n",Temp_Value);
	if((Temp_Value<=23.0f)||(Temp_Value>=27.0f)) 
	{
	  ReturnByte|=0x04;
	}
	
	Temp_Value = ReadTempx(4);
	 GUIPRINTF("Temp_Value_4[%f]\r\n",Temp_Value);
	if((Temp_Value<=23.0f)||(Temp_Value>=27.0f)) 
	{
	  ReturnByte|=0x08;
	}
	
	for(trytime=0;trytime<10;trytime++)//校验B值 如果正确break 错误校验十次直到正确或达到次数 否则置位bit
	{
		calLeakCurrentBvalue();
		BvalueBuf[trytime]=leakCurrenRefVol;
		if((BvalueBuf[trytime]>=AD_MIN_B)&&(BvalueBuf[trytime]<=AD_MAX_B))
		{
			//读取小板上的漏电流的参考B值。
			readE2promData(LEAKCURREN_REF_VOL,&leakCurrenRefVol,2);
			break;
		}
	}
	if(trytime>=10)
		ReturnByte|=0x10;

	if(ReturnByte !=0)
	{
	GUIPRINTF("ADIO_temp ReturnByte=0x%05x\r\n",ReturnByte);
	GUIPRINTF("ADIO_temp test fail.\r\n");
	}
	else
	GUIPRINTF("ADIO_temp test success.\r\n");
	
	return ReturnByte;


}


