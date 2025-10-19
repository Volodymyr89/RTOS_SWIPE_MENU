#ifndef _SDCARD_LIB_
#define _SDCARD_LIB_

#include "fatfs.h"
#include <stdbool.h>

typedef enum {
  CREATE_FOLDER = 0,
  DELETE_FOLDER
} SD_Create_Delete_Folder_t;

FRESULT  WriteSDCard (const char *filepath, uint8_t openorcreatefile, char *string);
FRESULT  ReadSDCard (const char *filepath, char *bufstring, uint8_t bytestoread);
void SignalLEd(bool state);
FRESULT  CreateDirectorySDCard (const char *filepath, SD_Create_Delete_Folder_t createordelete);
FRESULT  PutTimestamp (const char *filepath, const FILINFO* info);
#endif