#ifndef _RTOSTASKS_
#define _RTOSTASKS_

#define MAX_MENU_COUNT (uint8_t)(TASK_COUNT - 1)

typedef enum {
  DEFAULT_TASK = 0,
  MENU0_TASK,
  MENU1_TASK,
  MENU2_TASK,
  MENU3_TASK,
  TASK_COUNT
} tasks_t;

typedef enum {
  OLEDSWIPESIGNAL = 0x00000001,
  MENU0SIGNAL = 0x00000002,
  MENU1SIGNAL = 0x00000003,
  MENU2SIGNAL = 0x00000004,
  MENU3SIGNAL = 0x00000005,
} OledSwipeSignals_t;



#endif