/**
  **************************************************************************************
  * @file font.h
  * @author skr
  * @date 2026/4/15
  * @brief
  **************************************************************************************
  */

#ifndef OLED_SHOW_LIB_H
#define OLED_SHOW_LIB_H

typedef enum {
    font_F6x8 = 6,
    font_F8x16 = 8,
    font_F16x32 = 16
} fontSize;

/*ASCII字模数据声明*/
extern const uint8_t F16x32[][64];
extern const uint8_t F8x16[][16];
extern const uint8_t F6x8[][6];

extern const uint8_t gImage_logo[108];

#endif //OLED_SHOW_LIB_H
