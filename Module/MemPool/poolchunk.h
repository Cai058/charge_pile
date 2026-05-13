#ifndef __POOLCHUNK_H__
#define __POOLCHUNK_H__
#include "list_pool_chunk.h"

//#define USE_RTX_POOLCHUNK

//#define CONF_POOLCHUNK



#ifdef  CONF_POOLCHUNK

//#define CONFIG_DEBUG
//can modify begin
#define PAGESIZE 128
#define SDRAMSIZE  1*1024*1024
#define MEMINFOCOUNT  200
//can modify end

#define FREEINFOCOUNT (MEMINFOCOUNT/2 + 1)
#define STRUCTSIZE  20
#define MALLOCLEVE  11

#define MALFREEINOFSIZE  ((FREEINFOCOUNT + PAGESIZE + MEMINFOCOUNT)*STRUCTSIZE)
#define POOLCHUNKSIZE (SDRAMSIZE  - MALFREEINOFSIZE)

#endif

#define SDRAM  __attribute__ ((section ("EXRAM")))
void MemOperationInit(void);
void * malloc(size_t Size);
void free(void *MemAdd);

#endif
