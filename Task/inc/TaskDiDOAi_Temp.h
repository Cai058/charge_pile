#include "DiDoAi.h"
#include "RTL.h"
#include "GlobalDefine.h"
#include "TaskFeedWatchdog.h"

extern float fCurrentTemp[4];
extern float fDelTempOneMin[4];
extern float fDelTempQuaMin[4];
//extern float fLeakCurrent;
extern u8 uDiState[2];



typedef struct
{
	u8 hour;
	u8 min;
	u8 second;
}DIDO_WORKTIME;

