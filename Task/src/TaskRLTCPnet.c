#include "TaskRLTCPnet.h"

extern OS_TID TCPMainAPP;
extern uint8_t g_NetRxBuffer[358400] SDRAM;		//串口2接收数据
extern char Configbuf[8192] SDRAM;
extern u32 Configbufcount;
extern u32 g_NetRxCounter;		//串口2接收数据长度
extern volatile uint8_t g_NetReceiveState;		//串口2接收1帧数据标志
extern mbedtls_ssl_context ssl;


/*外部变量*/
extern uint16_t Feeddogflag;
/*
*********************************************************************************************************
*	函 数 名: TaskTCPTimeTick()
*	功能说明: RL-TCPnet时间基准更新
*	形    参：无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskTCPTimeTick()
{
	os_itv_set(100);
	
	while(1)
	{
		os_itv_wait();
		
		/* RL-TCPnet时间基准更新函数 */
		timer_tick ();
		os_evt_set(RLTCPHANDLEEVT,TCPMainAPP);
		
	}
}

/*
*********************************************************************************************************
*	函 数 名: TaskTCPMain
*	功能说明: RL-TCPnet网络主任务
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskTCPMain(void)
{
	while (1) 
	{
//		/* RL-TCPnet处理函数 */
//		os_evt_wait_and(RLTCPHANDLEEVT,0xFFFF);
//		while(main_TcpNet()==__TRUE){}
//		//检测掉线重连
//		TCPnetTest();	
	  os_dly_wait(500);
	}
}

/*
*********************************************************************************************************
*	函 数 名: TaskTCPRevHandle
*	功能说明: RL-TCPnet接收数据包处理
*	形    参: 无
*	返 回 值: 无
*********************************************************************************************************
*/
__task void TaskTCPRevHandle(void)
{
	int ret;
	
	while(1)
	{
		os_evt_wait_and(0x0001,0xFFFF);
		
//		memset( g_NetRxBuffer, 0, 8192 );
//		while(1)
//		{
//			ret = mbedtls_ssl_read( &ssl, g_NetRxBuffer, 8192 );

//			if( ret == MBEDTLS_ERR_SSL_WANT_READ || ret == MBEDTLS_ERR_SSL_WANT_WRITE )
//				continue;

//			if( ret == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY || ret<=0)
//				break;
//			else
//			{
//				g_NetRxCounter = ret;
//				break;
//			}
//		}
//		
//		if(ret>0)
//		{
//			ret=MQTTPacket_read(g_NetRxBuffer,8192,transport_getdata);
//			switch(ret)
//			{
//				case PUBACK:
//					os_evt_set(0x0001,GprsSendRecv);
//					break;
//				case PUBLISH:
//					Configbufcount=g_NetRxCounter;
//					memcpy(Configbuf,g_NetRxBuffer,g_NetRxCounter);
//					memset(g_NetRxBuffer,0,g_NetRxCounter);
//					g_NetRxCounter=0;
//					Publishflag=1;
//					break;
//				default:
//					break;
//			}
//		}
		Feeddogflag=Feeddogflag | TASK_BIT_0;
		os_dly_wait(5000);
	}
}

