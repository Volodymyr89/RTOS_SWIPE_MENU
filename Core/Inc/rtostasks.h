#ifndef _RTOSTASKS_
#define _RTOSTASKS_

typedef enum{
  OLEDSWIPESIGNAL     =  0x00000001,
  SDCARDREADSIGNAL    =  0x00000002,
  SDCARDWRITESIGNAL   =  0x00000003
}OledSwipeSignals_t;

#endif