#include  <stdarg.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <math.h>
#include  "File_Config.h"
#include  "init.h"
#include  "transport.h"
#include  "2GModuleHandle.h"

/*变量声明*/
extern uint8_t g_NetRxBuffer[MAX_CODE_LEN];		//串口4接收数据
extern unsigned int g_NetRxCounter;			//串口4接收数据长度
extern volatile uint8_t g_NetReceiveState;		//串口4接收完1帧数据标志

extern char APN[20];

/*外部函数声明*/
extern uint32_t WriteToFile(char *path,uint8_t *data,long ofs,uint32_t len);
extern void CreateNewFile(char *path);

/*函数声明*/
int get_code(void);
