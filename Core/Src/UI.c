#include "UI.h"
#include "main.h"

uint8_t wasTouched = 0;
Screen screen = PASSWORD_LIST_SCREEN;

uint8_t activeField = 0; /* website = 0
							username = 1
							password = 2
 	 	 	 	 	 	 */
uint8_t cPagePasswordList = 0;

char newUserFields[3][FIELD_SIZE];
const char *keys[3][5] = {
    { "1234567890", "azertyuiop", "qsdfghjklm", "wxcvbn'.@-", "\1\2 ,;:!?\b\t" },
    { "1234567890", "AZERTYUIOP", "QSDFGHJKLM", "WXCVBN'.@-", "\1\2 ,;:!?\b\t" },
    { "1234567890", "!\"#$%&'()*", "+,-./:;<=>", "?@[\\]^_{|}", "\1\2 `~,.?\b\t" }
};
 uint8_t kbPage = 0; /*houd bij welke van de 3 keyboard screens er zichtbaar zijn
							0: lowercase
							1: uppercase
							2: symbols
							*/



/*************************************************************************************************************
 * lcd funcs
**************************************************************************************************************/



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


void resetNewUserScreen(void)
{
    BSP_LCD_SelectLayer(0);
    BSP_LCD_Clear(LCD_COLOR_WHITE);

    memset(newUserFields, 0, sizeof(newUserFields));   // maakt strings leeg
    activeField = 0;
    kbPage = 0;


    drawLayer0();
}




/*************************************************************************************************************
 * touch control
**************************************************************************************************************/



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

        if(screen == PASSWORD_LIST_SCREEN)
        {
        	if(insideCheck(tx, ty, SCREEN_END_BTN, 0, BTN_W, BTN_H))//new button
        	{
                screen = NEW_USER_SCREEN;
                BSP_LCD_SetLayerVisible(1, DISABLE);
        	}
        	else if (insideCheck(tx, ty, 182, SCREEN_FOOTER, BTN_W, BTN_H))   // reset button
        	{
        		eraseFlash();
        		cPagePasswordList = 0;
        		drawPasswordList();
    		}
    		else if(insideCheck(tx, ty, SCREEN_END_BTN, SCREEN_FOOTER, BTN_W, BTN_H)) //next button
    		{
    			if ((cPagePasswordList + 1) * 6 < accCount)
    			{
    			    cPagePasswordList++;
    			    drawPasswordList();
    			}
    		}
        	else if(insideCheck(tx, ty, 0, SCREEN_FOOTER, BTN_W, BTN_H)) //prev button
        	{
        		if(cPagePasswordList > 0)
        		{
        			cPagePasswordList--;
        			drawPasswordList();
        		}
        	}
        	else
        	{
        	    for (uint8_t i = 0; i < 6; i++)
        	    {
        	        if (insideCheck(tx, ty, 0, 34 + i * 34, SCREEN_W, 33))
        	        {
        	            typeAccount(cPagePasswordList * 6 + i);
        	            break;
        	        }
        	    }
        	}
        }





    else if (screen == NEW_USER_SCREEN)
        {
        	if(insideCheck(tx, ty, 0, 0, BTN_W, BTN_H)) //cancel button
        	{
    			resetNewUserScreen();
                screen = PASSWORD_LIST_SCREEN;
                BSP_LCD_SetLayerVisible(1, ENABLE);
        	}
        	else if (insideCheck(tx, ty, SCREEN_END_BTN, 0, BTN_W, BTN_H))//confirm button
        	{
        		if(fieldCheck())
        		{
        			saveAccount(newUserFields[0],newUserFields[1], newUserFields[2]);
        			resetNewUserScreen();
        			drawPasswordList();
        			screen = PASSWORD_LIST_SCREEN;
        			BSP_LCD_SetLayerVisible(1, ENABLE);
        		}
        	}

        	else if (insideCheck(tx, ty, BTN_W, 33, SCREEN_W - BTN_W, BTN_H))  // website invul veld
        	{
        	    activeField = 0;
        	}
        	else if (insideCheck(tx, ty, BTN_W, 66, SCREEN_W - BTN_W, BTN_H))  // username invul veld
        	{
        	    activeField = 1;
        	}
        	else if (insideCheck(tx, ty, BTN_W, 99, SCREEN_W - BTN_W, BTN_H))  // password invul veld
        	{
        	    activeField = 2;
        	}
        	else if (ty >= KB_Y)
        	{
        	    handleKey(getKey(tx, ty));
        	}
        }
    }
    wasTouched = touched;
}



/*************************************************************************************************************
 * keyboard handeling
**************************************************************************************************************/



char getKey(uint16_t tx, uint16_t ty)
{
    return keys[kbPage]//welk keyboard
				[(ty - KB_Y) / KEY_H] //row
				 [tx / KEY_W]; //column
}


void handleKey(char key)
{
    BSP_LCD_SelectLayer(0);              // the keyboard screen

    /*speciale keys
     * \1 switch tussen upper en lowercase
     * \2 switch tussen lowercase en symbols
     * \t next gaat naar volgende tekstveld (wrapt rond)
     * */
    if (key == '\1') { kbPage = (kbPage == 1) ? 0 : 1; drawKeyboard(); return; }
    if (key == '\2') { kbPage = (kbPage == 2) ? 0 : 2; drawKeyboard(); return; }
    if (key == '\t')        { activeField = (activeField + 1) % 3;    return; }

    char *text = newUserFields[activeField];
    size_t len = strlen(text);

    if (key == '\b') //backslash
    {
        if (len > 0) text[len - 1] = '\0'; //laatste char verwijderen
    }
    else if (len < FIELD_SIZE - 1)
    {
        text[len] = key;
        text[len + 1] = '\0';
    }


    // redraw the field
    uint16_t y = 33 + activeField * 33; //y - waarde bepalen van field
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_FillRect(BTN_W, y, SCREEN_W - BTN_W, BTN_H);
    drawEmptyButton(BTN_W, y, SCREEN_W - BTN_W, BTN_H, LCD_COLOR_BLACK, text);
}



/*************************************************************************************************************
 * PASSWORD List
**************************************************************************************************************/

void drawPasswordList(void)
{
	BSP_LCD_SelectLayer(1);
	for(uint16_t i = 0; i < 6; i++)
	{
		uint16_t index = cPagePasswordList * 6;
		char *accDetails = getAccountName(index + i);
		if(accDetails)
		{
	        drawEmptyButton(0, 34 + i * 34, SCREEN_W, 33, LCD_COLOR_BLACK, accDetails);
		}
		else
		{
	        drawEmptyButton(0, 34 + i * 34, SCREEN_W, 33, LCD_COLOR_BLACK, "");
		}
	}
}






/*************************************************************************************************************
 * DRAWING FUNCTIONS
**************************************************************************************************************/

void drawLayer0(void)
{

	  BSP_LCD_SetBackColor(LCD_COLOR_WHITE);
	  BSP_LCD_SetTextColor(LCD_COLOR_WHITE);

	  drawButton(0,0,SCREEN_W,BTN_H,LCD_COLOR_LIGHTBLUE , " ");
	  drawButton(0,0,BTN_W,BTN_H,LCD_COLOR_DARKBLUE , "cancel");
	  drawButton(SCREEN_END_BTN,0,BTN_W,BTN_H,LCD_COLOR_DARKBLUE,"confirm");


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
    drawButton(SCREEN_END_BTN, 0, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "new");

    drawPasswordList();

    // bottom bar
    drawButton(0,   SCREEN_FOOTER, SCREEN_W, BTN_H, LCD_COLOR_LIGHTBLUE, " ");
    drawButton(0,   SCREEN_FOOTER, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "prev");
    drawButton(182, SCREEN_FOOTER, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "reset");
    drawButton(SCREEN_END_BTN, SCREEN_FOOTER, BTN_W,    BTN_H, LCD_COLOR_DARKBLUE,  "next");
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
    // clear the old content
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_FillRect(x, y, buttonW - 1, buttonH - 1);

    // outline
    BSP_LCD_SetTextColor(borderColor);
    BSP_LCD_DrawRect(x, y, buttonW - 1, buttonH - 1);

    // typed text, left aligned
    uint32_t textY = y + (buttonH - Font16.Height) / 2;

    BSP_LCD_SetFont(&Font16);
    BSP_LCD_SetBackColor(LCD_COLOR_WHITE);
    BSP_LCD_SetTextColor(LCD_COLOR_BLACK);
    BSP_LCD_DisplayStringAt(x + 6, textY, (uint8_t *)label, LEFT_MODE);
}


void drawKeyboard(void)
{
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 10; c++) {
            char key = keys[kbPage][r][c];
            char one[2] = { key, '\0' };
            char *label = one;

            if (key == '\1') label = "Aa";
            if (key == '\2') label = "#+=";
            if (key == ' ')  label = "spc";
            if (key == '\b') label = "Del";
            if (key == '\t') label = "Next";

            drawButton(c * KEY_W, KB_Y + r * KEY_H, KEY_W - 1, KEY_H - 1, KEY_COLOR, label);
        }
    }
}




/*************************************************************************************************************
 * random
**************************************************************************************************************/


uint8_t fieldCheck(void)
{
	for(uint8_t i = 0; i < 3; i++)
	{
		if(strlen(newUserFields[i]) == 0) return 0;
	}
	return 1;
}

