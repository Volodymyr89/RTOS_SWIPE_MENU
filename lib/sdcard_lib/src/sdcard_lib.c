#include "sdcard_lib.h"
#include <stdio.h>

#define BUFSIZE      100

typedef enum {
  LED_OFF = 0,
  LED_ON
} LED_State_t;

void SignalLEd(bool state){
  if(state){
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, RESET);
  }
  else{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
  }
}

FRESULT CreateDirectorySDCard (const char *filepath, SD_Create_Delete_Folder_t createordelete){
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is invalid */;
  SignalLEd(LED_ON);
  static FATFS g_sFatFs;
  if(f_mount(&g_sFatFs, "0:", 1) == FR_OK){            // "0:" is logical drive number
      if(createordelete == CREATE_FOLDER){
        fresult = f_mkdir(filepath);               //create directory on SD card
     }
      else{
        fresult = f_unlink(filepath);              //delete directory on SD card
     }
  }
  else{
      fresult = FR_DISK_ERR;
  } 
  SignalLEd(LED_OFF);
  return fresult;
}

FRESULT  PutTimestamp (const char *filepath, const FILINFO* info){
  SignalLEd(LED_ON);
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is inv  alid */;
  fresult = f_utime(filepath, info);   //set timestamp on file or directory
  SignalLEd(LED_OFF);
  return fresult;
}
FRESULT  WriteSDCard (const char *filepath, uint8_t openorcreatefile, char *string){
  char buffer[BUFSIZE] = {[0 ... (BUFSIZE-1)] = '\0'};
  static FATFS g_sFatFs;
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is invalid */;
  FIL file;
  int len;
  SignalLEd(LED_ON);
  UINT bytes_written = 0;
  if(f_mount(&g_sFatFs, "0:", 0) == FR_OK){                             //mount SD card
    if(f_open(&file, filepath, openorcreatefile | FA_WRITE) == FR_OK){ //open file on SD card
      if(f_lseek(&file, file.fsize) == FR_OK){                        //go to the end of the file
        fresult = FR_OK;                  
      }
      else{
        fresult = FR_DISK_ERR;
      }
    }
    else{
      fresult = FR_DISK_ERR;
    }
  }
  else{
    fresult = FR_DISK_ERR;
  }
       
  len = sprintf(buffer, string);    //generate some string
  if(len<=BUFSIZE && fresult == FR_OK){
    fresult = f_write(&file, buffer, len, &bytes_written);     //write data to the file
  }
  fresult = f_close(&file);
  SignalLEd(LED_OFF);
  return fresult;
}

FRESULT  ReadSDCard (const char *filepath, char *bufstring, uint8_t bytestoread){
  SignalLEd(LED_ON);
  static FATFS g_sFatFs;
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is invalid */;
  FIL file;
  UINT bytes_read = 0;
  if(f_mount(&g_sFatFs, "0:", 0) == FR_OK){        //mount SD card
    if(f_open(&file, filepath, FA_OPEN_ALWAYS | FA_READ) == FR_OK){ //open file on SD card
        if(f_read(&file, bufstring, bytestoread, &bytes_read) == FR_OK){     //read data to the file
          fresult = f_close(&file);
        }
        else{
          fresult = FR_DISK_ERR;
        }
    }
    else{
      fresult = FR_DISK_ERR;
    }
  }
  else{
    fresult = FR_DISK_ERR;
  }

  SignalLEd(LED_OFF);
  return fresult;
}
