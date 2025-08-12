#ifndef _SD_CARD_LIB_
#define _SD_CARD_LIB_

#include "fatfs.h"

FRESULT  WriteSDCard (const char *filepath, uint8_t openorcreatefile, char *string);
FRESULT  ReadSDCard (const char *filepath, char *bufstring, uint8_t bytestoread);


#endif