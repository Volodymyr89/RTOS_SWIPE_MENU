#include "oled_128x32.h"
#include "font.h"


#if !defined  (OLED_128X32) || (OLED_128X64)
   #warning ################ Please define OLED Display Type ################################
#endif

extern I2C_HandleTypeDef hi2c1;
extern DMA_HandleTypeDef hdma_i2c1_tx;

#if defined OLED_128X32
   // @var array Chache memory Lcd 4 * 128 = 512
   uint8_t oled_buffer_array[MEM_SIZE] = {SSD1306_DATA_STREAM};
   uint8_t _counter = 0;
#else

#endif


uint8_t init_ssd1306[] = {         
  SSD1306_COMMAND_STREAM,
  SSD1306_DISPLAY_OFF,                                            // 0xAE = Set Display OFF
  SSD1306_SET_MUX_RATIO,
   0x1F,                                                           // 0xA8 - 0x3F for 128 x 64 version (64MUX)  
                                                                  //  - 0x1F for 128 x 32 version (32MUX)
  SSD1306_MEMORY_ADDR_MODE,
  0x00,                                                           // 0x20 = Set Memory Addressing Mode
                                                                  // 0x00 - Horizontal Addressing Mode
                                                                  // 0x01 - Vertical Addressing Mode
                                                                  // 0x02 - Page Addressing Mode (RESET)
  SSD1306_SET_START_LINE,                                         // 0x40
  SSD1306_DISPLAY_OFFSET,
  0x00,                                                           // 0xD3
  SSD1306_SEG_REMAP_OP,                                           // 0xA0 / remap 0xA1
  SSD1306_COM_SCAN_DIR_OP,                                        // 0xC0 / remap 0xC8
  SSD1306_COM_PIN_CONF,
  0x02,                                                           // 0xDA, 0x12 - Disable COM Left/Right remap, Alternative COM pin configuration
                                                                  // 0x12 - for 128 x 64 version
                                                                  // 0x02 - for 128 x 32 version
  SSD1306_SET_CONTRAST,
  0xF0,                                                           // 0x81, 0x7F - reset value (max 0xFF)
  SSD1306_DIS_ENT_DISP_ON,                                        // 0xA4
  SSD1306_DIS_NORMAL,                                             // 0xA6
  SSD1306_SET_OSC_FREQ,
  0x80,                                                           // 0xD5, 0x80 => D=1; DCLK = Fosc / D <=> DCLK = Fosc
  SSD1306_SET_PRECHARGE, 
  0xc2,                                                           // 0xD9, higher value less blinking
                                                                  // 0xC2, 1st phase = 2 DCLK,  2nd phase = 13 DCLK
  SSD1306_VCOM_DESELECT,
  0x20,                                                           // Set V COMH Deselect, reset value 0x22 = 0,77xUcc
  SSD1306_SET_CHAR_REG,
  0x14,                                                           // 0x8D, Enable charge pump during display on
  SSD1306_DEACT_SCROLL,                                           // 0x2E
  0xA4,                                                           //follow RAM content A5 set entire display ON
  SSD1306_DISPLAY_ON,                                             // 0xAF = Set Display ON
};



#if defined OLED_128X32
   oled_128x32_possition_t oled_128x32_possition = {0, 0};
#else
   oled_128x32_possition_t oled_128x64_possition = {0, 0};
#endif

uint8_t init_oled_array_size = (sizeof(init_ssd1306)/sizeof(init_ssd1306[0]));

oled_status I2C_DMA_Transmit(uint8_t *data_ptr, uint16_t size) {
   uint8_t return_status = 0;

   while(HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY){}
   if (HAL_I2C_Master_Transmit_DMA(&hi2c1, OLED_I2C_ADDRESS, data_ptr, size) == HAL_OK){
      return_status = SSD1306_OK;
   }
   else{
      return_status = SSD1306_ERROR;
   }

   return return_status;
}
oled_status oled_128x32_Init(uint8_t *data, uint8_t size){
   uint8_t return_status = SSD1306_ERROR;

   while(HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY){}
   if (HAL_I2C_Master_Transmit_DMA(&hi2c1, OLED_I2C_ADDRESS, data, size) == HAL_OK){
      return_status = SSD1306_OK;
   }
   else{
      return_status = SSD1306_ERROR;
   }

   return return_status;
  
}

oled_status oled_128x32_Update(uint8_t *data){
     return I2C_DMA_Transmit(data, MEM_SIZE);
}

oled_status oled_128x32_Set_Position(oled_128x32_possition_t *position, uint8_t posx, uint8_t posy){
   uint8_t status;
   uint8_t page = 0;
   page =  posy >> 3; // find page
   position->x_pos = posx;
   position->offset = (posx + (page << 7) + 1) + 1;
   status = SSD1306_OK;   

   if ((posx > MAX_X) || (posy > MAX_Y)) {                               // if out of range
      return status = SSD1306_ERROR;                                         // out of range
   }
   else{
      page =  posy >> 3; // find page
      position->offset = (posx + (page << 7) + 1) + 1;
      status = SSD1306_OK;   
   }

   return status;
}

oled_status oled_128x32_Set_Pixel(uint8_t x, uint8_t y){
  uint8_t pixel = 0;
  uint8_t page = 0;
  static uint32_t index =0;
  page = y >> 3;                                                  // find page (y / 8)
  pixel = 1 << (y - (page << 3));                                 // which pixel (y % 8)
  index = x + (page << 7) + 1;                                        // update counter
  oled_buffer_array[index++] |= pixel;                            // save pixel

   return SSD1306_OK;
}

inline oled_status oled_128x32_Clear(void){
   uint8_t status = SSD1306_ERROR;
   for(uint16_t i=1; i<MEM_SIZE; i++){
      oled_buffer_array[i] = 0;
   }
   status = SSD1306_OK;

   return status;
}

static uint16_t total_shift = 0; // global variable for scroll function

inline oled_status oled_128x32_DrawChar(char character, uint8_t fonts, bool scroll){
  uint8_t status;
  uint8_t columns_number = 0;
  uint8_t char_cols_lenth = 0;
  uint8_t const *chose_font_ptr = NULL;

    // Check if character is valid
    if (character < 32 || character > 126){
        status = SSD1306_ERROR;
    }
    else
    {
      switch (fonts)
       {
       case FONT_5x8_:
             char_cols_lenth = CHARS_COLS_LENGTH_5x8;
             chose_font_ptr = &FONT_5x8[character - 32][columns_number];
          break;
       case FONT_6x8_:
             char_cols_lenth = CHARS_COLS_LENGTH_6x8;
             chose_font_ptr = &FONT_6x8[character - 32][columns_number];
          break;
       case FONT_8x8_:
             char_cols_lenth = CHARS_COLS_LENGTH_8x8;
             chose_font_ptr = &FONT_8x8[character - 32][columns_number];
          break;                    
         default:
         break;
      }
      if (scroll == true){ // if scroll is activated text will be shifting  to right in runtime
         columns_number = char_cols_lenth;
         uint8_t char_shift = 0;
         while(char_shift < char_cols_lenth){
            oled_buffer_array[oled_128x32_possition.offset] = chose_font_ptr[columns_number--];
            total_shift++;
            char_shift++;
            oled_128x32_Update(oled_buffer_array);
            for(uint8_t i = total_shift; i > 0; i--){
               oled_buffer_array[oled_128x32_possition.offset+i] = oled_buffer_array[oled_128x32_possition.offset+i-1];
            }
            if(total_shift + oled_128x32_possition.x_pos >= MAX_X){ // when text reach the end of screen start clearing from begining
               oled_buffer_array[oled_128x32_possition.offset + total_shift--] = 0x00; // clear string characters when they reach limit on screen

            }
         }
      }
      else{
         while(columns_number < char_cols_lenth){
            oled_buffer_array[oled_128x32_possition.offset] = chose_font_ptr[columns_number];
            columns_number++;
            if(oled_128x32_possition.offset < MEM_SIZE){
               oled_128x32_possition.offset++;
            }
            else{
               status = SSD1306_ERROR;
               break;
            }
         }
      }
    }

   return status;
}

void scroll_through_display(char *str, uint8_t fonts, bool scroll, uint8_t scroll_untill){
  uint8_t len = strlen(str);

  if(scroll){
      while (len > 0) {
        oled_128x32_DrawChar (str[--len], fonts, scroll);
      }
      oled_buffer_array[oled_128x32_possition.offset] = 0x00;
      while(scroll_untill--){                     
         total_shift++;
         oled_128x32_Update(oled_buffer_array);
         for(uint16_t i = total_shift; i > 0; i--){
            oled_buffer_array[oled_128x32_possition.offset+i] = oled_buffer_array[oled_128x32_possition.offset+i-1];
         }
         if(total_shift + oled_128x32_possition.x_pos >= MAX_X){ // when text reach the end of screen start clearing from begining
            oled_buffer_array[oled_128x32_possition.offset + total_shift--] = 0x00; // clear string characters when they reach limit on screen

         }
      }
  }
}

void oled_128x32_DrawString (char *str, uint8_t fonts, bool scroll){
    while (*str != '\0') {
       oled_128x32_DrawChar (*str++, fonts, scroll);
    }
}

