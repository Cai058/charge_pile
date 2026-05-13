#ifndef __OPEN_NUM_TEST_H__
#define __OPEN_NUM_TEST_H__

#include <stdio.h>
#include <RTL.h>

/*
FILE* FOPEN  (
    const char* filename,   
    const char* mode);      

*/

FILE * FOPEN(const char* filename,  const char* mode);

/*
int FCLOSE  (
    FILE* fileStream);             

*/

int FCLOSE(FILE *fileStream);
extern void SystemReboot(void);

#endif

