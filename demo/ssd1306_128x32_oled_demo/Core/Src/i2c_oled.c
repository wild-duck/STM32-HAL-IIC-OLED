/**
  **************************************************************************************
  * @file i2d_oled.c
  * @author skr
  * @date 2026/4/13
  * @brief IIC OLED显示函数
  **************************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "i2c_oled.h"
#include "oled_show_lib.h"

/**
 * 数据存储格式：
 * 纵向8点，高位在下，先从左到右，再从上到下
 * 每一个Bit对应一个像素点
 *
 *      B0 B0                  B0 B0
 *      B1 B1                  B1 B1
 *      B2 B2                  B2 B2
 *      B3 B3  ------------->  B3 B3 --
 *      B4 B4                  B4 B4  |
 *      B5 B5                  B5 B5  |
 *      B6 B6                  B6 B6  |
 *      B7 B7                  B7 B7  |
 *                                    |
 *  -----------------------------------
 *  |
 *  |   B0 B0                  B0 B0
 *  |   B1 B1                  B1 B1
 *  |   B2 B2                  B2 B2
 *  --> B3 B3  ------------->  B3 B3
 *      B4 B4                  B4 B4
 *      B5 B5                  B5 B5
 *      B6 B6                  B6 B6
 *      B7 B7                  B7 B7
 *
 * 坐标轴定义：
 * 左上角为(0, 0)点
 * 横向向右为X轴
 * 纵向向下为Y轴
 *
 *       0             X轴
 *      .------------------------------->
 *    0 |
 *      |
 *      |
 *      |
 *  Y轴 |
 *      |
 *      |
 *      |
 *      |
 *      v
 *
 */


/* Function ------------------------------------------------------------------*/

/**
 * OLED 命令发送
 * @param OLED_Structure OLED对象结构体
 * @param cmd 命令内容 1byte
 */
void I2C_OLED_CMD(I2C_OLED_TypeDef *OLED_Structure, uint8_t cmd) {

    if (OLED_Structure->I2C_Type == SOFT_I2C) { // 如果对象是软件IIC
        Soft_I2C_Start(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, OLED_Structure->OLED_Addr);  // 从机地址，SA0=0,RW=0
        Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, 0x00);  // 控制字节，Co=0,D/C#=0
        Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, cmd);  // 命令码
        Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Stop(&OLED_Structure->Soft_I2C_Structure);
    } else if (OLED_Structure->I2C_Type == HARD_I2C) {
        HAL_I2C_Mem_Write(OLED_Structure->Hard_I2C_Structure, OLED_Structure->OLED_Addr, 0x00, I2C_MEMADD_SIZE_8BIT,
                          &cmd, 1, 0x100);
    }
}

/**
 * OLED 数据发送
 * @param OLED_Structure OLED对象结构体
 * @param pdata 待发送数据缓冲区指针
 * @param len 待发送数据长度
 */
void I2C_OLED_Data(I2C_OLED_TypeDef *OLED_Structure, const uint8_t *pdata, uint16_t len) {
    uint16_t i;

    if (OLED_Structure->I2C_Type == SOFT_I2C) { // 如果对象是软件IIC
        Soft_I2C_Start(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, OLED_Structure->OLED_Addr);  // 从机地址，SA0=0,RW=0
        Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);

        Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, 0x40);  // 控制字节，Co=0,D/C#=1
        Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);
        for (i = 0; i < len; i++) {
            Soft_I2C_Send_Byte(&OLED_Structure->Soft_I2C_Structure, *(pdata + i));  // 数据发送，按字节
            Soft_I2C_Receive_Ack(&OLED_Structure->Soft_I2C_Structure);
        }

        Soft_I2C_Stop(&OLED_Structure->Soft_I2C_Structure);
    } else if (OLED_Structure->I2C_Type == HARD_I2C) {
        HAL_I2C_Mem_Write(OLED_Structure->Hard_I2C_Structure, OLED_Structure->OLED_Addr, 0x40, I2C_MEMADD_SIZE_8BIT,
                          (uint8_t *) pdata, len, 0x100);
    }
}

/* 以下函数对屏幕直接进行操作 -------------------------------------------------------------------------------------------- */

/**
 * OLED 初始化
 * @param OLED_Structure OLED对象结构体
 * @note 需要调用在CubeMX自动生成的引脚配置函数之后
 */
void I2C_OLED_Init(I2C_OLED_TypeDef *OLED_Structure) {
    if (OLED_Structure->I2C_Type == SOFT_I2C) {
        Soft_I2C_Init(&OLED_Structure->Soft_I2C_Structure);
    }


    I2C_OLED_CMD(OLED_Structure, 0xae); // 设置显示关闭，0xAE关闭，0xAF开启

    I2C_OLED_CMD(OLED_Structure, 0xa8); // 设置多路复用率
    I2C_OLED_CMD(OLED_Structure, 0x1f); // 0x0E~0x3F

    I2C_OLED_CMD(OLED_Structure, 0xd3); // 设置显示偏移
    I2C_OLED_CMD(OLED_Structure, 0x00); // 0x00~0x7F

    I2C_OLED_CMD(OLED_Structure, 0x40); // 设置显示开始行，0x40~0x7F

    I2C_OLED_CMD(OLED_Structure, 0xa0); // 设置左右方向，0xA1正常，0xA0左右反置

    I2C_OLED_CMD(OLED_Structure, 0xc0); // 设置上下方向，0xC8正常，0xC0上下反置

    I2C_OLED_CMD(OLED_Structure, 0xda); // 设置COM引脚硬件配置
    I2C_OLED_CMD(OLED_Structure, 0x02); // 串行 COM 引脚配置。禁用 COM 左/右重映射

    I2C_OLED_CMD(OLED_Structure, 0x81); // 设置对比度
    I2C_OLED_CMD(OLED_Structure, 0x7f); // 0x00~0xFF

    I2C_OLED_CMD(OLED_Structure, 0xa4); // 设置整个显示打开/关闭

    I2C_OLED_CMD(OLED_Structure, 0xa6); // 设置正常/反色显示，0xA6正常，0xA7反色

    I2C_OLED_CMD(OLED_Structure, 0xd5); // 设置显示时钟分频比/振荡器频率
    I2C_OLED_CMD(OLED_Structure, 0x80); // 0x00~0xFF

    I2C_OLED_CMD(OLED_Structure, 0x8d); // 设置充电泵
    I2C_OLED_CMD(OLED_Structure, 0x14);

    I2C_OLED_CMD(OLED_Structure, 0xaf); // 设置显示开启

}

/**
 * 光标位置确定函数，用于设置刷新起始位置
 * @param OLED_Structure OLED对象结构体
 * @param x OLED屏幕x轴坐标
 * @param page OLED屏幕y轴坐标，从起始位置起，每八位为一页
 */
void I2C_OLED_Set_Cursor(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t page) {

    I2C_OLED_CMD(OLED_Structure, 0xb0 | page);  // 写入指定页数
    I2C_OLED_CMD(OLED_Structure, 0x10 | ((x & 0xf0) >> 4)); // 写入横坐标高4位
    I2C_OLED_CMD(OLED_Structure, 0x00 | (x & 0x0f)); // 写入横坐标低4位

}

/**
 * OLED屏幕更新函数，将屏幕缓冲区的内容更新到整个屏幕
 * @param OLED_Structure OLED对象结构体
 */
void I2C_OLED_Update(I2C_OLED_TypeDef *OLED_Structure) {
    uint8_t i;
    for (i = 0; i < OLED_Structure->Pic_Height / 8; i++) {
        I2C_OLED_Set_Cursor(OLED_Structure, 0, i);
        I2C_OLED_Data(OLED_Structure, OLED_Structure->pBuffer + i * OLED_Structure->Pic_Width,
                      OLED_Structure->Pic_Width);
    }
}

/**
 * OLED屏幕更新函数，将缓冲区的局部区域更新到屏幕上的对应位置
 * @param OLED_Structure OLED对象结构体
 * @param x 更新区域的x坐标，左上角
 * @param y 更新区域的y坐标，左上角
 * @param width 更新区域对的宽度（像素）
 * @param height 更新区域的高度（像素）
 */
void I2C_OLED_Update_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
    uint8_t i;

    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;
    if ((x + width) > OLED_Structure->Pic_Width) width = OLED_Structure->Pic_Width - x;
    if ((y + height) > OLED_Structure->Pic_Height) height = OLED_Structure->Pic_Height - y;

    for (i = y / 8; i < (y + height - 1) / 8 + 1; i++) {
        I2C_OLED_Set_Cursor(OLED_Structure, x, i);
        I2C_OLED_Data(OLED_Structure, OLED_Structure->pBuffer + i * OLED_Structure->Pic_Width + x, width);
    }
}

/* 以下函数仅操作图像缓冲区 ---------------------------------------------------------------------------------------------- */

/**
 * OLED 清屏函数，将屏幕整个清空
 * @param OLED_Structure OLED对象结构体
 */
void I2C_OLED_Clear(I2C_OLED_TypeDef *OLED_Structure) {
    uint8_t i, j;
    for (i = 0; i < (OLED_Structure->Pic_Height / 8); i++) {
        for (j = 0; j < OLED_Structure->Pic_Width; j++) {
            *(OLED_Structure->pBuffer + i * (OLED_Structure->Pic_Width) + j) = 0x00;
        }
    }
}

/**
 * OLED 清屏函数，将屏幕指定矩形区域清空
 * @param OLED_Structure OLED对象结构体
 * @param x 指定矩形区域的左上角x轴位置
 * @param y 指定矩形区域的左上角y轴位置
 * @param width 指定矩形区域的宽度
 * @param height 指定矩形区域的高度
 */
void I2C_OLED_Clear_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
    uint8_t i, j;

    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;
    if ((x + width) > OLED_Structure->Pic_Width) width = OLED_Structure->Pic_Width - x;
    if ((y + height) > OLED_Structure->Pic_Height) height = OLED_Structure->Pic_Height - y;

    for (i = y; i < y + height; i++) {
        for (j = x; j < x + width; j++) {
            *(OLED_Structure->pBuffer + (i / 8) * (OLED_Structure->Pic_Width) + j) &= ~(0x01 << (i % 8));
        }
    }
}

/**
 * OLED 填充函数，将屏幕填满
 * @param OLED_Structure OLED对象结构体
 */
void I2C_OLED_Fill(I2C_OLED_TypeDef *OLED_Structure) {
    uint8_t i, j;
    for (i = 0; i < (OLED_Structure->Pic_Height / 8); i++) {
        for (j = 0; j < OLED_Structure->Pic_Width; j++) {
            *(OLED_Structure->pBuffer + i * (OLED_Structure->Pic_Width) + j) = 0xff;
        }
    }
}

/**
 * OLED 清屏函数，将屏幕指定矩形区域填充
 * @param OLED_Structure OLED对象结构体
 * @param x 指定矩形区域的左上角x轴位置
 * @param y 指定矩形区域的左上角y轴位置
 * @param width 指定矩形区域的宽度
 * @param height 指定矩形区域的高度
 */
void I2C_OLED_Fill_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
    uint8_t i, j;

    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;
    if ((x + width) > OLED_Structure->Pic_Width) width = OLED_Structure->Pic_Width - x;
    if ((y + height) > OLED_Structure->Pic_Height) height = OLED_Structure->Pic_Height - y;

    for (i = y; i < y + height; i++) {
        for (j = x; j < x + width; j++) {
            *(OLED_Structure->pBuffer + (i / 8) * (OLED_Structure->Pic_Width) + j) |= (0x01 << (i % 8));
        }
    }
}

/**
 * OLED 屏幕反显函数，将屏幕中显示的内容反显
 * @param OLED_Structure OLED对象结构体
 */
void I2C_OLED_Reverse(I2C_OLED_TypeDef *OLED_Structure) {
    uint8_t i, j;
    for (i = 0; i < (OLED_Structure->Pic_Height / 8); i++) {
        for (j = 0; j < OLED_Structure->Pic_Width; j++) {
            *(OLED_Structure->pBuffer + i * (OLED_Structure->Pic_Width) + j) ^= 0xff;
        }
    }
}

/**
 * OLED 屏幕反显函数，将屏幕中指定矩形区域显示的内容反显
 * @param OLED_Structure OLED对象结构体
 * @param x 指定矩形区域的左上角x轴位置
 * @param y 指定矩形区域的左上角y轴位置
 * @param width 指定矩形区域的宽度
 * @param height 指定矩形区域的高度
 */
void I2C_OLED_Reverse_Area(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
    uint8_t i, j;

    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;
    if ((x + width) > OLED_Structure->Pic_Width) width = OLED_Structure->Pic_Width - x;
    if ((y + height) > OLED_Structure->Pic_Height) height = OLED_Structure->Pic_Height - y;

    for (i = y; i < y + height; i++) {
        for (j = x; j < x + width; j++) {
            *(OLED_Structure->pBuffer + (i / 8) * (OLED_Structure->Pic_Width) + j) ^= (0x01 << (i % 8));
        }
    }
}

/**
 * OLED 画点
 * @param OLED_Structure OLED对象结构体
 * @param x x轴位置
 * @param y y轴位置
 */
void I2C_OLED_Draw_Point(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y) {
    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;

    *(OLED_Structure->pBuffer + (y / 8) * (OLED_Structure->Pic_Width) + x) |= 0x01 << (y % 8);
}

/**
 * OLED 显示图像
 * @param OLED_Structure OLED对象结构体
 * @param x 图像左上角x坐标
 * @param y 图像右上角y坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param image 指定要显示的图像
 */
void I2C_OLED_Image(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint8_t width, uint8_t height,
                    const uint8_t *image) {
    uint8_t i, j;

    // 参数检查，防止超限
    if (x > (OLED_Structure->Pic_Width - 1)) return;
    if (y > (OLED_Structure->Pic_Height - 1)) return;
    if ((x + width) > OLED_Structure->Pic_Width) width = OLED_Structure->Pic_Width - x;
    if ((y + height) > OLED_Structure->Pic_Height) height = OLED_Structure->Pic_Height - y;

    I2C_OLED_Clear_Area(OLED_Structure, x, y, width, height);
    for (i = 0; i < (height - 1) / 8 + 1; i++) {
        for (j = 0; j < width; j++) {
            *(OLED_Structure->pBuffer + (y / 8 + i) * (OLED_Structure->Pic_Width) + x + j) =
                    *(image + i * width + j) << (y % 8);

            /*使用continue的目的是，下一页超出边界时，上一页的后续内容还需要继续显示*/
            if (y / 8 + i + 1 > 7) continue;

            *(OLED_Structure->pBuffer + (y / 8 + i + 1) * (OLED_Structure->Pic_Width) + x + j) =
                    *(image + i * width + j) >> (8 - y % 8);
        }
    }
}

/**
 * OLED显示字符
 * @param OLED_Structure OLED对象结构体
 * @param x 字符左上角x坐标
 * @param y 字符左上角y坐标
 * @param Char 指定要显示的字符
 * @param font 指定字符集
 * @note 显示的字符只包含ascii码部分范围
 */
void I2C_OLED_Char(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, char Char, fontSize font) {
    if (font == font_F6x8) {
        I2C_OLED_Image(OLED_Structure, x, y, 6, 8, F6x8[Char - ' ']);
    }
    if (font == font_F8x16) {
        I2C_OLED_Image(OLED_Structure, x, y, 8, 16, F8x16[Char - ' ']);
    }
    if (font == font_F16x32) {
        I2C_OLED_Image(OLED_Structure, x, y, 16, 32, F16x32[Char - ' ']);
    }
}

/**
 * OLED显示正整数
 * @param OLED_Structure OLED对象结构体
 * @param x 数字左上角x坐标
 * @param y 数字左上角x坐标
 * @param num 指定要显示的正整数
 * @param len 正整数的位数
 * @param font 指定字符集
 */
void I2C_OLED_Num(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, uint32_t num, uint8_t len, fontSize font) {
    uint8_t i;
    for (i = 0; i < len; i++) {
        I2C_OLED_Char(OLED_Structure, x + (len - i - 1) * font, y, (num % 10) + '0', font);
        num /= 10;
    }
}

/**
 * OLED显示浮点数
 * @param OLED_Structure OLED对象结构体
 * @param x 数字左上角x坐标
 * @param y 数字左上角x坐标
 * @param num 指定要显示的浮点数
 * @param int_len 整数部分的长度
 * @param float_len 小数部分的长度
 * @param font 指定字符集
 * @param pos_sign 是否显示‘＋’号
 *      @arg 1 显示‘＋’号
 *      @arg 0 不显示‘＋’号
 * @note 小数点也占用一个字符长度，因此最终数字的占用的字符长度为：int_len + float_len + 1
 */
void
I2C_OLED_Float(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, double num, uint8_t int_len, uint8_t float_len,
               fontSize font, uint8_t pos_sign) {
    uint32_t int_num;
    uint32_t float_num;
    uint8_t i;

    if (num >= 0 && pos_sign) {
        I2C_OLED_Char(OLED_Structure, x, y, '+', font); // 显示+号
    } else if (num < 0) {
        I2C_OLED_Char(OLED_Structure, x, y, '-', font); // 显示-号
        num = -num;
    }

    int_num = (uint32_t) num;
    num -= int_num;
    for (i = 0; i < float_len; i++) {
        num *= 10;
    }
    float_num = (uint32_t) (num + 0.5);

    I2C_OLED_Num(OLED_Structure, x + font, y, int_num, int_len, font);
    I2C_OLED_Char(OLED_Structure, x + font * (int_len + 1), y, '.', font);
    I2C_OLED_Num(OLED_Structure, x + font * (int_len + 2), y, float_num, float_len, font);

}

/**
 * OLED显示字符串
 * @param OLED_Structure OLED对象结构体
 * @param x 字符串左上角x坐标
 * @param y 字符串左上角y坐标
 * @param str 指定要显示的字符串
 * @param font 指定字符集
 * @note 显示的字符只包含ascii码部分范围
 */
void I2C_OLED_Str(I2C_OLED_TypeDef *OLED_Structure, uint8_t x, uint8_t y, const char *str, fontSize font) {
    uint8_t i = 0;

    while (*(str + i) != '\0') {
        I2C_OLED_Char(OLED_Structure, x + font * i, y, *(str + i), font);
        i++;
    }
}
