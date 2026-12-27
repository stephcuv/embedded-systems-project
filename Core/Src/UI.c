#include "UI.h"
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
	  BSP_LCD_Clear(LCD_COLOR_WHITE);
	  drawLayer0();
	  BSP_LCD_SelectLayer(1);
	  /* Clear the foreground Layer */
	  BSP_LCD_Clear(LCD_COLOR_WHITE);
	  drawLayer1();

	  BSP_LCD_SetLayerVisible(1, DISABLE);
	  BSP_LCD_SetLayerVisible(1, ENABLE);

	  BSP_TS_Init(480, 272);
}





uint8_t insideCheck(uint16_t tx, uint16_t ty, uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
    uint16_t left   = x;
    uint16_t right  = x + w;
    uint16_t top    = y;
    uint16_t bottom = y + h;

    uint8_t insideHorizontal = (tx >= left) && (tx < right);
    uint8_t insideVertical   = (ty >= top)  && (ty < bottom);

    return insideHorizontal && insideVertical;
}

uint8_t wasTouched = 0;
Screen screen = PASSWORD_LIST_SCREEN;


void uiTouchCheck(void)
{
    TS_StateTypeDef ts;
    BSP_TS_GetState(&ts);

    uint8_t touched = ts.touchDetected > 0;
    if(touched && !wasTouched)
    {
    	//coordinaten van touch op scherm
        uint16_t tx = ts.touchX[0];
        uint16_t ty = ts.touchY[0];

        if (screen == PASSWORD_LIST_SCREEN && insideCheck(tx, ty, 364, 0, BTN_W, BTN_H))//new button rechts bovenaan
        {
            screen = NEW_USER_SCREEN;
            BSP_LCD_SetLayerVisible(1, DISABLE);
        }
        else if (screen == NEW_USER_SCREEN && insideCheck(tx, ty, 0, 0, BTN_W, BTN_H)) //cancel button links bovenaan
        {
            screen = PASSWORD_LIST_SCREEN;
            BSP_LCD_SetLayerVisible(1, ENABLE);
        }
        else if (screen == NEW_USER_SCREEN && insideCheck(tx, ty, 0, 0, 364, BTN_H)) //confirm button rechts bovenaan
        {
        	//fieldcheck
        	//write to mem
            screen = PASSWORD_LIST_SCREEN;
            BSP_LCD_SetLayerVisible(1, ENABLE);
        }
    }
    wasTouched = touched;
}










void drawLayer0(void)
{
	  BSP_LCD_SetBackColor(LCD_COLOR_WHITE);
	  BSP_LCD_SetTextColor(LCD_COLOR_WHITE);

	  drawButton(0,0,SCREEN_W,BTN_H,LCD_COLOR_LIGHTBLUE , " ");
	  drawButton(0,0,BTN_W,BTN_H,LCD_COLOR_DARKBLUE , "cancel");
	  drawButton(364,0,BTN_W,BTN_H,LCD_COLOR_DARKBLUE,"confirm");


	  drawButton(0, 33, BTN_W,BTN_H, LCD_COLOR_DARKBLUE, "website");
	  drawButton(0, 66, BTN_W,BTN_H, LCD_COLOR_DARKBLUE, "username");
	  drawButton(0, 99, BTN_W,BTN_H, LCD_COLOR_DARKBLUE, "password");

	  drawEmptyButton(BTN_W, 33, SCREEN_W - BTN_W, BTN_H, LCD_COLOR_BLACK, "");
	  drawEmptyButton(BTN_W, 66, SCREEN_W - BTN_W, BTN_H, LCD_COLOR_BLACK, "");
	  drawEmptyButton(BTN_W, 99, SCREEN_W - BTN_W, BTN_H, LCD_COLOR_BLACK, "");

	  drawKeyboard();
}
void drawLayer1(void)
{
    // header
    drawButton(0,   0, SCREEN_W, BTN_H, LCD_COLOR_LIGHTBLUE, " ");
    drawButton(0,   0, BTN_W,    BTN_H, LCD_COLOR_LIGHTBLUE, "passwords");
    drawButton(364, 0, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "new");

    for (int i = 0; i < 6; i++)
    {
        drawEmptyButton(0, 34 + i * 34, SCREEN_W, 33, LCD_COLOR_BLACK, "");
    }

    // bottom bar
    drawButton(0,   240, SCREEN_W, BTN_H, LCD_COLOR_LIGHTBLUE, " ");
    drawButton(0,   240, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "prev");
    drawButton(182, 240, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "reset");
    drawButton(364, 240, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "next");
}









void drawButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t backgroundColor, char *label)
{
    BSP_LCD_SetTextColor(backgroundColor);
    BSP_LCD_FillRect(x, y, buttonW, buttonH);

    // centre the text in the button
    uint32_t textX = x + (buttonW - strlen(label) * Font16.Width) / 2;
    uint32_t textY = y + (buttonH - Font16.Height) / 2;

    BSP_LCD_SetFont(&Font16);
    BSP_LCD_SetBackColor(backgroundColor);
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DisplayStringAt(textX, textY, (uint8_t *)label, LEFT_MODE);
}


void drawEmptyButton(uint16_t x, uint16_t y, uint16_t buttonW, uint16_t buttonH, uint32_t borderColor, char *label)
{
    // outline only
    BSP_LCD_SetTextColor(borderColor);
    BSP_LCD_DrawRect(x, y, buttonW - 1, buttonH - 1);

    // typed text, left aligned
    uint32_t textX = x + (buttonW - strlen(label) * Font16.Width) / 2;
    uint32_t textY = y + (buttonH - Font16.Height) / 2;

    BSP_LCD_SetFont(&Font16);
    BSP_LCD_SetBackColor(LCD_COLOR_WHITE);
    BSP_LCD_SetTextColor(LCD_COLOR_BLACK);
    BSP_LCD_DisplayStringAt(textX + 6, textY, (uint8_t *)label, LEFT_MODE);
}



void drawKeyboard(void)
{
    const char *rows[4] = { "1234567890", "azertyuiop", "qsdfghjklm", "wxcvbn'" };

    for (int r = 0; r < 4; r++)
    {// row 4 starts after Shift
        uint16_t startX = (r == 3) ? 72 : 0;
        for (int i = 0; rows[r][i] != '\0'; i++)
        {
            char label[2] = { rows[r][i], '\0' };
            drawButton(startX + i * KEY_W, KB_Y + r * KEY_H, KEY_W - 1, KEY_H - 1, KEY_COLOR, label);
        }
    }

    uint16_t y = KB_Y + 3 * KEY_H;
    drawButton(0,   y, 71, KEY_H - 1, KEY_COLOR, "Shift");
    drawButton(408, y, 71, KEY_H - 1, KEY_COLOR, "Del");

    y += KEY_H;
    drawButton(0,   y, 95,  KEY_H - 1, KEY_COLOR, "#+=");
    drawButton(96,  y, 47,  KEY_H - 1, KEY_COLOR, "@");
    drawButton(144, y, 191, KEY_H - 1, KEY_COLOR, "space");
    drawButton(336, y, 47,  KEY_H - 1, KEY_COLOR, ".");
    drawButton(384, y, 95,  KEY_H - 1, KEY_COLOR, "Next");
}


