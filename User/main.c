#include "init.h"		/* �ײ�Ӳ������ */
#include "SystemTask.h"
#include "GlobalDefine.h"	///by cph 0622

 
//nand_id_struct nand_id;
extern volatile uint16_t ADC_ConvertedValue[7];
static uint64_t AppTaskStartStk[4096/8] 	__attribute__((at(0x10000000+1024*35)));

#define SHARE_GLOBAL
/*��������*/

__task void AppTaskStart(void);
u8 Test_adc_fun(void);
u8 Test_DIDO_fun(void);
void HardWare2SW_ver(void);
void Tasks_Bit_all(void);///by cph 0630
void Adaptation_hardware_funs(void);///by cph 0702
void Register_sys_tasks(void);///by cph 0702
void GPRS_4G_Check_SIM(void);///by cph 0702
void Read_ATM90_FREQ(void);

uint8_t GetIpPortRet =1;
OS_MUT SaveLogMutex;///by cph 0715
//OS_MUT Mutsenddata;// to do 
extern OS_MUT FileMutex;///cph 0511
extern uint8_t CCIDerrorflag;
extern uint8_t CPINerrorflag;
extern char DefaultAddr[20];
extern char DefaultPort[20];///by zl 0729
extern u8 SFVersion[3];// by hzl 0813
extern u8 gu8_has_SID;///by cph 0827

char TD_SOFT_VERSION[30]= "V0.0.0_G060R_5A";
char SOFT_4G_VERSION[40]= "N58-R07-STD-BZ_V20-06B";///by cph 0817
char SIM_Operator[20]= {0};// HZL 8.30
char SIM_2G_4G[10]= "4G-Mode";// cph 0901

//V1.0.0  sw version.. 
//G--4Gͨ��,L--Lora
//R-ʶ��,A--����,
//5A/400A--����������Χ,
//LCD--ѡ��-��������--�����---

#if(SHIDIAN_SPI==0)////stm32f429 board....by cph 0902
char *Ver_Table[17]=
{
	"V0.0.0_G060R_5A",///0
	"V1.1.4_G060R_5A",///1by cph 0730
	"V1.1.4_G060R_400A",
	"V1.1.4_G061A_5A",////3
	"V1.1.4_G061A_400A",////4
	
	"V1.1.4_G060R_5A_LCD",///5  ����汾
	"V1.1.4_G060R_400A_LCD",
	"V1.1.4_G061A_5A_LCD",///7
	"V1.1.4_G061A_400A_LCD",////8

};
#else ////stm32f429 board....by cph 0902
char *Ver_Table[17]=
{
	"V0.0.0_S060R_5A",   			///0
	"V1.4.9_S060R_5A",  			///1by cph 0730
	"V1.1.4_S060R_400A",
	"V1.4.9_S061A_5A",  			////3
	"V1.1.4_S061A_400A", 			////4
							
	"V1.1.4_S060R_5A_LCD", 		///5  ����汾
	"V1.1.4_S060R_400A_LCD",                        
	"V1.1.4_S061A_5A_LCD", 	  ///7
	"V1.1.4_S061A_400A_LCD",  ////8

};
#endif

/*
//FlashFs API�ķ���ֵ //
static const char * ReVal_Table[]= 
{
	"0���ɹ�",				                        
	"1��IO����I/O������ʼ��ʧ�ܣ�����û�д洢�豸�������豸��ʼ��ʧ��",
	"2�������󣬹���ʧ�ܣ�����FAT�ļ�ϵͳ��ζ����Ч��MBR��������¼���߷�FAT��ʽ",
	"3��FAT��־��ʼ��ʧ�ܣ�FAT��ʼ���ɹ��ˣ�������־��ʼ��ʧ��",
};
*/

extern void FileSystemInit(void);
extern void fill_buffer_nand(uint8_t *pbuffer, uint16_t buffer_lenght, uint32_t value);
extern void UpdateHandle(void);
extern void HW_WatchdogEnable(void);
extern void _4GModuleGPIOInit(void);//by cph 0628
extern void RS232COM5Init(void);
extern int SetUpdateFile_flag(uint8_t value);
extern uint8_t Down_UpdateFile_from_net(void);
extern void PowerOnCalibrationTime(void);
extern void sdram_writebuffer_8(uint32_t sdram_device,uint8_t* pbuffer, uint32_t writeaddr, uint32_t numbytetowrite);
extern void sdram_readbuffer_8(uint32_t sdram_device,uint8_t* pbuffer, uint32_t readaddr, uint32_t numbytetoread);
extern void fill_buffer_Sdram(uint8_t *pbuffer, uint16_t buffer_lenght, uint32_t value);
extern void Board_ModuleTest(void);///by cph 0527
extern void delay_1ms(uint32_t count);

extern void Get_adc_startstate(void);
extern void ADC_DMA_DeInit(void);
extern void ADC_Config_test(void);//by cph 0611
extern void ADC_Config(void);///by cph 0622
extern void GPRS_COM4DeInit(void);
extern void GPRSCOM4Init(void);///////by cph 0629
extern void USART3_Init(void);

extern void Read_Hour_fileNums(void);///by cph 0709
extern void Read_Days_fileNums(void);///by cph 0709
extern void Clear_Day_fileNums(void);///by cph 0710
extern void Clear_Hour_fileNums(void);///by cph 0710
extern int MCTDOperation(uint8_t mode,char *writemctd);//by hzl 7.27
extern int ConnectServer_MQTT(void);///by cph 0723

extern char *itoa_my(int value,char *string,int radix);
extern void  Read_LeakCurrent_value(void);////by cph 0823
extern void Jude_3U3I_Fault(void);///void  by cph 0824



/*
*********************************************************************************************************
*	�� �� ��: main
*	����˵��: c�������
*	��    �Σ���
*	�� �� ֵ: �������(���账��)
*********************************************************************************************************
*/

#define BUFFER_SIZE 1024
extern uint8_t txbuffer[BUFFER_SIZE], rxbuffer[BUFFER_SIZE];
extern uint32_t writereadaddr;
__IO uint32_t  status= 0;

/* EXMC SDRAM bank definition */
#define EXMC_SDRAM_DEVICE0                  ((uint32_t)0x00000004U)       /*!< SDRAM device0 */
#define WRITE_READ_ADDR            					((uint32_t)0x0000)///by cph 0527

uint8_t get_u_bufer[10]={0xFE,0xFE,0xFE,0xFE,0x68,0x06,0x05,0x00,0x55,0xaa};
//======================================================================================================
	
#if 1

OS_TID Led_print1_threadID ;
OS_TID Led_print2_threadID ;
static uint64_t Led_print1_thread_stk[1024/8];
static uint64_t Led_print2_thread_stk[1024/8];
//static uint64_t AppTaskStart_test_stk[1024/8];//by cph 0622
static uint8_t  tsk_mutflag= 0;
static char nandflash_test[]="nandfalsh test arrar.";
extern  int  WriteFile(char *TextBuff, const char *FileName, int TextSize);
extern  void Board_ModuleTest(void);///by cph 0526
extern  int  WriteFile(char *TextBuff, const char *FileName, int TextSize);
	
__task void Led_print1_thread(void)
{
		//int i=0;
		//int bw=0;
		int ret_value =0;
//		FILE *Fout;
//		uint32_t starttime=0;
	while(1)
	{
		while(tsk_mutflag == 0)
		{
			printf("Led_print1_thread is runing...\r\n");
//			LED2_ON();///GPE-3
//			starttime=sysTickGetTick();
//			while(sysTickGetTick()-starttime<10){};	
//			LED2_OFF();
			ret_value = WriteFile(nandflash_test,"N0:\\update\\updateflag.txt",sizeof(nandflash_test));
			
				//-----------Write file ------------------------------------
			if(ret_value==0)
			printf("write file success.\r\n");
			else
			printf("write file fail.\r\n");
	
			tsk_mutflag  = 1;		
		}
		
		os_dly_wait(1000);
		
	}
	
}

__task void Led_print2_thread(void)
{
//		int ret_value =0;
		FILE *Fout;
		uint32_t bw;
	
	while(1)
	{
		while(tsk_mutflag == 1)
		{
			printf("Led_print2_thread is runing...\r\n");
			
			Fout=fopen("N0:\\update\\updateflag.txt","r");
			if(Fout!=NULL)
			{
						// ������ //
					memset(rxbuffer,0,sizeof(nandflash_test));
					bw = fread(rxbuffer, sizeof(int8_t), sizeof(nandflash_test), Fout);
					if(bw == sizeof(nandflash_test))
					printf("Upgrade flag value :%s \r\n",rxbuffer);
					
					if(DeleteSendFile("N0:\\update\\updateflag.txt")==0)
					printf("Delete File  ok\r\n");
					else
					printf("Delete Failed\r\n");
			}
			else
			{
				printf("Fout=NULL\r\n");
			}
			if(FCLOSE(Fout)!=0)
			{
					printf("Close file Error and Delete\r\n");
					fdelete("N0:\\update\\updateflag.txt");
			}
			else
			{
					printf("Close Ok\r\n");
			}   
			
			tsk_mutflag=0;

		}
		
		os_dly_wait(1000);	
		
	}

}

__task void AppTaskStart_test(void)
{

		printf("Enter tsk create 2 tsks.\r\n");
		Led_print1_threadID = os_tsk_create_user(Led_print1_thread,
										  4, 
										  &Led_print1_thread_stk,
										  sizeof(Led_print1_thread_stk));
	
		printf("Led_print1_threadID == %d \r\n",Led_print1_threadID);
	

		Led_print2_threadID = os_tsk_create_user(Led_print2_thread,
										  2,
										  &Led_print2_thread_stk,
										  sizeof(Led_print2_thread_stk));

		printf("Led_print2_threadID == %d \r\n",Led_print2_threadID);

		if((Led_print1_threadID != 0)&& (Led_print1_threadID!= 0))
		{
			g_TskCreate_success =1;
			printf("App_TaskStartup success.\r\n");  
		}
	   while(1)
    	{
       os_dly_wait(100);
    	}
}

#endif 
	
	
uint8_t Test_EXMC_Sdram(void)
{
		uint16_t i = 0;
		uint32_t writereadstatus = 0;
	//	uint32_t k=0;
		uint8_t ret=0;
	
	  	GUIPRINTF("\r\nEnter EXMC_SDRAM test....");
		fill_buffer_Sdram(txbuffer, BUFFER_SIZE , 0x00);
	/*
		for(k = 0; k < BUFFER_SIZE; k ++)
		{
		printf("0x%0x ",txbuffer[k]);
		if(((k+1)%16) == 0)
		{
		printf("\r\n");
		}
		}
	*/
	    /* write data to SDRAM */
    sdram_writebuffer_8(EXMC_SDRAM_DEVICE0,txbuffer, WRITE_READ_ADDR, BUFFER_SIZE);
    GUIPRINTF("\r\nEXMC_SDRAM Write data completed!");
		delay_1ms(10);
    /* read data from SDRAM */
    sdram_readbuffer_8(EXMC_SDRAM_DEVICE0,rxbuffer, WRITE_READ_ADDR, BUFFER_SIZE);
   
    GUIPRINTF("\r\nEXMC_SDRAM Read data completed!");
    delay_1ms(10);
		/*
		for(k = 0; k < BUFFER_SIZE; k ++)
		{
			printf("0x%0x ",rxbuffer[k]);
			if(((k+1)%16) == 0)
			{
			printf("\r\n");
			}
		}
		*/
    /* compare two buffers */
    for(i = 0;i < BUFFER_SIZE;i++)
	{
        if (rxbuffer[i] != txbuffer[i])
		{
            writereadstatus ++;
            break;
        }
    }
    GUIPRINTF("\r\nEXMC_SDRAM Check the data.Result:");
    if(writereadstatus)
		{		ret =1;
        printf("\r\nEXMC_SDRAM Test failed!\r\n");
				return ret;
    }else
		{
        GUIPRINTF("\r\nEXMC_SDRAM Test successed!\r\n");
				return ret;
    }
}


void Board_device_init(void)
{
	printf("Enter.BSP GPIO init...\r\n");
	GPRSCOM4Init();	
	_4GModuleGPIOInit();//by cph 0628
	DiDoAiGPIOInit();
	relayInit();
	//RS232COM5Init();
	RS485COM6Init();
	LEDGPIOInit();

	ADCInit();
	printf("Enter.RTC&E2Prom init...\r\n");
	bsp_InitI2C();
	RTC8563_Init();
	I2CeepromInit();
}


void Board_application_init()
{
	RTCDateTime rtctime;
	printf("Enter.FileSys init...\r\n");
	FileSystemInit();
	printf("\r\nEnter.Disk U init...\r\n");
	usbh_OpenMassStorage();
	CheckUSBConect();
	HW_WatchdogEnable();////by cph 0803  dont move to other postion...
	RS485_RECV_MODE_ENABLE;
	/*����оƬ��ʼ��*/
	printf("Enter.M90E36 chip  init...\r\n");
	spiM90E36Init();
	M90e36_setCalMode();
	M90e36_setParameter();
	Read_ATM90_FREQ();///by cph 0702
	printf("\r\nRead out & Set.M90E36 chip Parameter OK...\r\n");
	#if (0)
	//MCTDOperation(0,"00000000000");
	MCTDOperation(0,"A2012121204");
	HWVersion=G061_2_400A_ANDIAN;
	Workmode=NORMALMODE;
	//Workmode=TESTMODE;
	#endif	
	ReadConfig();	
	SetUpdateFile_flag(0);		
	SetRebootFlag(0);

	ReadChargInfoConfig();

#if FILE_COUNT_E2PROM
	#if(1)
	{
		Read_Hour_fileNums();
		Read_Days_fileNums();///by cph 0709
	}
	#else////clear E2Prom  file datas...
	{
		Clear_Day_fileNums();
		Clear_Hour_fileNums();
		printf("Clear Hour&Day files ok,Please update new bin.\r\n");
		while(1);
	}
	#endif
#endif 

#if 0
		// Workmode=NORMALMODE;
		//Workmode=TESTMODE;
		//HWVersion=G061_5A_ANDIAN;
		//memcpy(SID,"R2012121206",11);
		//memcpy(SID,"R2104100297",11);
		//memcpy(SID,"R2104100300",11);
		Board_ModuleTest();///by cph 0527
		while(1);
#endif 

	////-------------------------------------------------
	HardWare2SW_ver();
	printf("\r\n************************************************************\r\n");
	printf("*****H06x & SW_Version :%s         *******\r\n",TD_SOFT_VERSION);
	printf("*****H06x & HW_Version :0x%02x      *************************\r\n",HWVersion);
	printf("*****Start RTX-Tasks Real Runing...*************************\r\n");	
	printf("************************************************************\r\n");	
	printf("Adaptation_hardware_funs....\r\n");
	
	Adaptation_hardware_funs();
	Tasks_Bit_all();///by cph 0630
//---------------------------------------------------------------------------------
	if(Workmode==TESTMODE ||
	(HWVersion ==G061_5A_ANDIAN )|| 
	(HWVersion == G061_2_400A_ANDIAN)||
	(HWVersion == G061_5A_ANDIAN_LCD) ||
	(HWVersion == G061_2_400A_ANDIAN_LCD))////����U
	{
		TIM4_Int_Init(50-1,450-1);	//��ʱ��4��ʼ����4KHZ
		TIM5_Int_Init(40000-1,9000-1); //hzl 7.20 ������¶ȶ�ʱ��///2s....by cph 0730
		////Tout = ((arr+1)*(psc+1))/Tclk ;
	}
	
#if 1
	RTC_GetDateTime(&rtctime);
	printf("\r\nRTC Time:%04d-%02d-%02d %02d:%02d:%02d\r\n",rtctime.bYears+2000,rtctime.bMonths,
			rtctime.bDays,rtctime.bHours,rtctime.bMinutes,rtctime.bSeconds);			
	//printf("CTNum:%d\r\n",CTNumber);
#endif

}


u8 Test_adc_fun(void)
{
	float ADC_ConvertedValueLocal[7]={0};
	u8 i=0;
	u8 ret =0; 
	ADC_DMA_DeInit();
	ADC_Config_test();
	delay_1ms(100);
	GUIPRINTF("******This is a ADC test******\r\n");
	//while(1)	  
	{ 	  
	
		Get_adc_startstate();
		for(i=0;i<7;i++)
		{
			ADC_ConvertedValueLocal[i] =(float) ADC_ConvertedValue[i]/4096*1.25f;	
		//printf("The %d AD value =0x%04X\n",i,ADC_ConvertedValue[i]);	
		//printf("The %d AD value =%f V\n",i,ADC_ConvertedValueLocal[i]); 
		}
		memset(ADC_ConvertedValue,0.0f,sizeof(ADC_ConvertedValue));
		//delay_1ms(2000);
		
		for(i=0;i<7;i++)
		{
			if((ADC_ConvertedValueLocal[i]==0.0f)||(ADC_ConvertedValueLocal[i]>1.25f))
			{
				ret =1;
				break;
			}
		}
	}

	delay_1ms(1000);
	ADC_DMA_DeInit();
	ADC_Config();///by cph 0607

	return ret ;

}

////by cph 0609-----------------------------------------
void Get_NumFromString(char* p_in,u8 *q_out)
{
	u8 i=0;
	u8 j=0;
	
	while((p_in[i]!='\0')&& (j<3))///
	{
		if((p_in[i]>='0')&&(p_in[i]<='9'))//���������
		{
		q_out[j] = (p_in[i]-'0');
		//printf("ver:%d \r\n",q_out[j]);
		j++;
		i++;
		}
		else 
		i++;
	}

}


u8 Test_DIDO_fun(void)
{
	u8 ret =1;
	ON_RELAY_B();
	ON_RELAY_C();
	delay_1ms(100);
	GUIPRINTF("******This is a DIDO test******\r\n");
	if((READ_DI1()==0)&&(READ_DI2()==0))
	ret = 0 ;
	else
	ret =1;

	OFF_RELAY_B();
	OFF_RELAY_C();
	return ret;
		

}


void HardWare2SW_ver(void)
{
	//printf("HWVersion:%d\r\n",HWVersion);
	if((HWVersion != 0x00) && (HWVersion >= 0x11)&&(HWVersion <= 0x18))	
	strcpy(TD_SOFT_VERSION,Ver_Table[HWVersion-0x10]);

	/*
	else if((HWVersion == G060_2_400A_SHIDIAN))	
	strcpy(TD_SOFT_VERSION_table,"V1.0.2_G060R_400A");
	else if((HWVersion == G061_5A_ANDIAN))	
	strcpy(TD_SOFT_VERSION_table,"V1.0.2_G061A_5A");
	else if((HWVersion == G061_2_400A_ANDIAN))	
	strcpy(TD_SOFT_VERSION_table,"V1.0.2_G061A_400A");
	*/
	else 
	strcpy(TD_SOFT_VERSION,"V0.0.0_G060R_5A");

}
/*
*********************************************************************************************************
*	�� �� ��: main
*	����˵��: c�������
*	��    �Σ���
*	�� �� ֵ: �������(���账��)
*********************************************************************************************************
*/


int main(void)
{
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);	//����NVIC�жϷ���4
	bsp_InitDWT();
	TIM3_Int_Init(10-1,9000-1);	////TIM3 as  sys-tick source...100ms one tick .by cph 0527
	GUICOM1Init();
	SystemCoreClock_checkout(); ///by cph 0511 
	printf("\r\n*******************************************\r\n");
	printf("******* Startup from App        ********** \r\n");
	printf("*******   date:2021.11.26        ********* \r\n");
	printf("*******************************************\r\n");
	printf("S03x &app &SoftWare Version :%s\r\n",TD_SOFT_VERSION);
	Test_EXMC_Sdram();////by cph 0526
	Board_device_init();
	Board_application_init();///by cph 0604
	
	#if 1
 	os_sys_init_user(AppTaskStart,           
	                16,                       
	                 &AppTaskStartStk,       
	                 sizeof(AppTaskStartStk)); 
	#else 
	 os_sys_init_user(AppTaskStart_test,           
	                 7,                       
	                 &AppTaskStart_test_stk,       
	                 sizeof(AppTaskStart_test_stk)); 
	#endif 							 
	while(1)
	{
		printf("Hello \r\n");
	}
	
}


void CreateUpgradeFileApp(char *path,char *Data)
{
	FILE *fin;
	FILE *fout;
	FINFO Info;
	uint32_t bw;
	char TestReadBuf[100]={0};
	memset(&Info, 0, sizeof(FINFO));
	if(ffind(path, &Info) == 0)
	{
		fdelete(path);
	}
	fin = fopen (path, "w");
	printf("Filepath %s\r\n",path);
	if(fin==NULL)
	{
		printf("No file stream\r\n");
		return ;
	}
	else
	{
		bw=fwrite(Data,sizeof(u8),strlen(Data),fin);
		if(bw == strlen(Data))
		{
			printf("д������\r\n");
			fclose(fin);
			
			memset(&Info, 0, sizeof(FINFO));
			if(ffind(path, &Info) == 0)
			{
				fout = fopen (path, "r");
				fread(TestReadBuf,sizeof(u8),100,fout);
				printf("%s\r\n",TestReadBuf);
			}
		}
		else
		{ 
			printf("д������ʧ��\r\n");
		}
			/* �ر��ļ� */
		fclose(fin);
	}
	
}

/*
*********************************************************************************************************
*	�� �� ��: CheckUSBConect()
*	����˵��: �ϵ����U���Ƿ����ӣ������ӣ�����U������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void CheckUSBConect(void)
{
	u32 starttime=0;
	
	/*���U���Ƿ����ӣ����5S�������ӣ�����U������*/
	starttime=sysTickGetTick();
	while (sysTickGetTick()-starttime<50) 
	{	
		USBH_Process(&USB_OTG_Core, &USB_Host);
		if(USBConnectFlag==1)
		{
			printf("USB-MSC disk is found OK.\r\n");
			//LED3_ON();
			LED4_ON();
			delay_1ms(1000);///by cph 0729
			UpdateHandle();
			if(USBConnectFlag==0)
			{
				printf("Update failed,please Update code again...\r\n");
				//LED3_OFF();
				LED4_OFF();			
				return;
			}
		}	
		else
			;
		//DEBUGPRINT("USB MSC  Link fail or nothing usb msc device.\r\n");

	}
}

/*
*********************************************************************************************************
*	�� �� ��: AppTaskStart()
*	����˵��: ��ʼ�������ڴ�����������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/


__task void AppTaskStart(void)
{

	/*��ʼ�������ź���*/	
	os_mut_init(FileMutex);
	//os_mut_init(SaveLogMutex);///by cph 0715
	//os_mut_init(Mutsenddata);
	os_mut_init(Mutpublish);

	if(Workmode==NORMALMODE)
		printf("----Workmode is NormalMode  Now---\r\n");
	else if(Workmode==TESTMODE)
		printf("----Workmode is TestMode  Now---\r\n");
	else if(Workmode==RTCWRONGMODE)
		printf("----Workmode is RTCWrongMode  Now---\r\n");

	Register_sys_tasks();/////register sys tasks  for adaption......
	g_TskCreate_success =1;  ////by cph 0528
	printf("App_Tasks_Startup success.[%d]\r\n",g_TskCreate_success);
	SYS_general_Log("sys.App_Tasks_Startup.success.");///by cph 0811
	
	///����U----////by cph 0826----
	if( (HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN)||
		(HWVersion == G061_5A_ANDIAN_LCD) ||(HWVersion == G061_2_400A_ANDIAN_LCD))
	{
		printf(">>>>>Start TaskAD_LC_Scope.[%d]\r\n",16);
	}
	
    while(1)///by cph 0827
    {
		///����U----
		if( (HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN)||
			(HWVersion == G061_5A_ANDIAN_LCD) ||(HWVersion == G061_2_400A_ANDIAN_LCD))
		{
			///by cph 0827
			// if(gu8_has_SID ==1)
			// {
			//    Read_LeakCurrent_value();
			//    Jude_3U3I_Fault();///by cph 0824
			// }
		}
       os_dly_wait(50);
    }
}




/*
*********************************************************************************************************
*	�� �� ��: SystemReboot()
*	����˵��: ϵͳ��λ����
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void SystemReboot(void)
{
	/*������*/
	eepromHandle();
	SetRebootFlag(1);
	__set_FAULTMASK(1);      
	NVIC_SystemReset();
}

void MicrocontrollerReboot(void)
{
	__set_FAULTMASK(1);      
	NVIC_SystemReset();
}

void Tasks_Bit_all(void)///by cph 0630 
{
	//g_TskBitAll = ( TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2 );
	g_TskBitAll = ( TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2 );
	///delete  task_Bit3......////by cph 0727
#if 0
	if((HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN))
	{
		//g_TskBitAll = (TASK_BIT_0|TASK_BIT_1|TASK_BIT_2|TASK_BIT_3|TASK_BIT_4|TASK_BIT_5|TASK_BIT_6|TASK_BIT_7|TASK_BIT_8);
		g_TskBitAll = (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2 |TASK_BIT_4 |TASK_BIT_5 |TASK_BIT_7|TASK_BIT_8);
	}
	else if((HWVersion ==G061_5A_ANDIAN_LCD)|| (HWVersion == G061_2_400A_ANDIAN_LCD))///by cph 0827
	{
		g_TskBitAll = (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2 |TASK_BIT_4 |TASK_BIT_5 |TASK_BIT_7|TASK_BIT_8);
	}
	else if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN))
	{
		g_TskBitAll = (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2  |TASK_BIT_7|TASK_BIT_8);
	}
	else if((HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///by cph 0827
	{
		g_TskBitAll = (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2  |TASK_BIT_7|TASK_BIT_8);
	}
	else
		g_TskBitAll = (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2  |TASK_BIT_7|TASK_BIT_8);
#endif

}


void First_Connect_MQTT(void)///by cph 0721
{
	int ret =0;
	char ZeroArr[20]={0};
	//memcpy(Addr,ReserveAddr,sizeof(Addr));// by hzl 7.29		
	//memcpy(Port,ReservePort,sizeof(Port));

	if((memcmp(Addr,ZeroArr,sizeof(Addr))==0)||(memcmp(Port,ZeroArr,sizeof(Port))==0))
	{
		memcpy(Addr,DefaultAddr,sizeof(Addr));// by cph 0729	
		memcpy(Port,DefaultPort,sizeof(Port));
	}
	printf("MQTT_IP:%s Port: %s \r\n",Addr,Port);

	if(Workmode==NORMALMODE)
	{
		Device_Net_State_log();///by cph 0715
	}

	if( Error_flag == 1)///by cph 0810////RTC&Flash&mem..error_flag by cph 0810 
	{
		printf("Nandflash error,Please reboot.\r\n");
		ret=NandFlash_format();///by cph 0723
		if(ret==0)
		FileSystemInit();
		__set_FAULTMASK(1);      
		NVIC_SystemReset();///by cph 0723

	}
	DEBUGPRINT("First>>Connect Server_MQTT\r\n");
	ret= ConnectServer_MQTT();///by cph 0715
	
	//by hzl 8.12
	if((ret!=0)&&(GetIpPortRet==0))
	{
		memcpy(Addr,DefaultAddr,sizeof(Addr));// by cph 0729	
		memcpy(Port,DefaultPort,sizeof(Port)); 
		ret= ConnectServer_MQTT();///by cph 0715
		
		if(ret!=0)
		{
			printf("4G module Connect MQTT failed.\r\n");
			printf("4G module Connect MQTT failed.\r\n");
			printf("4G module Connect MQTT failed.\r\n");
			Workmode=TESTMODE;////By cph 0806
		}
		
	}
	else if((ret!=0)&&(GetIpPortRet!=0))
	{
		printf("4G module Connect MQTT failed.\r\n");
		printf("4G module Connect MQTT failed.\r\n");
		printf("4G module Connect MQTT failed.\r\n");
		Workmode=TESTMODE;////By cph 0806
	}

	if(Workmode == TESTMODE)////reboot sys... 
	{
		__set_FAULTMASK(1);      
		NVIC_SystemReset();///by cph 0821
	}
}


///by cph 0702=============================================================
void Adaptation_hardware_funs(void)////���ݲ�ͬӲ���汾�����䲻ͬ���ܺ���
{	

	uint8_t ret =0;
	if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN_LCD))
	{////һ��һ����

		if(Workmode ==NORMALMODE)///by cph 0723
		{
			Reboot4GModule();	
			ret =Down_UpdateFile_from_net(); ////Judge if not  upgrade app....
			if (ret == 0)
			{
				GPRS_4G_Check_SIM();////	Check sim card....
				//TEST
				//GetDemolish();// hzl 8.13
				PowerOnCalibrationTime();	////check 4G .net time to RTC
				#if 0
				GetIpPortRet = GetServerIP(Addr,Port);//hzl 8.10	
				if(GetIpPortRet==0)
					DEBUGPRINT("Addr:%s,Port:%s\r\n",Addr,Port);
				else
				{
					DEBUGPRINT("get server IP fail\r\n");
					memcpy(Addr,DefaultAddr,sizeof(Addr));// by cph 0729	
					memcpy(Port,DefaultPort,sizeof(Port));
				}
				First_Connect_MQTT();////connect MQTT...by cph 0721
				#endif	
			}
			else if(ret ==1)///by cph 0707
			{
				printf("4G Module is Error.and must be update it .\r\n");
				printf("4G Module is Error.and must be update it .\r\n");
				printf("4G Module is Error.and must be update it .\r\n");
				__set_FAULTMASK(1); 	 
				NVIC_SystemReset();///by cph 0821
			}
		}
		
		if((HWVersion >=G060_5A_SHIDIAN_LCD)&& (HWVersion <=G061_2_400A_ANDIAN_LCD))
		{
			////LCD ...uart3...init...
			 USART3_Init();//by cph 0702
		}

	}////�����.....
	else 
	{

	}
	
}

void Register_sys_tasks(void)
{
	SystemTask_1 SysTask_1;
	SystemTask_2 SysTask_2;
	SysTask_1.TaskSaveDeviceData 	= TaskSaveDeviceData;	//������������
	SysTask_1.TaskDebugUART 		= TaskDebugUART;		//GUI��������
	SysTask_1.TaskEventRecord 		= TaskEventRecord;		//�¼��澯
	SysTask_1.TaskFeedWatchdog 		= TaskFeedWatchdog;		//ι������
	
	if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN))
		SysTask_1.Task_test_Thread = Task_test_Thread;					   //LED
	else if((HWVersion >=G060_5A_SHIDIAN_LCD)&& (HWVersion <=G061_2_400A_ANDIAN_LCD))///LCD
		SysTask_1.TaskLCD = TaskLCD; ///LCD///by cph 0702
	else
		SysTask_1.Task_test_Thread = Task_test_Thread; //LED  by cph 0721

	AppTaskCreate_1(&SysTask_1,Workmode);
	
	////һ��һ����///4G
	if((HWVersion >=G060_5A_SHIDIAN)&& (HWVersion <=G061_2_400A_ANDIAN_LCD))///by cph 0702
	{
	SysTask_2.TaskGprsSendRecv 		= TaskGprsSendRecv;	//4Gģ�鷢����������
	SysTask_2.Task_4GAnalysisConf 	= Task_4GAnalysisConf;	//4G����ָ���������
	SysTask_2.TaskCalibrationTime 	= TaskCalibrationTime;//4G��ʱ����
	SysTask_2.TaskOperation_485			=	TaskOperation_485;//rs485// hzl 9.26
	}
	/////ʶ��U---
	if( (HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)||
		(HWVersion == G060_5A_SHIDIAN_LCD) ||(HWVersion == G060_2_400A_SHIDIAN_LCD))
	SysTask_2.Task_Recognition 		= Task_Recognition;

	///����U----
	else if( (HWVersion ==G061_5A_ANDIAN )|| (HWVersion == G061_2_400A_ANDIAN)||
		(HWVersion == G061_5A_ANDIAN_LCD) ||(HWVersion == G061_2_400A_ANDIAN_LCD))
	{
	SysTask_2.TaskADScope 			= TaskADScope;			//AD¼��
	SysTask_2.TaskADScopeSaveFile 	= TaskADScopeSaveFile;	//AD¼����������
	SysTask_2.TaskDiDOAi_Temp 		= TaskDiDOAi_Temp;	//�ɼ��ⲿ�Ŀ�����/�¶�/ʣ�����/�жϿ������
	}

	AppTaskCreate_2(&SysTask_2,Workmode);

}


void GPRS_4G_Check_SIM(void)
{
	int trytime=0;
    u8 Sim_state=0;

	for(trytime=0;trytime<3;trytime++)
	{
		Sim_state = _4GModuleReadyToConnect(); 
		if(Sim_state ==0)
		{
			printf("Work in 4G Mode and SIM card is ok.\r\n"); 
			commitMethod =0;
			simIsReady = 1;
			break;
		}
		else if((CCIDerrorflag==0)&&(CPINerrorflag ==0)&& (Sim_state == 2))  ///by cph 0719 
		{
			printf("SIM Card is no	data charges.\r\n");
		}
		else //4Gģ������//
		{			
			Reboot4GModule();
		}
	}

}

void Read_ATM90_FREQ(void)
{
	atm90e36ElecValue.freq=ATM90e36a_Read_WithCheck(FREQU);
	Freq=(unsigned int)((atm90e36ElecValue.freq+50)/100);
	if(Freq>55)
	{
		Freq=60;
		Wavepoints=402;
	}
	else
	{
		Freq=50;
		Wavepoints=480;
	}
	printf("Freq:%d,Wavepoints:%d\r\n",Freq,Wavepoints);
}

