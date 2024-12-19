#include "cmsis_os.h"
#include "rtostasks.h"
#include "oled_128x32.h"
#include "font.h"
#include "stdbool.h"

extern osThreadId defaultTaskHandle;
extern osThreadId SDCardWriteTaskHandle;
extern osThreadId OledSwipeMenuTaskHandle;
extern osThreadId SDCardReadTaskHandle;
extern osThreadId CreateTasksHandle;

volatile bool button_trigger = false;

#define  MAX_MENU_COUNT      4

extern oled_128x32_possition_t oled_128x32_possition;

typedef enum buttonstatus{
   BUTTON_ACTIVE,
   BUTTON_IDLE
}buttonstatus_t;

buttonstatus_t ButtonDeglitch(uint16_t delay){
  uint8_t deglitch = delay;
  bool button_pressed = false;
    while (deglitch--){
      if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET){
          button_pressed = true;
        }
        else{
          button_pressed = false;
          deglitch = delay;
        }
    }
    if(button_pressed){
      while((HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET)){}
    }
}

void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  static uint8_t menu = 0;
  /* Infinite loop */
  for(;;)
  {
      if(button_trigger == true){
       button_trigger = false;
       ButtonDeglitch(1000);
       if(menu<MAX_MENU_COUNT){
        menu++;
       }
        else{
          menu = 0;
        }
       switch(menu){
        case 1:
          osSignalSet(OledSwipeMenuTaskHandle, OLEDSWIPESIGNAL);
        break;
        case 2:

        break;
        case 3:

        break;
        case 4:

        break;
       }
 
      }
  }
  /* USER CODE END 5 */
}

void StartSDCardWriteTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardWriteTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(SDCARDWRITE, osWaitForever);
    if(event.value.signals == SDCARDWRITE){

     }
  // osDelay(1);
  /* USER CODE END StartSDCardWriteTask */
  }
}

void StartOledSwipeMenuTask(void const * argument)
{
  /* USER CODE BEGIN StartOledSwipeMenuTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(OLEDSWIPESIGNAL, osWaitForever);
    if(event.value.signals == OLEDSWIPESIGNAL){
      oled_128x32_Set_Position(&oled_128x32_possition, 40, 20);
      oled_128x32_DrawString ("Menu:", FONT_8x8_);
      oled_128x32_Update(oled_buffer_array);
    }
    else{

    }
   // osDelay(1);
  }
  /* USER CODE END StartOledSwipeMenuTask */
}

void StartSDCardReadTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardReadTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(SDCARDREAD, osWaitForever);
    if(event.value.signals == SDCARDREAD){
   
   }
   // osDelay(1);
  /* USER CODE END StartSDCardReadTask */
  }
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
    osThreadDef(OledSwipeMenuTask, StartOledSwipeMenuTask, osPriorityAboveNormal, 0, 256);
    OledSwipeMenuTaskHandle = osThreadCreate(osThread(OledSwipeMenuTask), NULL);

     /* definition and creation of SDCardReadTask */
   osThreadDef(SDCardReadTask, StartSDCardReadTask, osPriorityNormal, 0, 64);
    SDCardReadTaskHandle = osThreadCreate(osThread(SDCardReadTask), NULL);
    vTaskDelete(NULL);
  }
  /* USER CODE END StartCreateTasks */
}