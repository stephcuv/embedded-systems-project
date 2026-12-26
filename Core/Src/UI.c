#include "UI.h"


static const button stdBtn = { 360, 4, 116, 32, "+ New" }; //new, cancel save, text
static const button stdKeyboardBtn = { 360, 4, 116, 32, "+ New" };



void lcdInitialize(void)
{

	//layer 0 = nieuw passwoord toevoegen
	// layer 1 = lijst bestaande passwoorden

	  BSP_LCD_Init();
	  BSP_LCD_LayerDefaultInit(1, LCD_FB_START_ADDRESS);
	  BSP_LCD_LayerDefaultInit(0, LCD_FB_START_ADDRESS+(480*272*4));
	  /* Enable the LCD */
	  BSP_LCD_DisplayOn();
	  /* Select the LCD Background Layer  */
	  BSP_LCD_SelectLayer(0);
	  /* Clear the Background Layer */
	  BSP_LCD_Clear(LCD_COLOR_LIGHTBLUE);
	  drawLayer0();
	  BSP_LCD_SelectLayer(1);
	  /* Clear the foreground Layer */
	  BSP_LCD_Clear(LCD_COLOR_LIGHTBLUE);
	  drawLayer1();


}


void drawLayer0(void)
{
	  BSP_LCD_SetBackColor(LCD_COLOR_LIGHTBLUE);
	  BSP_LCD_SetTextColor(LCD_COLOR_WHITE);


}
void drawLayer1(void)
{
	  BSP_LCD_SetBackColor(LCD_COLOR_LIGHTBLUE);
	  BSP_LCD_SetTextColor(LCD_COLOR_DARKBLUE);


	  drawButton(&stdBtn);
}



void drawButton(const button *b)
{
    BSP_LCD_SetTextColor(LCD_COLOR_DARKBLUE);
    BSP_LCD_FillRect(b->x, b->y, b->width, b->height);

    // centre the text in the button
    uint32_t textX = b->x + (b->width - strlen(b->buttonText) * Font16.Width) / 2;
    uint32_t textY = b->y + (b->height - Font16.Height) / 2;

    BSP_LCD_SetFont(&Font16);
    BSP_LCD_SetBackColor(LCD_COLOR_DARKBLUE);
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DisplayStringAt(textX, textY, (uint8_t *)b->buttonText, LEFT_MODE);
}



