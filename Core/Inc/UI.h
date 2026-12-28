#ifndef UI_H
#define UI_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "stm32746g_discovery_lcd.h"
#include "stm32746g_discovery_ts.h"


#define KEY_COLOR LCD_COLOR_DARKGRAY

#define FIELD_SIZE 32 //zelfde als FLASH_INPUT_SIZE

#define KEY_SHIFT   1
#define KEY_SYMBOLS 2


#define BTN_W 116
#define BTN_H 32

#define SCREEN_W 480
#define SCREEN_FOOTER 240
#define SCREEN_END_BTN 364

#define KEY_W 48
#define KEY_H 28
#define KB_Y  132


#define KEY_SHIFT   1
#define KEY_SYMBOLS 2


typedef enum { PASSWORD_LIST_SCREEN, NEW_USER_SCREEN } Screen;

void lcdInitialize(void);
void resetNewUserScreen(void);


void uiTouchCheck(void);
uint8_t insideCheck(uint16_t tx, uint16_t ty, uint16_t x, uint16_t y, uint16_t w, uint16_t h);

uint8_t fieldCheck(void);

char getKey(uint16_t tx, uint16_t ty);
void handleKey(char key);

void drawPasswordList(void);
void drawLayer0(void);
void drawLayer1(void);
void drawButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t backgroundColor, char *label);
void drawEmptyButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t borderColor, char *label);
void drawKeyboard(void);


#endif //UI_H
