#include "cmsis_os.h"
#include "rtostasks.h"
#include "oled_128x32.h"
#include "font.h"
#include "stdbool.h"
#include "stdint.h"


osThreadId defaultTaskHandle;
uint32_t defaultTaskBuffer[ 64 ];
osStaticThreadDef_t defaultTaskControlBlock;
osThreadId SDCardWriteTaskHandle;
uint32_t SDCardWriteTaskBuffer[ 64 ];
osStaticThreadDef_t SDCardWriteTaskControlBlock;
osThreadId OledSwipeMenuTaskHandle;
uint32_t OledSwipeMenuTaskBuffer[ 64 ];
osStaticThreadDef_t OledSwipeMenuTaskControlBlock;
osThreadId SDCardReadTaskHandle;
uint32_t SDCardReadTaskBuffer[ 64 ];
osStaticThreadDef_t SDCardReadTaskControlBlock;
osThreadId DisplayUpdateTaskHandle;
uint32_t DisplayUpdateTaskBuffer[ 64 ];
osStaticThreadDef_t DisplayUpdateTaskControlBlock;

volatile bool button_trigger = false;

#define  MAX_MENU_COUNT      1

extern oled_128x32_possition_t oled_128x32_possition;




typedef enum buttonstatus{
   BUTTON_ACTIVE,
   BUTTON_IDLE
}buttonstatus_t;

buttonstatus_t ButtonDeglitch(uint16_t delay){
  uint8_t deglitch = delay;
  buttonstatus_t status = BUTTON_IDLE;
      while(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET){
            if (deglitch-- > 0){
              status = BUTTON_ACTIVE;
              break;
            }
            else{
              status = BUTTON_IDLE;
            }
         }
         return status;
}

void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
      if(button_trigger == true){
        button_trigger = false;
        if ( ButtonDeglitch(50) == BUTTON_ACTIVE){
          osSignalSet(OledSwipeMenuTaskHandle, OLEDSWIPESIGNAL);
        }
      }
  }
  /* USER CODE END 5 */
}

void StartOledSwipeMenuTask(void const * argument)
{
  /* USER CODE BEGIN StartOledSwipeMenuTask */
  static uint8_t menu = 0;
 // UBaseType_t Stack = 0;
  /* Infinite loop */
  for(;;)
  {
   // Stack = uxTaskGetStackHighWaterMark(NULL);
    osEvent event = osSignalWait(OLEDSWIPESIGNAL, osWaitForever);
    if(event.value.signals == OLEDSWIPESIGNAL){
       switch(menu){
        case 0:
          oled_128x32_Clear();
          oled_128x32_Set_Position(&oled_128x32_possition, 9, 2);
          oled_128x32_DrawString ("SDCARD_W", FONT_6x8_);
      break;
        case 1:
          oled_128x32_Clear();
          oled_128x32_Set_Position(&oled_128x32_possition, 9, 2);
          oled_128x32_DrawString ("SDCARD_R", FONT_6x8_);
      break;
        case 2:
          oled_128x32_Clear();
          oled_128x32_Set_Position(&oled_128x32_possition, 9, 2);
          oled_128x32_DrawString ("SDCARD_R", FONT_6x8_);
      break;
    }
      if(menu < MAX_MENU_COUNT){
         menu++;
      }
        else{
          menu = 0;
      }
    }
  }
  /* USER CODE END StartOledSwipeMenuTask */
}

void StartSDCardReadTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardReadTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(SDCARDREADSIGNAL, osWaitForever);
    if(event.value.signals == SDCARDREADSIGNAL){
        osDelay(1);
   }

  /* USER CODE END StartSDCardReadTask */
  }
} 

void StartSDCardWriteTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardWriteTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(SDCARDWRITESIGNAL, osWaitForever);
    if(event.value.signals == SDCARDWRITESIGNAL){
        osDelay(1);
     }

  /* USER CODE END StartSDCardWriteTask */
  }
}

void StartDisplayUpdateTask(void const * argument)
{
  /* USER CODE BEGIN StartDisplayUpdateTask */
  /* Infinite loop */
  for(;;)
  {
    oled_128x32_Update(oled_buffer_array);
    osDelay(10);
  }
  /* USER CODE END StartDisplayUpdateTask */
}

typedef enum {
  DEFAULT_TASK = 0,
  SDCARD_WRITE_TASK,
  OLED_SWIPE_MENU_TASK,
  SDCARD_READ_TASK,
  DISPLAY_UPDATE_TASK,
  TASK_COUNT
}taskscount_t;


void StartCreateTasks(void const * argument)
{
  /* USER CODE BEGIN StartCreateTasks */
  /* Infinite loop */
      /* definition and creation of defaultTask */

    osThreadStaticDef(DEFAULT_TASK, StartDefaultTask, osPriorityIdle, 0, 64, defaultTaskBuffer, &defaultTaskControlBlock);
    defaultTaskHandle = osThreadCreate(osThread(DEFAULT_TASK), NULL);
    /* definition and creation of SDCardWriteTask */
    osThreadStaticDef(SDCARD_WRITE_TASK, StartSDCardWriteTask, osPriorityNormal, 0, 64, SDCardWriteTaskBuffer, &SDCardWriteTaskControlBlock);
    SDCardWriteTaskHandle = osThreadCreate(osThread(SDCARD_WRITE_TASK), NULL);

    /* definition and creation of OledTask */
     osThreadStaticDef(OLED_SWIPE_MENU_TASK, StartOledSwipeMenuTask, osPriorityNormal, 0, 64, OledSwipeMenuTaskBuffer, &OledSwipeMenuTaskControlBlock);
     OledSwipeMenuTaskHandle = osThreadCreate(osThread(OLED_SWIPE_MENU_TASK), NULL);

     /* definition and creation of SDCardReadTask */
    osThreadStaticDef(SDCARD_READ_TASK, StartSDCardReadTask, osPriorityNormal, 0, 64, SDCardReadTaskBuffer, &SDCardReadTaskControlBlock);
    SDCardReadTaskHandle = osThreadCreate(osThread(SDCARD_READ_TASK), NULL);

      /* definition and creation of DisplayUpdateTask */
    osThreadStaticDef(DISPLAY_UPDATE_TASK, StartDisplayUpdateTask, osPriorityNormal, 0, 64, DisplayUpdateTaskBuffer, &DisplayUpdateTaskControlBlock);
    DisplayUpdateTaskHandle = osThreadCreate(osThread(DISPLAY_UPDATE_TASK), NULL);
    vTaskDelete(NULL);
  /* USER CODE END StartCreateTasks */
}