#ifndef __GETLATESTDOCUMENT_H__
#define __GETLATESTDOCUMENT_H__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <RTL.h>
#include "PCF8563_driver.h"
#include <File_Config.h>
#include "poolchunk.h"
#include "GlobalDefine.h"
#include "cJSON.h"
#include "eeprom.h"

/**
*GetLatestFile - 获取最新二十个文件
*@FileContext: 存储文件内容指针
*@PathName: 存储文件的绝对路径指针
*@FileType: 存储文件的类型指针
*return value: 1 无文件， -1 执行错误， 0执行成功
*/
int GetLatestFile(char *FileContext, char *PathName, int *FileType);

/**
*DeleteSendFile - 删除已发送成功的文件
*@PathName 需要删除文件的绝对路径
*return value: 0 删除成功， -1 删除失败
*/
int DeleteSendFile(const char *PathName);

/**
*WriteFileToNand - 写文件到nandflash中
*@TextBuff: 需要写入的文件内容
*@TextSize: 写入文件内容的大小
*@FileType: 写入文件的类型
*return value: 0 写入成功， -1 写入失败
*/
int  WriteFileToNand(char *TextBuff, int TextSize, int FileType);

/**
*OverstockedCount - 获取发送目录下文件个数
*@SendFileCount ： 存储文件个数的变量
*@PackFileCount :  已打包文件的个数
*@NandFreeCount :  NandFlash剩余量
*return value： none
*/
void OverstockedCount(int *SendFileCount, int *PackFileCount, int *NandFreeCount);
/**
*
*初始化文件系统
*/
extern void FileSystemInit(void);///by cph 0726


#endif


