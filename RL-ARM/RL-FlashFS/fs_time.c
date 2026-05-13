



/*----------------------------------------------------------------------------
 *      RL-ARM - FlashFS
 *----------------------------------------------------------------------------
 *      Name:    FS_TIME.C 
 *      Purpose: File System Time Support Functions
 *      Rev.:    V4.70
 *----------------------------------------------------------------------------
 *      This code is part of the RealView Run-Time Library.
 *      Copyright (c) 2004-2013 KEIL - An ARM Company. All rights reserved.
 *---------------------------------------------------------------------------*/

#include <RTL.h>
#include "PCF8563_driver.h"

/*----------------------------------------------------------------------------
 *      FS Time Functions
 *----------------------------------------------------------------------------
 *  Required functions for File System Time Support
 *   - U32 fs_get_time ()
 *   - U32 fs_get_date ()
 *---------------------------------------------------------------------------*/

static unsigned char RTC_GetDateTime_FS(RTCDateTime *pStruct)
{
	unsigned char err, trytime;
	unsigned char bSeconds, bMinutes, bHours, bDays, bMonths, bYears, bWeekdays;
	
	//if(g_TskCreate_success ==1)///by cph 0721
	//tsk_lock();
	for(trytime=0; trytime<10; trytime++)
	{
		err=0;
		if(RTC_GetSeconds(&bSeconds))
			err++;
		if(RTC_GetMinutes(&bMinutes))
			err++;
		if(RTC_GetHours(&bHours))
			err++;
		if(RTC_GetDays(&bDays))
			err++;
		if(RTC_GetMonths(&bMonths))
			err++;
		if(RTC_GetYears(&bYears))
			err++;
		if(RTC_GetWeekdays(&bWeekdays))
			err++;	
		if(err == 0)
		{
			pStruct->bSeconds = bSeconds;
			pStruct->bMinutes = bMinutes;
			pStruct->bHours = bHours;
			pStruct->bDays = bDays;
			pStruct->bMonths = bMonths;
			pStruct->bYears = bYears;
			pStruct->bWeekdays = bWeekdays;
			break;
		}		
	}
	if(((pStruct->bYears<18) || (pStruct->bYears>37)))
	{	
		//printf(">>>FS_RTC read out time error.\r\n");///by cph 0813
		return 1;//by cph 813
	}
	else
	{
		//printf(">>>FS_RTC read out time ok.\r\n");///by cph 0813
		return 0;
	}
	

}


/*--------------------------- fs_get_time -----------------------------------*/

U32 fs_get_time (void) 
{
  /* Return Current Time for FAT File Time stamp. */
	U32 h,m,s,time;
	RTCDateTime tim;
   u8 ret =0;///by cph 0813
  ret = RTC_GetDateTime_FS(&tim);///by cph 0813
  /* Modify here, add a system call to read RTC. */
  /* Hours:   0 - 23 */
  /* Minutes: 0 - 59 */
  /* Seconds: 0 - 59 */
  if(ret ==0)
  {
  h = tim.bHours;
  m = tim.bMinutes;
  s = tim.bSeconds;
  }
  else///by cph 0813
  {
	  h = 01;
	  m = 01;
	  s = 0;
  }
  time = (h << 16) | (m << 8) | s;
  return (time);
}


/*--------------------------- fs_get_date -----------------------------------*/

U32 fs_get_date (void) 
{
  /* Return Current Date for FAT File Time stamp. */
  U32 d,m,y,date;
  RTCDateTime tim;
  u8 ret =0;
 ret= RTC_GetDateTime_FS(&tim);
  /* Modify here, add a system call to read RTC. */
  /* Day:   1 - 31 */
  /* Month: 1 - 12 */
  /* Year:  1980 - 2107 */
  if(ret==0)

  {
  d = tim.bDays;
  m = tim.bMonths;
  y = tim.bYears+2000;
  }
  else///by cph 0813
  {
	  d = 01;
	  m = 01;
	  y = 21+2000;
  }
  
  date = (y << 16) | (m << 8) | d;
  return (date);
}


/*----------------------------------------------------------------------------
 * end of file
 *---------------------------------------------------------------------------*/




