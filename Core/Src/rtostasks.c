#include "cmsis_os.h"
#include "rtostasks.h"
#include "oled_128x32.h"
#include "font.h"

extern osThreadId defaultTaskHandle;
extern osThreadId SDCardWriteTaskHandle;
extern osThreadId OledSwipeMenuTaskHandle;
extern osThreadId SDCardReadTaskHandle;
extern osThreadId CreateTasksHandle;


void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

void StartSDCardWriteTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardWriteTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartSDCardWriteTask */
}

void StartOledSwipeMenuTask(void const * argument)
{
  /* USER CODE BEGIN StartOledSwipeMenuTask */
  /* Infinite loop */
  for(;;)
  {
    osEvent event = osSignalWait(OLEDSWIPESIGNAL, osWaitForever);
    if(event.value.signals == OLEDSWIPESIGNAL){
      oled_128x32_DrawString ("Menu:", FONT_6x8);

    }
    else{

    }
    osDelay(1);
  }
  /* USER CODE END StartOledSwipeMenuTask */
}

void StartSDCardReadTask(void const * argument)
{
  /* USER CODE BEGIN StartSDCardReadTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartSDCardReadTask */
}

void StartCreateTasks(void const * argument)
{
  /* USER CODE BEGIN StartCreateTasks */
  /* Infinite loop */
  for(;;)
  {
    /* definition and creation of SDCardWriteTask */
    osThreadDef(SDCardWriteTask, StartSDCardWriteTask, osPriorityIdle, 0, 128);
    SDCardWriteTaskHandle = osThreadCreate(osThread(SDCardWriteTask), NULL);

    /* definition and creation of OledTask */
    osThreadDef(OledSwipeMenuTask, StartOledSwipeMenuTask, osPriorityIdle, 0, 128);
    OledSwipeMenuTaskHandle = osThreadCreate(osThread(OledSwipeMenuTask), NULL);

     /* definition and creation of SDCardReadTask */
   osThreadDef(SDCardReadTask, StartSDCardReadTask, osPriorityIdle, 0, 128);
    SDCardReadTaskHandle = osThreadCreate(osThread(SDCardReadTask), NULL);
    vTaskDelete(NULL);
  }
  /* USER CODE END StartCreateTasks */
}