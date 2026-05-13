#ifndef _485UART_H_
#define _485UART_H_

#include "stm32f4xx.h"
#include "stm32f4xx_usart.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "sys.h"
#include "stdio.h"
#include <stdlib.h>
#include <string.h>
#include "crc16.h"
#include "init.h"
#include "GlobalDefine.h"
#include "RTL.h"
#include "poolchunk.h"


#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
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
	
#define USART6RECV_BUF_LEN 100
#define MODBUS_UART_COMM USART6	
	
//ֻ��Ҫ���ƽ��ռ��ɣ����Ͳ���Ҫ����
#define RS485_RECV_MODE_ENABLE  GPIO_ResetBits(GPIOB,GPIO_Pin_9)//RECV_Eable()
#define RS485_RECV_MODE_DISABLE GPIO_SetBits(GPIOB,GPIO_Pin_9) //RECV_Disable()
//#define ALIGN_UP(x, a)              ((x+a-1)&(~(a-1)))
//#define ALIGN_BACK(x, a)            ((a) * (((x) / (a))))
#define UART5RECV_BUF_LEN 100

//modbus
/*
*Modbus?RTU???????????????3.5??????????
*??????????????3.5????????,
*???????????????????????????????
*/ 
/*
*------------------------------------------------------------------
* start bit   |  device addr |   command |  CRC    |    end bit   |
*------------------------------------------------------------------
* T1-T2-T3-T4 |     8Bit     |    8bit   | 16Bit   |  T1-T2-T3-T4 |
*------------------------------------------------------------------
*/
/*
*???????:??????????,
*??????3.5????????,
*????????????????,T1-T2-T3-T4????????3.5????????,
*??????????????????
*/
//crc table!
//0x10 command register
#define SET_DEVICE_ADDR_REG		(u16)0x0000
#define SET_UART_BAUNDRATE_REG 	(u16)0x0001
#define SET_HARM_NUMBER_REG 	(u16)0x0002
//0x03 command register
#define A_PHASE_VOL_REG 	(u16)0x0000
#define B_PHASE_VOL_REG		(u16)0x0004
#define C_PHASE_VOL_REG		(u16)0x0008
#define A_PHASE_CUR_REG		(u16)0x000C
#define B_PHASE_CUR_REG		(u16)0x0010
#define C_PHASE_CUR_REG		(u16)0x0014

#define FREQ_REG			(u16)0x004A
#define AB_ANGLE_DVAL_REG	(u16)0x004E
#define BC_ANGLE_DVAL_REG	(u16)0x0052
#define CA_ANGLE_DVAL_REG	(u16)0x0056
#define TEMP_DVAL_REG		(u16)0x005A

#define A_PHASE_VOL_ANGLE_REG 	(u16)0x005E
#define B_PHASE_VOL_ANGLE_REG 	(u16)0x0062
#define C_PHASE_VOL_ANGLE_REG 	(u16)0x0066

#define ALL_HARD_POWER_REG 		(u16)0x0098
#define A_PHASE_HARD_POWER_REG 	(u16)0x009C
#define B_PHASE_HARD_POWER_REG 	(u16)0x00A0
#define C_PHASE_HARD_POWER_REG 	(u16)0x00A4

#define ALL_WASTED_POWER_REG 		(u16)0x00A8
#define A_PHASE_WASTED_POWER_REG 	(u16)0x00AC
#define B_PHASE_WASTED_POWER_REG 	(u16)0x00B0
#define C_PHASE_WASTED_POWER_REG 	(u16)0x00B4

#define ALL_STTL_POWER_REG 		(u16)0x00B8
#define SA_POWER_REG 			(u16)0x00BC
#define SB_POWER_REG 			(u16)0x00C0
#define SC_POWER_REG 			(u16)0x00C4

#define ALL_COSSTTL_POWER_REG 	(u16)0x00C8
#define COSA_POWER_REG 			(u16)0x00CC
#define COSB_POWER_REG 			(u16)0x00D0
#define COSC_POWER_REG 			(u16)0x00D4

#define ALL_KWHTTLI_POWER_REG 	(u16)0x0106
#define KWHAI_POWER_REG		(u16)0x010A
#define KWHBI_POWER_REG 		(u16)0x010E
#define KWHCI_POWER_REG		(u16)0x0112

#define ALL_KWHTTLE_POWER_REG 	(u16)0x0116
#define KWHAE_POWER_REG			(u16)0x011A
#define KWHBE_POWER_REG 		(u16)0x011E
#define KWHCE_POWER_REG			(u16)0x0122

#define ALL_KVARHTTLI_POWER_REG 	(u16)0x0126
#define KVARHAI_POWER_REG			(u16)0x012A
#define KVARHBI_POWER_REG			(u16)0x012E
#define KVARHCI_POWER_REG			(u16)0x0132

#define ALL_KVARHTTLE_POWER_REG 	(u16)0x0136
#define KVARHAE_POWER_REG			(u16)0x013A
#define KVARHBE_POWER_REG			(u16)0x013E
#define KVARHCE_POWER_REG			(u16)0x0142

#define ALL_KVAHTTL_POWER_REG 		(u16)0x0146
#define KVAHA_POWER_REG				(u16)0x014A
#define KVAHB_POWER_REG				(u16)0x014E
#define KVAHC_POWER_REG				(u16)0x0152


#define ALL_FUNDPTTL_POWER_REG 		(u16)0x0184
#define FUNDA_POWER_REG				(u16)0x0188
#define FUNDB_POWER_REG				(u16)0x018C
#define FUNDC_POWER_REG				(u16)0x0190

#define ALL_HARMPTTL_POWER_REG 		(u16)0x0194
#define HARMPA_POWER_REG			(u16)0x0198
#define HARMPB_POWER_REG			(u16)0x019C
#define HARMPC_POWER_REG			(u16)0x01A0

#define ALL_FUNDKWHTTLI_POWER_REG 	(u16)0x01D2
#define FUNDKWHAI_POWER_REG			(u16)0x01D6
#define FUNDKWHBI_POWER_REG			(u16)0x01DA
#define FUNDKWHCI_POWER_REG			(u16)0x01DE

#define ALL_FUNDKWHTTLE_POWER_REG 	(u16)0x01E2
#define FUNDKWHAE_POWER_REG			(u16)0x01E6
#define FUNDKWHBE_POWER_REG			(u16)0x01EA
#define FUNDKWHCE_POWER_REG			(u16)0x01EE

#define ALL_HARMKWHTTLI_POWER_REG 	(u16)0x01F2
#define HARMKWHAI_POWER_REG			(u16)0x01F6
#define HARMKWHBI_POWER_REG			(u16)0x01FA
#define HARMKWHCI_POWER_REG			(u16)0x01FE

#define ALL_HARMKWHTTLE_POWER_REG 	(u16)0x0202
#define HARMKWHAE_POWER_REG			(u16)0x0206
#define HARMKWHBE_POWER_REG			(u16)0x020A
#define HARMKWHCE_POWER_REG			(u16)0x020E

#define HARM2IA_REG 	(u16)0x0240
#define HARM3IA_REG		(u16)0x0244
#define HARM4IA_REG		(u16)0x0248
//..
#define HARM32IA_REG	(u16)0x0338

//.....
//device address 

#define BYTECOUNT_16bit 1
#define BYTECOUNT_8bit  0

#define RS485_RX_BUFSIZE	1024
#define RS485_TX_BUFSIZE	512
typedef struct{
	uint8_t RxBuf[RS485_RX_BUFSIZE];
	uint16_t RxCount;
	uint8_t RxNewFlag;
	
	uint8_t TxBuf[RS485_TX_BUFSIZE];
	uint16_t TxCount;
}RS485BUFF_T;

typedef struct{
	uint32_t baudrate;		/* USART_BaudRate */
	uint16_t wordlength;	/* USART_WordLength */
	uint16_t parity;		/* USART_Parity */
	uint16_t stopbits;		/* USART_StopBits */
	uint16_t timeout;		/* com timeout (ms)*/
}RS485CONFIG_T;

typedef  struct
{
	float ua;
	float ub;
	float uc;
	float ia;
	float ib;
	float ic;		
	float pttl;	
	float pa;
	float pb;
	float pc;
	float kwhttli;	
}SLAVE485_VALUE;

/*�ⲿ����*/
extern uint8_t volatile _485Revflag;
extern RS485BUFF_T g_t485Buff;
extern RS485CONFIG_T g_t485Config;

extern uint8_t _232Revflag;
extern RS485BUFF_T g_t232Buff;
extern S_485_PARAMETER	modbusParameter;
extern SLAVE485_VALUE Rs485EleStru;
/*��������*/	
void RS485COM6Init(void);
void RS485COM6ReConfig(void);
int uart6TxData(void* data,int len);
void clear485rxbuf( u16 len ) ;
void RS485COM6ReConfig(void);
void UART6_DMA_Send(uint8_t *buf, uint16_t len);

extern void Lcd_COM3Init(void);
extern int Uart3TxData(void* data,int len);
extern void Uart3_SendToGUI(u8 *send,u16 len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
