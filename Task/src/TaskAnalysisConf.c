#include "TaskAnalysisConf.h"
#include "TaskGprsSendRecv.h"
#include "TaskDiDoAi_Temp.h"///by cph 0622
#include "listen485Handle.h"
#include "DiDoAi.h"
#include "led.h"

/*�궨��*/
#define OFF 	1
#define ON		0
#define	SWITCHCONTROL	1
#define	RESTART				2
#define	SETTING				3
#define	UPGRADE				4

// 字节数组→32位大端（宏定义）
#define F_BIG_PDW(ray)   	(((ray)[3]) | 		\
                            ((ray)[2] << 8) | 	\
                            ((ray)[1] << 16) | 	\
                            ((ray)[0] << 24))

u8 TurnOnFLag[2]={0};///by cph 0817
extern u8 SwitchState;///by cph 0622
u8 uDiState[2]={0};
char RequestId[50]={0};
unsigned char *soeAckCCM;
unsigned char pubLoadCCM [MQTT_PUBLOAD_LEN];
char  Path_SID[80]={"eems/td/request/"};

char *pLinkTran = "+TCPTRANS: OK" ;
char *pLinkClose = "+TCPTRANS: Link Closed" ; 
char *pLinkDisconnect = "+IPSTATUS: DISCONNECT" ;
char *pGPRSDisconnect = "GPRS DISCONNECTION" ; 
char *pSerSockError = "error:is not a valid hex string";

const u8 targ1 = 0x68;
const u8 targ2 = 0x0A;

OS_RESULT xRet;

//const u16 frameTyp[4] = { 0x0123, 0x0001, 0x0121, 0x0151}; 
//stop Charg  , login succes ,  resp charg , Confirmation of bills 

uLong rxLen= 0;
static uLongf deZipLen;

extern int 	BatteryDev;////by hzl 0708
extern int 	HotfastDev;
extern int OtherDev;
extern int	ELEUploadFreq;////by zl 0716
extern int SaveHarmVal;

extern char* Adio_Para;////by zl 0716

extern  u8 Tasks_priority[14];///by cph 0730
extern char DefaultAddr[20];////by zl 0716
extern char DefaultPort[20];
extern u8 DataKey[2];

extern S_ATM_CAL_PARA	atm90E36CalPara;
extern DIDO_WORKTIME StartWorkTimeS1;//by hzl 8.17
extern DIDO_WORKTIME StopWorkTimeS1;
extern DIDO_WORKTIME StartWorkTimeS2;
extern DIDO_WORKTIME StopWorkTimeS2;
extern DEVICESTRUCTURE DevicePointsID; ////by zl 0716
extern int DIDOCONTROLBUTTON[2]; ////by cph 0817
extern char SOFT_4G_VERSION[40]; ///by cph 0818
extern char SIM_Operator[20]; ///by cph 0830
extern char SIM_2G_4G[10]; ///by cph 0901

extern const char *dataVers[1];////by Hzl 0809
extern const char *dataVersv2[1];
extern const char *dataVersv12[2];

extern TimePeriod periods[48];

const uint8_t dataArray[] = {
    0x68, 0x0a, 0x52, 0x32, 0x31, 0x30, 0x34, 0x31, 0x30, 0x30, 0x30, 0x34, 0x38,        
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x21,
    0x00, 0x4a, 0x63, 0x32, 0x36, 0x64, 0x36, 0x38, 0x34, 0x64, 0x61, 0x64, 0x61, 0x33,
    0x34, 0x63, 0x33, 0x62, 0x39, 0x66, 0x39, 0x38, 0x66, 0x61, 0x31, 0x35, 0x31, 0x65,
    0x65, 0x62, 0x34, 0x33, 0x63, 0x31, 0x32, 0x33, 0x34, 0x35, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x64, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x5f, 0xf3, 0x16
};

uint8_t buf1[32] = {0};
uint8_t buf2[32] = {0};

enum Part{SOECONFIG=1,SCOPECONFIG,ICPARAMS,SWITCHCONFIG,HARDWARECONFIG,APPLIANCE,ELECTRIC,RATIO_IDS,MQTTPORT,RS485,DATAKEY};

u32 HeartbeatMonitoringTime = 0 ;

/*��������*/
__task void Task_4GAnalysisConf(void);///by cph 0716
int PublishHandle(void);
void CommandHandleCommand(char *data);
//int CommandHandleConfig(char *data);///by cph 0818
int GetConfigData(char *data);
int GetCommandData(char *data);
int EletricSoeParseHandle(char *data);
void ReturnConfigPart(u8 PartType);
void ReplySucceed(void);
void ReturnStatus(void);////by zl 0716

int analyzing_time_of_use_rates( u8 *pdata );

/*��������*/
void UpdataDOON(void);
void UpdataDOOFF(void);
void UpdataDOOFF_Tim(u8 whichS);//hzl 8.17
void UpdataDOON_Tim(u8 whichS);
void UpdataDOONTwoS(u8 whichS);
void UpdataDOOFFTwoS(u8 whichS);

void DIDO_OutputConrtol_TIM(void);
cJSON* AddTempItem(u8 location);
cJSON* AddElectricItem(float threshold,int duration,float enable);

extern void CreateUpgradeFile(char *path,char *Data);
extern int _4G_Modlue_Ver_Check(char* FTP_IP,int FTP_port,char* filename);///by cph 0715

extern void TCPRECV(void);
uint8_t RespMsgPars(const uint8_t *p_recv, size_t length);
/*
*********************************************************************************************************
*	�� �� ��: Task_4GAnalysisConf()
*	����˵��: �ƶ�����ָ���������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
__task void Task_4GAnalysisConf(void)////by cph 0716
{
	u8 tcpstatus_PreState = 0; 
	u32 waittime;
	u16  cyc_time = 90 , cnt = 0; 

	printf(">>>>>Start Task_4GAnalysisConf.[%d]\r\n",Tasks_priority[6]);

	os_sem_init( Sem4GModelSerialPort, 0 );

	HeartbeatMonitoringTime = sysTickGetTick(); 

	while(1)
	{
		xRet = os_sem_wait( Sem4GModelSerialPort, 300 ); 
		if ( xRet == OS_R_SEM || xRet == OS_R_OK ) 
		{ 
			if (  g_t485Buff.RxCount > 0 ) 
				ClearKeepLiveMinTim(); 
			TCPRECV(); 
		} 

		if ( U32_AbsDiff( sysTickGetTick(), HeartbeatMonitoringTime ) > 10 * 60 * 15 ) 
		{
			relayPwrOff();
			if ( charginfo.gunStatus == 2)	
			{

				DEBUGPRINT("stop Charg  \r\n");
				
				charginfo.transaction_mode = 0 ;
				charginfo.stopcharg = 0x01 ; 
				charginfo.gunStatus = 3 ;  
				
				record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
				record_charging_station_operational_data( (u8*)&charginfo.stopcharg, (u16)offsetof(ChargInfo, stopcharg), sizeof(charginfo.stopcharg) ) ; 
				record_charging_station_operational_data( (u8*)&charginfo.transaction_mode, (u16)offsetof(ChargInfo, transaction_mode), sizeof(charginfo.transaction_mode) ) ; 

				Ctrl_LED_light( ONGREEN );
			}
		}
		
		// if ( GetKeepLiveMinTim() > 50 && GetKeepLiveMinTim() < 100 &&  charginfo.gunStatus != 2 ) 
		// {
		// 	charginfo.gunStatus = 2 ; 
		// 	GetCP56Time2aFunc( charginfo.startime, sizeof(charginfo.startime) ) ;
		// }
		// else if ( GetKeepLiveMinTim() > 500 &&  charginfo.gunStatus == 2 ) 
		// {
		// 	charginfo.gunStatus = 3 ; 
		// }
		
 
//		2025-11-25 wyl

//		if ( tcpstatus_PreState != charginfo.tcpstatus ) 
//		{ 
//		tsk_lock() ; 
//			if ( tcpstatus_PreState == 1 && charginfo.tcpstatus == 0 ) 
//			{

//				if ( PPPConnect() == 0 ) 
//				{
//					charginfo.tcpstatus = 0;
//				}
//				else 
//				{
//					charginfo.tcpstatus = 1;
//				}
//			}
//			tcpstatus_PreState = charginfo.tcpstatus ; 
//		tsk_unlock() ; 
//		} 

//		if ( tcpSta == 0 ) 
//		{ 
//			if ( sysTickGetTick() - HeartbeatMonitoringTime >  10 * cyc_time ) 
//			{ 
//				DEBUGPRINT( "**ERROR : sysTickGetTick() - HeartbeatMonitoringTime >   10 * %d \r\n", cyc_time ) ; 
//				tsk_lock() ; 
//					if ( PPPConnect() != 0 )
//					{
//						if ( ++cnt >= 10 ) 
//						{ 
//							SystemReboot() ; 
//						} 
//					}	
//					else 
//					{
//						cnt = 0; 
//						if ( charginfo.tcpstatus == 1 ) 
//						{ 
//							charginfo.tcpstatus = 0 ; 
//						} 
//					}

//					HeartbeatMonitoringTime = sysTickGetTick() ; 
//				tsk_unlock() ; 
//			} 

			/*
			// 8-hour cycle, Restart no more than three times per day.
			if ( sysTickGetTick() - HeartbeatMonitoringTime >  10 * 60 * 60 * 8 )
			{
				DEBUGPRINT("  sysTickGetTick() - HeartbeatMonitoringTime >  10 * 60 * 60 * 8 !!!  \r\n") ;  
				// Assuming that charging has been initiated, stop charging and report that the order has been processed.
				charginfo.gunStatus = 0 ;
				charginfo.accumulatedChargingTime = 0; 	 
				charginfo.chargingElectricity = 0 ; 	
				charginfo.consumptionAmount = 0; 		
				charginfo.chargingElectricity = 0; 		 
				charginfo.electricityCost = 0; 			 
				charginfo.serviceCost = 0; 				
				charginfo.transaction_mode = 0;
				charginfo.is_first_time = 1 ;
				charginfo.cumulative_costs = 0;
				if ( 0 == save_charing_info_to_eeprom( &charginfo, 0, sizeof(charginfo) ) )  
				{ 
					DEBUGPRINT(" save_charing_info_to_eeprom running sussce and SystemReboot() !!!  \r\n") ;  
					os_dly_wait(3000) ; 
				} 	
				SystemReboot() ; 	
			}
			else if ( sysTickGetTick() - HeartbeatMonitoringTime >  10 * 60 * 6  && sysTickGetTick() - HeartbeatMonitoringTime <  10 * 60 * 6 * 10 ) 
			{
				DEBUGPRINT("  sysTickGetTick() - HeartbeatMonitoringTime >   10 * 60 * 6  && tcpSta = 1  !!!  \r\n") ;  
				// TCP server heartbeat message timeout 6 minutes not received 
				// Enable reboot 4G module flag bit 
			tsk_lock(); 
				tcpSta = 1 ; 
				charginfo.tcpstatus = 0 ;
				charginfo.loginRet = 0 ;
				Reboot4GModule() ;
				GPRS_4G_Check_SIM() ;         ////	Check sim card.... 
				PowerOnCalibrationTime() ;	  ////	check 4G .net time to RTC	
				// tcpSta = 0 ;
			tsk_unlock(); 
			}
			else if ( sysTickGetTick() - HeartbeatMonitoringTime >  10 * 60 * 3  &&  sysTickGetTick() - HeartbeatMonitoringTime <  10 * 60 * 6 ) 
			{
			tsk_lock(); 
				DEBUGPRINT("  sysTickGetTick() - HeartbeatMonitoringTime >   10 * 60 * 3  &&  tcpSta = %d !!!  \r\n", tcpSta ) ;  
				if ( charginfo.gunStatus == 4 || charginfo.gunStatus == 2 ) 
				{
					DEBUGPRINT( "sysTickGetTick() - HeartbeatMonitoringTime >  600 * 3 , charginfo.gunStatus [%d]\r\n", charginfo.gunStatus )  ; 
					relayPwrOff() ;
					charginfo.transaction_mode = 0 ; 
					charginfo.stopcharg = 0x01 ; 
					charginfo.gunStatus = 3 ;  
					record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.stopcharg, (u16)offsetof(ChargInfo, stopcharg), sizeof(charginfo.stopcharg) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.transaction_mode, (u16)offsetof(ChargInfo, transaction_mode), sizeof(charginfo.transaction_mode) ) ; 
					Ctrl_LED_light( ONGREEN ) ; 
				}
			tsk_unlock(); 
			}
			else if ( sysTickGetTick() - HeartbeatMonitoringTime >  10 * 60 ) 
			{ 
			tsk_lock(); 
				DEBUGPRINT("  sysTickGetTick() - HeartbeatMonitoringTime >   10 * 60  && tcpSta = 0  !!!  \r\n") ;  
				if ( charginfo.tcpstatus == 1 )
					tcpclose() ;
				charginfo.tcpstatus = 0 ; 
			tsk_unlock();  
			} 
			*/
	//	} yuzhi*/*/
	
		Feeddogflag = Feeddogflag | TASK_BIT_2; 
		os_dly_wait(500); 
	}	
}

void TCPRECV(void)
{
	int i;
	static u32 waittime = 0;

	DEBUGPRINT("g_t485Buff.RxCount [%d].\r\n", g_t485Buff.RxCount); 
	for (i=0; i < g_t485Buff.RxCount; i++)
	{
		DEBUGPRINT("%02x ", g_t485Buff.RxBuf[i]);
	}
	DEBUGPRINT("\r\n");

	if ( g_t485Buff.RxCount != 0 )
	{
		RespMsgPars( g_t485Buff.RxBuf, g_t485Buff.RxCount );
		clear485rxbuf( g_t485Buff.RxCount );
	}
	
}

const  uint8_t *findByte( const uint8_t *data, size_t length, uint8_t target1, uint8_t target2 ) { 
    size_t i ;

	for ( i = 0; i < length-1; ++i) {
        if ( (data[i] == target1) && (data[i+1] == target2) ) {
            return &data[i];
        }
    }

	return NULL;
}

int find_data_in_buffer(const u8 *buffer, size_t buffer_size, const u8 *data_to_find, size_t data_size) {
    size_t i ;

	if (data_size > buffer_size) {
        // ���Ҫ���ҵ����ݱȻ��������󣬿϶��Ҳ���
        return -1;
    }

    for ( i = 0; i <= buffer_size - data_size; i++ ) {
        if ( memcmp(buffer + i, data_to_find, data_size) == 0 ) {
            // ����ҵ�ƥ������ݣ��������ڻ������е���ʼλ��
            return (int)i;
        }
    }

    // ��������껺������û���ҵ����ݣ�����-1
    return -1;
}

uint8_t RespMsgPars(const uint8_t *p_recv, size_t length) 
{
	char *p_ret = NULL ;
	const uint8_t *p_cmd = NULL ;
	uint16_t lenH = 0 , lenL = 0 , i  ;
	uint8_t *p_cpy = NULL ;	
	u8 *p_tran = NULL;
	size_t processLength = 0 ;
	u8 buf[18] = {0} ;
	int coordinates = 0 ;

	DEBUGPRINT(" ______ Enter RespMsgPars : [%d]\r\n", length );

	if ( NULL != strstr( (char *)p_recv, pSerSockError ) )
	{
	tsk_lock();
		DEBUGPRINT("recv : error:is not a valid hex string \r\n"); 
		// tcpSta = 1; 
	tsk_unlock();
	} 

	if ( NULL != strstr( (char *)p_recv, pLinkTran ) )
	{
	tsk_lock();
		DEBUGPRINT("recv : +TCPTRANS: OK \r\n"); 
		charginfo.tcpstatus = 1; 
	tsk_unlock();
	} 
	else if ( NULL != strstr( (char *)p_recv, "OK" ) ) 
	{
		DEBUGPRINT("recv : OK \r\n");
	tsk_lock();
		charginfo.semInfo |= 0x01;
	tsk_unlock();	
	}
	
	if ( NULL != strstr( (char *)p_recv, "+IPSTATUS: CONNECT" ) )
	{
		DEBUGPRINT("recv : +IPSTATUS: CONNECT \r\n");
	tsk_lock();
		charginfo.semInfo |= 0x02;
	tsk_unlock();	
	}
	
	if ( NULL != strstr( (char *)p_recv, pGPRSDisconnect ) )
	{
		DEBUGPRINT("recv : +GPRS DISCONNECTION \r\n");
	tsk_lock();
		charginfo.semInfo |= 0x04;
	tsk_unlock();	
	}

	if ( (NULL != strstr( (char *)p_recv, pLinkClose ) && length == 26 ) 
			|| (NULL != strstr( (char *)p_recv, pLinkDisconnect ) ) ) 
	{ 
	tsk_lock(); 
		DEBUGPRINT("recv : pLinkDisconnect or pLinkClose \r\n") ; 
		charginfo.tcpstatus = 0; 
		charginfo.loginRet = 0; 
	tsk_unlock(); 
	} 

	buf[0] = targ1;
	buf[1] = targ2;

	if ( sizeof(SID) < sizeof(buf) -2 )
		memcpy( &buf[2] , SID , sizeof(SID) );

	do 
	{
		// p_cmd = findByte( p_recv, length,  targ1, targ2 );
		coordinates = find_data_in_buffer( p_recv + processLength, length - processLength, buf, sizeof(SID) + 2 ) ; 
		if ( coordinates == -1 ) 
		{
			// DEBUGPRINT(" ______ find_data_in_buffer no find !!! \r\n" ); 
			return 0; 
		}
		p_cmd = p_recv + processLength + coordinates; 

		// DEBUGPRINT(" ______ Enter RespMsgPars _____ p_cmd : %02x  coordinates : %d  processLength : %d \r\n", *p_cmd, coordinates, processLength ); 

		if ( (p_recv + length) - p_cmd <= 27 ) 
		{
			// DEBUGPRINT("p_recv+length <= p_cmd+27 : %d %02x %02x\r\n", (p_recv + length)-(p_cmd+27), p_cmd[25], p_cmd[26] );
			return 0 ;
		}

		lenH = p_cmd[25] << 8 ;
		lenL = p_cmd[26] ;

		DEBUGPRINT("lenH | lenL : %04x \r\n", lenH | lenL);

		if ( ( lenH | lenL ) == 0x0001 
			|| ( lenH | lenL ) == 0x0003 
			|| ( lenH | lenL ) == 0x0121
			|| ( lenH | lenL ) == 0x0151
			|| ( lenH | lenL ) == 0x0123
			) 
		{
			// Refresh each time a heartbeat message is received
			HeartbeatMonitoringTime = sysTickGetTick() ;
		tsk_lock();	
			tcpSta = 0 ;
			charginfo.loginRet = 1 ;
			charginfo.tcpstatus = 1 ;
		tsk_unlock();
		}

		switch ( lenH | lenL )
		{
			case 0x0001: // login succes
				DEBUGPRINT("login succes 0x0001 : %02x \r\n", p_cmd[30]); 
			break;
			
			case 0x0121: // resp charg ������
			tsk_lock();
				if ( charginfo.gunStatus == 0 ) 
				{
					DEBUGPRINT("resp charg 0x0121 \r\n");
					charginfo.gunStatus = 4 ;
					// charginfo.PregunStatus = 4 ; 
					p_cpy = (uint8_t *)p_cmd ;
					
					for ( i = 0; i < 32; i++ ) 
					{
						charginfo.business_serial_number[i] = p_cpy[29+i] ; 	
					} 

					for ( i = 0; i < 32; i++ )  
					{  
						charginfo.user_account[i] = p_cpy[29+32+i] ; 	 
					} 

					charginfo.transaction_mode = p_cpy[29+32+32+4] ; 
					
					if ( p_cpy[29+32+32+4] == 0x40 ) 
					{ 
						charginfo.transaction_mode = 0x43 ;  
					} 
					
					DEBUGPRINT("______charginfo.transaction_mode : %02x \r\n", charginfo.transaction_mode ) ; 
				}
				record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
				record_charging_station_operational_data( (u8*)&charginfo.business_serial_number, (u16)offsetof(ChargInfo, business_serial_number), sizeof(charginfo.business_serial_number) ) ; 
				record_charging_station_operational_data( (u8*)&charginfo.user_account, (u16)offsetof(ChargInfo, user_account), sizeof(charginfo.user_account) ) ; 
				record_charging_station_operational_data( (u8*)&charginfo.transaction_mode, (u16)offsetof(ChargInfo, transaction_mode), sizeof(charginfo.transaction_mode) ) ; 
				
				SelectCorrespondingPhase( charginfo.transaction_mode ) ; 
				 
			tsk_unlock();
			break; 
 
			case 0x0151: // Confirmation of bills  
				DEBUGPRINT("Confirmation of bills 0x0151 : %02x \r\n", p_cmd[29]) ;   
			tsk_lock(); 
				charginfo.sendbillsucces = 1 ; 
				record_charging_station_operational_data( (u8*)&charginfo.sendbillsucces, (u16)offsetof(ChargInfo, sendbillsucces), sizeof(charginfo.sendbillsucces) ) ;  
			tsk_unlock(); 
			break;
			
			case 0x0123: // stop Charg 
			tsk_lock(); 
				//if ( charginfo.gunStatus == 2 || charginfo.gunStatus == 4 || charginfo.gunStatus ) 
				{
					DEBUGPRINT("stop Charg 0x0123 \r\n");
					
					charginfo.transaction_mode = 0 ;
					charginfo.stopcharg = 0x01 ; 
					charginfo.gunStatus = 3 ;  
					
					record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.stopcharg, (u16)offsetof(ChargInfo, stopcharg), sizeof(charginfo.stopcharg) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.transaction_mode, (u16)offsetof(ChargInfo, transaction_mode), sizeof(charginfo.transaction_mode) ) ; 

					Ctrl_LED_light( ONGREEN );

					relayPwrOff();
				}
			tsk_unlock();
			break;

			case 0x0023:
				DEBUGPRINT(" 0x0023 \r\n" ) ; 
				p_tran = (u8 *)&p_cmd[29] ;
				
			tsk_lock();
				analyzing_time_of_use_rates( p_tran ) ;
				if ( charginfo.rateResrpFlag == 0 ) {
					charginfo.rateResrpFlag	= 1 ;
					//record_charging_station_operational_data( (u8*)&charginfo.rateResrpFlag, (u16)offsetof(ChargInfo, rateResrpFlag), sizeof(charginfo.rateResrpFlag) ) ; 
				}
			tsk_unlock();
			break;

			case 0x0003: 
				DEBUGPRINT(" 0x0003 \r\n" ) ; 
				break;


			default:
			break;
		}

		lenH = p_cmd[27] << 8 ;
		lenL = p_cmd[28] ;
		
		if ( p_cmd[28 + (lenH | lenL) + 2 + 1] == 0x16 )
		{
			processLength = processLength + coordinates + 28 + (lenH | lenL) + 2 + 1 ;    
		}
		else 
		{
			processLength = processLength + coordinates + 26 ;
		}

		//  DEBUGPRINT(" ______ processLength : %d \r\n",  processLength ); 

	} while ( length > processLength + sizeof(SID) + 2 );

	return 1;
}

int analyzing_time_of_use_rates( u8 *pdata )
{
	// float peak_price = 1.5f;    // 尖时段电价
    // float high_price = 1.2f;    // 峰时段电价
    // float normal_price = 0.8f;  // 平时段电价
    // float low_price = 0.3f;     // 谷时段电价

	// float peak_service_price = 1.5f;    // 尖时段电价
    // float high_service_price = 1.2f;    // 峰时段电价
    // float normal_service_price = 0.8f;  // 平时段电价
    // float low_service_price = 0.3f;     // 谷时段电价

	u32 tmp[8];
	u8 i , start_idx;

	u8 *ptr = pdata;

	//DEBUGPRINT("%s ",  __func__); 
	for (i = 0; i < 8; i++) 
	{
        // 计算当前数据在数组中的起始索引（每个数据占4字节）
        start_idx = i * 4;
        // 从起始索引开始，取4字节解析为大端32位数据
        tmp[i] = F_BIG_PDW( &ptr[start_idx] );

		//DEBUGPRINT("[%d] ",  __func__, __LINE__, tmp[i] ); 
    }
	//DEBUGPRINT("\r\n");

	//后面连续48个字节的尖峰平谷属性 从 前面连续32个字节的单价费用空间结束起始
	ptr = pdata + 32 ; 

	 // 初始化48个时间段（每半小时一个）
    for ( i = 0; i < 48; i++ ) 
    {
        periods[i].start_hour = i / 2;
        periods[i].start_minute = (i % 2) * 30;
        // 设置时段类型
        if ( ptr[i] == PEAK ) {  

			periods[i].type = PEAK;
            periods[i].price = (float)(tmp[PEAK] * 0.0001f) ;
            periods[i].service_unit_price = (float)(tmp[4 + PEAK] * 0.0001f) ; 

        } else if ( ptr[i] == HIGH ) {  

			periods[i].type = HIGH;
            periods[i].price = (float)(tmp[HIGH] * 0.0001f) ;
            periods[i].service_unit_price = (float)(tmp[4 + HIGH] * 0.0001f) ;

        } else if ( ptr[i] == NORMAL ) {  

            periods[i].type = NORMAL;
            periods[i].price = (float)(tmp[NORMAL] * 0.0001f) ;
            periods[i].service_unit_price = (float)(tmp[4 + NORMAL] * 0.0001f) ;

        } else if ( ptr[i] == LOW ) {  

            periods[i].type = LOW;
            periods[i].price = (float)(tmp[LOW] * 0.0001f) ;
            periods[i].service_unit_price = (float)(tmp[4 + LOW] * 0.0001f) ;

        } else {

			DEBUGPRINT(" _%s_%d_ : Error !!! \r\n",  __func__, __LINE__ ); 
			return 0;
		}
    }
    
	return 1;
}

/*
*********************************************************************************************************
*	�� �� ��: PublishHandle
*	����˵��: �����յ���Publish���ģ�����һ����������ָ��
*	��    �Σ���
*	�� �� ֵ: -1-�յ������ݳ�����MQTT���ĳ��Ȳ���
			  -2-�յ����ݵĸ�ʽ����
			  0-��������ָ��ɹ�
			  1-����Publish����ʧ��
*********************************************************************************************************
*/
int PublishHandle(void)
{
	int len=0;//,rc=0;
	char *tmp=NULL;
	u8 ret=0;//by cph 0930
	cJSON *root=NULL;///by cph 0930
  	if(ATCONNECT==1)
	{	
		//DEBUGPRINT("Rev publish data from YUN.:%s \r\n",confiBufCCM);			
		tmp=strstr(confiBufCCM,"+MQTTSUB");
		tmp=strstr(tmp,",")+1;
		tmp=strstr(tmp,",")+1;
		len=atoi(tmp);
		memcpy(pubLoadCCM,strstr(tmp,",")+1,len); 
		//DEBUGPRINT("%s\r\n",pubLoadCCM);///by cph  0730...
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		deZipLen =MAX_CONFIG_LEN;
		
		//tsk_lock();///by cph  0730...
		ret = uncompress((Bytef *)confiBufCCM,&deZipLen,(Bytef *)(pubLoadCCM), len);
		if(ret!=0)
		printf("****unCompress fail,ret[%d]deZipLen[%d]****\r\n",ret,deZipLen);
		DEBUGPRINT("%s\r\n",confiBufCCM);
		root=cJSON_Parse(confiBufCCM);///by cph 0930
		if(root==NULL)
		printf("**** ConfiBufCCM CJSON error.***\r\n");
		if((ret == 0)&&(root!=NULL))
		{
			cJSON_Delete(root);///by cph 0930
			if(EletricSoeParseHandle((char *)confiBufCCM)==0)
			{		
				;
			}
		}
		//tsk_unlock();

		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		memset(pubLoadCCM,0,MQTT_PUBLOAD_LEN);

		Reset4GCOMData();
		//g_CountTime=0;
		configBufCount=0;
		return 0;		
		
	}
	else
	{
		return 0;		
		//	////by cph 0729//		
   }

}


void ReplySucceed(void)
{

	cJSON *root;
	char	*ReplyBuf=NULL;  
	char topic[50]={0};
	
	sprintf(topic,"eems/td/response/%s",SID);
	
	root = cJSON_CreateObject();
	cJSON_AddStringToObject(root,"request_id",RequestId);
	cJSON_AddNumberToObject(root,"status_code",200);
	cJSON_AddStringToObject(root,"message","ok");
	ReplyBuf=cJSON_Print(root);
	//����
	memset(soeAckCCM,0,MQTT_PUBLOAD_LEN);
	memcpy(soeAckCCM,ReplyBuf,strlen(ReplyBuf));
	printf("%s\r\n",ReplyBuf);
	if(ATCONNECT==1)
		zlibCompressSoeAT((char *)soeAckCCM,topic);
	else
		;//by cph 0729
		//zlibCompressSoe((char *)soeAckCCM,topic);
	
	cJSON_Delete(root);
	free(ReplyBuf);

}

/*
*********************************************************************************************************
*	�� �� ��: ReplyConfigFail()
*	����˵��: �ظ����ĸ�ʽ����
*	��    �Σ�*field�������λ�á�
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void ReplyConfigFail(char* message,int errorCode)
{
	
	cJSON *root;
	char	*ReplyBuf=NULL; 
	char topic[50]={0};
	
	sprintf(topic,"eems/td/response/%s",SID);
	
	root = cJSON_CreateObject();
	cJSON_AddStringToObject(root,"request_id",RequestId);
	cJSON_AddNumberToObject(root,"status_code",errorCode);
	cJSON_AddStringToObject(root,"message",message);
	ReplyBuf=cJSON_Print(root);
	//����
	memset(soeAckCCM,0,MQTT_PUBLOAD_LEN);
	memcpy(soeAckCCM,ReplyBuf,strlen(ReplyBuf));
	printf("--------the ack message is %s---------\r\n",ReplyBuf);
	if(ATCONNECT==1)
		zlibCompressSoeAT((char *)soeAckCCM,topic);
	else
		;///by cph 0729
		//zlibCompressSoe((char *)soeAckCCM,topic);
	
	cJSON_Delete(root);
	free(ReplyBuf);

}
/*
*********************************************************************************************************
*	�� �� ��: EletricSoeParseHandle()
*	����˵��: �ƶ�SOE����ָ���������
*	��    �Σ���
*	�� �� ֵ: 0 = �����ɹ���-1 = ����ʧ��
*********************************************************************************************************
*/
int EletricSoeParseHandle(char *data)
{
	cJSON *root;
	cJSON *item;
	cJSON *Part;
	char revmctd[15]={0};
	char errorMessage[100]={0};	///by cph 0520
	strcat(Path_SID,SID);
	root=cJSON_Parse(data);

	if(root==NULL)
	{
		//cJSON_Delete(root);//hzl 8.12
		DEBUGPRINT("cJSON_Parse failInParse!\r\n");
		sprintf(errorMessage,"%s","cJSON_Parse failInParse!");
		ReplyConfigFail(&errorMessage[0],500);
		return -1;
	}
	item=cJSON_GetObjectItem(root,"request_id");
	if(item==NULL)
	{
		cJSON_Delete(root);
		DEBUGPRINT("cJSON_Parse fail no req id!\r\n");
		sprintf(errorMessage,"%s","cJSON_Parse failInParse,no request_id!");
		ReplyConfigFail(&errorMessage[0],500);
		return -1;
	}
	else
	{
		memcpy(RequestId,item->valuestring,strlen(item->valuestring)+1);
	}
	
	item=cJSON_GetObjectItem(root,"sid");
	if(item==NULL)
	{
		cJSON_Delete(root);
		DEBUGPRINT("cJSON_Parse fail!No Sid!\r\n");
		sprintf(errorMessage,"%s","cJSON_Parse failInParse,no sid!");
		ReplyConfigFail(&errorMessage[0],500);
		return -1;
	}
	else
	{
		memcpy(revmctd,item->valuestring,SIDLEN);
		if(strncmp(SID,revmctd,SIDLEN)!=0)//������Ҫ�ú궨��
		{
			DEBUGPRINT("sid is not right,sid:%s\r\n",revmctd);
			cJSON_Delete(root);
			return -1;
		}
	}
	item=cJSON_GetObjectItem(root,"time");
	
	if(item==NULL)
	{
		cJSON_Delete(root);
		DEBUGPRINT("cJSON_Parse failInTime!\r\n");
		sprintf(errorMessage,"%s","cJSON_Parse failInParse,no time!");
		ReplyConfigFail(&errorMessage[0],500);
		return -1;
	}

	item=cJSON_GetObjectItem(root,"method");
	if(item!=NULL)
	{
		if(strcmp(item->valuestring,"config")==0)////by zl 0716
		{
			if(GetConfigData(data)==0)
			{
				cJSON_Delete(root);
				return 0;//��SOE������ �ظ�0
			}
			else
			{
				cJSON_Delete(root);
				return -1;
			}
		}
		else if(strcmp(item->valuestring,"command")==0)////by zl 0716
		{
			if(GetCommandData(data)==0)
			{
				cJSON_Delete(root);
				return 0;//��SOE��command �ظ�0
			}
			else
			{
				cJSON_Delete(root);
				return -1;
			}
		}
		else if(strcmp(item->valuestring,"get-status")==0)////by zl 0716
		{
			ReturnStatus();
			cJSON_Delete(root);
			return 0;
		}		
		else if(strcmp(item->valuestring,"get-config")==0)////by zl 0716
		{			
			Part=cJSON_GetObjectItem(root,"key");
			if(strstr(Part->valuestring,"soe"))
				ReturnConfigPart(SOECONFIG);
			else if(strstr(Part->valuestring,"scope"))
				ReturnConfigPart(SCOPECONFIG);		
			else if(strstr(Part->valuestring,"electric_ic"))
				ReturnConfigPart(ICPARAMS);
			else if(strstr(Part->valuestring,"adio"))////by zl 0716
				ReturnConfigPart(SWITCHCONFIG);			
			else if(strstr(Part->valuestring,"hardware"))
				ReturnConfigPart(HARDWARECONFIG);
			else if(strstr(Part->valuestring,"appliance"))
				ReturnConfigPart(APPLIANCE);
			else if(strstr(Part->valuestring,"electric"))////by zl 0716
				ReturnConfigPart(ELECTRIC);		
			else if(strstr(Part->valuestring,"ratio_ids"))////by zl 0716
				ReturnConfigPart(RATIO_IDS);				
			else if(strstr(Part->valuestring,"mqtt_ip_port"))
				ReturnConfigPart(MQTTPORT);	
			else if(strstr(Part->valuestring,"rs485"))
				ReturnConfigPart(RS485);				
			else if(strstr(Part->valuestring,"data_key"))////by zl 0716
				ReturnConfigPart(DATAKEY);
			else
			{
				sprintf(errorMessage,"%s","Error Has no key");
				ReplyConfigFail(&errorMessage[0],500);
				cJSON_Delete(root);
				return -1;	
			}
			cJSON_Delete(root);
			return 0;
		}
		else////by cph 0811
		{
			sprintf(errorMessage,"%s","Error Has no method");//08.18
			ReplyConfigFail(&errorMessage[0],500);			
			cJSON_Delete(root);
			return 0;
		}
	}
	else
	{
			sprintf(errorMessage,"%s","cJSON_Parse failInParse,no method!");
			ReplyConfigFail(&errorMessage[0],500);	
			cJSON_Delete(root);////by zl 0716
			return -1;		
	}


}

/*
*********************************************************************************************************
*	�� �� ��: GetConfigData()
*	����˵��: �ƶ�SOE����ָ���������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/

int GetConfigData(char *data)
{
	cJSON *root;
	cJSON *item;
	cJSON *SecondItem;
	cJSON	*ThirdItem;
	cJSON *FourthItem;
	cJSON *FifthItem;
	cJSON *InsideItem;
	cJSON *ArrItem;	////by zl 0716
  u8 trytime=0;
	u8 Device_Number=0;////by zl 0716
	u8 i=0;	
	int ret=0;
	u8 ret1=1;
	u8 ret2=1;
	u8 ret3=1;
	char errorMessage[50]={0};
	root=cJSON_Parse(data);
	item=cJSON_GetObjectItem(root,"data");
	if(item==NULL)
	{
		cJSON_Delete(root);
		DEBUGPRINT("cJSON_Parse fail Inside config item=NULL!\r\n");
		{
			sprintf(errorMessage,"%s","cJSON_Parse fail! no root");
			ReplyConfigFail(&errorMessage[0],500);
		}
		return -1;
	}
	else
	{
		//SOE�¼�������
		if((SecondItem=cJSON_GetObjectItem(item,"soe"))!=NULL)
		{
			ret1=0;
			
			ThirdItem=cJSON_GetObjectItem(SecondItem,"adio");// hzl 8.3
			if(ThirdItem!=NULL)
			{
				 FourthItem=cJSON_GetObjectItem(ThirdItem,"temp1");
				 if(FourthItem!=NULL)
				 {
						ret1=UpdateTemp(FourthItem,TEMP1STARTADDR);
				 }
				 FourthItem=cJSON_GetObjectItem(ThirdItem,"temp2");
				 if(FourthItem!=NULL)
				 {
						ret1=UpdateTemp(FourthItem,TEMP2STARTADDR);
				 }
				 FourthItem=cJSON_GetObjectItem(ThirdItem,"temp3");
				 if(FourthItem!=NULL)
				 {
						ret1=UpdateTemp(FourthItem,TEMP3STARTADDR);
				 }
				 FourthItem=cJSON_GetObjectItem(ThirdItem,"temp4");
				 if(FourthItem!=NULL)
				 {
						ret1=UpdateTemp(FourthItem,TEMP4STARTADDR);
				 }
				 FourthItem=cJSON_GetObjectItem(ThirdItem,"overResidualCurrent");
				 if(FourthItem!=NULL)
				 {
						ret1=UpdateAdio(FourthItem,LEAKCURRENTADDR);
		
						//hzl 9.9
						if((FifthItem=cJSON_GetObjectItem(FourthItem,"overRCnumberTHR"))!=NULL)
						{
							overRCnumberTHR=FifthItem->valuedouble;
							writeE2promData(OVER_LC_ADDR,&overRCnumberTHR,4);
							DEBUGPRINT("FifthItem->valuedouble=%f\r\n",FifthItem->valuedouble);
							DEBUGPRINT("overRCnumberTHR=%f\r\n",overRCnumberTHR);
						}							
				 }			 
			}			
			
			ThirdItem=cJSON_GetObjectItem(SecondItem,"electric");
			if(ThirdItem!=NULL)
			{///by zl 0623
				FourthItem=cJSON_GetObjectItem(ThirdItem,SID);
				if(FourthItem!=NULL)
				{
					//��ѹ�澯��ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"overU");
					if(FifthItem!=NULL)
					{				
						ret1=UpdateElectric(FifthItem,OVERUSTARTADDR);//���µ��������ú���	
					}
					//�����澯��ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"overI");
					if(FifthItem!=NULL)
					{		
						ret1=UpdateElectric(FifthItem,OVERIATHRDADDR);	//���µ���������
					}
					//Ƿѹ�澯��ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"underU");
					if(FifthItem!=NULL)
					{					
						ret1=UpdateElectric(FifthItem,UNDERUSTARTADDR);	//���µ���������		
					}
					//��ƽ���ѹ�澯��ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"unbalanceU");
					if(FifthItem!=NULL)
					{						
						ret1=UpdateElectric(FifthItem,UNBALANCEUSTARTADDR);//���µ���������	
					}
					//��ƽ������澯��ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"unbalanceI");
					if(FifthItem!=NULL)
					{		
						ret1=UpdateElectric(FifthItem,UNBALANCEISTARTADDR);//���µ���������	
					}
					//���๦��������ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"underPhasePF");
					if(FifthItem!=NULL)
					{		
						ret1=UpdateElectric(FifthItem,UNDERPFSTARTADDR);//���µ���������			
					}
					//���๦��������ֵ
					FifthItem=cJSON_GetObjectItem(FourthItem,"underTotalPF");
					if(FifthItem!=NULL)
					{		
						ret1=UpdateElectric(FifthItem,UNDERPFTTSTARTADDR);//���µ���������		
					}

					FifthItem=cJSON_GetObjectItem(FourthItem,"overPR");
					if(FifthItem!=NULL)
				  {
						ret1=UpdateAdio(FifthItem,LOADRATEADDR);//���µ���������
				  }
					FifthItem=cJSON_GetObjectItem(FourthItem,"overTHDU");
					if(FifthItem!=NULL)
				  {
						ret1=UpdateAdio(FifthItem,THDUATHRDADDR);//���µ���������
				  }
					FifthItem=cJSON_GetObjectItem(FourthItem,"overTHDI");
				 if(FifthItem!=NULL)
				  {
						ret1=UpdateAdio(FifthItem,THDIADDR);//���µ���������
				  }					
				}
				else
				{
					FourthItem=cJSON_GetObjectItem(ThirdItem,"A");
					if(FourthItem!=NULL)
					{
						FifthItem=cJSON_GetObjectItem(FourthItem,"overI");
						if(FifthItem!=NULL)
						{
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*OVERIATHRDADDR=InsideItem->valuedouble;
								ret1=1;
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"duration"))!=NULL)
							{
								*OVERIADURAADDR=InsideItem->valuedouble;
								ret1=1;
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*OVERIAENABLEADDR=InsideItem->valuedouble;
								ret1=1;
							}
						}
						FifthItem=cJSON_GetObjectItem(FourthItem,"overTHDU");
						if(FifthItem!=NULL)
						{
							
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*THDUATHRDADDR=InsideItem->valuedouble;
								ret1=1;	
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*THDUAENABLEADDR=InsideItem->valuedouble;		
								ret1=1;	
							}
						}	
					}
					FourthItem=cJSON_GetObjectItem(ThirdItem,"B");
					if(FourthItem!=NULL)
					{
						FifthItem=cJSON_GetObjectItem(FourthItem,"overI");
						if(FifthItem!=NULL)
						{
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*OVERIBTHRDADDR=InsideItem->valuedouble;
								ret1=1;		
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"duration"))!=NULL)
							{
								*OVERIBDURAADDR=InsideItem->valuedouble;
								ret1=1;
							}						
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*OVERIBENABLEADDR=InsideItem->valuedouble;
								ret1=1;							
							}							
						}
						FifthItem=cJSON_GetObjectItem(FourthItem,"overTHDU");
						if(FifthItem!=NULL)
						{
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*THDUBTHRDADDR=InsideItem->valuedouble;
								ret1=1;		
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*THDUBENABLEADDR=InsideItem->valuedouble;	
								ret1=1;								
							}							
						}	
					}			
					FourthItem=cJSON_GetObjectItem(ThirdItem,"C");
					if(FourthItem!=NULL)
					{
						FifthItem=cJSON_GetObjectItem(FourthItem,"overI");
						if(FifthItem!=NULL)
						{
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*OVERICTHRDADDR=InsideItem->valuedouble;
								ret1=1;	
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"duration"))!=NULL)
							{
								*OVERICDURAADDR=InsideItem->valuedouble;
								ret1=1;
							}						
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*OVERICENABLEADDR=InsideItem->valuedouble;
								ret1=1;	
							}							
						}
						FifthItem=cJSON_GetObjectItem(FourthItem,"overTHDU");
						if(FifthItem!=NULL)
						{
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"threshold"))!=NULL)
							{
								*THDUCTHRDADDR=InsideItem->valuedouble;
								ret1=1;	
							}
							if((InsideItem=cJSON_GetObjectItem(FifthItem,"enable"))!=NULL)
							{
								*THDUCENABLEADDR=InsideItem->valuedouble;	
								ret1=1;
							}							
						}	
					}
				}				
			}
			
		//�ѽṹ��д��eeprom	
		if((ret1!=1)||(writeE2promData(SOECONFIG_ADDR,&EventThreshold,sizeof(EventThreshold))!=1))
		{
			sprintf(errorMessage,"%s","SOE Config Err");
			ReplyConfigFail(&errorMessage[0],500);				
		}
		else
			ReplySucceed();

	}
	
	if((SecondItem=cJSON_GetObjectItem(item,"ratio_ids"))!=NULL)////by zl 0716
	{
		ThirdItem=cJSON_GetObjectItem(SecondItem,"point_ids");////by zl 0716
		if(ThirdItem!=NULL)
		{
			Device_Number=cJSON_GetArraySize(ThirdItem);
			if(Device_Number==0)// hzl 9.2
			{
				*POINTIDADDR=0;
				*(POINTIDADDR+1)=0;
				*(POINTIDADDR+2)=0;
				*MONITORIDADDR=0;
				*(MONITORIDADDR+1)=0;
				*(MONITORIDADDR+2)=0;
				*COMPANYIDADDR=0;
			}
			else
			{
				ret3=0;
				for(i=0;i<Device_Number;i++)
				{
					ArrItem=cJSON_GetArrayItem(ThirdItem,i);
					if((FourthItem=cJSON_GetObjectItem(ArrItem,"sid"))!=NULL)// hzl 9.1
					{
						if(strstr(SID,FourthItem->valuestring)!=NULL)////by zl 0716
						{
							if((FifthItem=cJSON_GetObjectItem(ArrItem,"meter_sn"))!=NULL)
							{
								if((strstr(FifthItem->valuestring,SID))!=NULL)
								{
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"pid"))!=NULL)
									{
										*POINTIDADDR=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"mtid"))!=NULL)
									{
										*MONITORIDADDR=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"cid"))!=NULL)
									{
										*COMPANYIDADDR=FifthItem->valueint;		
										ret3=1;
									}											
								}
								else if((strstr(FifthItem->valuestring,"A"))!=NULL)
								{
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"pid"))!=NULL)
									{
										*POINTIDADDR=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"mtid"))!=NULL)
									{
										*MONITORIDADDR=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"cid"))!=NULL)
									{
										*COMPANYIDADDR=FifthItem->valueint;	
										ret3=1;
									}
								}
								else if((strstr(FifthItem->valuestring,"B"))!=NULL)
								{
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"pid"))!=NULL)
									{
										*(POINTIDADDR+1)=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"mtid"))!=NULL)
									{
										*(MONITORIDADDR+1)=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"cid"))!=NULL)
									{
										*COMPANYIDADDR=FifthItem->valueint;	
										ret3=1;
									}
								}
								else if((strstr(FifthItem->valuestring,"C"))!=NULL)
								{
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"pid"))!=NULL)
									{
										*(POINTIDADDR+2)=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"mtid"))!=NULL)
									{
										*(MONITORIDADDR+2)=FifthItem->valueint;
										ret3=1;
									}
									if((FifthItem=cJSON_GetObjectItem(ArrItem,"cid"))!=NULL)
									{
										*COMPANYIDADDR=FifthItem->valueint;	
										ret3=1;
									}
								}									
							}
						}
					}
				}
			}
		}
		ThirdItem=cJSON_GetObjectItem(SecondItem,"location_ids");
		if(ThirdItem!=NULL)
		{		
			Device_Number=cJSON_GetArraySize(ThirdItem);
			if(Device_Number==0)// hzl 9.2
			{
				*T1LOCATIONADDR=0;
				*T2LOCATIONADDR=0;
				*T3LOCATIONADDR=0;
				*T4LOCATIONADDR=0;
				*RC1LOCATIONIDADDR=0;
				*SW1LOCATIONIDADDR=0;
				*SW2LOCATIONIDADDR=0;
				
			}
			else
			{
				ret3=0;// hzl 11.12
				for(i=0;i<Device_Number;i++)
				{
					ArrItem=cJSON_GetArrayItem(ThirdItem,i);
					if((FourthItem=cJSON_GetObjectItem(ArrItem,"sid"))!=NULL)
					{
						if(strstr(SID,FourthItem->valuestring)!=NULL)
						{
							if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"temp1")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*T1LOCATIONADDR=FourthItem->valueint;
									ret3=1;
								}
							}
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"temp2")!=NULL))// hzl 9.1
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*T2LOCATIONADDR=FourthItem->valueint;
									ret3=1;
								}
							}
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"temp3")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*T3LOCATIONADDR=FourthItem->valueint;		
									ret3=1;
								}
							}								
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"temp4")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*T4LOCATIONADDR=FourthItem->valueint;
									ret3=1;
								}
							}
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"residual_current")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*RC1LOCATIONIDADDR=FourthItem->valueint;
									ret3=1;
								}
							}
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"switch1")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*SW1LOCATIONIDADDR=FourthItem->valueint;
									ret3=1;
								}
							}
							else if(((FourthItem=cJSON_GetObjectItem(ArrItem,"field"))!=NULL)&&(strstr(FourthItem->valuestring,"switch2")!=NULL))
							{
								if((FourthItem=cJSON_GetObjectItem(ArrItem,"lid"))!=NULL)
								{
									*SW2LOCATIONIDADDR=FourthItem->valueint;
									ret3=1;
								}
							}		
							if((FourthItem=cJSON_GetObjectItem(ArrItem,"mtid"))!=NULL)
							{
								*MONITORIDADDR=FourthItem->valueint;	
								ret3=1;
							}
							if((FourthItem=cJSON_GetObjectItem(ArrItem,"cid"))!=NULL)
							{
								*COMPANYIDADDR=FourthItem->valueint;	
								ret3=1;
							}
						}
					}
				}
			}
		}				
		
		ThirdItem=cJSON_GetObjectItem(SecondItem,"ratio");
		if(ThirdItem!=NULL)// todo 
		{
			ret2=0;// hzl 8.16
			FourthItem=cJSON_GetObjectItem(ThirdItem,SID); //todo,ʹ��meter_sn��Ϊkey
			if(FourthItem!=NULL)////by zl 0716
			{
				ret2=1;
				/*��ȡCT���*/
				//todo,���浽ȫ�ֱ��������ұ��浽eeprom��
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"ctr"))!=NULL)
					*CTRAADDR=FifthItem->valuedouble;	//���²���
				else
					*CTRAADDR=1;
			/*��ȡPT���*/	
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"ptr"))!=NULL)		
					*PTRAADDR=FifthItem->valuedouble;  //���²���	
				else
					*PTRAADDR=1;
				/*��ȡ��ѹ������*/
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"vc"))!=NULL)	
					*VCAADDR=FifthItem->valuedouble;	  //���²���
				else
					*VCAADDR=0;
				/*��ȡTC*/
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"tc"))!=NULL)	
					*TCAADDR=FifthItem->valuedouble;   //���²���
				else
					*TCAADDR=0;
				/*��ȡRV*/
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"rv"))!=NULL)		
					*RVAADDR=FifthItem->valuedouble;//���²���
				else
					*RVAADDR=220;
				/*��ȡIMAX*/
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"imax"))!=NULL)		
					*IMAXAADDR=FifthItem->valuedouble;//���²���
				else
					*IMAXAADDR=0;
				/*��ȡ��׼Ƶ��*/
				if((FifthItem=cJSON_GetObjectItem(FourthItem,"nom_freq"))!=NULL)	
					*NOMFREQADDR=FifthItem->valuedouble;//���²���
				else
					*NOMFREQADDR=50;	
			}
			else
			{
				FourthItem=cJSON_GetObjectItem(ThirdItem,"A"); //todo,ʹ��meter_sn��Ϊkey
				if(FourthItem!=NULL)
				{
					ret2=1;
					/*��ȡCT���*/
					//todo,���浽ȫ�ֱ��������ұ��浽eeprom��
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ctr"))!=NULL)
						*CTRAADDR=FifthItem->valuedouble;	//���²���
					else
						*CTRAADDR=1;
				/*��ȡPT���*/	
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ptr"))!=NULL)		
						*PTRAADDR=FifthItem->valuedouble;  //���²���
					else
						*PTRAADDR=1;
					/*��ȡ��ѹ������*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"vc"))!=NULL)		
						*VCAADDR=FifthItem->valuedouble;	  //���²���
					else
						*VCAADDR=0;
					/*��ȡTC*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"tc"))!=NULL)		
						*TCAADDR=FifthItem->valuedouble;   //���²���
					else
						*TCAADDR=0;
					/*��ȡRV*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"rv"))!=NULL)	
						*RVAADDR=FifthItem->valuedouble;//���²���
					else
						*RVAADDR=220;
					/*��ȡIMAX*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"imax"))!=NULL)		
						*IMAXAADDR=FifthItem->valuedouble;//���²���
					else
						*IMAXAADDR=0;
					/*��ȡ��׼Ƶ��*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"nom_freq"))!=NULL)	
						*NOMFREQADDR=FifthItem->valuedouble;//���²���
					else
						*NOMFREQADDR=50;	
				}			
				FourthItem=cJSON_GetObjectItem(ThirdItem,"B"); //todo,ʹ��meter_sn��Ϊkey
				if(FourthItem!=NULL)
				{
					ret2=1;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ctr"))!=NULL)
						*CTRBADDR=FifthItem->valuedouble;	//���²���
					else
						*CTRBADDR=1;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ptr"))!=NULL)	
						*PTRBADDR=FifthItem->valuedouble;  //���²���	
					else
						*PTRBADDR=1;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"vc"))!=NULL)	
						*VCBADDR=FifthItem->valuedouble;	  //���²���
					else
						*VCBADDR=0;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"tc"))!=NULL)		
						*TCBADDR=FifthItem->valuedouble;   //���²���
					else
						*TCBADDR=0;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"rv"))!=NULL)	
						*RVBADDR=FifthItem->valuedouble;//���²���
					else
						*RVBADDR=220;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"imax"))!=NULL)		
						*IMAXBADDR=FifthItem->valuedouble;//���²���
					else
						*IMAXBADDR=0;
					/*��ȡ��׼Ƶ��*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"nom_freq"))!=NULL)	
						*NOMFREQADDR=FifthItem->valuedouble;//���²���
					else
						*NOMFREQADDR=50;
				}			
				FourthItem=cJSON_GetObjectItem(ThirdItem,"C"); //todo,ʹ��meter_sn��Ϊkey
				if(FourthItem!=NULL)
				{
					ret2=1;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ctr"))!=NULL)
						*CTRCADDR=FifthItem->valuedouble;	//���²���
					else
						*CTRCADDR=1;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"ptr"))!=NULL)		
						*PTRCADDR=FifthItem->valuedouble;  //���²���
					else
						*PTRCADDR=1;	
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"vc"))!=NULL)	
						*VCCADDR=FifthItem->valuedouble;	  //���²���
					else
						*VCCADDR=0;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"tc"))!=NULL)	
						*TCCADDR=FifthItem->valuedouble;   //���²���
					else
						*TCCADDR=0;
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"rv"))!=NULL)		
						*RVCADDR=FifthItem->valuedouble;//���²���
					else
						*RVCADDR=220;	
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"imax"))!=NULL)		
						*IMAXCADDR=FifthItem->valuedouble;//���²���
					else
						*IMAXCADDR=0;
					/*��ȡ��׼Ƶ��*/
					if((FifthItem=cJSON_GetObjectItem(FourthItem,"nom_freq"))!=NULL)	
						*NOMFREQADDR=FifthItem->valuedouble;//���²���
					else
						*NOMFREQADDR=50;
				}
			}			
		}	  // hzl 8.16
	 if((writeE2promData(POINTID_ADDR,&DevicePointsID,sizeof(DevicePointsID))!=1)||(writeE2promData(PARAMS_ADDR,&ParamsStruct,sizeof(ParamsStruct))!=1)||(ret2!=1)||(ret3!=1))
	 {
		 sprintf(errorMessage,"%s","No Meter_sn or write params failed");
		 ReplyConfigFail(&errorMessage[0],500);				
	 }
	 else
		 ReplySucceed();		

  }
  // to do ����û�в���
  if((SecondItem=cJSON_GetObjectItem(item,"rs485"))!=NULL)
	{
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_PARAMS_CONFIG);//485�ӱ����������ļ�
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			sprintf(errorMessage,"%s","Write 485config Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}
	}
  if((SecondItem=cJSON_GetObjectItem(item,"scope"))!=NULL)
	{
		if((ThirdItem=cJSON_GetObjectItem(SecondItem,"en_scope"))!=NULL)
		{
			for(trytime=0;trytime<5;trytime++)
			{
				ret=WriteFileToNand(data, strlen(data),FILE_REV_ADSCOPEPARA);//485�ӱ����������ļ�
				if(ret==0)
					break;
			}
			memset(confiBufCCM,0,MAX_CONFIG_LEN);
			if(trytime>=5)
			{
				sprintf(errorMessage,"%s","Write ADSCOPE Failed!");
				ReplyConfigFail(&errorMessage[0],500);
			}
			else
			{
				ReplySucceed();
				SystemReboot();
			}
		}

	}
	if((SecondItem=cJSON_GetObjectItem(item,"adio"))!=NULL)
	{
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_DIDOCONFIG);
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			sprintf(errorMessage,"%s","Write DIDOCONFIG Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}
	}////by zl 0716
	if((SecondItem=cJSON_GetObjectItem(item,"data_key"))!=NULL)
	{
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_DATAKEY);
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			sprintf(errorMessage,"%s","Write FILE_DATAKEY Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}		
	}
	
	if((SecondItem=cJSON_GetObjectItem(item,"mqtt_ip_port"))!=NULL)
	{
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_IPPORT);
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			memcpy(Addr,DefaultAddr,sizeof(Addr));
			memcpy(Port,DefaultPort,sizeof(Port));
			sprintf(errorMessage,"%s","Write FILE_IPPORT Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}		
	}
	if((SecondItem=cJSON_GetObjectItem(item,"electric"))!=NULL)
	{
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_ELECONFIG);
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			sprintf(errorMessage,"%s","Write FILE_ELECONFIG Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}		
	}		
	if((SecondItem=cJSON_GetObjectItem(item,"appliance"))!=NULL)
	{	
		for(trytime=0;trytime<5;trytime++)
		{
			ret=WriteFileToNand(data, strlen(data),FILE_RECOGUCONFIG);//485�ӱ����������ļ�
			if(ret==0)
				break;
		}
		memset(confiBufCCM,0,MAX_CONFIG_LEN);
		if(trytime>=5)
		{
			sprintf(errorMessage,"%s","Write FILE_RECOGUCONFIG Failed!");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
		{
			ReplySucceed();
			SystemReboot();
		}
	}
		cJSON_Delete(root);	
		return 0;
 }

	
}
/*
*********************************************************************************************************
*	�� �� ��: GetCommandData()
*	����˵��: �ƶ�SOE����ָ���������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
int GetCommandData(char *data)
{
	cJSON *root;
	cJSON *item;
	cJSON *SecondItem;
	cJSON *ThirdItem;
	u8 upgradeFlag=0;
	u8 Flagtemp1=0,Flagtemp2=0;
	u8 trytime=0;
	u8 Filed=0;
//	int Current_level=0;
//	u8 HasDIDO=0;
//	u8 Version=0;
	char errorMessage[20]={0};

	char ftp_ip[20]={0};
	char ftp_file[20]={0};
	u16  ftp_port=0;////by cph 0715

	
	root=cJSON_Parse(data);
	item=cJSON_GetObjectItem(root,"data");

//	float TempDeltaS=0;
	if(item==NULL)
	{
		cJSON_Delete(root);
		DEBUGPRINT("cJSON_Parse fail Inside command item=NULL!\r\n");
		return -1;
	}
  else
  {
		SecondItem=cJSON_GetObjectItem(item,"command");
		if(SecondItem!=NULL)
		{
			if(strcmp(SecondItem->valuestring,"switch_control")==0)///by cph 0716
			{
				SecondItem=cJSON_GetObjectItem(item,"params");
				if(SecondItem!=NULL)
				{
						ThirdItem=cJSON_GetObjectItem(SecondItem,"field");
						if(ThirdItem!=NULL)
						{
							if(strcmp(ThirdItem->valuestring,"switch1")==0)
								Filed=1;
							else if(strcmp(ThirdItem->valuestring,"switch2")==0)
								Filed=2;
						}
						if(Filed==1)
						{
							ThirdItem=cJSON_GetObjectItem(SecondItem,"value");
							if(ThirdItem!=NULL)
							{
								if(strcmp(ThirdItem->valuestring,"01")==0)
								{
									if((SwitchType==1)||(SwitchType==2))
									{
										UpdataDOON();
										return 0;
									}
									else if(SwitchType==3)
									{
										UpdataDOONTwoS(1);
										return 0;
									}
								}
								else if(strcmp(ThirdItem->valuestring,"10")==0)
								{
									if((SwitchType==1)||(SwitchType==2))
									{
										UpdataDOOFF();
										return 0;
									}
									else if(SwitchType==3)
									{
										UpdataDOOFFTwoS(1);
										return 0;
									}													
								}
							}
						}
						else if(Filed==2)
						{
							ThirdItem=cJSON_GetObjectItem(SecondItem,"value");
							if(ThirdItem!=NULL)
							{
								if(strcmp(ThirdItem->valuestring,"01")==0)
								{						
									if(SwitchType==3)
										UpdataDOONTwoS(2);
								}
								else if(strcmp(ThirdItem->valuestring,"10")==0)
								{
									if(SwitchType==3)
									{
										UpdataDOOFFTwoS(2);
										return 0;
									}								
								}						
							}
						}
					}
				}
				else if(strcmp(SecondItem->valuestring,"restart")==0)///by cph 0716
				{
					ReplySucceed();
					SystemReboot();	
				}
				else if(strcmp(SecondItem->valuestring,"setting")==0)//////by cph 0716
				{
					SecondItem=cJSON_GetObjectItem(item,"params");
					if(SecondItem!=NULL)
					{
							ThirdItem=cJSON_GetObjectItem(SecondItem,"electric");
							if(ThirdItem!=NULL)
							{
								if(ThirdItem->valuedouble==0)
								{
									/*�����������*/
									//DEBUGPRINT("�������\r\n");
									memset(confiBufCCM,0,MAX_CONFIG_LEN);
									CleanEnergToEeprom();
									ReplySucceed();
									SystemReboot();	
								}
							}
							ThirdItem=cJSON_GetObjectItem(SecondItem,"max_demand");
							if(ThirdItem!=NULL)
							{
								if(ThirdItem->valuedouble==0)
								{
									/*�����������*/
									Powermaxdemand=0;
									memset(Powerupdatetime,0,30);
									Kwhmaxdemand=0;
									memset(Kwhupdatetime,0,30);
									SaveMaxdemandToEeprom(1);
									SaveMaxdemandToEeprom(2);
									//DEBUGPRINT("���������������Ҫ�����豸\r\n");
									ReplySucceed();
									SystemReboot();
								}
							}
							ThirdItem=cJSON_GetObjectItem(SecondItem,"ctnum");
							if(ThirdItem!=NULL)
							{
								for(trytime=0;trytime<5;trytime++)
								{
									if(WriteFileToNand(data, strlen(data),FILE_REV_CTNUM)==0)
										break;
								}
								memset(confiBufCCM,0,MAX_CONFIG_LEN);
								if(trytime>=5)
								{
									sprintf(errorMessage,"%s","Write ctnum file error");
									ReplyConfigFail(&errorMessage[0],500);
								
								}
								else
									ReplySucceed();
							SystemReboot();
							}
							ThirdItem=cJSON_GetObjectItem(SecondItem,"meter_interval");
							if(ThirdItem!=NULL)
							{
									for(trytime=0;trytime<5;trytime++)
									{
										if(WriteFileToNand(data, strlen(data),FILE_REV_SAVEINTERVAL)==0)
											break;
									}
									memset(confiBufCCM,0,MAX_CONFIG_LEN);
									if(trytime>=5)
									{
										sprintf(errorMessage,"%s","Write meterinterval file error");
										ReplyConfigFail(&errorMessage[0],500);
									
									}
									else
									{
										ReplySucceed();
										SystemReboot();
									}
							}
							ThirdItem=cJSON_GetObjectItem(SecondItem,"harm_interval");
							if(ThirdItem!=NULL)
							{
									for(trytime=0;trytime<5;trytime++)
									{
										if(WriteFileToNand(data, strlen(data),FILE_REV_SAVEINTERVAL)==0)
											break;
									}
									memset(confiBufCCM,0,MAX_CONFIG_LEN);
									if(trytime>=5)
									{
										sprintf(errorMessage,"%s","Write harminterval file error");
										ReplyConfigFail(&errorMessage[0],500);
									
									}
									else
									{
										ReplySucceed();
										SystemReboot();
									}
							}
						}
					}
					else if(strcmp(SecondItem->valuestring,"upgrade")==0)///by cph 0716
					{
						SecondItem=cJSON_GetObjectItem(item,"params");
						if(SecondItem!=NULL)
						{
							ThirdItem=cJSON_GetObjectItem(SecondItem,"url");
							if(ThirdItem!=NULL)
							{
								memcpy(Downloadurl,ThirdItem->valuestring,strlen(ThirdItem->valuestring)+1);
								ThirdItem=cJSON_GetObjectItem(SecondItem,"md5");
								if(ThirdItem!=NULL)
								{
									memcpy(Downloadmd5,ThirdItem->valuestring,strlen(ThirdItem->valuestring)+1);
									 /*��������*/
									{
									upgradeFlag=1;
									memset(confiBufCCM,0,MAX_CONFIG_LEN);
									CreateUpgradeFile("N0:\\update\\updateurl.txt",Downloadurl);
									CreateUpgradeFile("N0:\\update\\updatemd5.txt",Downloadmd5);
									for(trytime=0;trytime<=10;trytime++)
									{
										writeE2promData(UPGRADEFLAG_ADDR,&upgradeFlag,1);
										writeE2promData(UPGRADEFLAGSPARE_ADDR,&upgradeFlag,1);
										readE2promData(UPGRADEFLAG_ADDR,&Flagtemp1,1);
										readE2promData(UPGRADEFLAGSPARE_ADDR,&Flagtemp2,1); 
										if((memcmp(&upgradeFlag,&Flagtemp1,1)==0)&&(memcmp(&upgradeFlag,&Flagtemp2,1)==0))
										{
											ReplySucceed();
											SystemReboot();
											break;
										}
									}
									if(trytime>=10)
									{
										sprintf(errorMessage,"%s","Write eeprom upgrade_flag=1 error");
										ReplyConfigFail(&errorMessage[0],500);						
									}
									}
								}
							}	 
						}				
					}
					else if(strcmp(SecondItem->valuestring,"hardware_module")==0)// need to do
					{

					}
					else if(strcmp(SecondItem->valuestring,"format_flash")==0)///by cph 0716
					{

						if(NandFlash_format()==0)///by cph 0723
						{
							ReplySucceed();
							SystemReboot();
						}
						else 
						{
							sprintf(errorMessage,"%s","Nand flash format error");
							ReplyConfigFail(&errorMessage[0],500);
						}

					}/////by cph 0715  for 4G module upgrade....
					else if(strcmp(SecondItem->valuestring,"4G_upgrade")==0)////by cph 0715
					{
						SecondItem=cJSON_GetObjectItem(item,"params");
						if(SecondItem!=NULL)
						{
							ThirdItem=cJSON_GetObjectItem(SecondItem,"ftp_ip");
							if(ThirdItem!=NULL)
							{
								memcpy(ftp_ip,ThirdItem->valuestring,strlen(ThirdItem->valuestring)+1);
								ThirdItem=cJSON_GetObjectItem(SecondItem,"ftp_file");
								if(ThirdItem!=NULL)
								{
									memcpy(ftp_file,ThirdItem->valuestring,strlen(ThirdItem->valuestring)+1);
								}
								
								ThirdItem=cJSON_GetObjectItem(SecondItem,"ftp_port");
								if(ThirdItem != NULL)
								{
									ftp_port = ThirdItem->valueint;
								////by cph 0721
									if((strcmp(ftp_ip,"000000")!=0)&&(strcmp(ftp_file,"000000")!=0) && (ftp_port!=0))
									{
									ReplySucceed();
									_4G_Modlue_Ver_Check(ftp_ip,ftp_port,ftp_file);////150s upgrade 4G  and  reboot systerm.
									}
									else////by cph  0715
									{
									sprintf(errorMessage,"%s","4G module upgrade fail. param error.");
									ReplyConfigFail(&errorMessage[0],500);
									}
								}
							}
						}
					}
					else if(strcmp(SecondItem->valuestring,"dismantle")==0)////by zhl 0723
					{
						memset(&DevicePointsID,0,sizeof(DevicePointsID));
						memset(&ParamsStruct,0,sizeof(ParamsStruct));
						if((writeE2promData(POINTID_ADDR,&DevicePointsID,sizeof(DevicePointsID))!=1)||(writeE2promData(PARAMS_ADDR,&ParamsStruct,sizeof(ParamsStruct))!=1))
						{
							sprintf(errorMessage,"%s","dismantle device Failed");
							ReplyConfigFail(&errorMessage[0],500);
							return -1;
						}
						else
						{	
							ReplySucceed();
							SystemReboot();			
						}
					}	
					else 
					{
						sprintf(errorMessage,"%s","No command");
						ReplyConfigFail(&errorMessage[0],500);
						return -1;
					}				
			}	
			return 0;
		}
}




/*
*********************************************************************************************************
*	�� �� ��: UpdateTemp
*	����˵��: �����¶�����
*	��    ��: cJSON*InsertItem  
*	�� �� ֵ: ��
*********************************************************************************************************
*/
//by zl 0623
int UpdateTemp(cJSON*InsertItem,void*StructAddr)
{
	cJSON* InsideItem;
	char ret=0;
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"overTemp"))!=NULL)
	{
		
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"threshold"))!=NULL)
		{
			*(float*)(StructAddr)=InsideItem->valuedouble;//�����¶���ֵ
			ret=1;
		}
	
		InsideItem=cJSON_GetObjectItem(InsertItem,"overTemp");
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"enable"))!=NULL)
		{
			*(((float*)(StructAddr))+1)=InsideItem->valuedouble;//�����Ƿ�ʹ��
			ret=1;
		}
	}			
  if((InsideItem=cJSON_GetObjectItem(InsertItem,"overTempRange1min"))!=NULL)
	{
		
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"threshold"))!=NULL)//����1�����¶���ֵ
		{
			*(((float*)(StructAddr))+2)=InsideItem->valuedouble;
			ret=1;
		}
		
		InsideItem=cJSON_GetObjectItem(InsertItem,"overTempRange1min");
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"enable"))!=NULL)//�����Ƿ�ʹ��
		{
			*(((float*)(StructAddr))+3)=InsideItem->valuedouble;
			ret=1;
		}
				
	}
  if((InsideItem=cJSON_GetObjectItem(InsertItem,"overTempRange15min"))!=NULL)
	{
		//by zl 0623
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"threshold"))!=NULL)//����15�����¶���ֵ
		{
			*(((float*)(StructAddr))+4)=InsideItem->valuedouble;
			ret=1;
		}
		
		InsideItem=cJSON_GetObjectItem(InsertItem,"overTempRange15min");
		if((InsideItem=cJSON_GetObjectItem(InsideItem,"enable"))!=NULL)//�����Ƿ�ʹ��
		{
			*(((float*)(StructAddr))+5)=InsideItem->valuedouble;
			ret=1;
		}			
	}
	return ret;

	
}
/*
*********************************************************************************************************
*	�� �� ��: UpdateAdio
*	����˵��: ����adio����
*	��    ��: cJSON*InsertItem  void*StructAddr
*	�� �� ֵ: ��
*********************************************************************************************************
*/
int UpdateAdio(cJSON* InsertItem,void*StructAddr)
{
	cJSON* InsideItem;
	char ret=0;
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"threshold"))!=NULL)
	{
		 *((float*)StructAddr)=InsideItem->valuedouble;//������ֵ
		 ret=1;
	}
	
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"enable"))!=NULL)
	{
		 *(((float*)(StructAddr))+1)=InsideItem->valuedouble;	//���³���ʱ��	
		 ret=1;
	}
	return ret;
}
/*
*********************************************************************************************************
*	�� �� ��: UpdateElectric
*	����˵��: ����Soe���ýṹ��
*	��    ��: cJSON*InsertItem  void*StructAddr
*	�� �� ֵ: ��
*********************************************************************************************************
*/
int UpdateElectric(cJSON* InsertItem,void*StructAddr)
{
	cJSON* InsideItem;
	char ret=0;
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"threshold"))!=NULL)
	{
		 *((float*)StructAddr)=InsideItem->valuedouble;//���µ�������ֵ
		 ret=1;
	}
	
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"duration"))!=NULL)
	{
		 *(((float*)(StructAddr))+1)=InsideItem->valuedouble;	//���µ���������ʱ��
		 ret=1;
	}		
	
	if((InsideItem=cJSON_GetObjectItem(InsertItem,"enable"))!=NULL)
	{
		 *(((float*)(StructAddr))+2)=InsideItem->valuedouble;	//�����Ƿ�ʹ��
		 ret=1;
	}

	return ret;
}


void UpdataDOON(void)
{
	//u32 waiteTime=0;
	char errorMessage[50]={0};

	ON_RELAY_C();///By cph 0817
	//waiteTime=sysTickGetTick();
	//while(sysTickGetTick()-waiteTime<10){}
	delay_1ms(800);
	
	uDiState[0]=READ_DI1();//���µ�ǰֵ ����������
	uDiState[1]=READ_DI2();
	SwitchState=1;
	if(SwitchType==1)
	{
		if(uDiState[0]==OFF)
		{
			ReplySucceed();
		}
		OFF_RELAY_C();
		if(uDiState[0]==ON)
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}		
	}
	else
	{
		ReplySucceed();
		OFF_RELAY_C();
	}		
}

void UpdataDOOFF(void)
{
	//u32 waiteTime=0;
	char errorMessage[50]={0};
	ON_RELAY_B();
	delay_1ms(800);////by cph 0817
	OFF_RELAY_B();
	//while(sysTickGetTick()-waiteTime<10){}
	delay_1ms(800);
	uDiState[0]=READ_DI1();
	uDiState[1]=READ_DI2();
	SwitchState=0;
	if(SwitchType==1)
	{
		if(uDiState[1]==ON)
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}
		else
			ReplySucceed();	
	}
	else
		ReplySucceed();
		
}


void UpdataDOOFF_Tim(u8 whichS)//hzl 8.17
{
	
	u32 waiteTime=0;
	
	if((SwitchType==2)&&(whichS==1))
	{
		ON_RELAY_B();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
		SwitchState=0;	
		OFF_RELAY_B();
	}
	else if(SwitchType==3)
	{
		if(whichS==1)
			OFF_RELAY_C();//C=A
		else if(whichS==2)
			OFF_RELAY_B();
	}	
	
}


void UpdataDOON_Tim(u8 whichS)
{
	u32 waiteTime=0;
	
	if((SwitchType==2)&&(whichS==1))
	{
		ON_RELAY_C();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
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


// hzl 8.17 for Switch_type=3
void UpdataDOONTwoS(u8 whichS)
{
	u32 waiteTime=0;
	char errorMessage[50];
	
	if(whichS==1)
	{
		ON_RELAY_C();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
		uDiState[0]=READ_DI1();// Updata state
		if(uDiState[0]==ON)
			ReplySucceed();
		else
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}
	}
	else if(whichS==2)
	{
		ON_RELAY_B();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
		uDiState[1]=READ_DI2();
		if(uDiState[1]==ON)
			ReplySucceed();
		else
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}
	}	
	
}

// hzl 8.17 for Switch_type=3
void UpdataDOOFFTwoS(u8 whichS)
{
	u32 waiteTime=0;
	char errorMessage[50];
	
	if(whichS==1)
	{
		OFF_RELAY_C();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
		uDiState[0]=READ_DI1();// Updata state
		if(uDiState[0]==OFF)
			ReplySucceed();
		else
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}
	}
	else if(whichS==2)
	{
		OFF_RELAY_B();
		waiteTime=sysTickGetTick();
		while(sysTickGetTick()-waiteTime<10){}
		uDiState[1]=READ_DI2();
		if(uDiState[1]==OFF)
			ReplySucceed();
		else
		{
			sprintf(errorMessage,"%s","break action is fail,no action");
			ReplyConfigFail(&errorMessage[0],500);
		}
	}
	
	
}


/*
*********************************************************************************************************
*	�� �� ��: ReturnConfig
*	����˵��: ��������
*	��    �Σ�
			  
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void ReturnConfigPart(u8 PartType)
{
	cJSON *root;
	char	*ReplyBuf=NULL; 
	char topic[50];
	cJSON *FirstItem;
	cJSON *SecondItem;
	cJSON *ThirdItem;
	cJSON *Items;
	cJSON *FourthItem;
	cJSON *ArrayItem;
	cJSON *LibItem;	
//	cJSON *LibArr;
	cJSON *LibArrbranch;
	u8 i=0,j=0;
	u8 ArrIndex=0;
	int datanum=0,packetnum=0,nandfree=0;
	
	OverstockedCount(&datanum, &packetnum, &nandfree);//�����ļ���Ŀ	
	sprintf(topic,"eems/td/response/%s",SID);
	
	root = cJSON_CreateObject();
	cJSON_AddStringToObject(root,"request_id",RequestId);
	cJSON_AddNumberToObject(root,"status_code",200);
	cJSON_AddStringToObject(root,"message","ok");	
	//�����汾

	cJSON_AddStringToObject(root,"software_version",TD_SOFT_VERSION);
	cJSON_AddStringToObject(root,"sid",SID);
	

	cJSON_AddItemToObject(root,"data",FirstItem=cJSON_CreateObject());

	switch(PartType)
	{
		case SOECONFIG:
			cJSON_AddItemToObject(FirstItem,"soe", SecondItem=cJSON_CreateObject());
			if((HWVersion==G060_5A_SHIDIAN)||(HWVersion==G060_2_400A_SHIDIAN)///by cph 0730
				||(HWVersion==G060_5A_SHIDIAN_LCD)||(HWVersion==G060_2_400A_SHIDIAN_LCD))
			{
				
				cJSON_AddItemToObject(SecondItem,"electric", ThirdItem=cJSON_CreateObject());
				cJSON_AddItemToObject(ThirdItem,"A", FourthItem=cJSON_CreateObject());
				//������ г��
				cJSON_AddItemToObject(FourthItem,OVERLOADI, Items=cJSON_CreateObject());
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.overIaThrd);
				cJSON_AddNumberToObject(Items,"duration",EventThreshold.overIaTime);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.overIaEnable);
				
				cJSON_AddItemToObject(FourthItem,POWERQUALITY, Items=cJSON_CreateObject());///by hzl 0708
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.UTHDaThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.UTHDaEnable);
				
				cJSON_AddItemToObject(ThirdItem,"B", FourthItem=cJSON_CreateObject());
				//������ г��
				cJSON_AddItemToObject(FourthItem,OVERLOADI, Items=cJSON_CreateObject());///by hzl 0708
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.overIbThrd);
				cJSON_AddNumberToObject(Items,"duration",EventThreshold.overIbTime);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.overIbEnable);
				
				cJSON_AddItemToObject(FourthItem,POWERQUALITY, Items=cJSON_CreateObject());///by hzl 0708
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.UTHDbThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.UTHDbEnable);

				cJSON_AddItemToObject(ThirdItem,"C", FourthItem=cJSON_CreateObject());
				//������ г��
				cJSON_AddItemToObject(FourthItem,OVERLOADI, Items=cJSON_CreateObject());///by hzl 0708
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.overIcThrd);
				cJSON_AddNumberToObject(Items,"duration",EventThreshold.overIcTime);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.overIcEnable);
				
				cJSON_AddItemToObject(FourthItem,POWERQUALITY, Items=cJSON_CreateObject());///by hzl 0708
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.UTHDcThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.UTHDcEnable);
			}
			else
			{
				
				cJSON_AddItemToObject(SecondItem,"adio", ThirdItem=cJSON_CreateObject());
				//�¶�����
				cJSON_AddItemToObject(ThirdItem,"temp1", AddTempItem(1));
				cJSON_AddItemToObject(ThirdItem,"temp2", AddTempItem(2));
				cJSON_AddItemToObject(ThirdItem,"temp3", AddTempItem(3));
				cJSON_AddItemToObject(ThirdItem,"temp4", AddTempItem(4));
				//©��������
				cJSON_AddItemToObject(ThirdItem,"residual_current", FourthItem=cJSON_CreateObject());
				cJSON_AddItemToObject(FourthItem,"overResidualCurrent", Items=cJSON_CreateObject());
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.leakCurrentThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.leakCurrentEnable);
				cJSON_AddNumberToObject(Items,"overRCnumberTHR", overRCnumberTHR);//hzl 9.9
				
				cJSON_AddItemToObject(SecondItem,"electric", ThirdItem=cJSON_CreateObject());
				cJSON_AddItemToObject(ThirdItem,SID, FourthItem=cJSON_CreateObject());
				cJSON_AddItemToObject(FourthItem,"overU", Items=AddElectricItem(EventThreshold.overUThrd,EventThreshold.overUTime,EventThreshold.overUEnable));
				cJSON_AddItemToObject(FourthItem,"overI", Items=AddElectricItem(EventThreshold.overIaThrd,EventThreshold.overIaTime,EventThreshold.overIaEnable));//A��氲��U
				cJSON_AddItemToObject(FourthItem,"underU", Items=AddElectricItem(EventThreshold.underUThrd,EventThreshold.underUTime,EventThreshold.underUEnable));
				cJSON_AddItemToObject(FourthItem,"unbalanceU", Items=AddElectricItem(EventThreshold.unbalanceUThrd,EventThreshold.unbalanceUTime,EventThreshold.unbalanceUEnable));	
				cJSON_AddItemToObject(FourthItem,"unbalanceI", Items=AddElectricItem(EventThreshold.unbalanceIThrd,EventThreshold.unbalanceITime,EventThreshold.unbalanceIEnable));	
				cJSON_AddItemToObject(FourthItem,"underPhasePF", Items=AddElectricItem(EventThreshold.underPFThrd,EventThreshold.underPFTime,EventThreshold.underPFEnable));
				cJSON_AddItemToObject(FourthItem,"underTotalPF", Items=AddElectricItem(EventThreshold.underPFTtlThrd,EventThreshold.underPFTtlTime,EventThreshold.underPFTtlEnable));
				//������ г��
				cJSON_AddItemToObject(FourthItem,"overPR", Items=cJSON_CreateObject());
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.loadRateThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.loadRateEnable);
				
				cJSON_AddItemToObject(FourthItem,"overTHDU", Items=cJSON_CreateObject());
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.UTHDaThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.UTHDaEnable);
				
				cJSON_AddItemToObject(FourthItem,"overTHDI", Items=cJSON_CreateObject());
				cJSON_AddNumberToObject(Items,"threshold",EventThreshold.ITHDThrd);
				cJSON_AddNumberToObject(Items,"enable",EventThreshold.ITHDEnable);
			
			
			}
			break;
		case ICPARAMS:
//	//����оƬ����	
			cJSON_AddItemToObject(FirstItem,"electric_ic_param", SecondItem=cJSON_CreateObject());		
			cJSON_AddItemToObject(SecondItem,SID, ThirdItem=cJSON_CreateObject());
			cJSON_AddNumberToObject(ThirdItem,"uaGrain",atm90E36CalPara.uaGrain);
			cJSON_AddNumberToObject(ThirdItem,"ubGrain",atm90E36CalPara.ubGrain);
			cJSON_AddNumberToObject(ThirdItem,"ucGrain",atm90E36CalPara.ucGrain);
			cJSON_AddNumberToObject(ThirdItem,"iaGrain",atm90E36CalPara.iaGrain);
			cJSON_AddNumberToObject(ThirdItem,"ibGrain",atm90E36CalPara.ibGrain);
			cJSON_AddNumberToObject(ThirdItem,"icGrain",atm90E36CalPara.icGrain);
			cJSON_AddNumberToObject(ThirdItem,"kwhaGrain",atm90E36CalPara.kwhaGrain);
			cJSON_AddNumberToObject(ThirdItem,"kwhbGrain",atm90E36CalPara.kwhbGrain);
			cJSON_AddNumberToObject(ThirdItem,"kwhcGrain",atm90E36CalPara.kwhcGrain);
			cJSON_AddNumberToObject(ThirdItem,"angleaGrain",atm90E36CalPara.angleaGrain);
			cJSON_AddNumberToObject(ThirdItem,"anglebGrain",atm90E36CalPara.anglebGrain);
			cJSON_AddNumberToObject(ThirdItem,"anglecGrain",atm90E36CalPara.anglecGrain);
			break;
		
//		//¼������
		case SCOPECONFIG:
			cJSON_AddItemToObject(FirstItem,"scope", SecondItem=cJSON_CreateObject());	
			cJSON_AddItemToObject(SecondItem,SID, ThirdItem=cJSON_CreateObject());	
			cJSON_AddItemToObject(ThirdItem,"coef", FourthItem=cJSON_CreateObject());	
			cJSON_AddNumberToObject(FourthItem,"Kua",SaveCabliData[0]);
			cJSON_AddNumberToObject(FourthItem,"Bua",SaveCabliData[1]);
			cJSON_AddNumberToObject(FourthItem,"Kub", SaveCabliData[2]);
			cJSON_AddNumberToObject(FourthItem,"Bub",SaveCabliData[3]);
			cJSON_AddNumberToObject(FourthItem,"Kuc",SaveCabliData[4]);
			cJSON_AddNumberToObject(FourthItem,"Buc",SaveCabliData[5]);
			cJSON_AddNumberToObject(FourthItem,"Kia",SaveCabliData[6]);
			cJSON_AddNumberToObject(FourthItem,"Bia",SaveCabliData[7]);
			cJSON_AddNumberToObject(FourthItem,"Kib", SaveCabliData[8]);
			cJSON_AddNumberToObject(FourthItem,"Bib",SaveCabliData[9]);
			cJSON_AddNumberToObject(FourthItem,"Kic",SaveCabliData[10]);
			cJSON_AddNumberToObject(FourthItem,"Bic",SaveCabliData[11]);
			//¼��������ֵ
			cJSON_AddItemToObject(ThirdItem,"threshold", FourthItem=cJSON_CreateObject());	
			cJSON_AddNumberToObject(FourthItem,"scopeEnable", adscopePara.en_scope);
			cJSON_AddNumberToObject(FourthItem,"scoplimit", adscopePara.scop_limit);
			cJSON_AddNumberToObject(FourthItem,"scopeEnableTime", adscopePara.en_timingscope);
			cJSON_AddNumberToObject(FourthItem,"umin", adscopePara.umin);
			cJSON_AddNumberToObject(FourthItem,"umax", adscopePara.umax);
			cJSON_AddNumberToObject(FourthItem,"urate", adscopePara.urate);
			cJSON_AddNumberToObject(FourthItem,"ugap", adscopePara.ugap);
			cJSON_AddNumberToObject(FourthItem,"irate",adscopePara.irate);
			cJSON_AddNumberToObject(FourthItem,"igap",adscopePara.igap);
			cJSON_AddNumberToObject(FourthItem,"imax",adscopePara.imax);
			cJSON_AddNumberToObject(FourthItem,"fmin",adscopePara.fmin);
			cJSON_AddNumberToObject(FourthItem,"fmax",adscopePara.fmax);
			cJSON_AddItemToObject(ThirdItem,"residual_current", FourthItem=cJSON_CreateObject());// hzl 9.9
			cJSON_AddNumberToObject(FourthItem,"ref_value",leakCurrenRefVol);			
			break;


//		//��������
		case SWITCHCONFIG:
			SecondItem=cJSON_CreateObject();////by zl 0716
			SecondItem=cJSON_Parse(Adio_Para);////by zl 0716
			cJSON_AddItemToObject(FirstItem,"adio",SecondItem);

			break;
			
		
		case ELECTRIC:////by zl 0729
			
			if((HWVersion==G060_5A_SHIDIAN)||(HWVersion==G060_2_400A_SHIDIAN)
				||(HWVersion==G060_5A_SHIDIAN_LCD)||(HWVersion==G060_2_400A_SHIDIAN_LCD))
			{
				cJSON_AddItemToObject(FirstItem,"electric", SecondItem=cJSON_CreateObject());
				cJSON_AddItemToObject(SecondItem,"A",ThirdItem=cJSON_CreateObject());
				cJSON_AddNumberToObject(ThirdItem,"upload_freq",ELEUploadFreq);
				cJSON_AddNumberToObject(ThirdItem,"harm_count",SaveHarmVal);

				cJSON_AddItemToObject(SecondItem,"B",ThirdItem=cJSON_CreateObject());
				cJSON_AddNumberToObject(ThirdItem,"upload_freq",ELEUploadFreq);
				cJSON_AddNumberToObject(ThirdItem,"harm_count",SaveHarmVal);	

				cJSON_AddItemToObject(SecondItem,"C",ThirdItem=cJSON_CreateObject());
				cJSON_AddNumberToObject(ThirdItem,"upload_freq",ELEUploadFreq);
				cJSON_AddNumberToObject(ThirdItem,"harm_count",SaveHarmVal);				
			
			}
			else
			{
				cJSON_AddItemToObject(FirstItem,"electric", SecondItem=cJSON_CreateObject());
				cJSON_AddItemToObject(SecondItem,SID,ThirdItem=cJSON_CreateObject());
				cJSON_AddNumberToObject(ThirdItem,"upload_freq",ELEUploadFreq);
				cJSON_AddNumberToObject(ThirdItem,"harm_count",SaveHarmVal);
			}
	

		
			break;
		//Ӳ����Ϣ �ź�ǿ�� Flash״̬��Ӳ���汾	
		
		case RATIO_IDS:////by zl 0716

			if((DevicePointsID.CompanyID==0)||////by hzl 8.5
				((DevicePointsID.MonitorID[0]==0)&&(DevicePointsID.MonitorID[1]==0)&&(DevicePointsID.MonitorID[2]==0)))
			{
				;
			}
			else
			{
				cJSON_AddItemToObject(FirstItem,"ratio_ids", SecondItem=cJSON_CreateObject());
				ThirdItem=cJSON_CreateObject();		
				ArrayItem=cJSON_CreateArray();
				if((HWVersion==G060_5A_SHIDIAN)||(HWVersion==G060_2_400A_SHIDIAN)||(HWVersion==G060_5A_SHIDIAN_LCD)||(HWVersion==G060_2_400A_SHIDIAN_LCD))
				{

					if((DevicePointsID.MonitorID[0]!=0)&&(DevicePointsID.PointID[0]))//hzl 9.3
					{
						cJSON_AddStringToObject(ThirdItem,"sid",SID);
						cJSON_AddStringToObject(ThirdItem,"meter_sn","A");
						cJSON_AddNumberToObject(ThirdItem,"pid",DevicePointsID.PointID[0]);
						cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);	
						cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
						cJSON_AddItemToArray(ArrayItem,ThirdItem);
					}

					if((DevicePointsID.MonitorID[1]!=0)&&(DevicePointsID.PointID[1]))//hzl 9.3
					{					
						ThirdItem=cJSON_CreateObject();	
						cJSON_AddStringToObject(ThirdItem,"sid",SID);
						cJSON_AddStringToObject(ThirdItem,"meter_sn","B");
						cJSON_AddNumberToObject(ThirdItem,"pid",DevicePointsID.PointID[1]);
						cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[1]);	
						cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
						cJSON_AddItemToArray(ArrayItem,ThirdItem);
					}

					if((DevicePointsID.MonitorID[2]!=0)&&(DevicePointsID.PointID[2]))//hzl 9.3
					{
						ThirdItem=cJSON_CreateObject();	
						cJSON_AddStringToObject(ThirdItem,"sid",SID);				
						cJSON_AddStringToObject(ThirdItem,"meter_sn","C");
						cJSON_AddNumberToObject(ThirdItem,"pid",DevicePointsID.PointID[2]);
						cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[2]);	
						cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
						cJSON_AddItemToArray(ArrayItem,ThirdItem);
					}
					
				}
				else
				{
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"meter_sn",SID);
					cJSON_AddNumberToObject(ThirdItem,"pid",DevicePointsID.PointID[0]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);	
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);				
				}
				cJSON_AddItemToObject(SecondItem,"point_ids",ArrayItem);
				ArrayItem=cJSON_CreateArray();	
				if((HWVersion==G061_2_400A_ANDIAN)||(HWVersion==G061_2_400A_ANDIAN_LCD)
					||(HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_5A_ANDIAN_LCD))
				{
					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","temp1");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[0]);// by hzl 7.29
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);					
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);	
					
					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","temp2");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[1]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);

					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","temp3");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[2]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);	

					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","temp4");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[3]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);	

					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","residual_current");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[4]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);	

					ThirdItem=cJSON_CreateObject();	
					cJSON_AddStringToObject(ThirdItem,"sid",SID);	
					cJSON_AddStringToObject(ThirdItem,"field","switch1");
					cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[6]);
					cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
					cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
					cJSON_AddItemToArray(ArrayItem,ThirdItem);
					
					if(SwitchType==3)// hzl 8.18
					{
						ThirdItem=cJSON_CreateObject();	
						cJSON_AddStringToObject(ThirdItem,"sid",SID);	
						cJSON_AddStringToObject(ThirdItem,"field","switch2");
						cJSON_AddNumberToObject(ThirdItem,"lid",DevicePointsID.LocationID[7]);
						cJSON_AddNumberToObject(ThirdItem,"mtid",DevicePointsID.MonitorID[0]);
						cJSON_AddNumberToObject(ThirdItem,"cid",DevicePointsID.CompanyID);
						cJSON_AddItemToArray(ArrayItem,ThirdItem);
					}						

					cJSON_AddItemToObject(SecondItem,"location_ids",ArrayItem);
				}
				Items=cJSON_CreateObject();
				cJSON_AddItemToObject(SecondItem,"ratio",Items);
				if((HWVersion==G060_5A_SHIDIAN)||(HWVersion==G060_2_400A_SHIDIAN)||
					(HWVersion==G060_5A_SHIDIAN_LCD)||(HWVersion==G060_2_400A_SHIDIAN_LCD))
				 {
					cJSON_AddItemToObject(Items,"A", ThirdItem=cJSON_CreateObject());
					cJSON_AddNumberToObject(ThirdItem,"ctr",ParamsStruct.ctra);
					cJSON_AddNumberToObject(ThirdItem,"ptr",ParamsStruct.ptra);
					cJSON_AddNumberToObject(ThirdItem,"vc",ParamsStruct.vca);
					cJSON_AddNumberToObject(ThirdItem,"tc",ParamsStruct.tca);
					cJSON_AddNumberToObject(ThirdItem,"rv",ParamsStruct.rva);
					cJSON_AddNumberToObject(ThirdItem,"imax",ParamsStruct.imaxa);
					cJSON_AddNumberToObject(ThirdItem,"nom_freq",ParamsStruct.nom_freq);

					cJSON_AddItemToObject(Items,"B", ThirdItem=cJSON_CreateObject());
					cJSON_AddNumberToObject(ThirdItem,"ctr",ParamsStruct.ctrb);
					cJSON_AddNumberToObject(ThirdItem,"ptr",ParamsStruct.ptrb);
					cJSON_AddNumberToObject(ThirdItem,"vc",ParamsStruct.vcb);
					cJSON_AddNumberToObject(ThirdItem,"tc",ParamsStruct.tcb);
					cJSON_AddNumberToObject(ThirdItem,"rv",ParamsStruct.rvb);
					cJSON_AddNumberToObject(ThirdItem,"imax",ParamsStruct.imaxb);
					cJSON_AddNumberToObject(ThirdItem,"nom_freq",ParamsStruct.nom_freq);

					cJSON_AddItemToObject(Items,"C", ThirdItem=cJSON_CreateObject());
					cJSON_AddNumberToObject(ThirdItem,"ctr",ParamsStruct.ctrc);
					cJSON_AddNumberToObject(ThirdItem,"ptr",ParamsStruct.ptrc);
					cJSON_AddNumberToObject(ThirdItem,"vc",ParamsStruct.vcc);
					cJSON_AddNumberToObject(ThirdItem,"tc",ParamsStruct.tcc);
					cJSON_AddNumberToObject(ThirdItem,"rv",ParamsStruct.rvc);
					cJSON_AddNumberToObject(ThirdItem,"imax",ParamsStruct.imaxc);
					cJSON_AddNumberToObject(ThirdItem,"nom_freq",ParamsStruct.nom_freq);				 
				 }				 
				 else
				 {
					cJSON_AddItemToObject(Items,SID, ThirdItem=cJSON_CreateObject());
					cJSON_AddNumberToObject(ThirdItem,"ctr",ParamsStruct.ctra);
					cJSON_AddNumberToObject(ThirdItem,"ptr",ParamsStruct.ptra);
					cJSON_AddNumberToObject(ThirdItem,"vc",ParamsStruct.vca);
					cJSON_AddNumberToObject(ThirdItem,"tc",ParamsStruct.tca);
					cJSON_AddNumberToObject(ThirdItem,"imax",ParamsStruct.imaxa);
					cJSON_AddNumberToObject(ThirdItem,"nom_freq",ParamsStruct.nom_freq);
				 }				
			}
			break;
		
		case MQTTPORT:
			cJSON_AddItemToObject(FirstItem,"mqtt_ip_port", SecondItem=cJSON_CreateObject());
			cJSON_AddStringToObject(SecondItem,"ip",Addr);
			cJSON_AddStringToObject(SecondItem,"port",Port);
			break;
		
		case RS485:
			SecondItem=cJSON_CreateObject();
			SecondItem=cJSON_Parse(RS485_Para);
			cJSON_AddItemToObject(FirstItem,"rs485", SecondItem);
			break;		

		case DATAKEY:
			cJSON_AddItemToObject(FirstItem,"data_key", SecondItem=cJSON_CreateObject());
			ThirdItem=cJSON_CreateObject();
		
			if((DataKey[0]!=0)&&(DataKey[1]!=0))
			{
				ArrayItem=cJSON_CreateStringArray(dataVersv12,2);
				cJSON_AddItemToArray(ThirdItem,ArrayItem);
				cJSON_AddItemToObject(SecondItem,"key_name",ArrayItem);
			}
			else if(DataKey[0]!=0)
			{
				ArrayItem=cJSON_CreateStringArray(dataVers,1);
				cJSON_AddItemToArray(ThirdItem,ArrayItem);
				cJSON_AddItemToObject(SecondItem,"key_name",ArrayItem);			
			}
			else if(DataKey[1]!=0)
			{
				ArrayItem=cJSON_CreateStringArray(dataVersv2,1);
				cJSON_AddItemToArray(ThirdItem,ArrayItem);
				cJSON_AddItemToObject(SecondItem,"key_name",ArrayItem);				
			}
			break;			
			
		//Ӳ����Ϣ �ź�ǿ�� Flash״̬��Ӳ���汾	
		case HARDWARECONFIG:	
			cJSON_AddItemToObject(FirstItem,"hardware", SecondItem=cJSON_CreateObject());
			cJSON_AddStringToObject(SecondItem,"iccid",Iccid);
			cJSON_AddNumberToObject(SecondItem,"rssi",GetRssi);
			cJSON_AddNumberToObject(SecondItem,"datanum",datanum);
			cJSON_AddNumberToObject(SecondItem,"nandfree",nandfree);
			cJSON_AddStringToObject(SecondItem,"4G_Verson",SOFT_4G_VERSION);///by cph 0818
			cJSON_AddStringToObject(SecondItem,"SIM_Operator",SIM_Operator);///by hzl 0830
			cJSON_AddStringToObject(SecondItem,"SIM_2G4G",SIM_2G_4G);///by CPH 0901
			
			cJSON_AddItemToObject(SecondItem,"meter_spec", ThirdItem=cJSON_CreateObject());
			cJSON_AddItemToObject(ThirdItem,SID, FourthItem=cJSON_CreateObject());

			if((HWVersion==G060_5A_SHIDIAN)||(HWVersion==G060_5A_SHIDIAN_LCD))////By cph 0609
			{
				cJSON_AddNumberToObject(FourthItem,"current_level",5);
				cJSON_AddNumberToObject(FourthItem,"has_board",0);
			}
			else if((HWVersion==G060_2_400A_SHIDIAN)||(HWVersion==G060_2_400A_SHIDIAN_LCD))
			{
				cJSON_AddNumberToObject(FourthItem,"current_level",400);
				cJSON_AddNumberToObject(FourthItem,"has_board",0);
			}
			else if((HWVersion==G061_5A_ANDIAN)||(HWVersion==G061_5A_ANDIAN_LCD))
			{
				cJSON_AddNumberToObject(FourthItem,"current_level",5);
				cJSON_AddNumberToObject(FourthItem,"has_board",1);
			}
			else if((HWVersion==G061_2_400A_ANDIAN)||(HWVersion==G061_2_400A_ANDIAN_LCD))
			{
				cJSON_AddNumberToObject(FourthItem,"current_level",400);
				cJSON_AddNumberToObject(FourthItem,"has_board",1);
			}	
			
			break;
		case APPLIANCE:
			cJSON_AddItemToObject(FirstItem,"appliance", SecondItem=cJSON_CreateObject());
			cJSON_AddItemToObject(SecondItem,"A", ThirdItem=cJSON_CreateObject());			
			cJSON_AddItemToObject(ThirdItem,"feature_lib", FourthItem=cJSON_CreateObject());		
			ArrayItem=cJSON_CreateArray();
			cJSON_AddItemToObject(FourthItem,"appliance_list", ArrayItem);		
			for(i=0;i<DeviceTypeNum;i++)
			{
				cJSON_AddItemToArray(ArrayItem,cJSON_CreateString(DeviceType[i]));
				LibItem=cJSON_CreateArray();
				for(j=0;j<EachItemArrlen[i];j++)
				{
					LibArrbranch=cJSON_CreateFloatArray(FeatureLab[ArrIndex++],10);			
					cJSON_AddItemToArray(LibItem,LibArrbranch);
				}
				cJSON_AddItemToObject(FourthItem,DeviceType[i],LibItem);						
			}
			ArrIndex=0;				
			cJSON_AddNumberToObject(ThirdItem,"trans_threshold",DeltaS);	
			cJSON_AddItemToObject(ThirdItem,"delay_time",FourthItem=cJSON_CreateObject());///by hzl 0708
			cJSON_AddNumberToObject(FourthItem,"ele_car_battery",BatteryDev);
			cJSON_AddNumberToObject(FourthItem,"hot_fast",HotfastDev);
			cJSON_AddNumberToObject(FourthItem,"other",OtherDev);///by hzl 0708

			cJSON_AddItemToObject(SecondItem,"B", ThirdItem=cJSON_CreateObject());			
			cJSON_AddItemToObject(ThirdItem,"feature_lib", FourthItem=cJSON_CreateObject());		
			ArrayItem=cJSON_CreateArray();
			cJSON_AddItemToObject(FourthItem,"appliance_list", ArrayItem);			
			for(i=0;i<DeviceTypeNum;i++)
			{
				cJSON_AddItemToArray(ArrayItem,cJSON_CreateString(DeviceType[i]));
				LibItem=cJSON_CreateArray();
				for(j=0;j<EachItemArrlen[i];j++)
				{
					LibArrbranch=cJSON_CreateFloatArray(FeatureLab[ArrIndex++],10);			
					cJSON_AddItemToArray(LibItem,LibArrbranch);
				}
				cJSON_AddItemToObject(FourthItem,DeviceType[i],LibItem);						
			}
			ArrIndex=0;					
			cJSON_AddNumberToObject(ThirdItem,"trans_threshold",DeltaS);	
			cJSON_AddItemToObject(ThirdItem,"delay_time",FourthItem=cJSON_CreateObject());///by hzl 0708
			cJSON_AddNumberToObject(FourthItem,"ele_car_battery",BatteryDev);
			cJSON_AddNumberToObject(FourthItem,"hot_fast",HotfastDev);
			cJSON_AddNumberToObject(FourthItem,"other",OtherDev);			

			cJSON_AddItemToObject(SecondItem,"C", ThirdItem=cJSON_CreateObject());			
			cJSON_AddItemToObject(ThirdItem,"feature_lib", FourthItem=cJSON_CreateObject());		
			ArrayItem=cJSON_CreateArray();
			cJSON_AddItemToObject(FourthItem,"appliance_list", ArrayItem);			
			for(i=0;i<DeviceTypeNum;i++)
			{
				cJSON_AddItemToArray(ArrayItem,cJSON_CreateString(DeviceType[i]));
				LibItem=cJSON_CreateArray();
				for(j=0;j<EachItemArrlen[i];j++)
				{
					LibArrbranch=cJSON_CreateFloatArray(FeatureLab[ArrIndex++],10);			
					cJSON_AddItemToArray(LibItem,LibArrbranch);
				}
				cJSON_AddItemToObject(FourthItem,DeviceType[i],LibItem);						
			}
			ArrIndex=0;			
			cJSON_AddNumberToObject(ThirdItem,"trans_threshold",DeltaS);
			cJSON_AddItemToObject(ThirdItem,"delay_time",FourthItem=cJSON_CreateObject());///by hzl 0708
			cJSON_AddNumberToObject(FourthItem,"ele_car_battery",BatteryDev);
			cJSON_AddNumberToObject(FourthItem,"hot_fast",HotfastDev);
			cJSON_AddNumberToObject(FourthItem,"other",OtherDev);			
			break;
	}
	ReplyBuf=cJSON_Print(root);
	//����
	memset(pubLoadCCM,0,MQTT_PUBLOAD_LEN);
	memcpy(pubLoadCCM,ReplyBuf,strlen((char *)ReplyBuf));
	//printf("The pubLoadCCM Ret msg len is %d,%s\r\n",strlen((char *)pubLoadCCM),pubLoadCCM);
	if(ATCONNECT==1)
		zlibCompressSoeAT((char *)pubLoadCCM,topic);
	else
		;///by cph 0729
		//zlibCompressSoe((char *)pubLoadCCM,topic);
	
	cJSON_Delete(root);
	free(ReplyBuf);

}


/*////by zl 0623
*********************************************************************************************************
*	�� �� ��: AddTempItem
*	����˵��: �����¶����ýṹ��
*	��    �Σ�
			  
*	�� �� ֵ: cJSON�ṹ��
*********************************************************************************************************
*/
cJSON* AddTempItem(u8 location)
{
  cJSON* root;
	cJSON* Item;
	float TempArr[6]={0};
	root = cJSON_CreateObject();

	switch(location)
	{
		case 1:
		{
			TempArr[0]=EventThreshold.overTemp1TH[0];
			TempArr[1]=EventThreshold.overTemp1TH[1];
			TempArr[2]=EventThreshold.overTemp1TH[2];
			TempArr[3]=EventThreshold.overTemp1TH[3];
			TempArr[4]=EventThreshold.overTemp1TH[4];
			TempArr[5]=EventThreshold.overTemp1TH[5];
			break;
		}
	  case 2:
		{
			TempArr[0]=EventThreshold.overTemp2TH[0];
			TempArr[1]=EventThreshold.overTemp2TH[1];
			TempArr[2]=EventThreshold.overTemp2TH[2];
			TempArr[3]=EventThreshold.overTemp2TH[3];
			TempArr[4]=EventThreshold.overTemp2TH[4];
			TempArr[5]=EventThreshold.overTemp2TH[5];
			break;
		}
		case 3:	
		{
			TempArr[0]=EventThreshold.overTemp3TH[0];
			TempArr[1]=EventThreshold.overTemp3TH[1];
			TempArr[2]=EventThreshold.overTemp3TH[2];
			TempArr[3]=EventThreshold.overTemp3TH[3];
			TempArr[4]=EventThreshold.overTemp3TH[4];
			TempArr[5]=EventThreshold.overTemp3TH[5];
			break;
		}
		case 4:	
		{
			TempArr[0]=EventThreshold.overTemp4TH[0];
			TempArr[1]=EventThreshold.overTemp4TH[1];
			TempArr[2]=EventThreshold.overTemp4TH[2];
			TempArr[3]=EventThreshold.overTemp4TH[3];
			TempArr[4]=EventThreshold.overTemp4TH[4];
			TempArr[5]=EventThreshold.overTemp4TH[5];
			break;
		}
	}
	root = cJSON_CreateObject();
	cJSON_AddItemToObject(root,"overTemp", Item=cJSON_CreateObject());
	cJSON_AddNumberToObject(Item,"threshold",TempArr[0]);
	cJSON_AddNumberToObject(Item,"enable",TempArr[1]);
	cJSON_AddItemToObject(root,"overTempRange1min", Item=cJSON_CreateObject());
	cJSON_AddNumberToObject(Item,"threshold",TempArr[2]);
	cJSON_AddNumberToObject(Item,"enable",TempArr[3]);
	cJSON_AddItemToObject(root,"overTempRange15min", Item=cJSON_CreateObject());
	cJSON_AddNumberToObject(Item,"threshold",TempArr[4]);
	cJSON_AddNumberToObject(Item,"enable",TempArr[5]);
	
	return root;
}
/*
*********************************************************************************************************
*	�� �� ��: AddTempItem
*	����˵��: ���ӵ������ýṹ��
*	��    �Σ�
			  
*	�� �� ֵ: cJSON�ṹ��
*********************************************************************************************************
*/
cJSON* AddElectricItem(float threshold,int duration,float enable)
{
  cJSON* root;
	root = cJSON_CreateObject();
	cJSON_AddNumberToObject(root,"threshold",threshold);
	cJSON_AddNumberToObject(root,"duration",duration);
	cJSON_AddNumberToObject(root,"enable",enable);
	return root;
}

void DIDO_OutputConrtol_TIM(void)///by cph 0817
{
	RTCDateTime RTCtime;

	RTC_GetDateTime(&RTCtime);
	
	if(DIDOCONTROLBUTTON[0]==1)//by hzl 0817
	{
		if(((RTCtime.bHours==StartWorkTimeS1.hour)&&(RTCtime.bMinutes>=StartWorkTimeS1.min))&&(TurnOnFLag[0]!=1))
		{
			UpdataDOON_Tim(1);
			DEBUGPRINT("Turn On 1 \r\n");
			TurnOnFLag[0]=1;
		}

		if((RTCtime.bHours==StopWorkTimeS1.hour)&&(RTCtime.bMinutes>=StopWorkTimeS1.min)&&(TurnOnFLag[0]!=0))
		{
			UpdataDOOFF_Tim(1);
			DEBUGPRINT("Turn Off 1 \r\n");
			TurnOnFLag[0]=0;
		}
	}
	if(DIDOCONTROLBUTTON[1]==1)
	{
		if(((RTCtime.bHours==StartWorkTimeS2.hour)&&(RTCtime.bMinutes>=StartWorkTimeS2.min))&&(TurnOnFLag[1]!=1))
		{
			UpdataDOON_Tim(2);
			DEBUGPRINT("Turn On 2 \r\n");
			TurnOnFLag[1]=1;
		}

		if((RTCtime.bHours==StopWorkTimeS2.hour)&&(RTCtime.bMinutes>=StopWorkTimeS2.min)&&(TurnOnFLag[1]!=0))
		{
			UpdataDOOFF_Tim(2);
			DEBUGPRINT("Turn Off 2 \r\n");
			TurnOnFLag[1]=0;
		}	
	}
	
}

void ReturnStatus(void)////by zl 0716
{
	
	cJSON *root;
	cJSON *FirstItem;
	cJSON *SecondItem;
	char	*ReplyBuf=NULL; 
	char topic[50];
	char revaddr[30]={0};
	
	int datanum=0,packetnum=0,nandfree=0;
	OverstockedCount(&datanum, &packetnum, &nandfree);	
	sprintf(topic,"eems/td/response/%s",SID);
	
	sprintf(revaddr,"%s:%s",Addr,Port);
	
	
	root = cJSON_CreateObject();
	cJSON_AddStringToObject(root,"request_id",RequestId);
	cJSON_AddNumberToObject(root,"status_code",200);
	cJSON_AddStringToObject(root,"message","ok");	
	cJSON_AddStringToObject(root,"software_version",TD_SOFT_VERSION);	
	cJSON_AddItemToObject(root,"data",FirstItem=cJSON_CreateObject());
	
	//����оƬ����	
	cJSON_AddItemToObject(FirstItem,"atmCalPara", SecondItem=cJSON_CreateObject());		
	cJSON_AddNumberToObject(SecondItem,"uagain",atm90E36CalPara.uaGrain);
	cJSON_AddNumberToObject(SecondItem,"ubgain",atm90E36CalPara.ubGrain);
	cJSON_AddNumberToObject(SecondItem,"ucgain",atm90E36CalPara.ucGrain);
	cJSON_AddNumberToObject(SecondItem,"iagain",atm90E36CalPara.iaGrain);
	cJSON_AddNumberToObject(SecondItem,"ibgain",atm90E36CalPara.ibGrain);
	cJSON_AddNumberToObject(SecondItem,"icgain",atm90E36CalPara.icGrain);
	cJSON_AddNumberToObject(SecondItem,"kwhagain",atm90E36CalPara.kwhaGrain);
	cJSON_AddNumberToObject(SecondItem,"kwhbgain",atm90E36CalPara.kwhbGrain);
	cJSON_AddNumberToObject(SecondItem,"kwhcgain",atm90E36CalPara.kwhcGrain);
	cJSON_AddNumberToObject(SecondItem,"angleagain",atm90E36CalPara.angleaGrain);
	cJSON_AddNumberToObject(SecondItem,"anglebgain",atm90E36CalPara.anglebGrain);
	cJSON_AddNumberToObject(SecondItem,"anglecgain",atm90E36CalPara.anglecGrain);
	//Ӳ������
	cJSON_AddNumberToObject(FirstItem,"data_num",datanum);
	cJSON_AddNumberToObject(FirstItem,"filepacket_num",packetnum);
	cJSON_AddNumberToObject(FirstItem,"nandflash_free",nandfree);	
	cJSON_AddStringToObject(FirstItem,"iccid",Iccid);
	cJSON_AddNumberToObject(FirstItem,"rssi",GetRssi);
	cJSON_AddStringToObject(FirstItem,"receiver_address",revaddr);
	cJSON_AddStringToObject(FirstItem,"protocol_version","v2.0.0");
	
	ReplyBuf=cJSON_Print(root);

	memset(pubLoadCCM,0,MQTT_PUBLOAD_LEN);////by zl 0716
	memcpy(pubLoadCCM,ReplyBuf,strlen((char *)ReplyBuf));
	printf("%s\r\n",pubLoadCCM);
	if(ATCONNECT==1)
		zlibCompressSoeAT((char *)pubLoadCCM,topic);
	else
		;///by cph 0729
		//zlibCompressSoe((char *)pubLoadCCM,topic);
	
	cJSON_Delete(root);
	free(ReplyBuf);


}////by zl 0716


