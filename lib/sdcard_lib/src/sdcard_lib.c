#include "sd_card_lib.h"
#include <stdio.h>

#define BUFSIZE      100

FRESULT  WriteSDCard (const char *filepath, uint8_t openorcreatefile, char *string){
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, RESET);
  char buffer[BUFSIZE] = {[0 ... 99] = '\0'};

  static FATFS g_sFatFs;
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is invalid */;
  FIL file;
  int len;
  UINT bytes_written = 0;
  fresult = f_mount(&g_sFatFs, "0:", 0);        //mount SD card
  fresult = f_open(&file, filepath, openorcreatefile | FA_WRITE); //open file on SD card
  fresult = f_lseek(&file, file.fsize);         //go to the end of the file
  len = sprintf(buffer, string);    //generate some string
  if(len<=BUFSIZE){
    fresult = f_write(&file, buffer, len, &bytes_written);     //write data to the file
  }
    fresult = f_close(&file);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
  return fresult;
}

FRESULT  ReadSDCard (const char *filepath, char *bufstring, uint8_t bytestoread){
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, RESET);
  static FATFS g_sFatFs;
  uint8_t fresult = FR_INVALID_PARAMETER	/* (19) Given parameter is invalid */;
  FIL file;
  UINT bytes_read = 0;
  fresult = f_mount(&g_sFatFs, "0:", 0);        //mount SD card
  fresult = f_open(&file, filepath, FA_OPEN_ALWAYS | FA_READ); //open file on SD card
  fresult = f_read(&file, bufstring, bytestoread, &bytes_read);     //read data to the file
  fresult = f_close(&file);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
  return fresult;
}
