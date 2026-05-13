#ifndef __LISTEN485HANDLE_H
#define __LISTEN485HANDLE_H

#include "stm32f4xx_usart.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "sys.h"
#include "timer.h"
#include "stdio.h"
#include <stdlib.h>
#include <string.h>
#include "485uart.h"
#include "GlobalDefine.h"
#include "cJSON.h"

#define DATA_AREA_SIZE 256 // ������������N�Ĵ�СΪ256�ֽڣ������Ը�����Ҫ����

#define UINT32_MAX  0xFFFFFFFF

typedef enum {
    FREE_0 = 0,
    FAULTS_1,
    CHARGING_2,
    DISCONTI_3,
    BOOKING_4
}GunStatus;

#pragma pack(1)

//����
typedef struct {
    uint8_t frame_header;            // 1���ֽڵ�֡ͷ
    uint8_t communication_version;   // 1���ֽڵ�ͨѶ�汾
    char device_id[16];              // 16���ַ����ַ������
    uint8_t encryption_method;       // 1���ֽڵļ��ܷ�ʽ
    uint32_t zero_padding;           // 4���ֽڵ�0�ֶ�
    uint8_t charging_gun_type;       // 1���ֽڵĳ��ǹ����
    uint8_t charging_gun_number;     // 1���ֽڵĳ��ǹ���
    uint16_t frame_type_id;          // 2���ֽڵ�֡���ͱ�ʶ
    uint16_t data_length;            // 2���ֽڵ��������򳤶�
    uint8_t heartbeatCnt;
    uint8_t heartbeatTim[7];                
    uint16_t crc_checksum;           // 2���ֽڵ�CRCУ���
    uint8_t frame_tail;              // 1���ֽڵ�֡β
}HeartBeatCustomFrame;

//��¼
typedef struct {
    uint8_t frame_header;            // 1���ֽڵ�֡ͷ
    uint8_t communication_version;   // 1���ֽڵ�ͨѶ�汾
    char device_id[16];              // 16���ַ����ַ������
    uint8_t encryption_method;       // 1���ֽڵļ��ܷ�ʽ
    uint32_t zero_padding;           // 4���ֽڵ�0�ֶ�
    
    uint8_t charging_gun_type;       // ���ǹ���ͣ���ʼ�ֽ�1������2�ֽ�
    uint8_t charging_gun_number;     // ���ǹ��ţ���ʼ�ֽ�2������1�ֽ�
    uint16_t device_type_identifier; // �豸���ͱ�ʶ����ʼ�ֽ�3������2�ֽ�
    uint16_t data_area_length;       // �������򳤶ȣ���ʼ�ֽ�5������2�ֽ�

    char company_name[20];           // ��˾���ƣ���ʼ�ֽ�20��ASCII���������룬���Ȳ�����油"\0"
    uint8_t device_type;             // �豸���ͣ���ʼ�ֽ�27������1�ֽ�
    uint8_t ac_charging_gun_count;   // �������ǹ��������ʼ�ֽ�28������1�ֽ�
    uint8_t dc_charging_gun_count;   // ֱ�����ǹ��������ʼ�ֽ�29������1�ֽ�
    char charging_pile_software_version[12]; // ���׮����汾�ţ�ASCII�룬���Ȳ�����油"\0"
    uint8_t current_time[7];           // ��ǰʱ�䣬��ʼ�ֽ�42��CP56Time2a��ʽ��ʾ����ʹ��uint64_t��ʾ��
    
    uint16_t crc_checksum;           // 2���ֽڵ�CRCУ���
    uint8_t frame_tail;              // 1���ֽڵ�֡β
} ChargingPileLogIn;

//�������״ ״̬��
typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;

    uint8_t chargingGunType; // ���ǹ���ͣ�1�ֽ�
    uint8_t chargingGunNumber; // ���ǹ��ţ�1�ֽ�
    uint16_t dataTypeIndicator; // �����ͱ�ʶ��2�ֽ�
    uint16_t dataAreaLength; // �������򳤶ȣ�2�ֽ�

    uint8_t acChargingGunCount; // �������ǹ����1�ֽ�
    uint16_t acChargingGunConnectionStatus; // �������ǹ����״̬��1�ֽ�
    uint8_t acChargingGunStatus; // �������Aǹ״̬�����16��ǹ��ÿ��״̬1�ֽ�
    
    uint16_t crc_checksum;
    uint8_t frame_tail;
} ChargingGunInfo;

//ʵʱ��Ϣ
typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;

    uint8_t chargingGunType;            // ���ǹ���ͣ�1�ֽ�
    uint8_t chargingGunSerialNumber;    // ���ǹ��ţ�1�ֽ�
    uint16_t dataTypeIndicator;         // �����ͱ�ʶ��2�ֽ�
    uint16_t dataAreaLength;            // �������򳤶ȣ�2�ֽ�
    uint32_t electricityCost;           // ��ѽ�4�ֽڣ���λ��0.01Ԫ/λ
    uint32_t serviceCost;               // ����ѽ�4�ֽڣ���λ��0.01Ԫ/λ
    uint32_t consumptionAmount;         // ���ѽ�4�ֽڣ���λ��0.01Ԫ/λ
    uint32_t chargingElectricity;       // ��������4�ֽڣ���λ��0.001kWh/λ
    uint32_t peakChargingElectricity;   // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t shoulderChargingElectricity; // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t flatChargingElectricity;   // ƽʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t valleyChargingElectricity; // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint16_t accumulatedChargingTime;   // �ۼƳ��ʱ�䣬2�ֽڣ�1min/λ
    uint16_t chargingPower;             // ��繦�ʣ�2�ֽڣ�������ݣ���λ��0.01kW/λ
    uint16_t chargingVoltage;           // ����ѹ��2�ֽڣ�������ݣ���λ��0.1V/λ
    uint16_t chargingCurrent;           // ��������2�ֽڣ�������ݣ���λ��0.01A/λ����ƫ��

    uint16_t crc_checksum;
    uint8_t frame_tail;
} RealTimeData;

//�˵���Ϣ
typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;

    uint8_t chargingGunType;       // ���ǹ���ͣ�1�ֽڣ�0x01
    uint8_t chargingGunSerialNumber; // ���ǹ��ţ�1�ֽڣ���ʵ����д
    uint16_t dataTypeIndicator;    // �����ͱ�ʶ��2�ֽڣ�0x0150
    uint16_t dataAreaLength;       // �������򳤶ȣ�1�ֽڣ�0x007D
    
    uint8_t transactionId[32];       // ��ˮ�ţ�32�ֽڣ�ASCII�룬����32λ��0
    uint8_t userAccount[32];         // �û��˻���32�ֽڣ�ASCII�룬����32λ��0
    
    uint32_t totalConsumptionCost; // �����ܽ�4�ֽڣ���λ��0.01Ԫ/λ 
    uint32_t chargingEnergy;       // ��������4�ֽڣ���λ��0.001kWh/λ
    
    uint8_t stopChargingReason;   // ֹͣ���ԭ��1�ֽڣ��μ���¼B
    uint8_t transactionType;       // �������ͣ�1�ֽڣ��μ���������н�������˵��
    uint8_t chargingType;          // ������ͣ�1�ֽڣ��μ���������г������˵��
    
    uint16_t chargingParameters;    // ��������2�ֽڣ��μ���������г�����˵��
    uint8_t  startTime[7];            // ��ʼ���ʱ�䣬7�ֽڣ�CP56Time2a��ʽ
    uint8_t  endTime[7];              // �������ʱ�䣬7�ֽڣ�CP56Time2a��ʽ
    uint16_t chargingDuration;     // ���ʱ����2�ֽڣ���λ������
    
    uint32_t peakChargingEnergy;   // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t shoulderChargingEnergy;// ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t flatChargingEnergy;   // ƽʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t valleyChargingEnergy; // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t totalElectricityCost; // ����ܽ�4�ֽڣ���λ��0.01Ԫ/λ
    uint32_t totalServiceCost;     // ������ܽ�4�ֽڣ���λ��0.01Ԫ/λ
    
    uint8_t preElectricityValue[6];  // ���ǰ���ֵ��6�ֽڣ���λ��0.001kWh/λ
    uint8_t postElectricityValue[6]; // ������ֵ��6�ֽڣ���λ��0.001kWh/λ

    uint16_t crc_checksum;
    uint8_t frame_tail;
} BillingData;

typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;

    uint8_t chargingGunType;       // ���ǹ���ͣ���ʼ�ֽ�1������1�ֽڣ��̶�ֵ0x01
    uint8_t chargingGunSerialNumber; // ���ǹ��ţ���ʼ�ֽ�2������1�ֽڣ���ʵ����д
    uint16_t dataTypeIndicator;    // �����ͱ�ʶ����ʼ�ֽ�3������2�ֽڣ��̶�ֵ0x0122
    uint16_t dataAreaLength;       // �������򳤶ȣ���ʼ�ֽ�5������2�ֽڣ��̶�ֵ0x0001
    uint8_t executionResult;       // ִ�н������ʼ�ֽ�7������1�ֽڣ�0: �ɹ���1: ʧ��

    uint16_t crc_checksum;
    uint8_t frame_tail;
} StopChargingResponse;

typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;

    uint8_t charging_gun_type;       // ���ǹ���ͣ���ʼ�ֽ�1������1�ֽڣ�0x01
    uint8_t charging_gun_number;     // ���ǹ��ţ���ʼ�ֽ�2������1�ֽڣ���ʵ����д
    uint16_t device_type_identifier; // �����ͱ�ʶ����ʼ�ֽ�3������2�ֽڣ�0x0121
    uint16_t data_area_length;       // �������򳤶ȣ���ʼ�ֽ�5������2�ֽڣ�0x004A
    char business_serial_number[32]; // ҵ����ˮ�ţ���ʼ�ֽ�7������32�ֽڣ�ASCII�룬����32λ��0
    char user_account[32];           // �û��˻�����ʼ�ֽ�39������32�ֽڣ�ASCII�룬����32λ��0
    int32_t account_balance;         // �˻�����ʼ�ֽ�71������4�ֽڣ��з���32λ������λ��0.01Ԫ
    uint8_t transaction_mode;       // ����ģʽ����ʼ�ֽ�75������1�ֽڣ�0: ����ģʽ, 1: ɨ��, 2: ˢ��, 3: ��������, 4: ��ؿ�
    uint8_t charging_type;          // ������ͣ���ʼ�ֽ�76������1�ֽڣ�0: �Զ�������1: ����ȣ�2: ����3: ��ʱ��
    uint16_t charging_parameter;    // ����������ʼ�ֽ�77������2�ֽڣ����ݳ�����͵�λ��ͬ
    uint16_t power_off_password;    // ͣ�����룬��ʼ�ֽ�79���޷��������û�����׮����������룬ֱ��ͣ��

    uint16_t crc_checksum;
    uint8_t frame_tail;
} ChargingRequestData;

/***********************************************************************************/
typedef struct {
    uint8_t tcpstatus;
    uint8_t loginRet;
    uint16_t connectStatus;
    // volatile uint8_t gunStatus;
    uint8_t gunStatus;
    // volatile uint8_t PregunStatus;

    uint8_t sendbillsucces;    

    uint8_t business_serial_number[32]; 
    uint8_t user_account[32]; 
    uint8_t transaction_mode;
    uint8_t startime[7];
    uint8_t endtime[7];
    uint8_t preElectricityValue[6];
    uint8_t postElectricityValue[6];
    //13
    // jilu 
    // volatile uint32_t preChargingElectricity;
    // volatile uint32_t postChargingElectricity;
    uint32_t preChargingElectricity;
    uint32_t postChargingElectricity;

    uint32_t electricityCost;          // ��ѽ��
    uint32_t serviceCost;              // ������
    uint32_t consumptionAmount;        // �����ܽ��
    uint32_t chargingElectricity;      // ��������4�ֽڣ���λ��0.001kWh/λ 
    
    // uint32_t preMinuteCount ;           // ��ʼ����ʱ�̷�����
    // uint32_t postMinuteCount ;          // ���ͱ���ʱ�̵ķ�����
    //32 
    uint16_t accumulatedChargingTime ;  // �ۼƳ��ʱ�䣬2�ֽڣ�1min/λ 
    // volatile uint16_t chargingPower ;            // ��繦�ʣ�2�ֽڣ�������ݣ���λ��0.01kW/λ 
    // volatile uint16_t chargingVoltage ;          // ����ѹ��2�ֽڣ�������ݣ���λ��0.1V/λ 
    // volatile uint16_t chargingCurrent ;          // ��������2�ֽڣ�������ݣ���λ��0.01A/λ����ƫ�� 
    uint16_t chargingPower ; 
    uint16_t chargingVoltage ;
    uint16_t chargingCurrent ;
    

    // volatile uint8_t stopcharg;                 // ����ָʾ��·���Ͽ����Լ��ϴ��˵�������״̬ 
    uint8_t stopcharg ;
    
    u8 semInfo ;
    u8 rateResrpFlag ;

    u32 last_energies ;
    u8 is_first_time ;
    u8 firstPer ;
    u32 countdown ;

    u32 cumulative_costs ; 
    u8 interval_prive; 
    //10
    u32 energies ;              // 区间段的电量记录

    uint32_t peakChargingEnergy;   // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t shoulderChargingEnergy;// ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t flatChargingEnergy;   // ƽʱ�γ�������4�ֽڣ���λ��0.001kWh/λ
    uint32_t valleyChargingEnergy; // ��ʱ�γ�������4�ֽڣ���λ��0.001kWh/λ

    u16 crc
} ChargInfo;


// 定义充电分时计费设置应答的结构体
typedef struct {
    uint8_t frame_header;
    uint8_t communication_version;
    char device_id[16];
    uint8_t encryption_method;
    uint32_t zero_padding;
    

    uint8_t charge_gun_type;    // 充电枪类型，起始字节1，长度1，根据实际情况设置
    uint8_t charge_gun_num;     // 充电枪序号，起始字节2，长度1，根据实际情况设置
    uint16_t frame_type;        // 帧类型标识，起始字节3，长度2，固定为0x0022
    uint16_t data_len;          // 数据区域长度，起始字节5，长度2，固定为0x0001
    uint8_t exec_result;        // 执行结果，起始字节7，长度1，0:成功，1:失败

    uint16_t crc_checksum;
    uint8_t frame_tail;
} ChargeTimeTariffResp;

// 时间段类型定义
typedef enum {
    PEAK = 0,     // 尖时段
    HIGH = 1,     // 峰时段
    NORMAL = 2,   // 平时段
    LOW = 3       // 谷时段
} PeriodType;

// 每个时间段的定义
typedef struct {
    int start_hour;             // 开始小时
    int start_minute;           // 开始分钟
    PeriodType type;            // 时段类型
    float price;                // 电费 单价（元/小时）
    float service_unit_price ;  // 服务 单价
} TimePeriod;

// 日期时间结构体
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} DateTime;

#pragma pack()

extern ChargInfo charginfo;

extern TimePeriod periods[48];

extern u16 last_calculated_min ;
// extern u32 last_energies ;
// extern u8 is_first_time ;

extern u8 changrheartbeat[41] ;
extern u8 changrlogin[74+1] ;
extern u8 changrstatus[36+1] ;
extern u8 changrrealtime[46+26+1] ;
extern u8 changrbilldata[135+26+1] ;
extern u8 changrStopdata[33+1] ;
extern u8 changrBuildTariffResponse[sizeof(ChargeTimeTariffResp)+1];

int Listen485_ListenData(void);
extern int  WriteFileToNand(char *TextBuff, int TextSize, int FileType);

extern void swapString( u8 *p_u8, u32 value ) ;
extern u32 swapEndian( u32 value ) ;
extern u16 swapBytes( u16 value ) ;

extern u8 *loginfunc(void);
extern u8 *heartbeatfunc(void);

extern u8 *ChargingGunStatus(uint16_t connectSta, uint8_t sta);
extern u8 *RealTimeInfo(ChargInfo *pDat);
extern u8 *billdataInfo(ChargInfo *pDat);
extern u8 *stopCharge(void);

extern u8 *build_charge_time_tariff_response( void );

extern int calculate_fee_incremental( u8 *ptr_start_time, u32 now_energies, u32 *ptr_eleCost, u32 *ptr_servCost )  ;
extern int  calculate_fee( u8 *ptr_start_time, const u16 total_minutes, const float total_kwh, u32 *ptr_eleCost, u32 *ptr_servCost )  ;

extern int calculate_fee_total(  u32 now_energies, u32 *ptr_eleCost, u32 *ptr_servCost ) ;
u16 data_validation_function( void *pdat, u16 data_len ) ;
uint32_t calculate_charging_minutes(const DateTime* start, const DateTime* end) ; 
u32 conversion_time_func( u8 *p_cp56time ) ;
//extern float calculate_fee( const DateTime* start, const DateTime* end ) ;
#endif


