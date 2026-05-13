#ifndef __ETHMODULEHANDLE_H
#define __ETHMODULEHANDLE_H

#include "timer.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "transport.h"
#include "SaveLog.h"

/*http默认端口*/
#define HTTP_PORT 			80

/*DNS解析结果*/
#define DNS_SUCCESS			(1)
#define DNS_NONAME			(1<<1)
#define DNS_TIMEOUT			(1<<2)
#define DNS_ERROR			(1<<3)

/*外部变量*/


/*函数声明*/
int ETHGetWebInfo(char *buf,char *url);
int SSLConnectServer(const char *addr,const char *port);
int ETHTCPTransClose(void);
#endif
