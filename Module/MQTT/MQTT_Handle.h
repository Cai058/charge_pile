#ifndef __MQTT_HANDLE_H
#define __MQTT_HANDLE_H

#include <string.h>
#include <stdlib.h>
#include "sha256.h"
#include "NetWorkHandle.h"
#include "transport.h"
#include "MQTTPacket.h"

#define KEEPALIVE 				350


extern char Addr[20];
extern char Port[20];


extern void SendDisconnectAT(void);
extern void SendDisconnect(void);
extern int ConnectServer(void);
#endif
