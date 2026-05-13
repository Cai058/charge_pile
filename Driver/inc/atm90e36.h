#ifndef __ATM90E36_H_
#define __ATM90E36_H_

#include <stdio.h>
#include "stm32f4xx_gpio.h"
#include "eepromHandle.h"


#define PSTARTTH		0x35
#define PPHASETH		0x38
#define	MMODE1			0x34
#define	PHIA			0x48
#define	PHIB			0x4A	
#define	PHIC			0x4C
#define	GAINA			0x47
#define	GAINB			0x49
#define	GAINC			0x4B
#define CONFIGSTART		0x30
#define	CALSTART		0x40
#define	HARMSTART		0x50
#define	ADJSTART		0x60
#define	PLCONSTH		0x31	
#define	PLCONSTL		0x32
#define	SYSSTATUS0		0x01
#define	UGAINA			0x61		
#define	IGAINA			0x62
#define	UGAINB			0x65		
#define	IGAINB			0x66
#define	UGAINC			0x69		
#define	IGAINC			0x6A
#define M90E36_MODEVALUE  0x8765
#define M90E36_MODE_CAL   0x5678

/*����ĺ�������*/	
extern void spiM90E36Init(void);
extern void ATM90e36a_Write(u16 u16Dat,u16 addr);
extern u16 ATM90e36a_Read(u16 addr);
extern u16 ATM90e36a_Read_WithCheck(u16 addr);
extern u16 ATM90e36a_ReadKwh(u16 addr);
extern void M90e36_setParameter(void);
extern void M90e36_setCalMode(void);
extern uint8_t ATM90E36_ResetEnergy(void) ; 
/*���������ĺ���*/	
extern int ReadHardWare_Version(void);///by cph 0609
#endif

