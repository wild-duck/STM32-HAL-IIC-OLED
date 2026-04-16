/**
  **************************************************************************************
  * @file delay.h
  * @author skr
  * @date 2026/4/11
  * @brief
  **************************************************************************************
  */

#ifndef DELAY_H
#define DELAY_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Prototypes ----------------------------------------------------------------*/
void Delay_init(void);
void Delay_init_op(void);
void Delay_us(uint32_t delay);
void Delay_long_us(uint32_t delay);

#endif //DELAY_H
