#include  <stdarg.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <math.h>
#include <string.h>
#include "File_Config.h"
#include "init.h"
#include "md5.h"

/*º¯ÊıÉùÃ÷*/
char *MD5_file (char *path, int md5_len);
int Cal_MD5(char *path,char *res);
int Cal_DataMD5(unsigned char *data,unsigned int len, char *res);

