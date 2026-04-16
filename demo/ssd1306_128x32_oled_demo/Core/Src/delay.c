/**
  **************************************************************************************
  * @file delay.c
  * @author shaokairu
  * @date 2026.4.11
  * @brief 延时函数，指令延时，非中断
  **************************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "delay.h"

/* Variables -----------------------------------------------------------------*/
volatile float usDelayBase; // 1us内累加指令运行次数

/* Function ------------------------------------------------------------------*/

/**
 * 延时初始化函数，用于测量最小时间单位，需要调用在系统时钟配置之后。
 */
void Delay_init(void) {
    volatile uint32_t time_ticks_1, time_ticks_2;   // 时刻标签，两个时刻相隔1ms
    volatile uint32_t counter = 0;

    time_ticks_1 = HAL_GetTick() + 1;
    time_ticks_2 = time_ticks_1 + 1;

    while (HAL_GetTick() != time_ticks_1); // 等到系统运行到第1个时刻标签

    while (HAL_GetTick() != time_ticks_2) counter++; // 等到系统运行到第2个时刻标签，在1ms的时间内，计数器不断累加

    usDelayBase = ((float) counter) / 1000; // 计算1us等效的累计指令运行次数

}

/**
 * 延时初始化函数，用于测量最小时间单位，需要调用在系统时钟配置之后。
 * 计时更加精准，需要1s以上的准备时间。
 */
void Delay_init_op(void) {
    volatile uint32_t time_ticks_1, time_ticks_2; // 时刻标签，两个时刻相隔1ms

    volatile uint32_t counter = 0;
    volatile float c = 1; // 校准系数

    time_ticks_1 = HAL_GetTick() + 1;
    time_ticks_2 = time_ticks_1 + 1;

    while (HAL_GetTick() != time_ticks_1); // 等到系统运行到第1个时刻标签

    while (HAL_GetTick() != time_ticks_2) counter++; // 等到系统运行到第2个时刻标签，在1ms的时间内，计数器不断累加

    usDelayBase = ((float) counter) / 1000; // 计算1us等效的累计指令运行次数

    time_ticks_1 = HAL_GetTick();
    Delay_us(1000000);
    time_ticks_2 = HAL_GetTick();

    c = ((float) 1000.0) / ((float) (time_ticks_2 - time_ticks_1));
    usDelayBase = c * usDelayBase;

}

/**
 * 微秒级延时函数
 * @param delay 延时时长，单位us
 */
void Delay_us(uint32_t delay) {
    volatile uint32_t counter = 0;
    volatile uint32_t usNum = (uint32_t) ((float) delay * usDelayBase);

    while (counter != usNum) counter++;

}

/**
 * 微秒级延时，延时较长时间拥有更高精度
 * @param delay 延时时长，单位us
 */
void Delay_long_us(uint32_t delay) {
    volatile uint32_t counter = 0;
    volatile uint32_t msNum = delay / 1000;
    volatile uint32_t usNum = (uint32_t) ((float) (delay % 1000) * usDelayBase);

    HAL_Delay(msNum);
    while (counter != usNum) counter++;

}