#include <main.h>

#define CLEAR_PINS 8

// All Pins that are connected to the Shield.
const uint8_t Port_A_Pins[11] = {0,1,2,3,4,5,6,7,8,9,10};
const uint8_t Port_B_Pins[8] = {0,3,4,5,6,8,9,10};
const uint8_t Port_C_Pins[3] = {0,1,7};

// Pins for Column Select Logic to drive LED Matrix
const uint8_t Column_Select_Pins[3] = {7,9,8};  // MSB to LSB 1-7
GPIO_TypeDef* Column_Select_Ports[3] = {GPIOC, GPIOB, GPIOB};

// Pins for Row Selection on LED Matrix
const uint8_t Row_Select_Pins[8] = {7,6,10,3,5,4,10,8};
GPIO_TypeDef* Row_Select_Ports[8] = {GPIOA, GPIOA, GPIOA, GPIOB, GPIOB, GPIOB, GPIOB, GPIOA};

// Pins for IR Receiver Input
const uint8_t IR_Receiver_Pins[4] = {0,1,4,0};
GPIO_TypeDef* IR_Receiver_Ports[4] = {GPIOA, GPIOA, GPIOA, GPIOB};

// A5 = NORTH, A7 = EAST, B6 = SOUTH, A6 = WEST, C1 
const uint8_t Button_Pins[5] = {1,5,7,6,6};
GPIO_TypeDef* Button_Ports[5] = {GPIOC, GPIOA, GPIOA, GPIOB, GPIOA};

const uint8_t Green_LED_Pin = 0;
GPIO_TypeDef* Green_LED_Port = GPIOC;

// Pin to drive IR LEDs
const uint8_t Orange_LED_IR_Enable_Pin = 9;
GPIO_TypeDef* Orange_LED_IR_Enable_Port = GPIOA;

struct Timer *delayTimer = NULL;

// Font data to be displayed on LED Matrix
const uint8_t bigA[8] = {0x3C, 0x7E, 0xC3, 0xC3, 0xFF, 0xFF, 0xC3, 0xC3};
const uint8_t bigB[8] = {0xF8, 0xFC, 0xC4, 0xF8, 0xF8, 0xC4, 0xFC, 0xF8};
const uint8_t bigC[8] = {0x7E, 0xFF, 0xC3, 0xC0, 0xC0, 0xC3, 0xFF, 0x7E};
const uint8_t bigD[8] = {0xF8, 0xFE, 0xC6, 0xC3, 0xC3, 0xC6, 0xFE, 0xF8};
const uint8_t bigN[8] = {0x00, 0xC3, 0xE3, 0xF3, 0xDB, 0xCF, 0xC7, 0xC3};
const uint8_t bigE[8] = {0xFF, 0xFF, 0xC0, 0xFF, 0xFF, 0xC0, 0xFF, 0xFF};
const uint8_t bigS[8] = {0x3C, 0xFF, 0xC3, 0xF8, 0x1F, 0xC3, 0xFF, 0x3C};
const uint8_t bigW[8] = {0xC3, 0xC3, 0xDB, 0xDB, 0xDB, 0xFF, 0x7E, 0x66};
const uint8_t bigO[8] = {0x3C, 0x7E, 0xC3, 0xC3, 0xC3, 0xC3, 0x7E, 0x3C};
const uint8_t blank[8] = {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

const uint8_t* fontTable[10] = {bigA, bigB, bigC, bigD, bigN, bigE, bigS, bigW, bigO, blank};

// Global index to selected font
uint8_t fontIndex = 10;

// Flags to control tests
uint8_t buttonTestFlag = 0;
uint8_t IR_Test_Flag = 0;

void timerDelay(struct Timer *timer, uint32_t delayMilliSecs);
void timerMicroDelay(struct Timer *timer, uint32_t delayMicroSecs);
void binaryToPin(uint8_t num);
void drawLetterToMatrix(const uint8_t* letter);
void pinSetup();
void matrixTest();
void LEDTest();
void buttonCheck();
void receiverCheck();
void emitterCheck();
void setButtonsToInput();
void setButtonsToOutput();

int main(void)
{ 
    timerAllocation(&delayTimer);
    
    delayTimer->number = 2;
    delayTimer->prescaler = 8;
    
    timerInit(delayTimer);
    timerSetPrescaler(delayTimer);
    timerCounterReset(delayTimer);
    timerEnable(delayTimer);

    pinSetup();
    matrixTest();
    LEDTest();

    while(!buttonTestFlag && !IR_Test_Flag){
        setButtonsToOutput();
        drawLetterToMatrix(fontTable[fontIndex]);
        setButtonsToInput();
        if(!buttonTestFlag){
            buttonCheck();
        }
        if(!IR_Test_Flag){
            receiverCheck();
        }
    }

    while(1)
    {
        //Scrolling "Test Complete" Message
    }
}

void timerDelay(struct Timer *timer, uint32_t delayMilliSecs)
{
    timerCounterReset(timer);
    while (*(timer->counter) < (delayMilliSecs*1000));
}

void timerMicroDelay(struct Timer *timer, uint32_t delayMicroSecs)
{
    timerCounterReset(timer);
    while (*(timer->counter) < (delayMicroSecs));
}

void pinSetup()
{
    // Set all pins low 
    for(int i = 0; i < 11; i++)
    {
        GPIO_Pin_Init(GPIOA, Port_A_Pins[i]);
        GPIO_Pin_Write(GPIOA, Port_A_Pins[i], LOW);
    }

    for(int i = 0; i < 8; i++)
    {
        GPIO_Pin_Init(GPIOB, Port_B_Pins[i]);
        GPIO_Pin_Write(GPIOB, Port_B_Pins[i], LOW);
    }

    for(int i = 0; i < 3; i++)
    {
        GPIO_Pin_Init(GPIOC, Port_C_Pins[i]);
        GPIO_Pin_Write(GPIOC, Port_C_Pins[i], LOW);
    }
    
    // Set row select pins high to ensure no row is selected
    for(int i = 0; i < 8; i++)
    {
        GPIO_Pin_Write(Row_Select_Ports[i], Row_Select_Pins[i], HIGH); 
    }

      for(int i = 0; i < 5; i++)
    {   
        GPIO_Pin_SetPUPD(Button_Ports[i], Button_Pins[i], PULL_UP);
    }

    for(int i = 0; i < 4; i++)
    {
        GPIO_Pin_SetMode(IR_Receiver_Ports[i], IR_Receiver_Pins[i], INPUT);
    }

    
}

void matrixTest()
{
    for(int i = 0; i < 8; i++)
    {
        GPIO_Pin_Write(Row_Select_Ports[i], Row_Select_Pins[i], LOW);
        for(int j = 0; j < 8; j++)
        {
            binaryToPin(j);
            timerDelay(delayTimer, 50);
            binaryToPin(CLEAR_PINS);
        }
        GPIO_Pin_Write(Row_Select_Ports[i], Row_Select_Pins[i], HIGH);
    }
}

void LEDTest()
{
    GPIO_Pin_Init(Orange_LED_IR_Enable_Port, Orange_LED_IR_Enable_Pin);
    GPIO_Pin_SetPUPD(Orange_LED_IR_Enable_Port, Orange_LED_IR_Enable_Pin, PULL_DOWN);
    GPIO_Pin_Write(Orange_LED_IR_Enable_Port, Orange_LED_IR_Enable_Pin, HIGH);

    GPIO_Pin_Init(Green_LED_Port, Green_LED_Pin);
    GPIO_Pin_Write(Green_LED_Port, Green_LED_Pin, HIGH);
    timerDelay(delayTimer, 2000);
    GPIO_Pin_Write(Green_LED_Port, Green_LED_Pin, LOW);
    GPIO_Pin_Write(Orange_LED_IR_Enable_Port, Orange_LED_IR_Enable_Pin, LOW);
}

void drawLetterToMatrix(const uint8_t* letter)
{
    for(int i = 0; i < 8; i++)
    {
        GPIO_Pin_Write(Row_Select_Ports[i], Row_Select_Pins[i], LOW);
        for(int j = 0; j < 8; j++){
            uint8_t tmp = (0x1 << j) & letter[i];
            if(tmp){
                binaryToPin(7-j);
                timerMicroDelay(delayTimer, 400);
                binaryToPin(CLEAR_PINS);
            }
        }
        GPIO_Pin_Write(Row_Select_Ports[i], Row_Select_Pins[i], HIGH);
    }
}

void setButtonsToInput()
{
    for(int i = 0; i < 5; i++)
    {   
        GPIO_Pin_SetMode(Button_Ports[i], Button_Pins[i], INPUT);
    }
}

void setButtonsToOutput()
{
    for(int i = 0; i < 5; i++)
    {   
        GPIO_Pin_SetMode(Button_Ports[i], Button_Pins[i], OUTPUT);
    }
}

void binaryToPin(uint8_t num)
{
    if(num & 1)
    {
        GPIO_Pin_Write(Column_Select_Ports[2], Column_Select_Pins[2], HIGH);
    }
    if(num & (1 << 1))
    {
        GPIO_Pin_Write(Column_Select_Ports[1], Column_Select_Pins[1], HIGH);
    }
    if(num & (1 << 2))
    {
        GPIO_Pin_Write(Column_Select_Ports[0], Column_Select_Pins[0], HIGH);
    }

    if(num == CLEAR_PINS)
    {
        GPIO_Pin_Write(Column_Select_Ports[2], Column_Select_Pins[2], LOW);
        GPIO_Pin_Write(Column_Select_Ports[1], Column_Select_Pins[1], LOW);
        GPIO_Pin_Write(Column_Select_Ports[0], Column_Select_Pins[0], LOW);
    }
}

void buttonCheck()
{
    if(!(GPIOC->IDR & (1UL << 1)))
    {
        // Center
        fontIndex = 8;
    }
    else if(!(GPIOA->IDR & (1UL << 5)))
    {
        // North
        fontIndex = 4;

        /*
        binToPin(CLEAR_PINS);
        GPIO_Pin_Write(Row_Select_Ports[1], Row_Select_Pins[1], LOW);
        binToPin(3);
        timerDelay(delayTimer, 50);
        GPIO_Pin_Write(Row_Select_Ports[1], Row_Select_Pins[1], HIGH);
        */
    }
    else if(!(GPIOA->IDR & (1UL << 7)))
    {
        // EAST
        fontIndex = 5;
        /*
        binToPin(CLEAR_PINS);
        GPIO_Pin_Write(Row_Select_Ports[3], Row_Select_Pins[3], LOW);
        binToPin(7);
        timerDelay(delayTimer, 50);
        GPIO_Pin_Write(Row_Select_Ports[3], Row_Select_Pins[3], HIGH);
        */
    }
    else if(!(GPIOB->IDR & (1UL << 6)))
    {
        // SOUTH
        fontIndex = 6;
        /*
        binToPin(CLEAR_PINS);
        GPIO_Pin_Write(Row_Select_Ports[7], Row_Select_Pins[7], LOW);
        binToPin(3);
        timerDelay(delayTimer, 50);
        GPIO_Pin_Write(Row_Select_Ports[7], Row_Select_Pins[7], HIGH);
        */
    }
    else if(!(GPIOA->IDR & (1UL << 6)))
    {
        // WEST
        fontIndex = 7;
        /* binToPin(CLEAR_PINS);
        GPIO_Pin_Write(Row_Select_Ports[3], Row_Select_Pins[3], LOW);
        binToPin(0);
        timerDelay(delayTimer, 50);
        GPIO_Pin_Write(Row_Select_Ports[3], Row_Select_Pins[3], HIGH);
        */
    }

    if(!(GPIOA->IDR & (1UL << 6)) &&  !(GPIOA->IDR & (1UL << 7)))
    {
        
    }
}

void receiverCheck()
{   
    if(IR_Receiver_Ports[0]->IDR & 1)
    {
       fontIndex = 0;
    }
    else if(IR_Receiver_Ports[1]->IDR & (1 << 1))
    {
       fontIndex = 1;
    }
    else if(IR_Receiver_Ports[2]->IDR & (1 << 4))
    {
       fontIndex = 2;
    }
    else if(IR_Receiver_Ports[3]->IDR & 1)
    {
      fontIndex = 3;
    }

    //If South and North are pressed
    if(!(GPIOB->IDR & (1UL << 6)) && !(GPIOA->IDR & (1UL << 5)))
    {
    
    }
        
}
