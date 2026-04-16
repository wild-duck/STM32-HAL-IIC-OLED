/**
  **************************************************************************************
  * @file soft_i2c.h
  * @author skr
  * @date 2026/4/11
  * @brief 本文件包含了“soft_i2c.c”中所有函数、结构体、枚举的原型
  **************************************************************************************
  */

#ifndef SOFT_I2C_H
#define SOFT_I2C_H

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Typedef -------------------------------------------------------------------*/
// SDA线模式
typedef enum {
    SDA_OUTPUT,
    SDA_INPUT
} IIC_SDA_MODE;

// 应答模式
typedef enum {
    IIC_nACK,
    IIC_ACK
} IIC_ACK_MODE;

// 软件IIC对象结构体
typedef struct {
    GPIO_TypeDef *I2C_CLK_Port;
    uint16_t I2C_CLK_Pin;
    GPIO_TypeDef *I2C_SDA_Port;
    uint16_t I2C_SDA_Pin;
} Soft_I2C_TypeDef;

/* Prototypes ----------------------------------------------------------------*/
void Soft_I2C_Init(Soft_I2C_TypeDef *I2C_Structure);

void Soft_I2C_SDA_Mode(Soft_I2C_TypeDef *I2C_Structure, IIC_SDA_MODE mode);

void Soft_I2C_SDA_Write(Soft_I2C_TypeDef *I2C_Structure, GPIO_PinState state);

void Soft_I2C_CLK_Write(Soft_I2C_TypeDef *I2C_Structure, GPIO_PinState state);

GPIO_PinState Soft_I2C_SDA_Read(Soft_I2C_TypeDef *I2C_Structure);

void Soft_I2C_Start(Soft_I2C_TypeDef *I2C_Structure);

void Soft_I2C_Stop(Soft_I2C_TypeDef *I2C_Structure);

void Soft_I2C_Send_Ack(Soft_I2C_TypeDef *I2C_Structure, IIC_ACK_MODE mode);

IIC_ACK_MODE Soft_I2C_Receive_Ack(Soft_I2C_TypeDef *I2C_Structure);

void Soft_I2C_Send_Byte(Soft_I2C_TypeDef *I2C_Structure, uint8_t byte);

uint8_t Soft_I2C_Receive_Byte(Soft_I2C_TypeDef *I2C_Structure);


#endif //SOFT_I2C_H
