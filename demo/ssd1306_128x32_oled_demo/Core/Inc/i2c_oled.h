/**
  **************************************************************************************
  * @file i2c_oled.h
  * @author skr
  * @date 2026/4/13
  * @brief 本文件包含了“i2c_oled.c”中所有函数、结构体、枚举的原型
  **************************************************************************************
  */

#ifndef I2C_OLED_H
#define I2C_OLED_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "soft_i2c.h"
#include "oled_show_lib.h"

/* Typedef -------------------------------------------------------------------*/
// IIC类型
typedef enum {
    SOFT_I2C,
    HARD_I2C // 硬件IIC设置前需要在Cube中做好设置
} I2C_TYPE;

// OLED 对象结构体
typedef struct {
    uint8_t OLED_Addr;  // OLED屏幕地址
    uint8_t Pic_Height; // OLED屏幕高度（像素）
    uint8_t Pic_Width; // OLED屏幕宽度（像素）
    I2C_TYPE I2C_Type; // IIC 类型
    Soft_I2C_TypeDef Soft_I2C_Structure; // 软件IIC对象结构体
    I2C_HandleTypeDef *Hard_I2C_Structure; // 硬件IIC对象结构体
    uint8_t *pBuffer; // 图像缓冲区指针
} I2C_OLED_TypeDef;

/* Prototypes ----------------------------------------------------------------*/
void I2C_OLED_CMD(I2C_OLED_TypeDef *OLED_Structure, uint8_t cmd);

void I2C_OLED_Data(I2C_OLED_TypeDef *OLED_Structure, const uint8_t *pdata, uint16_t len);

void I2C_OLED_Init(I2C_OLED_TypeDef *OLED_Structure);

void I2C_OLED_Set_Cursor(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t page);

void I2C_OLED_Update(I2C_OLED_TypeDef *OLED_Structure);

void I2C_OLED_Update_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height);

void I2C_OLED_Clear(I2C_OLED_TypeDef *OLED_Structure);

void I2C_OLED_Clear_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height);

void I2C_OLED_Fill(I2C_OLED_TypeDef *OLED_Structure);

void I2C_OLED_Fill_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height);

void I2C_OLED_Reverse(I2C_OLED_TypeDef *OLED_Structure);

void I2C_OLED_Reverse_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height);

void I2C_OLED_Draw_Point(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y);

void I2C_OLED_Image(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t widthh, uint8_t height,
                    const uint8_t *image);

void I2C_OLED_Char(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, char Char, fontSize font);

void I2C_OLED_Num(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint32_t num, uint8_t len, fontSize font);

void
I2C_OLED_Float(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, double num, uint8_t int_len, uint8_t float_len,
               fontSize font, uint8_t pos_sign);

void I2C_OLED_Str(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, const char *str, fontSize font);


#endif //I2C_OLED_H
