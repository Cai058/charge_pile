/******************************************************************************

  Copyright (C), 2001-2011, DCN Co., Ltd.

 ******************************************************************************/

#ifndef __PCF8563_DRIVER_H__
#define __PCF8563_DRIVER_H__

#include "I2C_driver.h"
#include "timer.h"
#include "Globaldefine.h"

#define	PCF8563DRIVER	extern


typedef struct
{
	unsigned char uYesterday;
	unsigned char uYesterdayMonth;
	unsigned char uYesterdayYear;
	unsigned char bSeconds;
	unsigned char bMinutes;
	unsigned char bHours;
	unsigned char bDays;			// 1~31
	unsigned char bMonths;			// 1~12
	unsigned char bYears;			// 0~99, 0 for 2000
	unsigned char bWeekdays;
	signed char bTimeZone;		// UTC -12~+13
}RTCDateTime;


//----------------------------------------------------------------------
// 3. Functions Definitions
//----------------------------------------------------------------------
PCF8563DRIVER unsigned char RTC8563_Init(void);
PCF8563DRIVER unsigned char RTC_SetDefaultDateTime( void );
PCF8563DRIVER unsigned char RTC_SetSeconds(unsigned char bSeconds);
PCF8563DRIVER unsigned char RTC_GetSeconds(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetMinutes(unsigned char bMinutes);
PCF8563DRIVER unsigned char RTC_GetMinutes(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetHours(unsigned char bHours);
PCF8563DRIVER unsigned char RTC_GetHours(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetWeekdays(unsigned char bWeekdays);
PCF8563DRIVER unsigned char RTC_GetWeekdays(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetDays(unsigned char bDays);
PCF8563DRIVER unsigned char RTC_GetDays(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetMonths(unsigned char bMonths);
PCF8563DRIVER unsigned char RTC_GetMonths(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_SetYears(unsigned char bYears);
PCF8563DRIVER unsigned char RTC_GetYears(unsigned char *bpReadData);
PCF8563DRIVER unsigned char RTC_GetDateTime(RTCDateTime *pStruct);

PCF8563DRIVER void  RTC_SetDateTime(RTCDateTime *pStruct);
PCF8563DRIVER void  sDateAdd(RTCDateTime *pTime, signed char bShiftDays);
PCF8563DRIVER void  sTimeConvert(RTCDateTime *pSysTime, unsigned int* pUTC, unsigned char mode);
PCF8563DRIVER unsigned char sWeekDay(RTCDateTime *pTime);

extern void SystemReboot(void);

PCF8563DRIVER unsigned char RTC_GetDateTime_first(RTCDateTime *pStruct);
PCF8563DRIVER void  RTC_SetDateTime_first(RTCDateTime *pStruct);////by cph 0727


#endif 
