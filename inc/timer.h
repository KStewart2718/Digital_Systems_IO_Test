#ifndef _TIMER_H
#define _TIMER_H

#include <Device/stm32f3xx.h>
#include <stdlib.h>

enum Timer_Direction
{
    TIMER_UP,
    TIMER_DOWN
};

struct Timer
{
    uint8_t number : 4;
    uint8_t counter_direction : 1;
    uint16_t prescaler;
    uint32_t *counter;
    uint32_t *address;
};

void timerAllocation(struct Timer **timerAddr);
void timerInit(struct Timer *timer);
void timerDirection(struct Timer *timer);
void timerSetPrescaler(struct Timer *timer);
void timerAutoReload(struct Timer *timer, uint32_t val);
void timerCounterReset(struct Timer *timer);
void timerEnable(struct Timer *timer);

#endif