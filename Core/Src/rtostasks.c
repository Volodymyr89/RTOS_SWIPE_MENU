#include "cmsis_os.h"
#include "rtostasks.h"
#include "oled_128x32.h"
#include "font.h"
#include "stdbool.h"

extern osThreadId defaultTaskHandle;
extern osThreadId SDCardWriteTaskHandle;
extern osThreadId OledSwipeMenuTaskHandle;
extern osThreadId SDCardReadTaskHandle;
extern osThreadId DisplayUpdateTaskHandle;
extern osThreadId CreateTasksHandle;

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
          oled_128x32_Set_Position(&oled_128x32_possition, 15, 20);
          oled_128x32_DrawString ("WRITE TO SD CARD", FONT_6x8_);

      break;
        case 1:
          oled_128x32_Clear();
          oled_128x32_Set_Position(&oled_128x32_possition, 15, 20);
          oled_128x32_DrawString ("READ FROM SD CARD", FONT_6x8_);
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

void StartCreateTasks(void const * argument)
{
  /* USER CODE BEGIN StartCreateTasks */
  /* Infinite loop */
  for(;;)
  {
    /* definition and creation of SDCardWriteTask */
    osThreadDef(SDCardWriteTask, StartSDCardWriteTask, osPriorityNormal, 0, 64);
    SDCardWriteTaskHandle = osThreadCreate(osThread(SDCardWriteTask), NULL);

    /* definition and creation of OledTask */
    osThreadDef(OledSwipeMenuTask, StartOledSwipeMenuTask, osPriorityNormal, 0, 64);
    OledSwipeMenuTaskHandle = osThreadCreate(osThread(OledSwipeMenuTask), NULL);

     /* definition and creation of SDCardReadTask */
    osThreadDef(SDCardReadTask, StartSDCardReadTask, osPriorityNormal, 0, 64);
    SDCardReadTaskHandle = osThreadCreate(osThread(SDCardReadTask), NULL);

      /* definition and creation of DisplayUpdateTask */
    osThreadDef(DisplayUpdateTask, StartDisplayUpdateTask, osPriorityNormal, 0, 64);
    DisplayUpdateTaskHandle = osThreadCreate(osThread(DisplayUpdateTask), NULL);
    vTaskDelete(NULL);
  }
  /* USER CODE END StartCreateTasks */
}