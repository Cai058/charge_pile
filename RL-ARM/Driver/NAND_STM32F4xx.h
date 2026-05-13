#ifndef __NAND_STM32F1xx_H
#define __NAND_STM32F1xx_H

#include "File_Config.h"
#include <stdint.h>
#include "stm32f4xx_fmc.h"

#define NAND_UNKNOW		0xFFFFFFFF

/* Exported constants --------------------------------------------------------*/
#define CMD_AREA                   (uint32_t)(1<<16)  /* A16 = CLE  high */
#define ADDR_AREA                  (uint32_t)(1<<17)  /* A17 = ALE high */
#define DATA_AREA                  ((uint32_t)0x00000000)


/* NAND id structure */
typedef struct
{
    uint8_t maker_id;
    uint8_t device_id;
    uint8_t third_id;
    uint8_t fourth_id;
}nand_id_struct;
/* NAND memory address computation */
#define ADDR_1ST_CYCLE(ADDR)       (uint8_t)((ADDR)& 0xFF)
#define ADDR_2ND_CYCLE(ADDR)       (uint8_t)(((ADDR)& 0xFF00) >> 8)
#define ADDR_3RD_CYCLE(ADDR)       (uint8_t)(((ADDR)& 0xFF0000) >> 16)
#define ADDR_4TH_CYCLE(ADDR)       (uint8_t)(((ADDR)& 0xFF000000) >> 24)


/* FSMC NAND memory command */
#define	NAND_CMD_AREA_A            ((uint8_t)0x00)
#define	NAND_CMD_AREA_B            ((uint8_t)0x01)
#define NAND_CMD_AREA_C            ((uint8_t)0x50)
#define NAND_CMD_AREA_TRUE1        ((uint8_t)0x30)

#define NAND_CMD_WRITE0            ((uint8_t)0x80)
#define NAND_CMD_WRITE_TRUE1       ((uint8_t)0x10)

#define NAND_CMD_ERASE0            ((uint8_t)0x60)
#define NAND_CMD_ERASE1            ((uint8_t)0xD0)


#define NAND_CMD_LOCK_STATUS       ((uint8_t)0x7A)
#define NAND_BUSY                  ((uint8_t)0x00)
#define NAND_ERROR                 ((uint8_t)0x01)
#define NAND_READY                 ((uint8_t)0x40)
#define NAND_TIMEOUT_ERROR         ((uint8_t)0x80)

#define NAND_PAGE_SIZE             ((uint16_t)0x0800) /* 2 * 1024 bytes per page w/o Spare Area */
#define NAND_BLOCK_SIZE            ((uint16_t)0x0040) /* 64 pages per block */
#define NAND_ZONE_SIZE             ((uint16_t)0x800) /* 2048 Block per zone */
#define NAND_SPARE_AREA_SIZE       ((uint16_t)0x0040) /* last 64 bytes as spare area */
#define NAND_MAX_ZONE              ((uint16_t)0x0001) /* 1 zones of 4096 block */
#define NAND_ADDR_5					1			/* 1表示只发送4个字节的地址，1表示5个 */

/* 命令代码定义 */
#define NAND_CMD_COPYBACK_A			((uint8_t)0x00)		/* PAGE COPY-BACK 命令序列 */
#define NAND_CMD_COPYBACK_B			((uint8_t)0x35)
#define NAND_CMD_COPYBACK_C			((uint8_t)0x85)
#define NAND_CMD_COPYBACK_D			((uint8_t)0x10)

#define MAX_PHY_BLOCKS_PER_ZONE     2048	/* 每个区最大物理块号 */
#define MAX_LOG_BLOCKS_PER_ZONE     2000	/* 每个区最大逻辑块号 */

#define NAND_BLOCK_COUNT			2048 /* 块个数 */
#define NAND_PAGE_TOTAL_SIZE		(NAND_PAGE_SIZE + NAND_SPARE_AREA_SIZE)	/* 页面总大小 */


#define LSN0_OFFSET				0		/* 块内第1个page备用区的第0个字节 */
#define LSN1_OFFSET				1		/* 块内第1个page备用区的第1个字节 */
#define LSN2_OFFSET				2		/* 块内第1个page备用区的第2个字节 */
#define LSN3_OFFSET				3		/* 块内第1个page备用区的第3个字节 */
#define COR_OFFSET				4		/* 块内第1个page备用区的第3个字节 */
#define BBM_OFFSET				5		/* 块内第1个page备用区的第3个字节 */ 
#define ECC_OFFSET				6		/* 块内第1个page备用区的第3个字节 */  

#define NAND_OK  				0
#define NAND_FAIL 				1
#define NAND_TIMEOUT 			2

void NAND_Init(void);
void NAND_UnInit(void);
uint8_t NAND_Format(void);
uint32_t NAND_ReadID(nand_id_struct* nand_id);
uint8_t FSMC_NAND_ReadPage(uint8_t *_pBuffer, uint32_t _ulPageNo, uint16_t _usAddrInPage, uint16_t _usByteCount);
uint8_t FSMC_NAND_WritePage(uint8_t *_pBuffer, uint32_t _ulPageNo, uint16_t _usAddrInPage, uint16_t _usByteCount);
uint8_t FSMC_NAND_EraseBlock(uint32_t _ulBlockNo);

#endif /* __FSMC_NAND_H */
