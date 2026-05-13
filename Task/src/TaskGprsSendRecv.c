#include "TaskGprsSendRecv.h"
#include "Led.h"////by cph 0722
#include "listen485Handle.h"
#include "timer.h"	
#include <stdlib.h>
#include <math.h>
#include <stddef.h>


#define ONEFILE_TRY_NUM   2

#define  XK_TEST  0

OS_MUT Mutpublish;

//uint32_t Publishpacketid=1; 
unsigned char publishBufCCM[READ_FILE_MAXBYTE] __attribute__((at(0x10000000+1024*40)));
unsigned char mallocBuffCCM[SEND_FILE_MAXBYTE]  __attribute__((at(0x10000000+1024*40+READ_FILE_MAXBYTE))); 
unsigned char ackBufferCCM[ACK_FILE_MAXBYTE]  ;// __attribute__((at(0x10000000+1024*24+READ_FILE_MAXBYTE+ACK_FILE_MAXBYTE)));

u8 tcpSta = 0; 

unsigned int Sendcount=1;
static char Send_filePath[70]={0};///by cph 0813
char publishtopic[50]={0};
char  Errorpcsmsg[10][256] SDRAM;//cph  0517
uint32_t count_errormsg=0;

// extern u8 changrheartbeat[41] ;
// extern u8 changrlogin[74+1] ;
// extern u8 changrstatus[36+1] ;
// extern u8 changrrealtime[46+26+1] ;
// extern u8 changrbilldata[136+26+1] ;

extern u8 changrheartbeat[41] ;
extern u8 changrlogin[74+1] ;
extern u8 changrstatus[36+1] ;
extern u8 changrrealtime[46+26+1] ;
extern u8 changrbilldata[135+26+1] ; 
extern u8 changrStopdata[33+1];
extern u8 changrBuildTariffResponse[sizeof(ChargeTimeTariffResp)+1];
extern TimePeriod periods[48];
//uint8_t volatile g_Send_Flie_FinshFlg=0;///by cph 0722
extern  u8 Tasks_priority[14];///by cph 0730

extern u16 last_calculated_min ;
// extern u32 last_energies ;
// extern u8 is_first_time ;

//extern float calculate_fee( const DateTime* start, const DateTime* end ) ;
extern int calculate_fee( u8 *ptr_start_time, const u16 total_minutes, const float total_kwh, u32 *ptr_eleCost, u32 *ptr_servCost )  ; 
extern int calculate_fee_incremental( u8 *ptr_start_time, u32 now_energies, u32 *ptr_eleCost, u32 *ptr_servCost )  ;
extern int calculate_fee_total(  u32 now_energies, u32 *ptr_eleCost, u32 *ptr_servCost ) ;

char Filetype[13][15]=
{
	"scope",
	"electric",
	"state",
	"config",
	"error",
	" ",
	" ",
	" ",
	" ",
	"listen",
	"other"
	"adio"	
};

//extern char ReserveAddr[20];
//extern char ReservePort[20];///by cph 0729

__task void TaskGprsSendRecv(void);
int SendPublish(void);
//int PubackHandle(uint16_t msgid);//by cph 0731
int zlibCompress(char *fileBuffer, char *topic,int buflen);
//void zlibCompressSoe( char *fileBuffer, char *topic);//by cph 0729
u8 zlibCompressSoeAT( char *fileBuffer, char *topic);
int Send_Long_msg_4G(char *topic,int blen);///////by cph 0802

extern void PublishFailHandle(void);
extern void Update_Hour_fileNums(void);
extern void Read_Hour_fileNums(void);///by cph 0709
extern void Update_day_fileNums(void);
extern void Read_Days_fileNums(void);///by cph 0709

#if  1
void ChargeGun_IdleRebootCheck(uint8_t status, u32 tick) ; 
 int TCPConect(void);
 int TcpRecvAck( u8 *buf , u16 size );
 int InqTcpLinkStatus ( linkNum num , u16 *pSize ) ;
 int TcpRecData ( linkNum num , u8 *pdat, u16 *plen ) ;
 int TcpSendData ( linkNum num , u16 length , u8 *pdata, format param ) ;
 int CloseTcpLink ( linkNum num ) ;
 int CreateTcpLink ( linkNum num , char *addr , char *port ) ;
 int SetRecvMode ( aop n , format param ) ;
 int TcpTRANSData ( u16 length , u8 *pdata ) ;
 int CycInqIPStatus (void);
 int SwitchTcpTransMode(u8 mod);
 int close_tcp_trans_link(void);
 void tcpclose(void);
 //void TCPRECV(void);
 #endif

/*
*********************************************************************************************************
*	�� �� ��: TaskGprsSendRecv()
*	����˵��: 4Gģ�����ݷ�������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
__task void TaskGprsSendRecv(void)
{
	//int ret=0;
	// static u8 zlibCompress_fail=0;////by cph 0806
	// static u32 Connect_SendFailTime = 0;
	// static u32 Reset_SendFailTime = 0;
	// static u8 first_TimeFail = 0;

	u16 staCnt = 1;
	u8 cnt[6] = {0} , cntNumber = 0 , cyc_cnt = 0 , data_day = 0 ;
	u16 len = 0, freeBufSize, failCnt = 0, failCloesCnt = 0 ;
	int ret  = -1 , i ;
	u32 minter_cnt = 0, waittime = 0 , stoptim , tmp ;
	uint8_t gunStatusUppSta = 0 , is_frist_enter = 1 ;
	RTCDateTime now_RTCtime, last_RTCtime ;

	printf( ">>>>>Start TaskGprsSendRecv.[%d]\r\n", Tasks_priority[5] ) ; 
	waittime = sysTickGetTick() ;
	stoptim = waittime ; 
	Ctrl_LED_light( ONGREEN );

	while(1) 
	{ 
#if 1		
	#if 1

		if ( charginfo.tcpstatus == 0 ) 
		{
			// os_dly_wait(1000) ; 
			// ret = TCPConect() ; 
			// os_dly_wait(3000) ; 
			
			loginfunc() ;  
			TcpTRANSData(sizeof(changrlogin)-1, changrlogin) ; 
			DEBUGPRINT("loginfunc\r\n") ; 
			os_dly_wait(5000) ; 
			if ( charginfo.tcpstatus != 1 ) 
			{
				DEBUGPRINT("** ERROR : Not logged in to the server !!! && charginfo.tcpstatus = 1 \r\n") ; 
				charginfo.tcpstatus = 1 ;
			}
		}

		// if ( charginfo.tcpstatus != 1 ) 
		// { 
		// 	os_dly_wait(1000 * 3); 
		// 	goto BACK;
		// }

		if ( sysTickGetTick() - waittime >= 15 )  
		{
			if ( charginfo.loginRet == 1 ) 
			{
				cnt[0] += 1 ;
				cnt[2] += 1 ;
			}
			if ( charginfo.gunStatus == 2 )
			{
				cnt[1] += 1 ;
			}
			if ( charginfo.loginRet == 0 ) 
			{
				cnt[4] += 1 ;
			}
			if ( charginfo.gunStatus == 4 ) 
			{
				cnt[5]++ ;
			}
		#if (XK_TEST == 1)
			cnt[5] += 1; 
		#endif
			waittime = sysTickGetTick() ;
		}

		if ( charginfo.loginRet == 0 && cnt[4] == 6 ) 
		{ 
			loginfunc() ; 
			TcpTRANSData(sizeof(changrlogin)-1, changrlogin) ; 
			DEBUGPRINT("loginfunc\r\n") ; 
			cnt[4] = 0; 
		} 

	#if (XK_TEST == 1)
		if ( cnt[5] >= 10 ) 
	#else 
		if ( charginfo.loginRet == 1 && cnt[0] == 8 ) 
	#endif 
		{  
			faultLED = 0 ;
			heartbeatfunc() ; 
			TcpTRANSData(sizeof(changrheartbeat)-1, changrheartbeat) ; 
			DEBUGPRINT("heartbeatfunc : %d \r\n",  GetKeepLiveMinTim()) ; 
			cnt[0] = 0 ;
		}

		if ( charginfo.gunStatus == 2 && cnt[1] >= cntNumber ) 
		{ 
			DEBUGPRINT("Enter ### charginfo.gunStatus : %d\r\n" , charginfo.gunStatus) ;
		tsk_lock() ;
			if ( is_frist_enter ) 
			{ 
				if ( charginfo.postChargingElectricity == 0  && charginfo.preChargingElectricity > 0 ) 
				{ 
					charginfo.postChargingElectricity = charginfo.preChargingElectricity ;  
				} 
				for (cyc_cnt = 0; cyc_cnt <  3; cyc_cnt++)
				{
					if ( charginfo.postChargingElectricity < charginfo.preChargingElectricity ) 
					{
						tsk_unlock() ;

						os_dly_wait(1000) ;
						
						tsk_lock() ;
					}
					else 
						break;
				}
				if ( charginfo.postChargingElectricity < charginfo.preChargingElectricity ) 
				{
					charginfo.postChargingElectricity = charginfo.preChargingElectricity ;  
				}
				is_frist_enter = 0 ; 
			} 
			ret = calculate_fee_incremental( charginfo.startime, charginfo.postChargingElectricity, &charginfo.electricityCost, &charginfo.serviceCost ) ; 
			if ( ret == 0 ) 
			{
				charginfo.consumptionAmount = charginfo.electricityCost + charginfo.serviceCost ; 

				minter_cnt = conversion_time_func( charginfo.startime ) ; 
				// if ( ( minter_cnt > 0 ) && ( minter_cnt > charginfo.accumulatedChargingTime ) && ( minter_cnt < (charginfo.accumulatedChargingTime + 3)) ) 
				if ( ( minter_cnt > 0 ) && ( minter_cnt > charginfo.accumulatedChargingTime ) ) 
				{
					charginfo.accumulatedChargingTime = (u16) minter_cnt ;
				}

				record_charging_station_operational_data( (u8*)&charginfo, 0, sizeof(charginfo) ) ;  
			} 
			else if ( ret == 2 ) 
			{ 
				minter_cnt = conversion_time_func( charginfo.startime ) ; 
				// if ( ( minter_cnt > 0 ) && ( minter_cnt > charginfo.accumulatedChargingTime ) && ( minter_cnt < (charginfo.accumulatedChargingTime + 3)) ) 
				if ( ( minter_cnt > 0 ) && ( minter_cnt > charginfo.accumulatedChargingTime ) ) 
				{ 
					charginfo.accumulatedChargingTime = (u16) minter_cnt ; 
				} 
				record_charging_station_operational_data( (u8*)&charginfo, 0, sizeof(charginfo) ) ;  
			} 
		tsk_unlock() ; 

			DEBUGPRINT( "RealTimeInfo : accumulatedChargingTime [%d] chargingElectricity[%d] electricityCost[%d] serviceCost[%d] consumptionAmount[%d] \n" ,\
										charginfo.accumulatedChargingTime, charginfo.chargingElectricity, 			\
										charginfo.electricityCost, 				\
										charginfo.serviceCost, 					\
										charginfo.consumptionAmount ) ; 

			RealTimeInfo( &charginfo ) ; 
			TcpTRANSData( sizeof(changrrealtime)-1, changrrealtime ) ; 
			cnt[1] = 0 ; 
			cntNumber = 10 ; 
		} 

		if ( charginfo.gunStatus != gunStatusUppSta || cnt[2] == 33 ) 
		{ 
			DEBUGPRINT("ChargingGunStatus , charginfo.gunStatus : %d\r\n" , charginfo.gunStatus) ;
			if ( charginfo.gunStatus == 2 ) 
			{
				charginfo.connectStatus = 0x0001 ; 
			}
			if ( charginfo.gunStatus == 0 || charginfo.gunStatus == 1 )  
			{
				charginfo.connectStatus = 0x0000 ; 
			}
			ChargingGunStatus( charginfo.connectStatus, charginfo.gunStatus ) ; 
			TcpTRANSData( sizeof(changrstatus)-1, changrstatus ) ;	
			gunStatusUppSta = charginfo.gunStatus ; 
			cnt[2] = 0 ; 
		}  

		if ( charginfo.gunStatus == 3 ) 
		{ 
			DEBUGPRINT("billdataInfo \r\n") ; 
		tsk_lock() ;

			for ( cyc_cnt = 0 ; cyc_cnt <  3; cyc_cnt++ ) 
			{
				GetCP56Time2aFunc( charginfo.endtime, sizeof(charginfo.endtime) ) ;   
				minter_cnt = conversion_time_func( charginfo.startime ) ; 
				if ( ( minter_cnt > 0 ) && ( minter_cnt > charginfo.accumulatedChargingTime ) ) 
				{
					charginfo.accumulatedChargingTime = (u16) minter_cnt ; 
				}

				if ( charginfo.accumulatedChargingTime < 60 * 24 )
					break;
				else 
				{
					tsk_unlock() ;
					os_dly_wait(1000) ;
					tsk_lock() ;
				}
			}
			
			swapString( charginfo.preElectricityValue , charginfo.preChargingElectricity ) ;  

			if ( is_float_invalid(atm90e36ElecValue.kwhttli) || atm90e36ElecValue.kwhttli < 0.0f || atm90e36ElecValue.kwhttli > MAX_LEGAL_KWH ) 
			{
				charginfo.postChargingElectricity = charginfo.postChargingElectricity ; 
    		}
			else 
			{
				charginfo.postChargingElectricity =  ( u32 )round( atm90e36ElecValue.kwhttli * 1000 ) ; 	
			}

			swapString( charginfo.postElectricityValue , charginfo.postChargingElectricity ) ; 

			if ( charginfo.is_first_time != 1 ) 
			{
				calculate_fee_total( charginfo.postChargingElectricity, &charginfo.electricityCost, &charginfo.serviceCost ) ; 
				charginfo.consumptionAmount = charginfo.electricityCost + charginfo.serviceCost ;
				if ( charginfo.consumptionAmount < (u32)( charginfo.cumulative_costs / 10.0f ) ) 
				{
					charginfo.consumptionAmount = (u32)( charginfo.cumulative_costs / 10.0f ) ; 
				}
			} 

			if ( charginfo.consumptionAmount != 0 && charginfo.accumulatedChargingTime == 0 ) 
			{
				charginfo.accumulatedChargingTime = 1;			
			}

			billdataInfo(&charginfo) ; 

		tsk_unlock() ;

			TcpTRANSData(sizeof(changrbilldata)-1, changrbilldata) ; 
			if ( charginfo.firstPer !=  0 ) 
			{ 
				charginfo.firstPer = 0; 	
			} 
			cnt[5] = 0; 

			os_dly_wait(1000) ;
			relayPwrOff();
			os_dly_wait(1000) ;

			for ( i = 0 ; i < 4 ; i++ )
			{
				if ( charginfo.sendbillsucces != 1 )
				{
					TcpTRANSData(sizeof(changrbilldata)-1, changrbilldata) ;
				}
				else 
				{
					charginfo.sendbillsucces = 0 ;
					break ;
				}
				os_dly_wait(3000) ;
			}    
			i = 0;

		tsk_lock(); 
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

        	charginfo.peakChargingEnergy = 0 ;
        	charginfo.shoulderChargingEnergy = 0 ;
        	charginfo.flatChargingEnergy = 0 ;
        	charginfo.valleyChargingEnergy = 0 ;

			charginfo.chargingVoltage = 0 ;
			charginfo.chargingCurrent = 0 ;
			
			is_frist_enter = 1 ;
			record_charging_station_operational_data( (u8*)&charginfo, 0, sizeof(charginfo) ) ; 
		tsk_unlock(); 

			cntNumber = 0;

		} 

		if ( charginfo.gunStatus == 4 ) 
		{   
			//if ( charginfo.chargingVoltage > 2000 && charginfo.chargingCurrent > ( 2 * 100 ) ) 
			if ( charginfo.chargingCurrent > ( 2 * 100 ) ) 
			{
				DEBUGPRINT("charginfo.gunStatus == 4 charginfo.chargingVoltage %d  charginfo.chargingCurrent %d \r\n",  \
																						charginfo.chargingVoltage,  \
																						charginfo.chargingCurrent ) ; 
				os_dly_wait( 3000 ) ; 
				
				//if ( charginfo.chargingVoltage > 2000 && charginfo.chargingCurrent > ( 2 * 100) ) 
				if ( charginfo.chargingCurrent > ( 2 * 100 ) ) 
				{  
				tsk_lock(); 
					cnt[5] = 0; 
					GetCP56Time2aFunc( charginfo.startime, sizeof(charginfo.startime) ) ;  
					// charginfo.preMinuteCount = GetSysMinuteTim() ; 
					// DEBUGPRINT("_____ charginfo.gunStatus == 4  ----->  2   charginfo.preMinuteCount %d , start time %d:%d \r\n" , charginfo.preMinuteCount, charginfo.startime[2] , charginfo.startime[1]) ;
					if ( is_float_invalid(atm90e36ElecValue.kwhttli) || atm90e36ElecValue.kwhttli < 0.0f || atm90e36ElecValue.kwhttli > MAX_LEGAL_KWH ) 
					{
						charginfo.preChargingElectricity = charginfo.preChargingElectricity ; 
					}
					else 
					{
						charginfo.preChargingElectricity =  ( u32 )round( atm90e36ElecValue.kwhttli * 1000 ) ; 	
					}
					charginfo.gunStatus = 2 ; 
					Ctrl_LED_light( ONRED ); 
					record_charging_station_operational_data( (u8*)&charginfo.startime, (u16)offsetof(ChargInfo, startime), sizeof(charginfo.startime) ) ; 
					// record_charging_station_operational_data( (u8*)&charginfo.preMinuteCount, (u16)offsetof(ChargInfo, preMinuteCount), sizeof(charginfo.preMinuteCount) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
				tsk_unlock(); 
				} 
			} 
			else 
			{ 
				if ( cnt[5] < 2 ) 
				{ 
					GetCP56Time2aFunc( charginfo.startime, sizeof(charginfo.startime) ) ; 
				}

				if ( cnt[5] >= 120 )  
				{ 
					cnt[5] = 0; 
				tsk_lock();  
					charginfo.gunStatus = 3 ;  
					Ctrl_LED_light( ONGREEN );  
					record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
				tsk_unlock();	
				} 
			} 
		}   
		
		/* 
			Charging status is charging. Determine the stop condition : Is the current less than 0.1*100 ?  
		*/
		// if ( charginfo.gunStatus == 2 && charginfo.chargingVoltage > 2000 ) {
		if ( charginfo.gunStatus == 2 ) {	

			if ( charginfo.chargingCurrent < ( 0.1 * 100 ) ) 
			{
				os_dly_wait( 3000 );

				if ( charginfo.chargingCurrent < ( 0.1 * 100 ) ) {
					DEBUGPRINT(" charginfo.chargingCurrent < ( 0.1 * 100) \r\n") ;
				tsk_lock() ;
					relayPwrOff() ;
					charginfo.stopcharg = 0x01 ;
					charginfo.gunStatus = 3 ;
					Ctrl_LED_light( ONGREEN ) ;
					if ( charginfo.firstPer !=  0 ) 
					{ 
						charginfo.firstPer = 0 ;	
					}
					record_charging_station_operational_data( (u8*)&charginfo.stopcharg, (u16)offsetof(ChargInfo, stopcharg), sizeof(charginfo.stopcharg) ) ; 
					record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
					// record_charging_station_operational_data( (u8*)&charginfo.firstPer, (u16)offsetof(ChargInfo, firstPer), sizeof(charginfo.firstPer) ) ; 
				tsk_unlock() ;
				}
			}
			else if ( charginfo.chargingCurrent < ( 1 * 100) ) 
			{
				DEBUGPRINT(" charginfo.chargingCurrent < ( 1 * 100) \r\n") ; 
				if ( charginfo.firstPer == 0 ) 
				{
					charginfo.countdown = sysTickGetTick() ; 
					charginfo.firstPer = 1;	
				// tsk_lock() ;	
					// record_charging_station_operational_data( (u8*)&charginfo.countdown, (u16)offsetof(ChargInfo, countdown), sizeof(charginfo.countdown) ) ; 
					// record_charging_station_operational_data( (u8*)&charginfo.firstPer, (u16)offsetof(ChargInfo, firstPer), sizeof(charginfo.firstPer) ) ; 
				// tsk_unlock() ;
						
				} 
				else 
				{
					if ( sysTickGetTick() - charginfo.countdown > 600*30 ) 
					{ 
					tsk_lock();
						relayPwrOff();
						charginfo.stopcharg = 0x01 ; 
						charginfo.gunStatus = 3 ; 
						Ctrl_LED_light( ONGREEN );
						charginfo.firstPer = 0;
						record_charging_station_operational_data( (u8*)&charginfo.stopcharg, (u16)offsetof(ChargInfo, stopcharg), sizeof(charginfo.stopcharg) ) ; 
						record_charging_station_operational_data( (u8*)&charginfo.gunStatus, (u16)offsetof(ChargInfo, gunStatus), sizeof(charginfo.gunStatus) ) ; 
						// record_charging_station_operational_data( (u8*)&charginfo.firstPer, (u16)offsetof(ChargInfo, firstPer), sizeof(charginfo.firstPer) ) ; 
					tsk_unlock();		 
					}
				}		
			} 
			// else 
			// {
			// 	if ( charginfo.firstPer == 1 ) 
			// 	{
			// 		charginfo.firstPer = 0;	
			// 		// record_charging_station_operational_data( (u8*)&charginfo.firstPer, (u16)offsetof(ChargInfo, firstPer), sizeof(charginfo.firstPer) ) ; 
			// 	}
					
			// }
		}

		if ( charginfo.rateResrpFlag == 1 ) 
		{ 
			TcpTRANSData(sizeof(changrBuildTariffResponse)-1, build_charge_time_tariff_response()) ; 
			tsk_lock();
				charginfo.rateResrpFlag = 0;
			tsk_unlock();
		}

		ChargeGun_IdleRebootCheck( charginfo.gunStatus , stoptim );

	#endif

	#if 0

		if ( charginfo.tcpstatus == 0 ) {
			ret = TCPConect() ;
			if ( ret  == 0 ) {
				tsk_lock() ;	
				charginfo.tcpstatus = 1 ;
				tsk_unlock() ;
			}
			else 
				continue;
		}
		
		if ( sysTickGetTick() - waittime >= 50 ) { 

			waittime = sysTickGetTick();
			staCnt++;

			if ( staCnt == 2 ) {
				loginfunc();
				DEBUGPRINT("loginfunc\r\n");
				// DEBUGPRINT("cnt [%d].\r\n", sizeof(changrlogin)-1);
				// for (i=0;i<sizeof(changrlogin)-1;i++)
				// {
				// 	DEBUGPRINT("%02x ", changrlogin[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrlogin)-1, changrlogin);
			}

			if ( staCnt%3 == 0) {
				RealTimeInfo(&charginfo);
				DEBUGPRINT("RealTimeInfo\r\n");
				// DEBUGPRINT("changrrealtime cnt [%d].\r\n", sizeof(changrrealtime)-1);
				// for (i=0; i<sizeof(changrrealtime)-1; i++)
				// {
				// 	DEBUGPRINT("%02x ", changrrealtime[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrrealtime)-1, changrrealtime);
			}

			if ( staCnt%7 == 0) {
				ChargingGunStatus(0x0001,0x00);
				DEBUGPRINT("ChargingGunStatus\r\n");
				// DEBUGPRINT("changrstatus cnt [%d].\r\n", sizeof(changrstatus)-1);
				// for (i=0; i<sizeof(changrstatus)-1; i++)
				// {
				// 	DEBUGPRINT("%02x ", changrstatus[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrstatus)-1, changrstatus);	
			}

			if ( staCnt%8 == 0) {
				heartbeatfunc();
				DEBUGPRINT("heartbeatfunc\r\n");
				// DEBUGPRINT("changrstatus cnt [%d].\r\n", sizeof(changrheartbeat)-1);
				// for (i=0; i<sizeof(changrheartbeat)-1; i++)
				// {
				// 	DEBUGPRINT("%02x ", changrheartbeat[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrheartbeat)-1, changrheartbeat);	
			}

			if ( staCnt%9 == 0) {
				billdataInfo(&charginfo);
				DEBUGPRINT("billdataInfo\r\n");
				// DEBUGPRINT("changrbilldata cnt [%d].\r\n", sizeof(changrbilldata)-1);
				// for (i=0; i<sizeof(changrbilldata)-1; i++)
				// {
				// 	DEBUGPRINT("%02x ", changrbilldata[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrbilldata)-1, changrbilldata);	
			}

			if ( staCnt%10 == 0) {
				stopCharge();
				// DEBUGPRINT("changrStopdata cnt [%d].\r\n", sizeof(changrStopdata)-1);
				// for (i=0; i<sizeof(changrStopdata)-1; i++)
				// {
				// 	DEBUGPRINT("%02x ", changrStopdata[i]);
				// }
				// DEBUGPRINT("\r\n");
				TcpTRANSData(sizeof(changrStopdata)-1, changrStopdata);	
				
				staCnt = 0;
			}
		}
	#endif

		#if 0
		if ( sysTickGetTick() - inqtime >= 30 ) {
			inqtime = sysTickGetTick();
			ret = InqTcpLinkStatus( LINK_NUM , &freeBufSize );
			if ( ret ) {        
				failCnt++;	 
			}
			if ( failCnt > 3 ) {
				ret = CloseTcpLink( LINK_NUM );	
				if ( ret == 0 ) { 
					tcpSta = 0;
					DEBUGPRINT("CloseTcpLink set succes \r\n");
				}
				else 
					DEBUGPRINT("CloseTcpLink set failed \r\n");
			}
		}
		#endif 

#endif
		BACK:
		Feeddogflag = Feeddogflag | TASK_BIT_0;
		os_dly_wait(500);

    }
		#if 0	
			if((Transmodeflag==0) && (Connectflag==1))
			{
				first_TimeFail = 0;
				//if(OS_R_OK==os_mut_wait(Mutpublish,3000))	//���û�г�ʱ30s//by cph 0731
				//if(0)
				os_mut_wait(&Mutpublish,3000);	//���û�г�ʱ30s//by cph 0731
				{
					//DEBUGPRINT("Thead:4G Send ...\r\n");
					ret= SendPublish();
					if(ret==2)////send file fail.....
					{
						if(sysTickGetTick()>12000)///20mins...later..
						{
							//SYS_ERR_Log("Send file fail and reboot 4G module");///by cph 0811
							printf("20mins later,4G Link Close and reboot 4G module.id[%d].\r\n",Sendcount);
							//SystemReboot();
							PublishFailHandle();//by cph 0625
						}
						else
						{
							//SYS_ERR_Log("Send file fail and reboot 4G module.");
							printf("4G Link close,less 20mins.\r\n");
							PublishFailHandle();
						}
					}
					else if(ret ==3)
					{	////by cph 0806
						printf("zlibCompress file is error.[%d]\r\n",zlibCompress_fail+1);
						if(zlibCompress_fail++>= 10)///by cph 0913
						{
							zlibCompress_fail=0;///by cph 0811
							RTC_FLASH_MEM_Log("zlibCompress file is error or memory leak.");//by cph  0811
							SystemReboot();
						}
					}
					else if(ret == -2)////by cph 0721
						printf("Find file is error.\r\n");
					else if(ret == 1)
					{
						LED4_ON();
						delay_1ms(120);
						LED4_OFF();
						printf("Send one file is success.\r\n");
					}
					else 
						;
						//DEBUGPRINT("no file ...\r\n");
			  }
				os_mut_release(&Mutpublish);
				//printf("release Mutpublish.\r\n");
			}
			else
			{
				if(first_TimeFail == 0)
				{
					first_TimeFail = 1;
					Connect_SendFailTime = sysTickGetTick();
					Reset_SendFailTime = sysTickGetTick();
				}
				if(sysTickGetTick()-Reset_SendFailTime>18000) //0.5h����
				{
					printf("0.5h later,the net is err ,reboot system.id[%d]\r\n",Sendcount);
					SYS_ERR_Log("0.5h later,the net is err ,reboot system.");//by cph  0811
					SystemReboot();
				}		
				else if((sysTickGetTick()-Connect_SendFailTime>3000)&&(first_TimeFail == 1)) //5min��λ4Gģ��
				{
					printf("5mins later try once again for linking 4G.\r\n");///by cph  0811
					SYS_ERR_Log("5mins later try once again for linking 4G.");
					Connect_SendFailTime = sysTickGetTick();					
					os_mut_wait(&Mutpublish,1000);//10s	///by cph 0811
					PublishFailHandle();
					os_mut_release(&Mutpublish);
				}
				DEBUGPRINT("MQTT Server Disconnet��Cannot to Send:Transmode:%d,Connectflag:%d,id[%d]\r\n",Transmodeflag,Connectflag,Sendcount);
				//printf("The NET is error ,Reboot system.id[%d],id[%d]\r\n",Sendcount,Publishpacketid);
			}
		

		BACK:///by cph 0813
		Feeddogflag=Feeddogflag | TASK_BIT_0;
		os_dly_wait(100);///by cph 0906
		#endif 
    
}

/*****************************************
 * 私有函数：判断闰年（适配2000-2099年）
 * @param year: 年份（0~99，对应2000~2099）
 * @retval true=闰年，false=平年
 *****************************************/
static bool isLeapYear(uint8_t year)
{
    uint16_t fullYear = 2000 + year;
    // 闰年规则：能被4整除且不能被100整除，或能被400整除（2000-2099仅需判断4的倍数）
    return ((fullYear % 4 == 0) && (fullYear % 100 != 0)) || (fullYear % 400 == 0);
}

/*****************************************
 * 私有函数：获取指定月份的天数（考虑闰年）
 * @param month: 月份（1~12）
 * @param year: 年份（0~99，对应2000~2099）
 * @retval 月份天数（28/29/30/31），非法月份返回0
 *****************************************/
static uint8_t  getDaysOfMonth(uint8_t month, uint8_t year)
{
    switch(month)
    {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0; // 非法月份
    }
}

/*****************************************
 * 私有函数：计算"日期+1"后的真实日期（处理跨月/跨年）
 * @param currDay: 当前日期
 * @param currMonth: 当前月份
 * @param currYear: 当前年份（0~99）
 * @retval 日期+1后的真实日期（如31+1→1，28+1→29（闰年2月））
 *****************************************/
static uint8_t getNextDay(uint8_t currDay, uint8_t currMonth, uint8_t currYear)
{
    uint8_t maxDays = getDaysOfMonth(currMonth, currYear); // 复用之前的月份天数函数
    if (currDay >= maxDays)
    {
        return 1; // 月末，+1后为下月1号
    }
    else
    {
        return currDay + 1;
    }
}

/*****************************************
 * 公有函数：校验RTCDateTime时间的合法性
 * @param pCurrTime: 当前时间指针（不可为NULL）
 * @retval true=时间合法，false=时间非法
 *****************************************/
bool RTC_CheckTimeValid(const RTCDateTime *pCurrTime)
{
    // 1. 空指针校验
    if (pCurrTime == NULL)
    {
        return false;
    }

    // 2. 基础字段范围校验
    if (pCurrTime->bSeconds > 59)        return false; // 秒：0~59
    if (pCurrTime->bMinutes > 59)        return false; // 分：0~59
    if (pCurrTime->bHours > 23)          return false; // 时：0~23
    if (pCurrTime->bMonths < 1 || pCurrTime->bMonths > 12) return false; // 月：1~12
    if (pCurrTime->bYears > 99)          return false; // 年：0~99
    // if (pCurrTime->bTimeZone < -12 || pCurrTime->bTimeZone > 13) return false; // 时区：-12~+13
    // if (pCurrTime->bWeekdays > 6)        return false; // 星期：0~6

    // 3. 日期合法性（匹配当月天数）
    uint8_t maxDays = getDaysOfMonth(pCurrTime->bMonths, pCurrTime->bYears);
    if (pCurrTime->bDays < 1 || pCurrTime->bDays > maxDays)
    {
        return false;
    }

    // // 4. 昨日字段（非核心，简单范围校验）
    // if (pCurrTime->uYesterday > maxDays) return false;
    // if (pCurrTime->uYesterdayMonth < 1 || pCurrTime->uYesterdayMonth > 12) return false;
    // if (pCurrTime->uYesterdayYear > 99)  return false;

    return true;
}
/*****************************************
 * 定时重启逻辑
 *****************************************/
void ChargeGun_IdleRebootCheck(uint8_t status, u32 tick)
{
	u32 stoptim = tick ; 

    // 1. 基础条件校验：充电枪空闲 + 达到检查间隔
    if ((status != GUN_STATUS_IDLE) ||
        (U32_AbsDiff(sysTickGetTick(), stoptim) < CHECK_INTERVAL_MS))
    {
        return; // 不满足条件，直接返回
    }

    // 2. 读取RTC时间并校验合法性
    RTCDateTime now_RTCtime = {0};
    uint8_t rtcRet = RTC_GetDateTime(&now_RTCtime);
    if (rtcRet != 0) // 0=RTC读取成功且时间合法
    {
        // 日志：RTC读取失败/时间非法
        printf("RebootCheck: RTC read fail, ret=%d\r\n", rtcRet);
        // stoptim = sysTickGetTick(); // 更新检查时间，避免频繁进入
        return;
    }

    // 3. 校验RTC时间字段合法性（双重保障）
    if (!RTC_CheckTimeValid(&now_RTCtime))
    {
        printf("RebootCheck: RTC time invalid, day=%d, month=%d, year=%d\r\n",now_RTCtime.bDays, now_RTCtime.bMonths, now_RTCtime.bYears);
        // stoptim = sysTickGetTick();
        return;
    }

    // 4. 判断是否为凌晨3点（核心时间条件）
    if (now_RTCtime.bHours != TARGET_REBOOT_HOUR)
    {
        stoptim = sysTickGetTick(); // 更新检查时间
        return;
    }

    // 5. 读取历史重启日期（加锁保护，避免多任务竞态）
    uint8_t data_day = 0;
    
	tsk_lock(); 
    uint8_t readRet = ReadRebootTime(&data_day);
    tsk_unlock();
    
	if (readRet != 0)
    {
        // 读取失败，默认初始化重启日期为当前日期
        printf("RebootCheck: ReadRebootTime fail, init to current day=%d\r\n", now_RTCtime.bDays);
        tsk_lock();
        SaveRebootTimeFunc(&now_RTCtime.bDays);
        tsk_unlock();
        stoptim = sysTickGetTick();
        return;
    }

	// 6. 校验日期（检查日期合法性）
	uint8_t max_day = getDaysOfMonth(now_RTCtime.bMonths, now_RTCtime.bYears);
	
	if ( data_day < 1 || data_day > max_day )
	{
		// 日期非法或未初始化，默认初始化日期为当前日期
        // printf("RebootCheck: ReadRebootTime fail, init to current day=%d\r\n", now_RTCtime.bDays);
        tsk_lock();
        SaveRebootTimeFunc(&now_RTCtime.bDays);
        tsk_unlock();
        stoptim = sysTickGetTick();
        return;
	}

	if ( data_day == now_RTCtime.bDays )
	{
		// 同一日，不重启
    	stoptim = sysTickGetTick();
    	return;
	}

    // 6. 校验日期（处理跨月边界）
    // uint8_t expectDay = getNextDay(data_day, now_RTCtime.bMonths, now_RTCtime.bYears);
    // if (expectDay != now_RTCtime.bDays)
    // {
    //     // 未到次日，不重启
    //     stoptim = sysTickGetTick();
    //     return;
    // }

    // 7. 执行重启前准备
    // 7.1 保存新的重启日期（加锁保护）
    tsk_lock();
    SaveRebootTimeFunc(&now_RTCtime.bDays);
    tsk_unlock();

    // 7.2 释放资源（工业级必备：关闭外设、保存数据）
    // CloseChargeGunPeriph(); // 关闭充电枪相关外设
    // SaveSysConfig();        // 保存系统配置

    // 7.3 可靠延时（替代os_dly_wait，避免被打断）
    uint32_t delayStart = sysTickGetTick();
    while (U32_AbsDiff(sysTickGetTick(), delayStart) < REBOOT_DELAY_MS);

    // 7.4 记录重启日志（可选，如写入Flash）
    printf("RebootCheck: trigger reboot at %04d-%02d-%02d %02d:00\r\n", RTC_YEAR_BASE + now_RTCtime.bYears, now_RTCtime.bMonths, now_RTCtime.bDays, TARGET_REBOOT_HOUR);

    // 7.5 执行重启（此函数执行后不会返回）
    MicrocontrollerReboot();

    // 8. 理论上不会执行到这里，更新stoptim（容错）
    stoptim = sysTickGetTick();
}

int  Get_Publish_topic(int Topic_type)///by cph 0721
{
	//MQTTString topicString = MQTTString_initializer;
	/*�����ļ����;���Publish������*/
	switch(Topic_type)
	{
		case MONITOR_DATA:
		case FILE_RS485_ADI0:	
			sprintf(publishtopic,"eems/td/adio/%s",SID);
			break;			
		case FILE_SCOPE:
			sprintf(publishtopic,"eems/td/scope/%s",SID);
			break;
		case FILE_ELECTRICAL:
		case FILE_RS485_ELECTRIC:
			sprintf(publishtopic,"eems/td/electric/%s",SID);
			break;
		case FILE_STATE:
			sprintf(publishtopic,"eems/td/log/%s",SID);
			break;
		case FILE_CONFIG:
			sprintf(publishtopic,"eems/td/log/%s",SID);
			break;
		case FILE_ERROR:
			sprintf(publishtopic,"eems/td/log/%s",SID);
			break;
		case FILE_RS485LISTEN:
			sprintf(publishtopic,"eems/td/listen/%s",SID);
			break;
		case FILE_OTHER:
			sprintf(publishtopic,"eems/td/other/%s",SID);
			break;
		case ERRORMSG:
			sprintf(publishtopic,"eems/td/log/%s",SID);
			break;
		case FILE_SOE:
			sprintf(publishtopic,"eems/td/soe/%s",SID);
			break;
		case FILE_RECOGU:
			sprintf(publishtopic,"eems/td/appliance/%s",SID);
			break;	
			//hzl 07.08	
		case FILE_WORKSHOP:	
			sprintf(publishtopic,"eems/td/workshop/%s",SID);	
			break;			
		case FILE_TENMINDEV:			
			sprintf(publishtopic,"eems/td/appliance/%s",SID);
			break;						
		case FILE_FIVEMINDEV:			
			sprintf(publishtopic,"eems/td/appliance/%s",SID);
			break;	
		default:
			{
				DeleteSendFile(Send_filePath);///by cph 0813
				return -1;
			}
	}
	return 0;

}
/*
*********************************************************************************************************
*	�� �� ��: SendPublish
*	����˵��: ��������
*	��    �Σ���
*	�� �� ֵ: -2-��ȡ�����ļ�ʧ��
			  -1-�ļ����ʹ���
			  1-���ͳɹ�
			  2-����ʧ��
			  2-��������ʧ��8���ļ�
			  3-ѹ��ʧ��
			  0-NO file.
*********************************************************************************************************
*/
int SendPublish(void)
{
	int sendtime=0;
	int buflen=0; 
	int topictype=254; 
	int ret =0;
	static uint16_t Sendfailtime=0;//by cph 0721

	//��ȡ���µ��ļ�//======================by cph 0810
	buflen=sizeof(publishBufCCM);
	memset((char *)publishBufCCM,0,READ_FILE_MAXBYTE);
	memset((char *)publishtopic,0,sizeof(publishtopic));///by cph 0916
	
	ret = GetLatestFile((char *)publishBufCCM,Send_filePath,&topictype);///0 ==find file...
	if(ret!= 0)
	{
		if(ret== -1)
		{
			printf("Find the file from nandflash is error.\r\n");
			return -2;//file  error
		}
		else 
			return 0;///no file...
	}
	else 
	;
	//=========================================
	//�����ļ����;���Publish������//
	ret = Get_Publish_topic(topictype);
	if(ret!=0)
	return -2;//file  error
	
	sendtime= zlibCompress((char *)publishBufCCM,(char *)publishtopic,buflen);///by cph 0804
	
	//�������-1������zlibѹ���쳣����Ҫ����ѹ����ֱ�ӷ��ء�
	//�������2����������ͶԴ�ʧ�ܡ�
	//��������������ѹ���ɹ�����Ҫɾ���ļ���
	if(sendtime== -1)
	 return 3;
	else if(sendtime>=ONEFILE_TRY_NUM)
	{
		Sendfailtime++;
		//��������3���ļ�ʧ��//
		if(Sendfailtime>=3)
		{
		Sendfailtime=0;
		return 2;
		}
		return 0;
	}
	else////send out file success and delete file...by cph 0810
	{	
		Sendfailtime = 0;
		//printf("SEND SUCCESS & Wait to Delete this file.\r\n");///by cph 0630
		DeleteSendFile(Send_filePath);
		#if FILE_COUNT_E2PROM
		tsk_lock();///by cph 0709
		//Read_Hour_fileNums();
		//Hours filenums...
		Update_Hour_fileNums();
		//Read_Hour_fileNums();
		/////days ...filenums
		Update_day_fileNums();
		tsk_unlock();
		#endif 
		return 1;	
	}
}
/*
*********************************************************************************************************
*	�� �� ��: PubackHandle
*	����˵��: ���մ���������Puback�ظ�
*	��    �Σ�msgid-Publish���ĵı��ı�ʶ��
*	�� �� ֵ: 
			  -2-��ʱδ�յ��ظ���
			  -1-�յ������ݸ�ʽ����
			  0-��ȷ�յ�Puback�ظ���
			  1-�յ��ı��ı�ʶ������
*********************************************************************************************************
*/
/*////by cph 0731
int PubackHandle(uint16_t msgid)
{
	unsigned char buf[20];
	int buflen=sizeof(buf);
	int ret;
	OS_RESULT result;
		unsigned char packettype=0;
		unsigned char dup=0;
		uint16_t packetid=0;	
	
	//�ȴ�ֱ���յ��ظ������ȴ�1S//
	result=os_evt_wait_and(0x0001,3000);
	if(result==OS_R_TMO)
	{
		DEBUGPRINT("��ʱδ�յ�puback\r\n");
		DEBUGPRINT("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
		return -2;
	}

	
	g_CountTime=0;
	ret=MQTTPacket_read(buf, buflen, transport_getdata);
	if (ret == PUBACK) 	
	{


		//���ȴ���4������puback֮����publish//
		if(g_NetRxCounter>4)
		{
			printf("puback����:%d\r\n",g_NetRxCounter);
			printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
			memcpy(confiBufCCM,g_NetRxBuffer+4,g_NetRxCounter-4);
			Publishflag=1;
		}
		
		g_NetReceiveState=0;
		MQTTDeserialize_ack(&packettype, &dup, &packetid, buf, buflen);
		
		Reset4GCOMData();
		g_CountTime=0;
		
		if(packetid==msgid)
			return 0;
		else
		{
			printf("����ID����:\r\n");
			printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
			return 1;
		}

	}
	else
	{
		printf("�յ����ݲ���puback\r\n");
		printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
		Reset4GCOMData();
		g_CountTime=0;
		return -1;
	}
		
}

*/

/*
*********************************************************************************************************
*	�� �� ��: PubackHandleSoe
*	����˵��: ���մ���������Puback�ظ�
*	��    �Σ�msgid-Publish���ĵı��ı�ʶ��
*	�� �� ֵ: 
			  -2-��ʱδ�յ��ظ���
			  -1-�յ������ݸ�ʽ����
			  0-��ȷ�յ�Puback�ظ���
			  1-�յ��ı��ı�ʶ������
*********************************************************************************************************
*/

/*///by cph 0731
int PubackHandleSoe(uint16_t msgid)
{
	unsigned char buf[20];
	int buflen=sizeof(buf);
	int ret;
	unsigned char packettype=0;
	unsigned char dup=0;
	uint16_t packetid=0;
	u32 waittime;

	waittime=sysTickGetTick();
	while(sysTickGetTick()-waittime<20);//�ȴ�1s
	
	Publishflag= 0;
	g_CountTime=0;
	ret=MQTTPacket_read(buf, buflen, transport_getdata);
	if (ret == PUBACK) 	
	{


		//���ȴ���4������puback֮����publish//
		if(g_NetRxCounter>4)
		{
			printf("puback����:%d\r\n",g_NetRxCounter);
			printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
			memcpy(confiBufCCM,g_NetRxBuffer+4,g_NetRxCounter-4);
			Publishflag=1;
		}
		
		g_NetReceiveState=0;
		MQTTDeserialize_ack(&packettype, &dup, &packetid, buf, buflen);
		
		Reset4GCOMData();
		g_CountTime=0;
		
		if(packetid==msgid)
			return 0;
		else
		{
			printf("����ID����:\r\n");
			printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
			return 1;
		}

	}
	else
	{
		printf("�յ����ݲ���puback\r\n");
		printf("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\r\n",\
				g_NetRxBuffer[0],g_NetRxBuffer[1],g_NetRxBuffer[2],g_NetRxBuffer[3],g_NetRxBuffer[4],\
				g_NetRxBuffer[5],g_NetRxBuffer[6],g_NetRxBuffer[7]);
		Reset4GCOMData();
		g_CountTime=0;
		return -1;
	}
		
}

*/
/*
*********************************************************************************************************
*	�� �� ��: zlibCompress
*	����˵��: ѹ���ļ�
*	��    �Σ�*fileBuffer��ѹ���ĵ�ַ��*topic ѹ�������⡣bufLen ѹ���ĳ���
*	�� �� ֵ: 
			  <3 : ���ͱ��ĳɹ������ҷ��س��Է��͵Ĵ���
			  -1��zlibѹ������

*********************************************************************************************************
*/

//uLongf deZipLen_tst=READ_FILE_MAXBYTE;
//char mallocBuffCCM_tst[READ_FILE_MAXBYTE];

int zlibCompress(char *fileBuffer, char *topic,int bufLen)
{
	
	uLong tlen=0;  
	//uLong blen=0;
	uLongf bflen=0;
//	int trySendtime;
	int ret =0;
	tsk_lock();
	//����ѹ��//
	memset(mallocBuffCCM,0,SEND_FILE_MAXBYTE);
	tlen=strlen((char *)fileBuffer);
	if(tlen==0)
	{
		memset(fileBuffer,0,bufLen);
		tsk_unlock();///by cph 0718
		printf("fileBuffer tlen=0.filename:%s.\r\n",Send_filePath);///by cph 0804
		return -1;
	}
	bflen = (uLongf) compressBound(tlen); 
	if(bflen==0)
	{
		memset(fileBuffer,0,bufLen);
		tsk_unlock();///by cph 0718
		printf("compressBound blen=0.\r\n");///by cph 0804
		return -1;
	}
	//printf("Before Compress =%s\r\n",fileBuffer);
	
	ret = compress((Bytef *)mallocBuffCCM, &bflen, (Bytef *)fileBuffer, tlen); 
	
	//printf("After Compress =%s\r\n",mallocBuffCCM);
	
	
	if((bflen==0)||(ret!=0))
	{
		memset(fileBuffer,0,bufLen);
		tsk_unlock();///by cph 0718
		if(bflen==0)
		printf("compress blen=0.\r\n");///by cph 0804
		if(ret!=0)
		{
			printf("compress ret!=0.ret[%d]\r\n",ret);///by cph 0807
		}
		
		return -1;
	}
	/*
	//by cph 0923--=========================================
	memset(mallocBuffCCM_tst,0,bufLen);
	deZipLen_tst = READ_FILE_MAXBYTE;
	ret= uncompress((Bytef *)mallocBuffCCM_tst,&deZipLen_tst,(Bytef *)(mallocBuffCCM), bflen);	
	if(ret==0)
	printf("****unCompress ok,len1[%d]len2[%d]\r\n",deZipLen_tst,tlen);
	//printf("unCompress :%s \r\n",mallocBuffCCM_tst);
	else
	printf("****unCompress fail,ret[%d]dst_len[%d]****\r\n",ret,deZipLen_tst);
	
	*/
	///by cph 0923===========================================
	///tsk_unlock();
	
	/*Publish����*/
	if(ATCONNECT==1)
	{
		//if((blen<1024)&&(blen>0))
		//ret= Send_Short_msg_4G(topic,blen);
		//else
		ret = Send_Long_msg_4G(topic,bflen);	
	}
	
	tsk_unlock();///by cph 0802
	
	memset(fileBuffer,0,bufLen);
	return ret ;
}



/*
void zlibCompressSoe(char *fileBuffer, char *topic)
{
	
  int len =0;
	MQTTString topicString = MQTTString_initializer;
	int buflen; 
	uLong tlen=0;  
	uLong blen=0;
  uint16_t soeID;
	
	//����ѹ��//
	tlen=strlen((char *)fileBuffer);
	blen = compressBound(tlen); 
	
	memset(mallocBuffCCM,0,SEND_FILE_MAXBYTE);
	tlen=strlen((char *)fileBuffer);
	blen = compressBound(tlen); 
	compress((Bytef *)mallocBuffCCM, &blen, (Bytef *)fileBuffer, tlen);

	//Publish����//
	topicString.cstring = topic;
	memset(ackBufferCCM,0,ACK_FILE_MAXBYTE);
	//ǿ�и�ֵID =1;
	soeID=Publishpacketid+1;
	len = MQTTSerialize_publish((unsigned char *)ackBufferCCM, buflen, 0, 1, 0, soeID, topicString, (unsigned char*)mallocBuffCCM, blen);
	//printf("the zlib  soe ack is %s\r\n",zlibBuffer);
	transport_sendPacketBuffer((unsigned char *)ackBufferCCM, len);
	PubackHandleSoe(soeID);///by cph 0622

}


*/

u8 zlibCompressSoeAT(char *fileBuffer, char *topic)
{
	
	uLong tlen=0; 
	uLong blen=0;
	u8 trytimes=0;
	int ret =0;//
	
	/*����ѹ��*/
	memset(mallocBuffCCM,0,SEND_FILE_MAXBYTE);
	tlen=strlen((char *)fileBuffer);
	if(tlen==0)////by cph 0730
	{
		memset(fileBuffer,0,tlen);////by cph 0928
		printf("tlen=0.\r\n");
		return 1;
	}
	blen = compressBound(tlen); 
	if(blen==0)////by cph 0730
	{
		memset(fileBuffer,0,tlen);////by cph 0928
		printf("compressBound.blen=0.\r\n");
		return 1;
	}
	ret = compress((Bytef *)mallocBuffCCM, &blen, (Bytef *)fileBuffer, tlen);
	if((blen==0)||(ret!=0))////by cph 0928
	{
		memset(fileBuffer,0,tlen);////by cph 0928
		if(blen==0)
		printf("compress blen=0.\r\n");///by cph 0804
		if(ret!=0)
		{
		printf("compress ret!=0.ret[%d]\r\n",ret);///by cph 0807
		}
		
		return 1;
	}

	//Publish����//
	memset(fileBuffer,0,tlen);
	sprintf((char *)fileBuffer,"AT+MQTTPUBS=0,1,\"%s\",%d",topic,(int)blen);
	for(trytimes=0;trytimes<ONEFILE_TRY_NUM+3;trytimes++)///by cph 0730
	{
		SendATCommand((char *)fileBuffer);
		Wait4GModuleAck(">");//by cph 0628
		SendPublishbuf((char *)mallocBuffCCM,blen);
		if(Wait4GModuleAck("OK")!=0)//by cph 0628
		{
			printf("wait ack is not OK.trytimes[%d]\r\n",trytimes);///by cph 0928
			continue;
		}
		else
			break;
	}
	if(trytimes>=ONEFILE_TRY_NUM+3)///by cph 0730
	{
	 	printf("****4G_AT return back msg fail.\r\n");
		return 1;
	}
	else
	{
		DEBUGPRINT("****4G_AT return back msg success.trytimes[%d]\r\n",trytimes);
		return 0;
	}
}

//////by cph 0731===============================

int Send_Long_msg_4G(char *topic,int blen)
{
		u8 trytimes=0;
		char fileBuffer[200]={0};
		
		//Publish---PUBS����//
		memset(fileBuffer,0,200);
		sprintf((char *)fileBuffer,"AT+MQTTPUBS=0,1,\"%s\",%d",topic,(int)blen);
		for(trytimes=0;trytimes<ONEFILE_TRY_NUM+2;trytimes++)///by cph 0730
		{
			SendATCommand((char *)fileBuffer);
			if(SIM_2GMODE==1)
			delay_1ms(300);
			if(Wait4GModuleAck(">")!=0)//by cph 0731
			{
			 printf("wait ack > error.trytimes[%d]\r\n",trytimes);///by cph 0831
			 continue;
			}
			SendPublishbuf((char *)mallocBuffCCM,blen);
			if(SIM_2GMODE==1)
			delay_1ms(1000);
			
			if(Wait4GModuleAck("OK")!=0)//by cph 0731
			{
				printf("wait ack is not OK.trytimes[%d]\r\n",trytimes);///by cph 0831
				continue;
			}
			else
			{
				printf("Send SUCCESS&Counts:[%d][%d][%d],topic��%s,Path_Name:%s\r\n",trytimes,Sendcount,blen,topic,Send_filePath);
				Sendcount++;
				if(Sendcount>=400000)//restart....210913...
				{
					__set_FAULTMASK(1); 	 
					NVIC_SystemReset();//����
				}
				break;
			}
		}
		if(trytimes>=ONEFILE_TRY_NUM+2)///by cph 0731
		{
			DEBUGPRINT(">>>>>Send_Long_msg_4G_file fail.\r\n");
			return 3;
		}
		else
		return 0;
}

#if  1

int SetRecvMode ( aop n , format param ) 
{
	int trytime;
	char attcp[20]={0};
 
	DEBUGPRINT("____Enter SetRecvMode.\r\n");

	sprintf(attcp,"AT+RECVMODE=%c,%c", n, param); 
	
	for(trytime=0;trytime<3;trytime++)
	{		
		SendATCommand(attcp);
		if(Wait4GModuleAck("OK")!=0)
			continue;
		else
			break;
	}
	
	if( trytime < 3 )
		return 0;
	else
		return 1;
}

int CreateTcpLink ( linkNum num , char *addr , char *port ) 
{
	int trytime; 
	char attcp[100]={0}; 

	DEBUGPRINT("____Enter CreateTcpLink.\r\n");
	sprintf(attcp, "AT+TCPSETUP=%c,%s,%s", num, addr, port );  
	
	for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		SendATCommand( attcp ); 
		if ( Wait4GModuleAck("OK") != 0 ) 
			continue; 
		else 
			break; 
	} 
	
	if ( trytime < 3 ) 
		return 0; 
	else 
		return 1; 
} 

int CreateTcpTransLink ( char *addr , char *port ) 
{
	int trytime; 
	char attcp[100]={0}; 

	DEBUGPRINT("____Enter CreateTcpTransLink.\r\n");
	sprintf(attcp, "AT+TCPTRANS=%s,%s", addr, port );  
	
	SendATCommand( attcp ); 
	// for ( trytime=0; trytime<3; trytime++ ) 
	// { 
		
	// 	if ( Wait4GModuleAck("OK") !  = 0 ) 
	// 		continue; 
	// 	else 
	// 		break; 
	// } 
	
	if ( trytime < 3 ) 
		return 0; 
	else 
		return 1; 
} 

int close_tcp_trans_link(void)
{
	// SendATCommand("AT+TRANSCLOSE") ; 
	int ret ;

	ret = _2GTCPTransClose();
	delay_1ms(2000) ; 

	return ret;
}

int CloseTcpLink ( linkNum num ) 
{
	int trytime; 
	char attcp[20]={0}; 

	DEBUGPRINT("____Enter CloseTcpLink.\r\n");

	sprintf(attcp, "AT+TCPCLOSE=%c", num); 
	
	for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		SendATCommand( attcp ); 
		if ( Wait4GModuleAck("OK") != 0 ) 
			continue; 
		else 
			break; 
	} 
	
	if ( trytime < 3 ) 
		return 0; 
	else 
		return 1; 
}

int TcpSendData ( linkNum num , u16 length , u8 *pdata, format param )   
{
	u8 trytime; 
	char attcp[30]={0}; 
	int cnt = 0;

	DEBUGPRINT("____Enter TcpSendData.\r\n");

	sprintf( attcp, "AT+TCPSEND=%c,%d,", num, length ); 
	
	for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		cnt = transport_sendPacketBuffer( attcp , strlen(attcp) );  
		DEBUGPRINT("cnt [%d].\r\n", cnt);
		cnt = transport_sendPacketBuffer( pdata , length );  
		DEBUGPRINT("cnt [%d].\r\n", cnt);

		memset(attcp, 0x00, sizeof(attcp)); 
		sprintf( attcp, ",%c\r\n", param ); 
		cnt = transport_sendPacketBuffer( attcp , strlen(attcp) ); 
		DEBUGPRINT("cnt [%d].\r\n", cnt);
		if ( Wait4GModuleAck("OK") != 0 ) 
			continue; 
		else 
			break; 
	} 
	
	if ( trytime < 3 ) 
		return 0; 
	else 
		return 1; 
}

int TcpTRANSData ( u16 length , u8 *pdata )   
{
	//u8 trytime; 
	//char attcp[30]={0}; 
	 int cnt = 0, i;

	//sprintf( attcp, "AT+TCPSEND=%c,%d,", num, length ); 
	
	//for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		//cnt = transport_sendPacketBuffer( attcp , strlen(attcp) );  
		//DEBUGPRINT("cnt [%d].\r\n", cnt);
		// cnt = transport_sendPacketBuffer( pdata , length );  
		UART6_DMA_Send( pdata, length );
		os_dly_wait(2000) ;

		// DEBUGPRINT( "____Enter TcpSendData send : %d \n ", length );
		// // DEBUGPRINT("length [%d].\r\n", length);
		// for (i=0;i<length;i++)
		// {
		// 	DEBUGPRINT("%02x ", pdata[i]);
		// }
		// DEBUGPRINT("\r\n");

		//memset(attcp, 0x00, sizeof(attcp)); 
		//sprintf( attcp, ",%c\r\n", param ); 
		//cnt = transport_sendPacketBuffer( attcp , strlen(attcp) ); 
		//DEBUGPRINT("cnt [%d].\r\n", cnt);
		//if ( Wait4GModuleAck("OK") != 0 ) 
		//	continue; 
		//else 
		//	break; 
	} 
	return 0;
	//if ( trytime < 3 ) 
	//	return 0; 
	//else 
	//	return 1; 
}

int TcpRecData ( linkNum num , u8 *pdat, u16 *plen ) 
{
	u8 *pDat = NULL, *pTmp = NULL;
	u16 len = 0, i ;

	if ( g_NetReceiveState ) 
	{
		DEBUGPRINT("____Enter TcpRecData.\r\n");
		for (i = 0; i<g_NetRxCounter; i++) {
			DEBUGPRINT("%c", g_NetRxBuffer[i]);	
		}
		DEBUGPRINT(".\r\n");

		pDat = (u8 *)strstr( g_NetRxBuffer, "+TCPRECV:" );
		if ( pDat != NULL )
		{
			DEBUGPRINT("\r\n%c .... \r\n", *pDat);

			len = atoi( pDat + strlen("+TCPRECV:") + 2 );	
			DEBUGPRINT("\r\n%d .... \r\n", len);
			*plen = len;
			pTmp = (u8 *)(strrchr( pDat, ',' ) + 1);
			memcpy(pdat, pTmp, len);
			return 0;
		}
	}

	return 1;
}

#endif

int CycInqIPStatus (void)
{
	int ret , i , cnt = 0;

	for (i=0; i<3; i++) {
		ret = SwitchTcpTransMode(1); 
		if ( ret != 1 )
			continue ;
		else
			break; 
	} 

	if ( ret != 1 )
		return -1;

	if ( ( charginfo.semInfo | 0xFD ) == 0xFF ) 
	{
		tsk_lock();
		charginfo.semInfo &= 0xFD ; 
		tsk_unlock(); 
	}

	for (i=0; i<3; i++) 
	{
		SendATCommand( "AT+IPSTATUS" ); 
		do
		{
			delay_1ms(1000);
		}
		while( ( ( charginfo.semInfo | 0xFD ) != 0xFF ) && ++cnt < 4 );  

		if ( cnt < 4 )
			break;
		else 
			continue;
	}

	if ( ( charginfo.semInfo | 0xFD ) != 0xFF )
		return -1;

	for (i=0; i<3; i++) {
		ret = SwitchTcpTransMode(0);
		if ( ret != 1 )
			continue ;
		else
			break; 
	} 

	if ( ret != 1 )
		return -1;
	
	return 1;
}


int SwitchTcpTransMode(u8 mod) 
{
	u8 cnt = 0;

	if ( ( charginfo.semInfo | 0xFE ) == 0xFF )
	{
		tsk_lock();
		charginfo.semInfo &= 0xFE ;
		tsk_unlock(); 
	}

	if ( mod == 1 ) 
	{
		SendATCommandNoEnter("+++") ;	
	} 
	else 
	{
		SendATCommandNoEnter("ATO") ;		
	}

	do
	{
		os_dly_wait( 1000 ) ;
	}
	while( ( ( charginfo.semInfo | 0xFE ) != 0xFF ) && ( ++cnt < 4 ) ) ; 
	
	if ( cnt < 4 )  
		return 1 ;
	else 
		return -1 ;
}

int InqTcpTransMode( void ) 
{
tsk_lock();	
	//if ( mod == 1 ) 
	{
		SendATCommandNoEnter  ("+++") ;	
		if ( Wait4GModuleAck("OK") != 0 ) 
		{
			DEBUGPRINT(" Send +++ failed !!! \r\n");
		}
		else 
		{
			DEBUGPRINT(" Send +++ succes !!! \r\n");
		}
	} 
	
	SendATCommand( "AT+IPSTATUS" ); 
	if ( Wait4GModuleAck("+IPSTATUS: CONNECT") != 0 ) 
	{
		DEBUGPRINT(" Send IPSTATUS failed !!! \r\n");
	}
	else 
	{
		DEBUGPRINT(" Send IPSTATUS succes !!! \r\n");
	}	

	SendATCommand("ATO") ;
	if ( Wait4GModuleAck("OK") != 0 ) 
	{
		DEBUGPRINT(" Send ATO failed !!! \r\n");
	}
	else 
	{
		DEBUGPRINT(" Send ATO succes !!! \r\n");
	}	
	
tsk_unlock(); 
}

int InqTcpLinkStatus ( linkNum num , u16 *pSize ) 
{
	char *pChar = NULL;
	int trytime; 
	int freeBufSize = 0;
	char attcp[50]={0}; 
	
	DEBUGPRINT("____Enter InqTcpLinkStatus.\r\n");

	sprintf( attcp, "AT+IPSTATUS=%c", num ); 
	
	for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		SendATCommand( attcp ); 

		memset((char *)attcp, 0x00, sizeof(attcp));

		if ( TcpRecvAck( attcp, sizeof(attcp) ) != 0 ) 
			continue; 
		
		if ( strstr( attcp, "+IPSTATUS:" ) == NULL ) 
			continue; 

		pChar = strstr( attcp, "CONNECT,TCP," ); 	
		
		if ( pChar == NULL )
			continue;
		else {
			freeBufSize = atoi( pChar + strlen("CONNECT,TCP,") ); 
			break;
		}															
	} 
	
	*pSize = (u16)freeBufSize; 

	if ( trytime < 3 ) 
		return 0; 
	else 
		return 1; 
}

int TcpRecvAck( u8 *buf , u16 size )
{
	u32 Starttime, waittime;
	int ret = 0;
	
	DEBUGPRINT("____Enter TcpRecvAck.\r\n");

	waittime = sysTickGetTick(); 
	while( sysTickGetTick() - waittime < 300 ) 
	{ 
		Starttime = sysTickGetTick(); 
		
		while( !g_NetReceiveState && (sysTickGetTick() - Starttime < (20*10)) );  
		Starttime = sysTickGetTick();

		while( sysTickGetTick() - Starttime < 5 ); 
		
		if ( g_NetReceiveState == 0 ) 
		{ 
			DEBUGPRINT("Get.ack.4G rev:null\r\n");  
			ret = 1; 
			goto _ret_ack; 
		} 
		else 
		{ 
			if (size > g_NetRxCounter)			
				memcpy(buf, g_NetRxBuffer, g_NetRxCounter); 
			else
				memcpy(buf, g_NetRxBuffer, size); 
			 
			DEBUGPRINT("TcpRecvAck : %.*s\r\n", g_NetRxCounter, g_NetRxBuffer);  

			ret = 0; 
			goto _ret_ack; 
		} 
	} 
	ret = 1; 

_ret_ack: 
	Reset4GModeRxBuffer(g_NetRxCounter);  
	return ret; 
}   

int TcpDisconect(void)
{
	int trytime, cnt = 0;

tsk_lock();
	charginfo.semInfo = 0;
tsk_unlock(); 

	for ( trytime=0; trytime<3; trytime++ ) 
	{ 
		SendATCommand( "AT+TRANSCLOSE" ); 
		do
		{
			os_dly_wait(1000);
		}
		while( charginfo.semInfo != 1 && ++cnt < 4 );
		
		if (charginfo.semInfo != 1)
			continue;
		else 
			break;															
	} 

	if ( charginfo.semInfo != 1 )
		return -1;
	else 
		return 1;
}

void tcpclose(void)
{
	DEBUGPRINT("____Enter tcpclose. +++ AT+TRANSCLOSE \r\n");

	SendATCommandNoEnter("+++");
	os_dly_wait(2000);
	SendATCommand( "AT+TRANSCLOSE" );
	os_dly_wait(2000); 
}

int TCPConect(void)
{
	char *pIP = "wkk5pqhj.dongtaiyuming.net"; 
	char *pPort = "48210";

	char *pBRIP = "111627hg4pz02.vicp.fun"; 
	char *pBRPort = "31054";

	int ret = -1;

	char *pIPWR = "192.168.1.25"; 
	char *pPORTWR = "12100";

	char *pIPQK = "124.71.69.104";
	char *pPORTQK = "1883";

	char *pIpXK = "124.71.69.104";
	char *pPortXK = "1883";

	DEBUGPRINT("____Enter TCPConect.\r\n");

#if (XK_TEST == 1)
	ret = CreateTcpTransLink( pIpXK, pPortXK );
#else
	// ret = CreateTcpTransLink( pIP, pPort );
	// ret = CreateTcpTransLink( pBRIP, pBRPort );
	ret = CreateTcpTransLink( pIPQK, pPORTQK );
#endif

	return ret;
	//CreateTcpTransLink( pIPWR, pPORTWR );

	// CreateTcpTransLink( pIP, pPort );

	// if ( tcpSta == 0 ) 
	// {
	// 	ret = SetRecvMode(active, hex);
	// 	if(ret==0)
	// 		DEBUGPRINT("SetRecvMode set succes \r\n");
	// 	else 
	// 		DEBUGPRINT("SetRecvMode set failed \r\n"); 

	// 	ret = CreateTcpLink( LINK_NUM, pIP, pPort);
	// 	if(ret==0) 
	// 	{
	// 		tcpSta = 1;
	// 		DEBUGPRINT("CreateTcpLink set succes \r\n");
	// 	}
	// 	else 
	// 		DEBUGPRINT("CreateTcpLink set failed \r\n");
	// }

	
}

void TCPTransFailedHandle(void)
{
	int ret =0;
	uint8_t tryAgain=5;
	u8 Sim_state=0;
	SYS_ERR_Log("TCP Trans Fail and 4G try to Connect again.");

	DEBUGPRINT("Net connect failed,Please reboot 4G.and Connect tcp server again.\r\n");
	DEBUGPRINT("GPRS_COM4 DeInit & Init...");
	GPRS_COM4DeInit();
	delay_1ms(100);
	GPRSCOM4Init();////uart4 close and init again .
	Reboot4GModule();	
	GPRS_Reset();
	delay_1ms(500);

_TRY_AGAIN:
	TcpDisconect();
	Sim_state = _4GModuleReadyToConnect();
	if(Sim_state==0)
	{
	 	//ret = ConnectServer_MQTT();
		PPPConnect();
	}
	else if((Sim_state == 2))
	{
		printf("SIM Card is no	data charges.\r\n");
	}
	else 
		printf("SIM Card is error.\r\n");

	DEBUGPRINT("MQTT AT.Server Link result[%d]\r\n",ret);
	if(((ret == 1 )||(ret == 2))&& (tryAgain>0))///by cph 0712
	{
		tryAgain -= 1;///by cph 0712
		goto _TRY_AGAIN;
	}
	else if(ret==0)///by cph 0811
	{
		printf("PublishFailHandle>>Connect MQTT Success again.\r\n");
		SYS_general_Log("Connect MQTT_Server success again.");
	}
}

void ReadChargInfoConfig(void)
{
	DEBUGPRINT("\r\n<<<<<<<  charginfo length : [%d]  charginfo.gunStatus : [%d] \r\n", sizeof(charginfo) , charginfo.gunStatus ) ; 

	get_charing_info_from_eeprom( &charginfo, sizeof(charginfo) ) ; 

	if ( charginfo.gunStatus > 4 ) 
	{
		charginfo.gunStatus = 0 ; 
	}

	DEBUGPRINT( "postChargingElectricity[%d] preChargingElectricity[%d] chargingElectricity[%d] last_energies[%d] is_first_time[%d]\r\n charginfo.gunStatus[%d]" ,  \
						charginfo.postChargingElectricity, charginfo.preChargingElectricity, charginfo.chargingElectricity,  \
						charginfo.last_energies, charginfo.is_first_time, charginfo.gunStatus  \
					  ) ; 

	if ( charginfo.gunStatus == 2 )				  
	{
		if ( charginfo.is_first_time == 0 )
			charginfo.is_first_time = 2 ;
	}

	charginfo.tcpstatus = 0;
	charginfo.loginRet = 0;
	charginfo.firstPer = 0;
}

int record_charging_station_operational_data( void* pdat, u16 offset, u16 data_len ) 
{
	int ret ; 

	// return 0 ; 

	charginfo.crc = data_validation_function( (u8*)&charginfo, sizeof(charginfo) - 2 ) ; 
	DEBUGPRINT("record_charging_station_operational_data : CRC : %d \r\n" , charginfo.crc) ;  
 
	ret = save_charing_info_to_eeprom( (u8*)pdat, offset, data_len ) ; 
	if ( ret != 0 )   
		DEBUGPRINT( "record_charging_station_operational_data : save_charing_info_to_eeprom : data : failed!!! \r\n" ) ;  
	 
	if ( ( offset != 0 ) || ( data_len != sizeof(charginfo) ) ) 
	{ 
		ret = save_charing_info_to_eeprom( (u8*)&charginfo.crc, (u16)offsetof(ChargInfo, crc), sizeof(charginfo.crc) ) ; 
		if ( ret != 0 ) 
			DEBUGPRINT( "record_charging_station_operational_data : save_charing_info_to_eeprom : CRC :failed!!! \r\n" ) ; 
	} 
 
	return 0; 
}

//////by cph 0731===============================


