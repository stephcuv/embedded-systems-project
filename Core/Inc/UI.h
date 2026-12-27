#ifndef UI_H
#define UI_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "stm32746g_discovery_lcd.h"


#define KEY_COLOR LCD_COLOR_DARKGRAY


#define BTN_W 116
#define BTN_H 32

#define SCREEN_W 480

#define KEY_W 48
#define KEY_H 28
#define KB_Y  132

void lcdInitialize(void);

static void drawLayer0(void);
static void drawLayer1(void);
void drawButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t backgroundColor, char *label);
void drawEmptyButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t borderColor, char *label);
void drawKeyboard(void);


#endif //UI_H
