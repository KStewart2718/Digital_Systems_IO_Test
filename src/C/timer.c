#include <timer.h>

static void timerAddressSwitch(struct Timer *timer)
{
    switch (timer->number)
    {
        case 2:
            timer->address = (uint32_t *)TIM2_BASE;
            timer->counter = timer->address + 9;
            break;
        case 3:
            timer->address = (uint32_t *)TIM3_BASE;
            timer->counter = timer->address + 9;
            break;
        case 4:
            timer->address = (uint32_t *)TIM4_BASE;
            timer->counter = timer->address + 9;
            break;
        default:
            break;
    }   
}

void timerAllocation(struct Timer **timerAddr)
{   
    if(*timerAddr != NULL)
    {
        free(*timerAddr);
    }

    *timerAddr = malloc(sizeof(struct Timer));
}

void timerInit(struct Timer *timer)
{  
    switch(timer->number)
    {
        case 2:
            RCC->APB1ENR |= 1UL;
            break;
        case 3:
            RCC->APB1ENR |= 1UL << 1;
            break;
        case 4:
            RCC->APB1ENR |= 1UL << 2;
            break;
        case 5:
            break;
        case 6:
            RCC->APB1ENR |= 1UL << 4;
            break;
        case 7:
            RCC->APB1ENR |= 1UL << 5;
            break;
        default:
            break;
    }
    timerAddressSwitch(timer);
}

void timerDirection(struct Timer *timer)
{
    *(timer->address) &= ~(timer->counter_direction << 4);
}

void timerSetPrescaler(struct Timer *timer)
{
    *(timer->address + 10) &= 0x0000;             //Clears Prescaler Register
    *(timer->address + 10) |= timer->prescaler;   //Sets Prescaler Register
    *(timer->address + 5) |= 1U;                 //Sets Update Generation Bit
}

void timerAutoReload(struct Timer *timer, uint32_t val)
{
    *(timer->address + 11) &= 0UL;
    *(timer->address + 11) |= val;
}

void timerCounterReset(struct Timer *timer)
{
    *(timer->counter) &= 0UL;
}

void timerEnable(struct Timer *timer)
{
    *(timer->address) |= 1U;        //Sets Counter Enable bit
}