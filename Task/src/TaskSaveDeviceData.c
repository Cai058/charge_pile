#include <math.h>
#include <stdint.h>
#include "TaskSaveDeviceData.h"
#include "listen485Handle.h"



/*��������*/
float Power[15]={0};
float Kwh[16]={0};
uint8_t Powerupdateflag=0;
uint8_t Kwhupdateflag=0;
uint8_t Pointer1=0;
uint8_t Pointer2=0;

extern int	ELEUploadFreq;////by zl 0716
extern u8 Tasks_priority[14];////by cph 0730

/*��������*/
void meterHandle(void);
void CalMaxDemand(void);
void ResetMaxDemand(void);
__task void TaskSaveDeviceData(void);
void eepromHandle(void);
void Display_EleMeterData(void);////by cph 0803
void AU_meterHandle_1min(void);////by cph 0901

/*
*********************************************************************************************************
*	�� �� ��: TaskSaveDeviceData()
*	����˵��: �����ļ������ļ����ͣ�meter��scope��config��state��error��
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
__task void TaskSaveDeviceData(void)
{
	static int count=0,savecount=1,saveharmcount=0,savefilecount=0;
	u32 savetime=0;
	savetime=sysTickGetTick();
	printf(">>>>>Start TaskSaveDeviceData.[%d]\r\n",Tasks_priority[0]);
	if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
	||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///by zl 0623
	ELEUploadFreq = 15;////by cph 0723
	

	while(1)
	{		
		if((sysTickGetTick() - savetime >= 10)) 
		{ 
			meterHandle();	 
			savetime = sysTickGetTick(); 
		} 

		Feeddogflag = Feeddogflag | TASK_BIT_1; 
		os_dly_wait(500); 

	#if 0
		if(Workmode !=NORMALMODE)
		goto BACK;///by cph 0813
	

		if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
			||(HWVersion ==G060_5A_SHIDIAN_LCD )||(HWVersion ==G060_2_400A_SHIDIAN_LCD))///by CPH 0802
		{
			//û�в����ſ��Խ��ж�ȡ�жϱ�־λ 
			if((saveEeltricAbraFlag[0]==0)&&(saveEeltricAbraFlag[1]==0)&&(saveEeltricAbraFlag[2]==0))
			//if(0)	
			{
				if((sysTickGetTick()-savetime>=140))///by cph 0906
				{
					DEBUGPRINT("Thread:Read data & Save file...\r\n");
					savetime=sysTickGetTick();	
					 //���û�г�ʱ6s����ȥ���ݡ������ʱ����ȥ��ȡ���ݡ�
					meterHandle();

					
					if(savecount>=(ELEUploadFreq/15))/////15s++++by cph 0723
					{
						savecount=0;
						SaveMeterElementdata(1);	
					}
					
					if(count>=12)
					{
						count=0;
						eepromHandle();
					}

					count++;
					savecount++;
					
				}
			}
		}
		else///by zl 0623....An  ...
		{
			if(((Systemrebootflag!=1) && (savefilecount>=480)) || (Systemrebootflag==1))
			{
				if(sysTickGetTick()-savetime>=140)///by cph 0901
				{
					savetime=sysTickGetTick();
					
					meterHandle();
					
					if((Transmodeflag!=0) || (Connectflag!=1))
						Savemeterinterval = 180;
					else
						Savemeterinterval = ELEUploadFreq;///60==1min
						
					if(savecount>=(Savemeterinterval/15))/////1...3mins
					{
						savecount=0;
						if(saveharmcount>=(Saveharminterval/15))///5mins
						{
							saveharmcount=0;
							SaveMeterElementdata(1);	
						}
						else
						{
							SaveMeterElementdata(0);
						}
					}
					////by cph 0714
					if(count>=12)
					{
						count=0;
						eepromHandle();
					}
					saveharmcount++;
					count++;
					savecount++;
				 	
				}

			}
			else/////
			{
				if(sysTickGetTick()-savetime>=140)///14s//By cph 0901
				{
					savetime=sysTickGetTick();
				  meterHandle();
					
					savefilecount++;
					if(saveharmcount>=(Saveharminterval/15))//300==5mins
					{
						saveharmcount=0;
						SaveMeterElementdata(1);
					}
					else
					{
						savetime=sysTickGetTick();
						SaveMeterElementdata(0);
					}
					
					if(count>=12)
					{
						count=0;
						eepromHandle();
					}
					saveharmcount++;
					count++;
				}

			}
		}



	BACK:
		Feeddogflag=Feeddogflag | TASK_BIT_1;
		os_dly_wait(1800);	///2000 by cph 00901
	#endif 

	}
}


// 手动解析 float 的 IEEE 754 格式，判断 NaN/无穷大/负数（无需 math.h）
int is_float_invalid(float val) 
{
    union {
        float f;
        uint32_t u;
    } float_union;
    float_union.f = val;

    uint32_t sign = (float_union.u >> 31) & 0x1;    // 符号位（1=负，0=正）
    uint32_t exponent = (float_union.u >> 23) & 0xFF; // 指数位（8位）
    uint32_t mantissa = float_union.u & 0x7FFFFF;  // 尾数位（23位）

    // 判定无效：NaN（指数全1+尾数非0）、+Infinity（指数全1+尾数0）、负数（符号位1）
    if ((exponent == 0xFF && mantissa != 0) ||  // NaN
        (exponent == 0xFF && mantissa == 0) ||  // +Infinity/-Infinity
        (sign == 1)) {                          // 负数（电能计量无效）
        return 1;
    }
    return 0;
}

// 无 math.h 版本：过滤特殊值 + 四舍五入转换（避免截断误差）
uint32_t filter_and_convert_kwh_to_wh(float kwh_val, u32 data) 
{
    // 1. 过滤特殊值、负数
    if (is_float_invalid(kwh_val)) {
        return data; // 异常时返回上一次有效值
    }

    // 2. 过滤超出合理范围的值
    if (kwh_val > MAX_LEGAL_KWH) {
        return data;
    }

    // 3. 四舍五入替代（无 roundf()）：加 0.5 后截断
    uint32_t current_wh = (uint32_t)(kwh_val * 1000.0f + 0.5f);

    return current_wh ;
}

#define EPSILON 1e-3f
static uint64_t g_last_valid_wh = 0;
static float g_last_valid_kwh = 0.0f;

// 判断电量是否为0（允许0.001kWh的误差）
int is_kwh_zero(float kwh) {
    if (is_float_invalid(kwh)) return 0; // 特殊值不算0
    return (fabs(kwh - 0.0f) < EPSILON);
}

// 判断累计电量是否递增（避免跳变/清零）
int is_kwh_increased(float current_kwh, float last_kwh) {
    if (is_float_invalid(current_kwh) || is_float_invalid(last_kwh)) {
        return 0; // 有特殊值，判定为未递增
    }
    // 允许微小负偏差（如0.001kWh），避免精度问题导致误判
    return (current_kwh >= last_kwh - EPSILON);
}

// 核心：读取电量后，先对比验证，再转换存储
uint64_t process_kwh_data(float current_kwh) 
{
    // 1. 对比：是否为特殊值
    if (is_float_invalid(current_kwh)) {
        printf("\rBattery data is NaN/Inf/negative number; use the last valid value.\n");
        return g_last_valid_wh;
    }

    // 2. 对比：是否超过合法上限
    if (current_kwh > MAX_LEGAL_KWH) {
        printf("\rBattery level exceeded limit( %f > %f), Use the last valid value\n", current_kwh, MAX_LEGAL_KWH);
        return g_last_valid_wh;
    }

    // 3. 对比：是否递增（允许微小负偏差）
    if (!is_kwh_increased(current_kwh, g_last_valid_kwh)) {
        printf( "\rBattery charge has not increased (current)%f < Last time%f ,Use the last valid value\n", current_kwh, g_last_valid_kwh );
        return g_last_valid_wh;
    }

    // 4. 对比：是否为0（初始化校验）
    if (is_kwh_zero(current_kwh) && g_last_valid_kwh > EPSILON) {
        printf("\rBattery level reset to zero; previous valid value retained.\n");
        return g_last_valid_wh;
    }

    // 5. 验证通过，转换存储
    uint64_t current_wh = (uint64_t)roundf(current_kwh * 1000.0f);

    g_last_valid_wh = current_wh;
    g_last_valid_kwh = current_kwh;
    return current_wh;
}

// #define MAX_LEGAL_U32_WH UINT32_MAX // 4294967295 Wh（约4295 kWh）
// static uint32_t g_last_valid_wh_32 = 0; // 存储u32格式的有效值

// /**
//  * @brief uint64_t转uint32_t（安全版，带溢出检测）
//  * @param u64_val 待转换的64位电量值（Wh）
//  * @param u32_val 转换后的32位结果（输出参数）
//  * @return 0=成功，1=溢出（转换失败）
//  */
// int uint64_to_uint32_safe(uint64_t u64_val, uint32_t *u32_val) {
//     // 1. 检测溢出：u64值超过u32最大值
//     if (u64_val > UINT32_MAX) {
//         printf("警告：电量值%llu Wh超过uint32_t最大值（%u），转换溢出！\n", u64_val, UINT32_MAX);
//         *u32_val = g_last_valid_wh_32; // 沿用上次有效值，避免数据错乱
//         return 1; // 标记溢出
//     }

//     // 2. 无溢出，安全转换
//     *u32_val = (uint32_t)u64_val;
//     g_last_valid_wh_32 = *u32_val; // 更新有效值

//     return 0;
// }

void test_float_compare() 
{
    // 测试用例：正常值、NaN、Inf、负数、未递增、超限、接近0
    float test_kwh[] = 
	{
        1234.567f,    // 正常值
        NAN,          // NaN
        INFINITY,     // Inf
        -100.0f,      // 负数
        1234.566f,    // 略小于上次（g_last_valid_kwh=1234.567f）
        1000001.0f,   // 超限
        0.0005f       // 接近0
    };

    g_last_valid_kwh = 1234.567f;

    for (int i = 0; i < 7; i++) 
	{
        printf("\r___%s___ %d  : %f   ____  process Wh:  %llu\r\n",__func__, i+1, test_kwh[i], process_kwh_data(test_kwh[i]));
    }
}

u8 ComparisonVoltage(void)
{
	uint32_t tmp_32_elec = 0,  tmp_32_voltage = 0, tmp_32_current = 0 , tmp_32_power = 0 ;

	if ( atm90e36ElecValue.ua/100.0f > 170.0f ) {
		tmp_32_voltage = ( u16 )( atm90e36ElecValue.ua/100.0f * 10 ) ; 
		tmp_32_current = ( u16 )( atm90e36ElecValue.ia/1000.0f * 100 ) ;
		tmp_32_power = ( u16 )(atm90e36ElecValue.pa * 100) ; 
	} else if ( atm90e36ElecValue.ub/100.0f > 170.0f ) { 
		tmp_32_voltage = ( u16 )( atm90e36ElecValue.ub/100.0f * 10 ) ; 
		tmp_32_current = ( u16 )( atm90e36ElecValue.ib/1000.0f * 100 ) ;
		tmp_32_power = ( u16 )(atm90e36ElecValue.pb * 100) ; 
	} else if ( atm90e36ElecValue.uc/100.0f > 170.0f ) { 
		tmp_32_voltage = ( u16 )( atm90e36ElecValue.uc/100.0f * 10 ) ; 
		tmp_32_current = ( u16 )( atm90e36ElecValue.ic/1000.0f * 100 ) ; 
		tmp_32_power = ( u16 )( atm90e36ElecValue.pc * 100 ) ; 
	}  else {
		tmp_32_voltage = 0 ; 
		tmp_32_current = 0 ; 
		tmp_32_power = 0 ; 
	}

	// if ( tmp_32_voltage < 300 )
	{
		charginfo.chargingVoltage = tmp_32_voltage ;
	}
	// if ( tmp_32_current < 40 )
	{
		charginfo.chargingCurrent = tmp_32_current ;
	}
	// if ( tmp_32_power < 8000 )
	{
		charginfo.chargingPower = tmp_32_power ; 
	}

	tmp_32_elec = ( uint32_t ) process_kwh_data( atm90e36ElecValue.kwhttli ) ; 

	
	if ( charginfo.gunStatus == 0 || charginfo.gunStatus == 4 ) { 
		charginfo.preChargingElectricity =  tmp_32_elec;
	} 
	else if ( charginfo.gunStatus == 3 || charginfo.gunStatus == 2 ) {  
		charginfo.postChargingElectricity =  tmp_32_elec;
	}
	
	printf("\ntmp_32_elec [%d]\n",  tmp_32_elec) ;

	return 1;
}

/*
*********************************************************************************************************
*	�� �� ��: meterHandle
*	����˵��: ��ȡ�������������ܡ�����/г������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void meterHandle(void)
{
	static u8 i=0;
	
	tsk_lock();
	CheckM90e36Status();
	//��ȡ��������//
	ReadCommElectricPamamter();	//�¼���¼��Ƶ�ʱȽϴ�ֱ�Ӵ��¼���¼�л�ȡ������
	
	ReadEnergy();
	
	ComparisonVoltage();
	//ʹ��г������//
	//  enableHarmCal();
	tsk_unlock();	
	//tsk_unlock();///by cph 0803
	//delay_1ms(800);///by cph 0901
	//starttime=sysTickGetTick();
	//while(sysTickGetTick()-starttime<10){}
	//��ȡ������г������//
	//tsk_lock();///by cph 0803

	// tsk_lock();
	// ReadFundHarmPamamter();
	
	// if( ++i >= 60 * 1 ) { // 1 min 
	// 	CalMaxDemand();
	// 	i = 0;
	// }
	// tsk_unlock();

	//Display_EleMeterData();///by cph 0803

	// if( ++i%20 == 0 )
	// {		
	//    Display_EleMeterData(); 
	// 	///by cph 0630
	// }
	
}

/*
*********************************************************************************************************
*	�� �� ��: CalMaxDemand
*	����˵��: �����������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
void CalMaxDemand(void)
{
	int i;
	float tmppower=0,tmpkwh=0;
	
	/*�ж��Ƿ������������*/
	//tsk_lock();	///by cph 0630	
	ResetMaxDemand();
	//ReadEnergy();
	//tsk_unlock();///by cph 0630
	if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))  //by zl 0623
	{
		Power[Pointer1]=atm90e36ElecValue.pttl * 1 * 1; //to do* ParamsStruct.ctr * ParamsStruct.ptr
		Kwh[Pointer2]=atm90e36ElecValue.kwhttli* 1 * 1; 
	}
	else 
	{
		Power[Pointer1]=atm90e36ElecValue.pttl * ParamsStruct.ctra * ParamsStruct.ptra;
		Kwh[Pointer2]=atm90e36ElecValue.kwhttli* ParamsStruct.ctra * ParamsStruct.ptra;
	}
	Pointer1++;
	Pointer2++;
	if(Pointer1>=15)
	{
		Pointer1=14;
		
		for(i=0;i<15;i++)
			tmppower=tmppower+Power[i];
		Powermaxdemand=tmppower/15.0f;
		if(tmppower>Powermaxdemand)
		{
			Powerupdateflag=1;
			Powermaxdemand=tmppower;
		}
		
		for(i=0;i<14;i++)
		{
			Power[i]=Power[i+1];
		}
	}
	else
	{
		if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))  ///by zl 0623
			Powermaxdemand=atm90e36ElecValue.pttl* 1 * 1;
		else
			Powermaxdemand=atm90e36ElecValue.pttl* ParamsStruct.ctra * ParamsStruct.ptra;
	}
	
	if(Pointer2>=16)
	{
		Pointer2=15;
		if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))  //by zl 0708
			Kwhmaxdemand=(Kwh[15]-Kwh[0])*4.0f * 1 * 1;
		else
			Kwhmaxdemand=(Kwh[15]-Kwh[0])*4.0f * ParamsStruct.ctra * ParamsStruct.ptra;	 
		
		if(tmpkwh>Kwhmaxdemand)
		{
			Kwhupdateflag=1;
			Kwhmaxdemand=tmpkwh;
		}
		
		for(i=0;i<15;i++)
		{
			Kwh[i]=Kwh[i+1];
		}
	}
	else
	{
		if((HWVersion ==G060_5A_SHIDIAN )|| (HWVersion == G060_2_400A_SHIDIAN)
		||(HWVersion ==G060_5A_SHIDIAN_LCD)|| (HWVersion == G060_2_400A_SHIDIAN_LCD))///by zl 0708
			Kwhmaxdemand=atm90e36ElecValue.kwhttli * 1 * 1;
		else
			Kwhmaxdemand=atm90e36ElecValue.kwhttli * ParamsStruct.ctra * ParamsStruct.ptra;
	}
	
//	DEBUGPRINT("the Powermaxdemand = %f\r\n",Powermaxdemand);
//	DEBUGPRINT("the Kwhmaxdemand = %f\r\n",Kwhmaxdemand);	
//	DEBUGPRINT("ParamsStruct.ctr = %f\r\n",ParamsStruct.ctr);	
//	DEBUGPRINT("ParamsStruct.ptr = %f\r\n",ParamsStruct.ptr);	
	
}

/*
*********************************************************************************************************
*	�� �� ��: ResetMaxDemand
*	����˵��: �ж��Ƿ������������
*	��    �Σ���
*	�� �� ֵ: ��
*********************************************************************************************************
*/
static void ResetMaxDemand()
{
	RTCDateTime mdtime;
	unsigned char mdmonth;
	
	RTC_GetDateTime(&mdtime);
	
	mdmonth=atoi(Powerupdatetime+5);
	if(mdmonth!=mdtime.bMonths)
	{
		Powermaxdemand=0;
		memset(Powerupdatetime,0,30);
		SaveMaxdemandToEeprom(1);
	}
	
	mdmonth=atoi(Kwhupdatetime+5);
	if(mdmonth!=mdtime.bMonths)
	{
		Kwhmaxdemand=0;
		memset(Kwhupdatetime,0,30);
		SaveMaxdemandToEeprom(2);
	}

}

void Display_EleMeterData(void)////by cph 0804
{

	DEBUGPRINT("\r\n");
	DEBUGPRINT("  ua:%.3f,	",(float)atm90e36ElecValue.ua/100.0f); 
	DEBUGPRINT("  ub:%.3f,	",(float)atm90e36ElecValue.ub/100.0f); 	
	DEBUGPRINT("  uc:%.3f,	",(float)atm90e36ElecValue.uc/100.0f); 
	DEBUGPRINT("  ia:%.3f,	",(float)atm90e36ElecValue.ia/1000.0f);	
	DEBUGPRINT("  ib:%.3f,	",(float)atm90e36ElecValue.ib/1000.0f);		
	DEBUGPRINT("  ic:%.3f,\r\n",(float)atm90e36ElecValue.ic/1000.0f);
	
	// DEBUGPRINT("freq:%.3f,	",(float)atm90e36ElecValue.freq/100.0f); 
	// DEBUGPRINT("pttl:%.3f,	",(float)atm90e36ElecValue.pttl);	
	// DEBUGPRINT("  pa:%.3f,	",(float)atm90e36ElecValue.pa);
	// DEBUGPRINT("  pb:%.3f,	",(float)atm90e36ElecValue.pb);		
	// DEBUGPRINT("  pc:%.3f,	",(float)atm90e36ElecValue.pc);
	// DEBUGPRINT("qttl:%.3f,\r\n",(float)atm90e36ElecValue.qttl);
	
	// DEBUGPRINT("  qa:%.3f,	",(float)atm90e36ElecValue.qa);
	// DEBUGPRINT("  qb:%.3f,	",(float)atm90e36ElecValue.qb);		
	// DEBUGPRINT("  qc:%.3f,	",(float)atm90e36ElecValue.qc);
	// DEBUGPRINT("sttl:%.3f,	",(float)atm90e36ElecValue.sttl);	
	// DEBUGPRINT("  sa:%.3f,	",(float)atm90e36ElecValue.sa);
	// DEBUGPRINT("  sb:%.3f,",(float)atm90e36ElecValue.sb);		
	// DEBUGPRINT("sc:%.3f,\r\n",(float)atm90e36ElecValue.sc);
	
	// DEBUGPRINT("costtl:%.3f	",(float)atm90e36ElecValue.costtl/1000.0f);	
	// DEBUGPRINT("cosa:%.3f,	",(float)atm90e36ElecValue.cosa/1000.0f);	
	// DEBUGPRINT("cosb:%.3f,	",(float)atm90e36ElecValue.cosb/1000.0f);		
	// DEBUGPRINT("cosc:%.3f,	",(float)atm90e36ElecValue.cosc/1000.0f);	
	DEBUGPRINT("kwhttli:%.3f\r\n",(float)atm90e36ElecValue.kwhttli);
	
	DEBUGPRINT("  kwhai:%.3f,",(float)atm90e36ElecValue.kwhai);
	DEBUGPRINT("	kwhbi:%.3f,",(float)atm90e36ElecValue.kwhbi);
	DEBUGPRINT("	kwhci:%.3f,	",(float)atm90e36ElecValue.kwhci);
	// DEBUGPRINT("Voltage Balance:%.3f,	",(float)atm90e36ElecValue.ubl);
	// DEBUGPRINT("Current Balance:%.3f,",(float)atm90e36ElecValue.ibl);
	DEBUGPRINT("\r\n");
}


void AU_meterHandle_1min(void)////by cph 0901
{
	//static u8 i=0;
	
	CheckM90e36Status();
	tsk_lock();
	//��ȡ��������//
	ReadCommElectricPamamter();	//�¼���¼��Ƶ�ʱȽϴ�ֱ�Ӵ��¼���¼�л�ȡ������
	//ʹ��г������//
	enableHarmCal();	
	//tsk_unlock();///by cph 0803
	delay_1ms(800);///by cph 0901
	//starttime=sysTickGetTick();
	//while(sysTickGetTick()-starttime<10){}
	//��ȡ������г������//
	//tsk_lock();///by cph 0803
	// ReadFundHarmPamamter();
	
	//Display_EleMeterData();///by cph 0803
	//i++;
	//if(i>=4)///by cph 0901
	// {
	// 	//i=0;
	// 	Display_EleMeterData();
	// 	CalMaxDemand();///by cph 0630
	// }
	// tsk_unlock();	///by cph 0630
}


