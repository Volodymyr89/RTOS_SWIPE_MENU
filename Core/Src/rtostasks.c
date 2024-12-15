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

void ButtonDeglitch(uint8_t delay){
  uint8_t deglitch = delay;
    while (deglitch--){
      osDelay(1);
      if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET){
          deglitch = delay;
        }
    }
}

void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
      if(button_trigger == true){
       button_trigger = false;
       ButtonDeglitch(70);
       osSignalSet(OledSwipeMenuTaskHandle, OLEDSWIPESIGNAL);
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
      oled_128x32_DrawString ("Menu:", FONT_6x8_);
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