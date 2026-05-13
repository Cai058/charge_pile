#ifndef __TASKGRPSSENDRECV_H
#define __TASKGRPSSENDRECV_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "MQTT_Handle.h"
#include "stm32f4xx.h"
#include "poolchunk.h"
#include "zlib.h"
#include "GetLatestDocumemt.h"
#include "transport.h"
#include "timer.h"	

/*�궨��*/
#define READ_FILE_MAXBYTE   (11*1024)//(9*1024)///by cph 0910
#define SEND_FILE_MAXBYTE   (7*1024)
#define ACK_FILE_MAXBYTE    (2*1024)

#define LINK_NUM   (ZERO + 0x30)      //  0 ~ 5 ;  max : 5     

// 宏定义：增强可读性和可维护性
#define GUN_STATUS_IDLE        0       // 充电枪空闲状态
#define CHECK_INTERVAL_MS      30*60*10  // 检查间隔：30分钟
#define TARGET_REBOOT_HOUR     3       // 目标重启小时：凌晨3点
#define REBOOT_DELAY_MS        1000    // 重启前延时（ms）
#define RTC_YEAR_BASE          2000    // RTC年份基准：0=2000年


typedef enum { 
    passive = 48,  //������ȡ
    active        //��������
} aop;

typedef enum { 
    ascii = 48,    
    hex 
} format;

typedef enum {
    ZERO = 0,
    ONE_1,
    TWO_2,
    THREE,
    FOUR,
    FIVE
} linkNum;

extern u8 tcpSta; 

/*���������ⱻ���õı����ͺ���*/
extern __task void TaskGprsSendRecv(void) ;
extern void ReadChargInfoConfig(void) ; 
///extern void zlibCompressSoe( char *fileBuffer, char *topic);///by cph 0729
extern u8 zlibCompressSoeAT( char *fileBuffer, char *topic) ;
extern int zlibCompress(char *fileBuffer, char *topic,int buflen) ;
extern unsigned char publishBufCCM[READ_FILE_MAXBYTE];
extern unsigned char mallocBuffCCM[SEND_FILE_MAXBYTE];
extern unsigned char ackBufferCCM[ACK_FILE_MAXBYTE];

/*�ⲿ����*/
//extern uint8_t NANDErrorflag;
extern uint8_t Error_flag;///by cph 0810
//extern char Errormsg[2048];///by cph 0810
extern char  Errorpcsmsg[10][256] SDRAM;
extern uint32_t count_errormsg;
//extern OS_MUT Mutsenddata;
extern int g_CountTime;
///extern uint8_t UpdateCommand;///by cph 0812
extern void SystemReboot(void);
extern int NandFlash_format(void);
extern uint8_t simIsReady;
extern int GetFile_index;////by cph 0721
extern void Device_Net_State_log(void);//by cph 0715
extern int record_charging_station_operational_data( void* pdat, u16 offset, u16 data_len ) ; 

#endif



