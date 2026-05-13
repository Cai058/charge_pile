#ifndef __RTC_H__
#define __RTC_H__
#include <RTL.h>

void bsp_InitRtc(void);
RL_TIME  GetTime(void);
int SetRTCTime(char *Rtime);


#endif
