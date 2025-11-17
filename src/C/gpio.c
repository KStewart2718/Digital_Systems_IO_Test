#include <gpio.h>

static void pinProg(GPIO_TypeDef *port, uint8_t pin, uint8_t mode)
{
	port->MODER &= ~(3UL << (pin*2));
	port->MODER |= mode << (pin*2);
	port->OTYPER &= 0UL << pin;
	port->OSPEEDR &= ~(3UL << (pin*2));
	port->PUPDR &= ~(3UL << (pin*2));
}

/*
 *	Initalises the GPIO Clock and set the pin to a low speed,
 *  output, no pull-up/pull-down mode
 */
void GPIO_Pin_Init(GPIO_TypeDef *port, uint8_t pinNumber)
{
	switch ((uint32_t)port)
	{
		case (uint32_t)GPIOA:
			RCC->AHBENR |= 1 << 17;
			break;
		case (uint32_t)GPIOB:
			RCC->AHBENR |= 1 << 18;
			break;
		case (uint32_t)GPIOC:
			RCC->AHBENR |= 1 << 19;
			break;
		case (uint32_t)GPIOD:
			RCC->AHBENR |= 1 << 20;
			break;
		default:
			break;
	}

	pinProg(port, pinNumber, OUTPUT);
}

void GPIO_Pin_Write(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_State state)
{
	port->BSRR |= 1UL << (pinNumber + state);
}

void GPIO_Pin_SetMode(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_Mode mode)
{
	port->MODER &= ~(3UL << (pinNumber * 2));
	port->MODER |= mode << (pinNumber * 2);
}

void GPIO_Pin_SetPUPD(GPIO_TypeDef *port, uint8_t pinNumber, enum Pin_PUPD pupd)
{
	port->PUPDR &= ~(3UL << (pinNumber * 2));
	port->PUPDR |= pupd << (pinNumber * 2);
}