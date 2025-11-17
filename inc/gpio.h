#ifndef _GPIO_H
#define _GPIO_H

#include <Device/stm32f3xx.h>


enum Pin_Mode
{
    INPUT,
    OUTPUT,
    ALT,
    ANALOG
};

enum Pin_Output_Type
{
    PUSH_PULL,
    OPEN_DRAIN
};

enum Pin_Output_Speed
{
    LOW_SPEED,
    MEDIUM_SPEED,
    HIGH_SPEED
};

enum Pin_PUPD
{
    NONE,
    PULL_UP,
    PULL_DOWN
};

enum Pin_State
{
    HIGH,
    LOW = 16
};

void GPIO_Pin_Init(GPIO_TypeDef *port, uint8_t pinNumber);
void GPIO_Pin_SetMode(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_Mode mode);
void GPIO_Pin_SetOutputType(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_Output_Type type);
void GPIO_Pin_SetOutputSpeed(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_Output_Speed speed);
void GPIO_Pin_SetPUPD(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_PUPD pupd);

void GPIO_Pin_Write(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_State state);
uint32_t GPIO_Pin_DigitalRead(GPIO_TypeDef *port, uint8_t pinNumber);

#endif