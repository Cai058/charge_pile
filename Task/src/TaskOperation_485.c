#include "TaskOperation_485.h"
#include "GlobalDefine.h"///by cph 0611
/*
*********************************************************************************************************
*	
*	RS485ͨ��������
*	�������ļ�ʱĬ�Ϲ���ģʽΪ��ΪCS12�Ĵӻ�����
*	�������ļ�ʱ���������ļ�������MODBUS��Ѱ��DLT645��Ѱ	
*
*********************************************************************************************************
*/


/*��������*/
__task void TaskOperation_485(void);
extern int uart5TxData(void* data,int len);///by cph 0622
extern void send485informtion(u8* sendData,u16* databuf);//by cph 0622


unsigned char RS485_Protocol;
unsigned char RS485_Workmode = WORKMODE_SLAVE;	/* Ĭ�Ϲ���ģʽΪ�ӻ�ģʽ */
extern char config_data[4096] SDRAM;
extern u8 Customize_SlaveNum;

char* RS485_Para=NULL;
int Save485Gap=THREESECOND;//�Զ���POLL������
extern int RS485SendCount;//�����ѹ�ļ����� RS485SendCount ���͵�485��Ѱ�ļ� datanumInFlash�����ļ����� fileNumcnter�����ļ�����
extern u32 fileNumcnter;
extern int datanumInFlash;
extern u8 Tasks_priority[14];




/*
*********************************************************************************************************
*	�� �� ��: RS485Config
*	����˵��: ��ȡ�����ļ�������������Ϣ����485����ģʽ�Լ���ز���
*	��    ��: ��
*	�� �� ֵ: 0��ʾ���óɹ�
			 -1��ʾ��ȡʧ��
*********************************************************************************************************
*/
int RS485_Config(void)
{
	FINFO Info;
	FILE *fin;
	cJSON *root = NULL;
	cJSON *config = NULL;
	cJSON *rs485 = NULL;
	cJSON *com1 = NULL;
	cJSON *para = NULL;
	cJSON *item = NULL;
	char Filepath[128]={0};
	
	sprintf(Filepath,"%s\\%s",CONFIGDIR,PARAMS_CONFIG);
	
	memset(&Info, 0, sizeof(FINFO));
	if(ffind(Filepath, &Info) != 0)
	{
		printf("%s file No Exist \r\n", Filepath);
		
		return -1;
	}
	
	fin = fopen (Filepath, "r"); 
	if(fin==NULL)
	{
		return -1;
	}

	// ������ //
	fread(config_data, sizeof(uint8_t), Info.size, fin);
	
	root = cJSON_Parse(config_data);
	if(NULL == root)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}
	
	config=cJSON_GetObjectItem(root,"data");
	if(NULL == config)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}

	rs485=cJSON_GetObjectItem(config,"rs485");
	if(NULL == rs485)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}
	else
		RS485_Para=cJSON_Print(rs485);

	com1=cJSON_GetObjectItem(rs485,"com1");
	if(NULL == com1)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}
	
	/* ��ȡ����ģʽ(��Ѱ/����) */

	item = cJSON_GetObjectItem(com1,"work_mode");
	if(NULL == item || NULL == item->valuestring)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}

	
	/* RS485����ģʽ */
	if(0 == strcmp(item->valuestring,"listen"))
	{
		RS485_Workmode = WORKMODE_LISTEN;
		
		/* ��ȡ�������ò��� */
		para = cJSON_GetObjectItem(com1,"parameters");
		if(NULL == para)
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}
		
		if(0 != RS485_ReadParameter(para))
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}
		
		/* ��ȡ��ʱʱ�� */
		item = cJSON_GetObjectItem(com1,"timeout");
		if(NULL == item || item->valuedouble <= 0)
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}
		g_t485Config.timeout = (uint16_t)((item->valuedouble) * 10);
		
		
		cJSON_Delete(root);
		fclose(fin);
		return 0;
	}
	
	else if(0 == strcmp(item->valuestring,"poll"))
	{
		RS485_Workmode = WORKMODE_POLL;
	}
	
	/* ��Ѱģʽ��ȡЭ������ */
	item = cJSON_GetObjectItem(com1,"protocol");
	if(NULL == item || NULL == item->valuestring)
	{
		cJSON_Delete(root);
		fclose(fin);
		return -1;
	}
	if(0 == strcmp(item->valuestring,"modbus"))
	{
		RS485_Protocol = PROTOCOL_MODBUS;
	}else if(0 == strcmp(item->valuestring,"dlt645"))
	{
		RS485_Protocol = PROTOCOL_DLT645;
	}
	/*�Զ���Э�� customize*/
	else if(0==strcmp(item->valuestring,"customize"))
	{
		RS485_Protocol=PROTOCOL_CUSTOMIZE;
	}
	
		
	/* DLT645��Ѱģʽ , ��ȡ�����ַ */
	if(RS485_Protocol == PROTOCOL_DLT645 && RS485_Workmode == WORKMODE_POLL)
	{
		_485PRINTF("DLT_ReadConfigInfo\r\n");
		if( 0 != DLT_ReadConfigInfo(com1))
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}	
	}
	
	/* MODBUS��Ѱģʽ,��ȡͨѶ��� */
	if(RS485_Protocol == PROTOCOL_MODBUS && RS485_Workmode == WORKMODE_POLL)
	{
		_485PRINTF("MODH_ReadConfigInfo\r\n");
		if(0 != MODH_ReadConfigInfo(com1))
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}	
	}
	/*CUSTOMOIZE�Զ���ģʽ */
	if(RS485_Protocol == PROTOCOL_CUSTOMIZE && RS485_Workmode == WORKMODE_POLL)
	{
	_485PRINTF("CUSTO_ReadConfigInfo\r\n");
	if(0!=CUSTO_ReadConfigInfo(com1))
		{
			cJSON_Delete(root);
			fclose(fin);
			return -1;
		}
	}
		
		
	cJSON_Delete(root);
	fclose(fin);
	return 0;
}



/*
*********************************************************************************************************
*	�� �� ��: TaskOperation_485()
*	����˵��: 485����
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
__task void TaskOperation_485(void)// hzl 10.11
{
	uint32_t systick = 0; 
	int DoubleTemp=0;//���ڴ�ű�����
	OS_RESULT feedresult;///by hzl 0926
	// memset(&g_t485Buff,0,sizeof(RS485BUFF_T));
	
	printf("RS485_Workmode=%d (0-SLAVE/1-POLL/2-LISTEN)\r\n",RS485_Workmode); 
	printf(">>>>>Start TaskOperation_485.[%d]\r\n",Tasks_priority[6]); 
	/* Ĭ�Ϲ���ģʽΪ�ӻ�ģʽ, Ĭ�ϴ��ڲ���Ϊ115200, 8, 'N', 1 */
	while(1)
	{
		// DEBUGPRINT("Thead:485 Poll ...\r\n");
		// DEBUGPRINT("modbusParameter.baudRate=%d...\r\n",modbusParameter.baudRate);
		// DEBUGPRINT("modbusParameter.slaveID=%d...\r\n",modbusParameter.slaveID);
		// DEBUGPRINT("g_t485Config.baudrate=%d...\r\n",g_t485Config.baudrate);
		
		feedresult=os_evt_wait_and(0x0002,0xFFFF);
		if(feedresult==OS_R_EVT)
		{		
			// if(RS485_Workmode == WORKMODE_SLAVE)
			// {
			// 	Slave485_Main();
			// }
			// if(RS485_Workmode == WORKMODE_LISTEN)
			// {
			// 	memset(&g_t485Buff,0,sizeof(RS485BUFF_T));
			// 	Listen485_ListenData();	
			// }
			// _485PRINTF("RS485_Protocol=%d\r\n",RS485_Protocol);
			// if(RS485_Protocol == PROTOCOL_MODBUS && RS485_Workmode == WORKMODE_POLL)	/* modbus poll */
			// {
			// 	systick = sysTickGetTick();
			// 	MODH_Poll();
			// }
			// else if (RS485_Protocol == PROTOCOL_DLT645 && RS485_Workmode == WORKMODE_POLL)/* dlt645 poll */
			// {
			// 	systick = sysTickGetTick();
			// 	DLT_Poll();
			// }
			// if(RS485_Protocol == PROTOCOL_CUSTOMIZE && RS485_Workmode == WORKMODE_POLL)/* customize poll */
			// {
			// 	_485PRINTF("Reconfig COM\r\n");
			// 	g_t485Config = CustoConfig;
			// 	RS485COM6ReConfig();//by cph 
				
			// 	if(Customize_SlaveNum==1||Customize_SlaveNum==2)//��ʼ�������� 12̨Ϊ3s 34̨Ϊ5s 56̨Ϊ7s
			// 		DoubleTemp=THREESECOND;
			// 	else if(Customize_SlaveNum==3||Customize_SlaveNum==4)
			// 		DoubleTemp=FIVESECOND;
			// 	else if(Customize_SlaveNum==5||Customize_SlaveNum==6)
			// 		DoubleTemp=SEVENSECOND;

			// 		if(datanumInFlash+fileNumcnter-RS485SendCount>5000)
			// 		{
			// 			Save485Gap=DoubleTemp*2;//�����ѹ�ļ�����5000�� ���������� 2*7+����ʱ��
			// 			if(datanumInFlash+fileNumcnter-RS485SendCount>20000)
			// 				Save485Gap=DoubleTemp*10;//����20000�� ����ʮ��7*10+����ʱ��
			// 		}
			// 		else
			// 			Save485Gap=DoubleTemp;
					
			// 		systick = sysTickGetTick();
			// 		while(sysTickGetTick() - systick < Save485Gap)
			// 		{
			// 		//os_dly_wait(100);
			// 		delay_1ms(100);///by cph 0714
			// 		}
			// 		CUSTO_Poll();
			// 		printf("RS485POLL sendfile num =%d\r\n",RS485SendCount);
			// }
			// else	
			// {
			// 		;
			// }

		// g_t485Buff.RxCount=0;
		}
		os_dly_wait(1000);
	}
}


/***************************** End Of File ***********************************/







