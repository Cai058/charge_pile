#ifndef __GLOBALDEFINE_H
#define __GLOBALDEFINE_H
#include "stm32f4xx.h"

#ifdef   SHARE_GLOBAL
#define  GLOBAL_SHARE
#else
#define  GLOBAL_SHARE  extern
#endif


#ifndef u8
typedef unsigned char u8;
#endif

#ifndef u16
typedef unsigned short u16;
#endif

#ifndef u32
typedef unsigned int u32;
#endif

#define PRODUCTION_IP			1			////production_ip_port  
#define CMD_4G_COUNTS			4			///by cph 0629
#define FILE_COUNT_E2PROM		0 			////by cph 0722
#define SHIDIAN_SPI   			1			// by cph ...1===old stm32board,0=new GD32borad...
#define SIM_2GMODE				0

/*��ش�ӡ*/
#define DEBUGPRINTF
#ifdef DEBUGPRINTF
	#define DEBUGPRINT(fmt,args...)	printf(fmt,##args)
#else
	#define DEBUGPRINT(fmt,args...)	/*do nothing*/
#endif

/*��ش�ӡ*/
//#define EVENTPRINTF
#ifdef EVENTPRINTF
	#define EVENTPRINTF(fmt,args...)	printf(fmt,##args)
#else
	#define EVENTPRINTF(fmt,args...)	/*do nothing*/
#endif

//#define DEBUGGUIPRINTF
#ifdef DEBUGGUIPRINTF
	#define GUIPRINTF(fmt,args...)	printf(fmt,##args)
#else
	#define GUIPRINTF(fmt,args...)	/*do nothing*/
#endif

//#define DEBUG485PRINTF
#ifdef DEBUG485PRINTF
	#define _485PRINTF(fmt,args...)	printf(fmt,##args)
#else
	#define _485PRINTF(fmt,args...)	/*do nothing*/
#endif


////by cph ---20210609----boardware version--///
#define G060_5A_SHIDIAN 		0x11
#define G060_2_400A_SHIDIAN		0x12
#define G061_5A_ANDIAN			0x13   
#define G061_2_400A_ANDIAN		0x14

#define G060_5A_SHIDIAN_LCD 	0x15
#define G060_2_400A_SHIDIAN_LCD	0x16
#define G061_5A_ANDIAN_LCD		0x17   
#define G061_2_400A_ANDIAN_LCD	0x18



////by cph ---20210609----boardware version--///
//by cph  software version ��//0609
//#define	TD_SOFT_VERSION			"V1.0.2_G06X"
extern  char TD_SOFT_VERSION[30];///by cph 0622


#define SAVER_LC_CNTER  8 //��ʱ������

#define ATCONNECT 		1

GLOBAL_SHARE uint8_t	HWVersion;
GLOBAL_SHARE float BigCTGain;
GLOBAL_SHARE float MaxCurthreshold;


/*ƽ����ѹ������У׼����*/
#define UA_CAL_VALUE  36604
#define UB_CAL_VALUE  36535
#define UC_CAL_VALUE  36561

#define IA_CAL_VALUE  15805
#define IB_CAL_VALUE  15788
#define IC_CAL_VALUE  15793


/*����ģʽ*/
#define NORMALMODE 		0x0A
#define TESTMODE		0x0B
#define RTCWRONGMODE	0x0C

/*ʱ����Դ*/
#define USERTCTIME		0x0E
#define USENETTIME		0x0F

/*�澯��״̬*/
#define _2GMODULEERROR	0xE0
#define RTCTIMEWRONG	0xE1
#define NOMCTD			0xE2

/*ʹ����̫������*/
//#define USEETH

#define RLTCPHANDLEEVT	0x0001

/*2G/4Gģ��*/
#define N10				0x10
#define N720			0x72

/*�ļ����Ͷ���*/
#define FILE_SCOPE				1
#define FILE_ELECTRICAL			2  
#define FILE_STATE				3
#define FILE_CONFIG				4
#define FILE_ERROR				5
#define FILE_REV_CTNUM			6
#define FILE_REV_485MODE		7
#define FILE_REV_ADSCOPEPARA	8
#define FILE_RS485_ELECTRIC    	9
#define FILE_RS485_ADI0    		10
#define FILE_RS485LISTEN 		11
#define FILE_OTHER				12
#define FILE_REV_SAVEINTERVAL	13
#define ERRORMSG				14
#define MONITOR_DATA			15
#define FILE_SOE				16
#define FILE_PARAMS_CONFIG 		17
#define FILE_TENMINDEV			18//#define FILE_PHASE_A1		18 //10Min���豸
#define FILE_FIVEMINDEV   		19//#define FILE_PHASE_B1		19//5Min���豸
#define FILE_DIDOCONFIG			20////by zl 0716
#define FILE_RECOGU				21
#define FILE_RECOGUCONFIG 		22
#define FILE_WORKSHOP 			23
#define FILE_DATAKEY			24////by zl 0716
#define FILE_IPPORT				25
#define FILE_ELECONFIG	     	26////by zl 0716
#define ERRORMSG_STATE			27////by cph 0914

#define CONFIGDIR 				"N0:\\Config"
#define CTNUMFILE				"CTNum.txt"
#define _485MODEFILE			"485Mode.txt"
#define ADSCOPEPARAFILE			"ADScopeConfig.txt"
#define SAVEFILEINTERVAL		"SaveFileInterval.txt"
#define	PARAMS_CONFIG 			"ParamsCofing.txt"
#define DIDOCONTROLCONFIG 		"DIDOConfig.txt"
#define RECOGUCONFIG			"RecogConfig.txt"
//#define DSTPATH   "N0:\\DataPack"
#define SendPack  				"N0:\\DataPack"
#define Rs485Pack 				"N0:\\RS485Pack"
#define ScopePack 				"N0:\\ScopePack"
#define SendPath 				"N0:\\SendData"
#define TenDevPath	"N0:\\TenMinDev"	//#define PathA1 "N0:\\PhaseA1Data"//����485�Զ�����Ѱ������������·��
#define FiveDevPath	"N0:\\FiveMinDev"	//#define PathB1 "N0:\\PhaseB1Data"
#define	RecongU					"N0:\\RecongUData"
#define	WorkShop				"N0:\\WorkShopData"
#define DATAKEYCONFIG 			"DataKeyConfig.txt"    ///by zl 0716
#define IPPORTCONFIG 			"IpPortConfig.txt"
#define ELECONFIG 				"ElectricConfig.txt"  ///by zl 0716

#define LOGPath 				"N0:\\log"
#define SCOPEPath  				"N0:\\ScopeData"
#define Rs485DateDirKey 		"R"
#define ScopeDateDirKey 		"S"

/*����оƬ��ض���*/
#define METER_THREE					3
#define METER_TWO					2
#define HARM_NUMBER  				32

/*eeprom��ַ����*/
/*eeprom��ַ����*/
#define SID_ADDRESS 							(0*64)
#define MODBUS_INFORMATION_ADDRESS  			(1*64)
#define ATM90E36_CAL_PARA_ADDRESS	   			100
#define LEAKCURREN_REF_VOL          			(5*64)
#define ENERGY_BLOAC_1_NUMBER      				(6*64)
#define SAVE_ENERGY_1_ADRESS					(7*64)

#define CHECK_CHARING_INFO_ADDR    				(10*64)
#define CHARING_INFO_ADDR    					(10*64 + 1)

#define CABLI_PARA_ADDR          				(175*64)

#define NANDFLASH_FORMAT_FLAG					(200*64)
#define SOECONFIG_ADDR							(202*64)
#define PARAMS_ADDR								(207*64)

#define HAREWARE_ARRD							(209*64)

#define MAXDEMANDPOWER_ADDR						(210*64)
#define MAXDEMANDKWH_ADDR						(215*64)

#define UPGRADEFLAG_ADDR						(220*64)
#define UPGRADEFLAGSPARE_ADDR					(221*64)
 
#define OVER_LC_ADDR							(223*64)

#define Hour_fileNums							(224*64)///by cph 0709
#define Days_fileNums							(225*64)///by cph 0709
#define POINTID_ADDR							(226*64)///by zl 0716

#define SYSTEMREBOOT_ADDR						(255*64)	
#define WACTHDOG_ADDR							(255*64+15)			
#define REBOOT_TIME_ADDR						(255*64+15+15)	
#define REBOOT_TIME_LEN							1


#define SID_ADDRESS_LEN 						11
#define ATM_CAL_PARA_LEN						24
#define ENERGY_LEN								80
#define SAVE_EERPROM_ENEGGY_LEN					96
#define CABLI_PARA_AD_LEN        				48
#define MAX_WRITE_NUMBER						100000
#define WRITE_EEPROM_ERR_CNTER   				50

#define CONST_1_100								0.01f
#define CONST_1_1000							0.001f

#ifndef TRUE
#define TRUE  1
#endif
	
#ifndef FALSE
#define FALSE 0
#endif

//adio С��ɼ���غ궨��
#define SQRT_TWO 		1.414f
#define PULL_UP_VOL 	1.25f
#define REF_AD_VOL 		2.5f
#define MAX_AD_VALUE 	4095.0f
#define ZERO_AD_VALUE 	2046.0f
#define AD_GAIN 		10.0f
#define AD2_GAIN 		6.2f
#define CONSTONT_1000 	1000.0f
#define AD_RES_VALUE 	200.0f
#define LK_GAIN 		1000.0f//800.0f  //2000.0f 
#define WAVE_CNTER 		10 //С�ڵ���40



/*485ͨѶ��ض���*/
#define MODBUS_INFORMATION_LEN 		   6
#define WRITE_EEPROM_ERR_CNTER   	   50
#define _485MASTER_MODE				   0xB0
#define _485SLAVE_MODE				   0xB1

/*GUI����*/
#define   UART_REPLY				0xD6
#define   CALIBRATION_UI     		0xD7
#define   CALIBRATION_KWH_ABC  		0xD8
#define   CALIBRATION_ANGLE_ABC  	0xD9
#define   SET_MCTD					0xDA
#define   SAVE_CAL_PARA				0xDB
#define   COMMIT_CAL_PARA			0xDC
#define   START_TEST_BARE_BOARD		0xDD
#define   COMMIT_VERSON				0xDE
#define   CLEAN_CAL_PATAMTER		0xDF
#define   GET_ATM_CAL_PATAMTER    	0x90
#define   GET_AD_CAL_PATAMTER     	0x91
#define   SIX_CALIB_220V_3A			0x92
#define   SIX_CALIB_110V_3A			0x93
#define   HARDWARE_VERSION			0x94
#define   DEFAULT_ATM_CAL_VALUE   	0x95 		
#define   TEST_EEPROM_GUI         	0x96
#define	  REBOOT_ST					0x97
#define   DELETE_MCTD				0x98
#define   COMMIT_ADCALPARA			0x99
#define	  SAVE_ADCAL_PARA			0x9A
#define   CALIBRATION_ADSCOPE     	0x9B
#define   CALIBRATION_LEAKCURRENT   0x9C
#define   DEBUG_HARDWARE    		0x9D
#define   FORMAT_NANDFLASH   		0x9E

/*AD¼����ֵ����*/
#define		CT3MINVOLTHREHOLD		187.0f
#define		CT3MAXVOLTHREHOLD		253.0f

#define		CT3MINVOLTHREHOLD_100V		67.0f
#define		CT3MAXVOLTHREHOLD_100V		49.0f
	
#define		CT2MINVOLTHREHOLD		85.0f
#define		CT2MAXVOLTHREHOLD		115.0f	
	
#define		MINCURTHREHOLD			0


#define		CT3VOLCHANGETHREHOLD		50.0f
#define		CT2VOLCHANGETHREHOLD		25.0f
#define		BIG_CURCHANGETHREHOLD		20.0f
#define		SMALL_CURCHANGETHREHOLD		1.0f

/*���������ж���ֵ*/
#define		CTNUM2UB			30.0f
#define		CTNUM2UAB			50.0f
#define		CTNUM2UCB			50.0f
#define		CTNUM2IB			0.1f
//485�궨��
#define PROTOCOL_MODBUS		0
#define PROTOCOL_DLT645		1
#define PROTOCOL_CUSTOMIZE 	2

#define WORKMODE_SLAVE		0
#define WORKMODE_POLL		1
#define WORKMODE_LISTEN		2


#define TASK_BIT_0	 (1 << 0)  //��������
#define TASK_BIT_1	 (1 << 1)  //��������
#define TASK_BIT_2	 (1 << 2)  //��������
#define TASK_BIT_3	 (1 << 3)  //��ʱ
#define TASK_BIT_4	 (1 << 4)  //AD¼��
#define TASK_BIT_5	 (1 << 5)  //AD¼������
#define TASK_BIT_6	 (1 << 6)  //485����
#define TASK_BIT_7	 (1 << 7)  //�¼���¼
#define TASK_BIT_8	 (1 << 8)  //DIDO

#define TASK_BIT_ALL (TASK_BIT_0 | TASK_BIT_1 | TASK_BIT_2 | TASK_BIT_3 |TASK_BIT_6|TASK_BIT_7|TASK_BIT_8)

#define	METER_NUMBER	10//���ʮ���ӱ�
#define ONE 1
#define TWO 2

//©��������
#define LCCOMPENSATE	1.05f


//ʶ��U
#define DEVICENUM_RECONGU	16	//�豸����

#define  MAX_LEGAL_KWH   1000000.0f 

/*���������ṹ��*/
typedef struct
{
	float ua;
	float ub;
	float uc;
	float ia;
	float ib;
	float ic;	
	float freq;
	float angua;
	float angub;	
	float anguc;
	float panga;
	float pangb;	
	float pangc;	
	float temperature;
	
	float pttl;	
	float pa;
	float pb;
	float pc;
	float qttl;
	float qa;
	float qb;
	float qc;		
	float sttl;
	float sa;
	float sb;
	float sc;	
	
	float costtl;
	float cosa;
	float cosb;	
	float cosc;	
	
	float kwhttli;
	float kwhai;
	float kwhbi;
	float kwhci;
	float kwhttle;
	float kwhae;
	float kwhbe;
	float kwhce;	
	float kvarhttli;
	float kvarhai;
	float kvarhbi;
	float kvarhci;
	float kvarhttle;
	float kvarhae;
	float kvarhbe;
	float kvarhce;
	float kvahttl;
	float kvaha;
	float kvahb;
	float kvahc;
	
	float fundia;
	float fundua;
	float fundib;
	float fundub;
	float fundic;
	float funduc;

	float fundpttl;
	float fundpa;
	float fundpb;
	float fundpc;
	float harmpttl;
	float harmpa;
	float harmpb;
	float harmpc;
	
	float THD[6];//
	float ubl;
	float ibl;
	
	float harmNumberIa[32];
	float harmNumberIb[32];	
	float harmNumberIc[32];	
	float harmNumberUa[32];
	float harmNumberUb[32];	
	float harmNumberUc[32];		

	float tempVale[2];
		
}S_ATM90E36_COMM_VALUE;

typedef unsigned short INT16U;                   /* Unsigned 16 bit quantity                           */
typedef signed   short INT16S;                   /* Signed   16 bit quantity                           */

typedef  struct 
{
 INT16U   uaGrain;
 INT16U   ubGrain;
 INT16U   ucGrain;	
 INT16U   iaGrain;
 INT16U   ibGrain;
 INT16U   icGrain;	
 INT16U   kwhaGrain;
 INT16U   kwhbGrain;
 INT16U   kwhcGrain;		
 INT16S   angleaGrain;
 INT16S   anglebGrain;
 INT16S   anglecGrain;		
}S_ATM_CAL_PARA;

/*AD¼�������ṹ��*/
typedef  struct 
{
	uint8_t en_scope;
	uint8_t en_timingscope;
	uint8_t harm;
	u16 scop_limit;
	float	umin;
	float 	umax;
	float	urate;
	float 	ugap;
	float 	imax;
	float	irate;
	float 	igap;
	float	fmin;
	float 	fmax;
}S_ADSCOPE_PARA;

/*485ͨѶ�ṹ��*/
typedef  struct 
{
 INT16U   slaveID;
 INT16U   baudRate;
 INT16U   harmNumber;
}S_485_PARAMETER;

/*pid mtid lid��*/
typedef struct
{
	u16 CompanyID;
	u16 MonitorID[3];//������һ��MonitorID ����֪��һ�� ʶ�����3��
	u16 PointID[3];//������һ��pointID ��������� "A" "B" "C"�����һ��
	u16 LocationID[8];//���8�� temp1 temp2 temp3 temp4 rc1 rc2 switch1 switch2 һ��Ϊ6��  temp1 temp2 temp3 temp4 rc1 switch1
}
DEVICESTRUCTURE;/////by zl 0716


/*����оƬ��ر�������*/
GLOBAL_SHARE S_ATM90E36_COMM_VALUE 		atm90e36ElecValue;
//GLOBAL_SHARE S_ATM_CAL_PARA		   		atm90E36CalPara;
//GLOBAL_SHARE S_ATM90E36_ENERGY_VALUE	atm90336EnergyValue;

/*
typedef struct
{
	u8 hour;
	u8 min;
	u8 second;
}DIDO_WORKTIME;
*/
//GLOBAL_SHARE DIDO_WORKTIME StartWorkTime;
//GLOBAL_SHARE DIDO_WORKTIME StopWorkTime;
GLOBAL_SHARE u8 DidoEnable;

/*AD¼������*/
GLOBAL_SHARE S_ADSCOPE_PARA	adscopePara;

GLOBAL_SHARE u8 PaStatus;										
GLOBAL_SHARE u8 PbStatus;
GLOBAL_SHARE u8 PcStatus;
GLOBAL_SHARE u8 CTNumber;
GLOBAL_SHARE float SaveCabliData[12];
GLOBAL_SHARE u8 Eeprom_Cabli;

GLOBAL_SHARE float StandardU[3];
GLOBAL_SHARE float StandardI[3];
GLOBAL_SHARE u8  Pb820MCTD[12];

/*DIDOAI����ز���*/
GLOBAL_SHARE float Temp[4];
GLOBAL_SHARE float AiValue[3];
GLOBAL_SHARE float residualCur;
GLOBAL_SHARE u8 DI[3];
GLOBAL_SHARE u8 DO[3];
GLOBAL_SHARE float AI[3];
/*485ͨѶ��ر�������*/
//GLOBAL_SHARE S_485_PARAMETER	modbusParameter;
GLOBAL_SHARE u8 _485Mode;

GLOBAL_SHARE u32 Savemeterinterval;		//meter�ļ�����ʱ����
GLOBAL_SHARE u32 SavemeterintervalCpy;
GLOBAL_SHARE u32 Saveharminterval;		//г���ļ�����ʱ����
GLOBAL_SHARE float Powermaxdemand;	//�����������
GLOBAL_SHARE float Kwhmaxdemand;	//����������
GLOBAL_SHARE char Powerupdatetime[30];
GLOBAL_SHARE char Kwhupdatetime[30];

GLOBAL_SHARE uint8_t Workmode;	//����ģʽ

GLOBAL_SHARE uint8_t _485communicateflag;
GLOBAL_SHARE uint8_t Slave485Working;	/*ȫ�ֱ�־��������ΪCS12�ӻ�����ʱ����Ϊ1*/

GLOBAL_SHARE uint8_t _2GType;

GLOBAL_SHARE unsigned int Freq;
GLOBAL_SHARE unsigned int Wavepoints;

GLOBAL_SHARE u16 leakCurrenRefVol;


GLOBAL_SHARE u8 readLeakageCurrentFlag;
GLOBAL_SHARE float fLeakCurrent;

GLOBAL_SHARE float averageRC;
GLOBAL_SHARE volatile u16 aiWaveCnter;///by cph 0807


GLOBAL_SHARE char phaseScope[10];
GLOBAL_SHARE char phaseScopeHis[10];
GLOBAL_SHARE char phaseScopeCpy[10];
GLOBAL_SHARE char faultType[10];
GLOBAL_SHARE char faultTypeHis[10];
GLOBAL_SHARE char faultTypeCpy[10];
GLOBAL_SHARE u16 scopeIndex;
GLOBAL_SHARE float overRCnumberTHR;

GLOBAL_SHARE int ChildPT[10];		//�����ct��� ���10��
GLOBAL_SHARE int ChildCT[10];		//�����pt���


#endif

