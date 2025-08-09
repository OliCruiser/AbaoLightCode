#ifndef __MAX7219_H__
#define __MAX7219_H__

#include <main.h>
#include <gpio.h>
extern const uint16_t disp1_num;
extern const uint16_t disp2_num;

void Max7219_Init(void);
void Max7219_Test(void);
void Max7219_Display(unsigned int mode,unsigned int i);
unsigned int Max7219_DisplayCount(unsigned int mode);
void Max7219_Digit(uint8_t ID, uint8_t column, uint8_t data);

#endif
