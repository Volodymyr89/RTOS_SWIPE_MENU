/**
 * -------------------------------------------------------------------------------------+
 * @desc        SSD1306 128x32 and 128x64 basic operation
 * -------------------------------------------------------------------------------------+
 * @source      
 *              Copyright (C) 2025 Volodymyr Batih.
 *              Written by Volodymyr Batih (volodymyrb89@gmail.com)
 *
 * @author      Volodymyr Batih
 * @date        08.10.2025
 * @file        SSSD1306_128x32_128x64.c
 * @version     1.0
 * @tested      STM32F103
 *
 * @depend      
 * -------------------------------------------------------------------------------------+
 * @descr       LCD basic initialisation, char, string functions and shift through the display (for example for different menu types)
 * -------------------------------------------------------------------------------------+
 * @usage       Display characters, strings and shift data across display
 */

#include "SSD1306_128x32_128x64.h"
#include "font.h"

extern I2C_HandleTypeDef hi2c1;
extern DMA_HandleTypeDef hdma_i2c1_tx;


#if defined OLED_128X32
// @var array Chache memory Lcd 4 * 128 = 512
uint8_t oled_buffer_array[MEM_SIZE] = {SSD1306_DATA_STREAM};
#else
uint8_t oled_buffer_array[MEM_SIZE] = {SSD1306_DATA_STREAM};
#endif

uint8_t init_ssd1306[] = {
    SSD1306_COMMAND_STREAM,
    SSD1306_DISPLAY_OFF,  // 0xAE = Set Display OFF
    SSD1306_SET_MUX_RATIO,
    #ifdef OLED_128X32
      0x1F,  // 0xA8 - 0x3F for 128 x 64 version (64MUX)
            //  - 0x1F for 128 x 32 version (32MUX)
    #else
      0x3F,
    #endif
    SSD1306_MEMORY_ADDR_MODE,
    0x00,                    // 0x20 = Set Memory Addressing Mode
                             // 0x00 - Horizontal Addressing Mode
                             // 0x01 - Vertical Addressing Mode
                             // 0x02 - Page Addressing Mode (RESET)
    SSD1306_SET_START_LINE,  // 0x40
    SSD1306_DISPLAY_OFFSET,
    0x00,                     // 0xD3
    SSD1306_SEG_REMAP_OP,     // 0xA0 / remap 0xA1
    SSD1306_COM_SCAN_DIR_OP,  // 0xC0 / remap 0xC8
    SSD1306_COM_PIN_CONF,
    #ifdef  OLED_128X32
      0x02,  // 0xDA, 0x12 - Disable COM Left/Right remap, Alternative COM pin
           // configuration 0x12 - for 128 x 64 version 0x02 - for 128 x 32
           // version
    #else
      0x12,
    #endif
    SSD1306_SET_CONTRAST,
    0xFF,                     // 0x81, 0x7F - reset value (max 0xFF)
    SSD1306_DIS_ENT_DISP_ON,  // 0xA4
    SSD1306_DIS_NORMAL,       // 0xA6
    SSD1306_SET_OSC_FREQ,
    0x80,  // 0xD5, 0x80 => D=1; DCLK = Fosc / D <=> DCLK = Fosc
    SSD1306_SET_PRECHARGE,
    0xC2,  // 0xD9, higher value less blinking
           // 0xC2, 1st phase = 2 DCLK,  2nd phase = 13 DCLK
    SSD1306_VCOM_DESELECT,
    0x20,  // Set V COMH Deselect, reset value 0x22 = 0,77xUcc
    SSD1306_SET_CHAR_REG,
    0x14,                  // 0x8D, Enable charge pump during display on
    SSD1306_DEACT_SCROLL,  // 0x2E
    0xA4,                  // follow RAM content 0xA4 and 0xA5 set entire display ON
    SSD1306_DISPLAY_ON,    // 0xAF = Set Display ON
};

oled_possition_t oled_possition = {0, 0};

typedef struct {
  uint32_t start_time;
  uint32_t stop_time;
  uint32_t diff_time;
}timeout_t;


/*simple way of catching error and handle it if possible*/
void error_catcher(error_code error){
  switch(error){
    case SSD1306_TIMEOUT:
      NVIC_SystemReset(); //issue full system reset
      break;
    case SSD1306_OUT_OF_RANGE:
      while(1){
        HAL_Delay(100);
      }
    case SSD1306_CHARACTER_OUT_OF_RANGE:
      while(1){
        HAL_Delay(100);
      }
    case SSD1306_POSSITION_OUT_OF_MEM_SIZE:
      while(1){
        HAL_Delay(100);
      }
  }
}

/*first define start possition od anything to be displyed*/
void oled_Set_Position(oled_possition_t *position, uint8_t posx, uint8_t posy) {
  uint8_t page = 0;
  page = posy >> 3;  // find page
  position->x_pos = posx;
  if ((posx > MAX_X) || (posy > MAX_Y)) {  // if out of range
    error_catcher(SSD1306_OUT_OF_RANGE);
  } else {
    position->offset = (posx + (page << 7) + 1) + 1;
  }
}


uint8_t init_oled_array_size = (sizeof(init_ssd1306) / sizeof(init_ssd1306[0])); // calculate size of array
/*transmit data using DMA*/
void I2C_DMA_Transmit(uint8_t *data_ptr, uint16_t size, uint8_t time_out) {
  timeout_t timeout = {0, 0, 0};
  timeout.start_time = HAL_GetTick();
  while(1){
    while (HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY){}
    while (HAL_I2C_Master_Transmit_DMA(&hi2c1, OLED_I2C_ADDRESS, data_ptr, size) != HAL_OK){}
    timeout.stop_time = HAL_GetTick();
    if(timeout.stop_time - timeout.start_time >= time_out){
       error_catcher(SSD1306_TIMEOUT);
    }
    else{
      break; //steo out of the function
    } 
  }
}
/*init oled display for basic operation*/
void oled_Init(uint8_t *data, uint8_t size) {
  I2C_DMA_Transmit(data, size, TIMEOUT);
}
/*call this to update data on the screen*/
void oled_Update(uint8_t *data) {
  I2C_DMA_Transmit(data, MEM_SIZE, TIMEOUT);
}

/*set one pixel*/
void oled_Set_Pixel(uint8_t x, uint8_t y) {
  uint8_t pixel = 0;
  uint8_t page = 0;
  static uint32_t index = 0;
  page = y >> 3;                        // find page (y / 8)
  pixel = 1 << (y - (page << 3));       // which pixel (y % 8)
  index = x + (page << 7) + 1;          // update counter
  oled_buffer_array[index++] |= pixel;  // save pixel
}

/*clear whole display*/
void oled_Clear(void) {
  for (uint16_t i = 1; i < MEM_SIZE; i++) {
    oled_buffer_array[i] = 0;
  }
}

uint16_t total_shift = 0;  // global variable for scroll function

/*draw character, includes shift function to use in scroll_through_display func*/
void oled_DrawChar(char character, uint8_t fonts, bool scroll) {
  uint8_t columns_number = 0;
  uint8_t char_cols_lenth = 0;
  uint8_t const *chose_font_ptr = NULL;


  // Check if character is valid
  if (character < 32 || character > 126) {
    error_catcher(SSD1306_CHARACTER_OUT_OF_RANGE);
  } else {
    switch (fonts) {
      #ifdef  USE_5x8_FONT
        case FONT_5x8_:
          char_cols_lenth = CHARS_COLS_LENGTH_5x8;
          chose_font_ptr = &FONT_5x8[character - 32][columns_number];
          break;
      #endif
      #ifdef USE_6x8_FONT
        case FONT_6x8_:
          char_cols_lenth = CHARS_COLS_LENGTH_6x8;
          chose_font_ptr = &FONT_6x8[character - 32][columns_number];
          break;
      #endif
      #ifdef USE_8x8_FONT
        case FONT_8x8_:
          char_cols_lenth = CHARS_COLS_LENGTH_8x8;
          chose_font_ptr = &FONT_8x8[character - 32][columns_number];
          break;
      #endif
      default:
        break;
    }
    if (scroll == true) {  // if scroll is activated text will be shifting  to
                           // right in runtime
      columns_number = char_cols_lenth - 1;
      uint8_t char_shift = 0;
      while (char_shift < char_cols_lenth) {
        oled_buffer_array[oled_possition.offset] = chose_font_ptr[columns_number];
        oled_Update(oled_buffer_array);
        columns_number--;
        total_shift++;
        char_shift++;
        for (uint8_t i = total_shift; i > 0; i--) {
          oled_buffer_array[oled_possition.offset + i] = oled_buffer_array[oled_possition.offset + i - 1];
        }
        if (total_shift + oled_possition.x_pos >=MAX_X) {  // when text reach the end of screen start clearing from// begining
          oled_buffer_array[oled_possition.offset + total_shift--] = 0x00;  // clear string characters when they reach limit on screen
        }
      }
    } else {
      while (columns_number < char_cols_lenth) {
        oled_buffer_array[oled_possition.offset] = chose_font_ptr[columns_number];
        columns_number++;
        if (oled_possition.offset < MEM_SIZE) {
          oled_possition.offset++;
        } else {
          error_catcher(SSD1306_POSSITION_OUT_OF_MEM_SIZE);
        }
      }
    }
  }
}

/*shift trough buffer any information speed of sequential shif depends on I2C speed too*/
void scroll_through_display(char *str, uint8_t fonts, uint8_t scroll_untill) {
  uint8_t len = strlen(str);
  while (len > 0) {
    oled_DrawChar(str[--len], fonts, true);
  }
  oled_buffer_array[oled_possition.offset] = 0x00;
  while (scroll_untill--) {
    total_shift++;
    oled_Update(oled_buffer_array);
    for (uint16_t i = total_shift; i > 0; i--) {
      oled_buffer_array[oled_possition.offset + i] =
          oled_buffer_array[oled_possition.offset + i - 1];
    }
    if (total_shift + oled_possition.x_pos >= MAX_X) {  // when text reach the end of screen start clearing from begining
      oled_buffer_array[oled_possition.offset + total_shift--] = 0x00;  // clear string characters when they reach limit on screen
    }
  }
}

/*Draw bunch of characters*/
void oled_DrawString(char *str, uint8_t fonts) {
  while (*str != '\0') {
    oled_DrawChar(*str++, fonts, false);
  }
}
