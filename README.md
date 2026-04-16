# STM32-HAL-IIC-OLED

[中文](#chinese) | [English](#english)

----------------------------------------------------------------------------------------
<a id="english"></a>
OLED display driver code based on the STM32 HAL library, supporting both software and hardware I2C.

Multiple OLED and I2C objects can be created using structures, enabling a single codebase to drive multiple displays simultaneously.

Currently, the display module supports rendering of English characters, integers, floating-point numbers, images, and pixel drawing. Other features have not been implemented yet.

## Example Description

### ssd1306_128x32_oled_demo

- Development Board: Punctual Atom STM32F103 Minimum System Board  
- Main Controller: STM32F103ZET6  

This demo uses the code provided in this project to drive a 0.91-inch OLED display, demonstrating the rendering of characters and numbers.

----------------------------------------------------------------------------------------
<a id="chinese"></a>

基于STM32 HAL库的OLED屏幕驱动代码，可以支持软件或者硬件IIC。

通过创建结构体的形式创建不同的OLED和IIC对象，实现一份代码驱动多个屏幕的效果。

显示部分目前只实现了英文、整数、浮点数、图像以及点画的功能，其余功能暂未实现。

## 例程说明

### ssd1306_128x32_oled_demo

- 开发板：正点原子STM32F103最小系统板
- 主控芯片：STM32F103ZET6

使用本项目提供的代码驱动0.91寸的oled屏幕实现字符和数字的显示



