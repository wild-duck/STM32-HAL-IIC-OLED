/**
  **************************************************************************************
  * @file soft_i2c.c
  * @author skr
  * @date 2026/4/11
  * @brief 基于HAL库，本文件提供了所有软件I2C的配置和通讯函数
  **************************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "soft_i2c.h"
#include "delay.h"

/* Function ------------------------------------------------------------------*/

/**
 * 软件I2C初始化
 * @param I2C_Structure 软件I2C函数操作对象
 */
void Soft_I2C_Init(Soft_I2C_TypeDef *I2C_Structure) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    HAL_GPIO_WritePin(I2C_Structure->I2C_CLK_Port, I2C_Structure->I2C_CLK_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(I2C_Structure->I2C_SDA_Port, I2C_Structure->I2C_SDA_Pin, GPIO_PIN_SET);

    GPIO_InitStruct.Pin = I2C_Structure->I2C_CLK_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(I2C_Structure->I2C_CLK_Port, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = I2C_Structure->I2C_SDA_Pin;
    HAL_GPIO_Init(I2C_Structure->I2C_SDA_Port, &GPIO_InitStruct);
}

/**
 * sda线模式设置
 * @param I2C_Structure 软件I2C函数操作对象
 * @param mode 输入输出模式
 *      @arg SDA_OUTPUT: 输出模式
 *      @arg SDA_INPUT: 输入模式
 */
void Soft_I2C_SDA_Mode(Soft_I2C_TypeDef *I2C_Structure, IIC_SDA_MODE mode) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (mode == SDA_OUTPUT) {
        HAL_GPIO_WritePin(I2C_Structure->I2C_SDA_Port, I2C_Structure->I2C_SDA_Pin, GPIO_PIN_SET);
        GPIO_InitStruct.Pin = I2C_Structure->I2C_SDA_Pin;
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(I2C_Structure->I2C_SDA_Port, &GPIO_InitStruct);
    } else if (mode == SDA_INPUT) {
        GPIO_InitStruct.Pin = I2C_Structure->I2C_SDA_Pin;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(I2C_Structure->I2C_SDA_Port, &GPIO_InitStruct);
    }
}

/**
 * SDA线电平控制
 * @param I2C_Structure 软件I2C函数操作对象
 * @param state SDA线引脚的电平状态，输入值为枚举GPIO_PinState之一
 *      @arg GPIO_PIN_SET: 引脚电平设为高
 *      @arg GPIO_PIN_RESET: 引脚电平设为低
 */
void Soft_I2C_SDA_Write(Soft_I2C_TypeDef *I2C_Structure, GPIO_PinState state) {

    HAL_GPIO_WritePin(I2C_Structure->I2C_SDA_Port, I2C_Structure->I2C_SDA_Pin, state);

}

/**
 * CLK线电平控制
 * @param I2C_Structure 软件I2C函数操作对象
 * @param state SDA线引脚的电平状态，输入值为枚举GPIO_PinState之一
 *      @arg GPIO_PIN_SET: 引脚电平设为高
 *      @arg GPIO_PIN_RESET: 引脚电平设为低
 */
void Soft_I2C_CLK_Write(Soft_I2C_TypeDef *I2C_Structure, GPIO_PinState state) {

    HAL_GPIO_WritePin(I2C_Structure->I2C_CLK_Port, I2C_Structure->I2C_CLK_Pin, state);

}

/**
 * SDA线电平读取
 * @return SDA线电平的值
 */
GPIO_PinState Soft_I2C_SDA_Read(Soft_I2C_TypeDef *I2C_Structure) {

    return HAL_GPIO_ReadPin(I2C_Structure->I2C_SDA_Port, I2C_Structure->I2C_SDA_Pin);

}

/**
 * iic开始信号
 */
void Soft_I2C_Start(Soft_I2C_TypeDef *I2C_Structure) {

    // SDA 和 SCL 均为高电平
    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
    Delay_us(2);
    // 在SCL 保持高电平期间，SDA 从高电平跳变为低电平，触发协议
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_RESET);
    Delay_us(2);
    // SDA 稳定低电平后，SCL 才从高电平跳变为低电平，进入数据传输阶段。
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);

}

/**
 * iic停止信号
 */
void Soft_I2C_Stop(Soft_I2C_TypeDef *I2C_Structure) {

    // SCL 处于低电平，SDA 保持低电平
    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_RESET);
    Delay_us(2);
    // 主设备先释放 SCL（由上拉电阻拉回高电平），并保持 SCL 高电平稳定
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
    Delay_us(2);
    // 在SCL 保持高电平期间，主设备释放 SDA，表示传输结束，总线进入空闲状态
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);

}

/**
 * iic发送应答信号
 * @param mode 发送应答类型
 *      @arg IIC_ACK: 应答
 *      @arg IIC_nACK: 无应答
 */
void Soft_I2C_Send_Ack(Soft_I2C_TypeDef *I2C_Structure, IIC_ACK_MODE mode) {

    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
    if (mode == IIC_ACK) {
        Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_RESET);
    } else if (mode == IIC_nACK) {
        Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);
    }
    Delay_us(1);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
    Delay_us(1);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
}

/**
 * iic接收应答信号
 * @return 接收到的应答类型
 *      @arg IIC_ACK: 应答
 *      @arg IIC_nACK: 无应答
 */
IIC_ACK_MODE Soft_I2C_Receive_Ack(Soft_I2C_TypeDef *I2C_Structure) {

    uint8_t con = 0;
    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);
    Delay_us(1);
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
    Soft_I2C_SDA_Mode(I2C_Structure, SDA_INPUT);
    Delay_us(1);
    while (Soft_I2C_SDA_Read(I2C_Structure)) {
        con++;
        if (con >= 255) {
            Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
            Delay_us(1);
            return IIC_nACK;
        }
    }
    Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
    Delay_us(1);

    return IIC_ACK;
}

/**
 * iic发送一个字节
 * @param byte 待发送的字节
 */
void Soft_I2C_Send_Byte(Soft_I2C_TypeDef *I2C_Structure, uint8_t byte) {

    uint8_t i;

    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    for (i = 0; i < 8; i++) {
        Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
        if ((byte & 0x80) >> 7) {
            Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);
        } else {
            Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_RESET);
        }
        byte <<= 1;
        Delay_us(1);
        Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
        Delay_us(1);
        Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
        Delay_us(1);
    }
}

/**
 * iic接收一个字节
 * @return 接收到的字节
 */
uint8_t Soft_I2C_Receive_Byte(Soft_I2C_TypeDef *I2C_Structure) {

    uint8_t i;
    uint8_t byte = 0;

    Soft_I2C_SDA_Mode(I2C_Structure, SDA_OUTPUT);
    Soft_I2C_SDA_Write(I2C_Structure, GPIO_PIN_SET);
    Soft_I2C_SDA_Mode(I2C_Structure, SDA_INPUT);
    for (i = 0; i < 8; i++) {
        Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_RESET);
        Delay_us(1);
        Soft_I2C_CLK_Write(I2C_Structure, GPIO_PIN_SET);
        byte <<= 1;
        if (Soft_I2C_SDA_Read(I2C_Structure)) {
            byte += 1;
        }
        Delay_us(1);
    }

    return byte;
}