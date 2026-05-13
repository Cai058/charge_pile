#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "transport.h"
#include "timer.h"

extern uint8_t g_2GModuleRxBuffer[358400];		//串口1接收数据
extern unsigned int g_2GModuleRxCounter;		//串口1接收数据长度
extern uint8_t g_2GModuleReceiveState;		//串口1接收完1帧数据标志
extern u32 g_uwTick;

int WaitWifiModuleAck(char *ack);
int WifiModuleConnectToWifi(char *name,char *psword);
int WifiModuleConnectToServer(char *addr,char *port);
int WifiModulePingWeb(char *addr);
int WifiModuleConnect(void);
int WifiModuleGetWebInfo(char *buf);
