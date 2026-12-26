#ifndef UI_H
#define UI_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "stm32746g_discovery_lcd.h"


typedef struct
{
	uint32_t x, y, width, height;
	const char *buttonText;

}button;



static void drawLayer0(void);
static void drawLayer1(void);
void drawButton(const button *b);
void lcdInitialize(void);


#endif //UI_H
