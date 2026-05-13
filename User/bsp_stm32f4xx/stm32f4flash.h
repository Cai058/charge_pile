#ifndef __STM32F4FLASH_H
#define __STM32F4FLASH_H

//#include "stm32f4xx.h"
#include <stdint.h>///by cph 0510
#include "stm32f4xx_flash.h"

#define STM32_FLASH_BASE 0x08000000 //STM32的FLASH起始地址

uint32_t STM32F4FLASH_ReadWord(uint32_t FlashAddr);
FLASH_Status STM32F4FLASH_CheckEmpty(uint32_t StartAddr,uint32_t EndAddr);
void STM32F4FLASH_Write(uint32_t WriteAddr,uint32_t *pBuffer,uint32_t NumToWrite);
void STM32F4FLASH_Read(uint32_t ReadAddr,uint32_t *pBuffer,uint32_t NumToRead);



#endif
