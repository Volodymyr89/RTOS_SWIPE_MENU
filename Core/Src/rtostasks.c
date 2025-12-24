/**
 * -------------------------------------------------------------------------------------+
 * @desc        RTOS tasks for OLED menu system with SD card support
 * -------------------------------------------------------------------------------------+
 * @source      
 *              Copyright (C) 2025 Volodymyr Batih.
 *              Written by Volodymyr Batih (volodymyrb89@gmail.com)
 *
 * @author      Volodymyr Batih
 * @date        19.10.2025
 * @file        rtostasks.c
 * @version     1.0
 * @tested      STM32F103
 *
 * @depend      
 * -------------------------------------------------------------------------------------+
 * @descr      This file contains RTOS tasks implementation for OLED menu system
 * -------------------------------------------------------------------------------------+
 * @usage      This code is intended to be used with STM32 microcontrollers for baic menu
 *            navigation on OLED display with SD card read/write capabilities.
 */

#include "font.h"
#include "SSD1306_128x32_128x64.h"
#include "sdcard_lib.h"
#include "stdbool.h"
#include "rtostasks.h"
#include "cmsis_os.h"

volatile bool button_trigger = false;

#ifdef USE_5x8_FONT
  uint8_t font_to_set = FONT_5x8_;
#endif
#ifdef USE_6x8_FONT
  uint8_t font_to_set = FONT_6x8_;
#endif
#ifdef USE_8x8_FONT
 uint8_t font_to_set = FONT_8x8_;
#endif

osThreadId defaultTaskHandle;
uint32_t defaultTaskBuffer[64];
osStaticThreadDef_t defaultTaskControlBlock;

osThreadId menu0TaskHandle;
uint32_t menu0TaskBuffer[64];
osStaticThreadDef_t menu0TaskControlBlock;

osThreadId menu1TaskHandle;
uint32_t menu1TaskBuffer[64];
osStaticThreadDef_t menu1TaskControlBlock;

osThreadId menu2TaskHandle;
uint32_t menu2TaskBuffer[64];
osStaticThreadDef_t menu2TaskControlBlock;

osThreadId menu3TaskHandle;
uint32_t menu3TaskBuffer[64];
osStaticThreadDef_t menu3TaskControlBlock;

osThreadId menu4TaskHandle;
uint32_t menu2TaskBuffer[64];
osStaticThreadDef_t menu2TaskControlBlock;

osThreadId OledSwipeMenuTaskHandle;
uint32_t OledSwipeMenuTaskBuffer[64];
osStaticThreadDef_t OledSwipeMenuTaskControlBlock;

osThreadId DisplayUpdateTaskHandle;
uint32_t DisplayUpdateTaskBuffer[64];
osStaticThreadDef_t DisplayUpdateTaskControlBlock;


extern oled_possition_t oled_128x32_possition;

typedef enum buttonstatus { BUTTON_PRESSED, BUTTON_IDLE } buttonstatus_t;

buttonstatus_t ButtonDeglitch(uint16_t delay) {
  uint8_t deglitch = delay;
  buttonstatus_t status = BUTTON_IDLE;
  while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET &&
         status == BUTTON_IDLE) {
    if (deglitch-- > 0) {
      status = BUTTON_PRESSED;
      break;
    } else {
      status = BUTTON_IDLE;
    }
  }
  return status;
}

void StartDefaultTask(void const* argument) {
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for (;;) {
    if (button_trigger == true) {
      button_trigger = false;
      if (ButtonDeglitch(80) == BUTTON_PRESSED) {
        osSignalSet(OledSwipeMenuTaskHandle, OLEDSWIPESIGNAL);
      }
    }
  }
  /* USER CODE END 5 */
}


void StartOledSwipeMenuTask(void const* argument) {
  /* USER CODE BEGIN StartOledSwipeMenuTask */
  static uint8_t menu = 0;
  // UBaseType_t Stack = 0;
  /* Infinite loop */
  for (;;) {
    // Stack = uxTaskGetStackHighWaterMark(NULL);
    osEvent event = osSignalWait(OLEDSWIPESIGNAL, osWaitForever);
    if (event.value.signals == OLEDSWIPESIGNAL) {
      switch (menu) {
        case 0:
          scroll_through_display("MENU_0    ", font_to_set, 40);
          event.value.signals = MENU0SIGNAL;
          break;
        case 1:
          scroll_through_display("MENU_1   ", font_to_set, 40);
          event.value.signals = MENU1SIGNAL;
          break;
        case 2:
          scroll_through_display("MENU_2    ", font_to_set, 40);
          event.value.signals = MENU2SIGNAL;
          break;
        case 3:
          scroll_through_display("MENU_3   ", font_to_set, 40);
          event.value.signals = MENU3SIGNAL;
          break;
      }
      if (menu < MAX_MENU_COUNT) {
        menu++;
      } else {
        menu = 0;
      }
    }
  }
  /* USER CODE END StartOledSwipeMenuTask */
}

void StartMenu0Task(void const* argument) {
  /* USER CODE BEGIN StartMenu0Task */
  /* Infinite loop */
// CreateDirectorySDCard("0:/menu0", CREATE_FOLDER);
//  WriteSDCard("0:/log.txt", FA_OPEN_ALWAYS,"Menu 0 accessed\r\n");
  for (;;) {
    osEvent event = osSignalWait(MENU0SIGNAL, osWaitForever);
    if (event.value.signals == MENU0SIGNAL) {

      osDelay(1);
    }

    /* USER CODE END StartMenu0Task */
  }
}

void StartMenu1Task(void const* argument) {
  /* USER CODE BEGIN StartMenu0Task */
  /* Infinite loop */
  for (;;) {
    osEvent event = osSignalWait(MENU1SIGNAL, osWaitForever);
    if (event.value.signals == MENU1SIGNAL) {
      osDelay(1);
    }

    /* USER CODE END StartMenu0Task */
  }
}

void StartMenu2Task(void const* argument) {
  /* USER CODE BEGIN StartMenu2Task */
  /* Infinite loop */
  for (;;) {
    osEvent event = osSignalWait(MENU2SIGNAL, osWaitForever);
    if (event.value.signals == MENU2SIGNAL) {
      osDelay(1);
    }

    /* USER CODE END StartMenu2Task */
  }
}

void StartMenu3Task(void const* argument) {
  /* USER CODE BEGIN StartMenu3Task */
  /* Infinite loop */
  for (;;) {
    osEvent event = osSignalWait(MENU3SIGNAL, osWaitForever);
    if (event.value.signals == MENU3SIGNAL) {
      osDelay(1);
    }

    /* USER CODE END StartMenu3Task */
  }
}

void StartDisplayUpdateTask(void const* argument) {
  /* USER CODE BEGIN StartDisplayUpdateTask */
  /* Infinite loop */
  for (;;) {
    oled_Update(oled_buffer_array);
    osDelay(10);
  }
  /* USER CODE END StartDisplayUpdateTask */
}

void StartCreateTasks(void const* argument) {
  /* USER CODE BEGIN StartCreateTasks */
  /* Infinite loop */
  /* definition and creation of defaultTask */
  osThreadStaticDef(DEFAULT_TASK, StartDefaultTask, osPriorityIdle, 0, 64,
                    defaultTaskBuffer, &defaultTaskControlBlock);
  defaultTaskHandle = osThreadCreate(osThread(DEFAULT_TASK), NULL);
  /* definition and creation of menu0Task */
  osThreadStaticDef(MENU0_TASK, StartMenu0Task, osPriorityNormal, 0, 64,
                    menu0TaskBuffer, &menu0TaskControlBlock);
  menu0TaskHandle = osThreadCreate(osThread(MENU0_TASK), NULL);

  /* definition and creation of menu1Task */
  osThreadStaticDef(MENU1_TASK, StartMenu1Task, osPriorityNormal, 0, 64,
                    menu1TaskBuffer, &menu1TaskControlBlock);
  menu1TaskHandle = osThreadCreate(osThread(MENU1_TASK), NULL);

  /* definition and creation of menu2Task */
  osThreadStaticDef(MENU2_TASK, StartMenu2Task, osPriorityNormal, 0, 64,
                    menu2TaskBuffer, &menu2TaskControlBlock);
  menu2TaskHandle = osThreadCreate(osThread(MENU2_TASK), NULL);

  /* definition and creation of menu3Task */
  osThreadStaticDef(MENU3_TASK, StartMenu3Task, osPriorityNormal, 0, 64,
                    menu3TaskBuffer, &menu3TaskControlBlock);
  menu3TaskHandle = osThreadCreate(osThread(MENU3_TASK), NULL);

  /* definition and creation of OledTask */
  osThreadStaticDef(OLED_SWIPE_MENU_TASK, StartOledSwipeMenuTask,
                    osPriorityNormal, 0, 64, OledSwipeMenuTaskBuffer,
                    &OledSwipeMenuTaskControlBlock);
  OledSwipeMenuTaskHandle =
      osThreadCreate(osThread(OLED_SWIPE_MENU_TASK), NULL);

  /* definition and creation of DisplayUpdateTask */
  osThreadStaticDef(DISPLAY_UPDATE_TASK, StartDisplayUpdateTask,
                    osPriorityNormal, 0, 64, DisplayUpdateTaskBuffer,
                    &DisplayUpdateTaskControlBlock);
  DisplayUpdateTaskHandle = osThreadCreate(osThread(DISPLAY_UPDATE_TASK), NULL);
  vTaskDelete(NULL);
  /* USER CODE END StartCreateTasks */
}