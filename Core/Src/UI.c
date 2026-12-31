#include <stdint.h>
#include <string.h>

#include "main.h"
#include "stm32746g_discovery_lcd.h"
#include "stm32746g_discovery_ts.h"

#include "UI.h"

#define uiSCREEN_WIDTH          ( 480U )
#define uiSCREEN_HEIGHT         ( 272U )
#define uiBYTES_PER_PIXEL       ( 4U )
#define uiLAYER_NEW_USER        ( 0U )
#define uiLAYER_PASSWORDS       ( 1U )

#define uiBUTTON_WIDTH          ( 116U )
#define uiBUTTON_HEIGHT         ( 32U )
#define uiRIGHT_BUTTON_X        ( uiSCREEN_WIDTH - uiBUTTON_WIDTH )
#define uiRESET_BUTTON_X        ( 182U )
#define uiFOOTER_Y              ( 240U )
#define uiBORDER                ( 1U )
#define uiTEXT_MARGIN           ( 6U )
#define uiHALF                  ( 2U )

#define uiROWS_PER_PAGE         ( 6U )
#define uiROW_FIRST_Y           ( 34U )
#define uiROW_PITCH             ( 34U )
#define uiROW_HEIGHT            ( 33U )

#define uiFIELD_SITE            ( 0U )
#define uiFIELD_EMAIL           ( 1U )
#define uiFIELD_PASSWORD        ( 2U )
#define uiFIELD_COUNT           ( 3U )
#define uiFIELD_PITCH           ( 33U )
#define uiFIELD_WIDTH           ( uiSCREEN_WIDTH - uiBUTTON_WIDTH )
#define uiFIELD_Y( ucField )    ( uiFIELD_PITCH * ( ( ucField ) + 1U ) )

#define uiKEY_WIDTH             ( 48U )
#define uiKEY_HEIGHT            ( 28U )
#define uiKEY_COLOR             ( LCD_COLOR_DARKGRAY )
#define uiKEYBOARD_Y            ( 132U )
#define uiKEYBOARD_ROWS         ( 5U )
#define uiKEYBOARD_COLUMNS      ( 10U )
#define uiPAGE_LOWER            ( 0U )
#define uiPAGE_UPPER            ( 1U )
#define uiPAGE_SYMBOLS          ( 2U )
#define uiPAGE_COUNT            ( 3U )
#define uiKEY_SHIFT             ( '\x01' )
#define uiKEY_SYMBOLS           ( '\x02' )
#define uiKEY_NEXT              ( '\t' )
#define uiKEY_DELETE            ( '\b' )

typedef enum
{
    ePasswordListScreen,
    eNewUserScreen
} Screen_t;

static void prvResetNewUserScreen( void );
static uint8_t prvInsideCheck( uint16_t usTouchX, uint16_t usTouchY, uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight );
static uint8_t prvFieldCheck( void );
static char prvGetKey( uint16_t usTouchX, uint16_t usTouchY );
static void prvHandleKey( char cKey );
static void prvDrawPasswordList( void );
static void prvDrawNewUserLayer( void );
static void prvDrawPasswordLayer( void );
static void prvDrawButton( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight, uint32_t ulBackColor, const char *pcLabel );
static void prvDrawEmptyButton( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight, const char *pcText );
static void prvDrawKeyboard( void );

static uint8_t ucActiveField = uiFIELD_SITE;   /* website = 0
							username = 1
							password = 2
 	 	 	 	 	 	 */
static uint8_t ucKeyboardPage = uiPAGE_LOWER;   /*houd bij welke van de 3 keyboard screens er zichtbaar zijn
							0: lowercase
							1: uppercase
							2: symbols
							*/
static uint16_t usPasswordPage = 0U;
static char cNewUserFields[ uiFIELD_COUNT ][ mainINPUT_SIZE ];
static const char * const pcKeys[ uiPAGE_COUNT ][ uiKEYBOARD_ROWS ] =
{
    { "1234567890", "azertyuiop", "qsdfghjklm", "wxcvbn'.@-", "\x01\x02 ,;:!?\b\t" },
    { "1234567890", "AZERTYUIOP", "QSDFGHJKLM", "WXCVBN'.@-", "\x01\x02 ,;:!?\b\t" },
    { "1234567890", "!\"#$%&'()*", "+,-./:;<=>", "?@[\\]^_{|}", "\x01\x02 `~,.?\b\t" }
};
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * lcd funcs
**************************************************************************************************************/
void vUiInitialize( void )
{
    //layer 0 = nieuw passwoord toevoegen
    // layer 1 = lijst bestaande passwoorden
    ( void ) BSP_LCD_Init();

    BSP_LCD_LayerDefaultInit( uiLAYER_PASSWORDS, LCD_FB_START_ADDRESS );
    BSP_LCD_LayerDefaultInit( uiLAYER_NEW_USER, LCD_FB_START_ADDRESS + ( uiSCREEN_WIDTH * uiSCREEN_HEIGHT * uiBYTES_PER_PIXEL ) );
    /* Enable the LCD */
    BSP_LCD_DisplayOn();

    /* Select the LCD Background Layer  */
    BSP_LCD_SelectLayer( uiLAYER_NEW_USER );
    /* Clear the Background Layer */
    BSP_LCD_Clear( LCD_COLOR_WHITE );
    prvDrawNewUserLayer();

    BSP_LCD_SelectLayer( uiLAYER_PASSWORDS );
    /* Clear the foreground Layer */
    BSP_LCD_Clear( LCD_COLOR_WHITE );
    prvDrawPasswordLayer();

    BSP_LCD_SetLayerVisible( uiLAYER_PASSWORDS, ENABLE );

    ( void ) BSP_TS_Init( uiSCREEN_WIDTH, uiSCREEN_HEIGHT );
}
/*-----------------------------------------------------------*/

static void prvResetNewUserScreen( void )
{
    BSP_LCD_SelectLayer( uiLAYER_NEW_USER );
    BSP_LCD_Clear( LCD_COLOR_WHITE );

    memset( cNewUserFields, 0, sizeof( cNewUserFields ) );   // maakt strings leeg
    ucActiveField = uiFIELD_SITE;
    ucKeyboardPage = uiPAGE_LOWER;

    prvDrawNewUserLayer();
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * touch control
**************************************************************************************************************/
static uint8_t prvInsideCheck( uint16_t usTouchX, uint16_t usTouchY, uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight )
{
uint8_t ucInside = 0U;

    if( ( usTouchX >= usX ) && ( usTouchX < ( usX + usWidth ) ) &&
        ( usTouchY >= usY ) && ( usTouchY < ( usY + usHeight ) ) )
    {
        ucInside = 1U;
    }

    return ucInside;
}
/*-----------------------------------------------------------*/

void vUiTouchCheck( void )
{
static uint8_t ucWasTouched = 0U;
static Screen_t eScreen = ePasswordListScreen;
TS_StateTypeDef xTouchState = { 0 };
uint8_t ucTouched = 0U;
uint16_t usTouchX;
uint16_t usTouchY;
uint16_t usRow;

    ( void ) BSP_TS_GetState( &xTouchState );

    if( xTouchState.touchDetected > 0U )
    {
        ucTouched = 1U;
    }

    if( ( ucTouched != 0U ) && ( ucWasTouched == 0U ) )
    {
        //coordinaten van touch op scherm
        usTouchX = xTouchState.touchX[ 0 ];
        usTouchY = xTouchState.touchY[ 0 ];

        if( eScreen == ePasswordListScreen )
        {
            if( prvInsideCheck( usTouchX, usTouchY, uiRIGHT_BUTTON_X, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   //new button
            {
                eScreen = eNewUserScreen;
                BSP_LCD_SetLayerVisible( uiLAYER_PASSWORDS, DISABLE );
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiRESET_BUTTON_X, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   // reset button
            {
                ( void ) xMainEraseFlash();
                usPasswordPage = 0U;
                prvDrawPasswordList();
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiRIGHT_BUTTON_X, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   //next button
            {
                if( ( ( usPasswordPage + 1U ) * uiROWS_PER_PAGE ) < ulMainAccountCount )
                {
                    usPasswordPage++;
                    prvDrawPasswordList();
                }
            }
            else if( prvInsideCheck( usTouchX, usTouchY, 0U, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   //prev button
            {
                if( usPasswordPage > 0U )
                {
                    usPasswordPage--;
                    prvDrawPasswordList();
                }
            }
            else
            {
                for( usRow = 0U; usRow < uiROWS_PER_PAGE; usRow++ )
                {
                    if( prvInsideCheck( usTouchX, usTouchY, 0U, uiROW_FIRST_Y + ( usRow * uiROW_PITCH ), uiSCREEN_WIDTH, uiROW_HEIGHT ) != 0U )
                    {
                        vMainTypeAccount( ( usPasswordPage * uiROWS_PER_PAGE ) + usRow );
                    }
                }
            }
        }
        else
        {
            if( prvInsideCheck( usTouchX, usTouchY, 0U, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   //cancel button
            {
                prvResetNewUserScreen();
                eScreen = ePasswordListScreen;
                BSP_LCD_SetLayerVisible( uiLAYER_PASSWORDS, ENABLE );
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiRIGHT_BUTTON_X, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT ) != 0U )   //confirm button
            {
                if( prvFieldCheck() != 0U )
                {
                    vMainSaveAccount( cNewUserFields[ uiFIELD_SITE ], cNewUserFields[ uiFIELD_EMAIL ], cNewUserFields[ uiFIELD_PASSWORD ] );
                    prvResetNewUserScreen();
                    prvDrawPasswordList();
                    eScreen = ePasswordListScreen;
                    BSP_LCD_SetLayerVisible( uiLAYER_PASSWORDS, ENABLE );
                }
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_SITE ), uiFIELD_WIDTH, uiBUTTON_HEIGHT ) != 0U )   // website invul veld
            {
                ucActiveField = uiFIELD_SITE;
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_EMAIL ), uiFIELD_WIDTH, uiBUTTON_HEIGHT ) != 0U )   // username invul veld
            {
                ucActiveField = uiFIELD_EMAIL;
            }
            else if( prvInsideCheck( usTouchX, usTouchY, uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_PASSWORD ), uiFIELD_WIDTH, uiBUTTON_HEIGHT ) != 0U )   // password invul veld
            {
                ucActiveField = uiFIELD_PASSWORD;
            }
            else if( usTouchY >= uiKEYBOARD_Y )
            {
                prvHandleKey( prvGetKey( usTouchX, usTouchY ) );
            }
            else
            {
                /* niets */
            }
        }
    }

    ucWasTouched = ucTouched;
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * keyboard handeling
**************************************************************************************************************/
static char prvGetKey( uint16_t usTouchX, uint16_t usTouchY )
{
char cKey = '\0';
uint16_t usRow;
uint16_t usColumn;

    usRow = ( usTouchY - uiKEYBOARD_Y ) / uiKEY_HEIGHT;   //row
    usColumn = usTouchX / uiKEY_WIDTH;   //column

    if( ( usRow < uiKEYBOARD_ROWS ) && ( usColumn < uiKEYBOARD_COLUMNS ) )
    {
        cKey = pcKeys[ ucKeyboardPage ][ usRow ][ usColumn ];   //welk keyboard
    }

    return cKey;
}
/*-----------------------------------------------------------*/

static void prvHandleKey( char cKey )
{
char *pcText;
size_t uxLength;

    BSP_LCD_SelectLayer( uiLAYER_NEW_USER );   // the keyboard screen

    /*speciale keys
     * \x01 switch tussen upper en lowercase
     * \x02 switch tussen lowercase en symbols
     * \t next gaat naar volgende tekstveld (wrapt rond)
     * */
    switch( cKey )
    {
        case uiKEY_SHIFT:
            ucKeyboardPage = ( ucKeyboardPage == uiPAGE_UPPER ) ? uiPAGE_LOWER : uiPAGE_UPPER;
            prvDrawKeyboard();
            break;

        case uiKEY_SYMBOLS:
            ucKeyboardPage = ( ucKeyboardPage == uiPAGE_SYMBOLS ) ? uiPAGE_LOWER : uiPAGE_SYMBOLS;
            prvDrawKeyboard();
            break;

        case uiKEY_NEXT:
            ucActiveField = ( ucActiveField + 1U ) % uiFIELD_COUNT;
            break;

        case uiKEY_DELETE:   //backslash
            pcText = cNewUserFields[ ucActiveField ];
            uxLength = strlen( pcText );

            if( uxLength > 0U )
            {
                pcText[ uxLength - 1U ] = '\0';   //laatste char verwijderen
            }
            break;

        default:
            pcText = cNewUserFields[ ucActiveField ];
            uxLength = strlen( pcText );

            if( uxLength < ( mainINPUT_SIZE - 1U ) )
            {
                pcText[ uxLength ] = cKey;
                pcText[ uxLength + 1U ] = '\0';
            }
            break;
    }

    // redraw the field
    prvDrawEmptyButton( uiBUTTON_WIDTH, uiFIELD_Y( ucActiveField ), uiFIELD_WIDTH, uiBUTTON_HEIGHT, cNewUserFields[ ucActiveField ] );   //y - waarde bepalen van field
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * PASSWORD List
**************************************************************************************************************/
static void prvDrawPasswordList( void )
{
uint16_t usRow;
uint16_t usY;
const char *pcName;

    BSP_LCD_SelectLayer( uiLAYER_PASSWORDS );

    for( usRow = 0U; usRow < uiROWS_PER_PAGE; usRow++ )
    {
        usY = uiROW_FIRST_Y + ( usRow * uiROW_PITCH );
        pcName = pcMainGetAccountName( ( usPasswordPage * uiROWS_PER_PAGE ) + usRow );

        if( pcName == NULL )
        {
            pcName = "";
        }

        prvDrawEmptyButton( 0U, usY, uiSCREEN_WIDTH, uiROW_HEIGHT, pcName );
    }
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * DRAWING FUNCTIONS
**************************************************************************************************************/
static void prvDrawNewUserLayer( void )
{
    prvDrawButton( 0U, 0U, uiSCREEN_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_LIGHTBLUE, " " );
    prvDrawButton( 0U, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "cancel" );
    prvDrawButton( uiRIGHT_BUTTON_X, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "confirm" );

    prvDrawButton( 0U, uiFIELD_Y( uiFIELD_SITE ), uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "website" );
    prvDrawButton( 0U, uiFIELD_Y( uiFIELD_EMAIL ), uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "username" );
    prvDrawButton( 0U, uiFIELD_Y( uiFIELD_PASSWORD ), uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "password" );

    prvDrawEmptyButton( uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_SITE ), uiFIELD_WIDTH, uiBUTTON_HEIGHT, "" );
    prvDrawEmptyButton( uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_EMAIL ), uiFIELD_WIDTH, uiBUTTON_HEIGHT, "" );
    prvDrawEmptyButton( uiBUTTON_WIDTH, uiFIELD_Y( uiFIELD_PASSWORD ), uiFIELD_WIDTH, uiBUTTON_HEIGHT, "" );

    prvDrawKeyboard();
}
/*-----------------------------------------------------------*/

static void prvDrawPasswordLayer( void )
{
    // header
    prvDrawButton( 0U, 0U, uiSCREEN_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_LIGHTBLUE, " " );
    prvDrawButton( 0U, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_LIGHTBLUE, "passwords" );
    prvDrawButton( uiRIGHT_BUTTON_X, 0U, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "new" );

    prvDrawPasswordList();

    // bottom bar
    prvDrawButton( 0U, uiFOOTER_Y, uiSCREEN_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_LIGHTBLUE, " " );
    prvDrawButton( 0U, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "prev" );
    prvDrawButton( uiRESET_BUTTON_X, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "reset" );
    prvDrawButton( uiRIGHT_BUTTON_X, uiFOOTER_Y, uiBUTTON_WIDTH, uiBUTTON_HEIGHT, LCD_COLOR_DARKBLUE, "next" );
}
/*-----------------------------------------------------------*/

static void prvDrawButton( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight, uint32_t ulBackColor, const char *pcLabel )
{
uint16_t usTextX;
uint16_t usTextY;

    BSP_LCD_SetTextColor( ulBackColor );
    BSP_LCD_FillRect( usX, usY, usWidth, usHeight );

    BSP_LCD_SetFont( &Font16 );
    // centre the text in the button
    usTextX = usX + ( ( usWidth - ( strlen( pcLabel ) * Font16.Width ) ) / uiHALF );
    usTextY = usY + ( ( usHeight - Font16.Height ) / uiHALF );

    BSP_LCD_SetBackColor( ulBackColor );
    BSP_LCD_SetTextColor( LCD_COLOR_WHITE );
    BSP_LCD_DisplayStringAt( usTextX, usTextY, ( uint8_t * ) pcLabel, LEFT_MODE );
}
/*-----------------------------------------------------------*/

static void prvDrawEmptyButton( uint16_t usX, uint16_t usY, uint16_t usWidth, uint16_t usHeight, const char *pcText )
{
uint16_t usTextY;

    // clear the old content
    BSP_LCD_SetTextColor( LCD_COLOR_WHITE );
    BSP_LCD_FillRect( usX, usY, usWidth - uiBORDER, usHeight - uiBORDER );

    // outline
    BSP_LCD_SetTextColor( LCD_COLOR_BLACK );
    BSP_LCD_DrawRect( usX, usY, usWidth - uiBORDER, usHeight - uiBORDER );

    // typed text, left aligned
    BSP_LCD_SetFont( &Font16 );
    usTextY = usY + ( ( usHeight - Font16.Height ) / uiHALF );
    BSP_LCD_SetBackColor( LCD_COLOR_WHITE );
    BSP_LCD_DisplayStringAt( usX + uiTEXT_MARGIN, usTextY, ( uint8_t * ) pcText, LEFT_MODE );
}
/*-----------------------------------------------------------*/

static void prvDrawKeyboard( void )
{
uint16_t usRow;
uint16_t usColumn;
char cSingleKey[ 2 ] = { '\0' };
const char *pcLabel;

    for( usRow = 0U; usRow < uiKEYBOARD_ROWS; usRow++ )
    {
        for( usColumn = 0U; usColumn < uiKEYBOARD_COLUMNS; usColumn++ )
        {
            cSingleKey[ 0 ] = pcKeys[ ucKeyboardPage ][ usRow ][ usColumn ];

            switch( cSingleKey[ 0 ] )
            {
                case uiKEY_SHIFT:
                    pcLabel = "Aa";
                    break;

                case uiKEY_SYMBOLS:
                    pcLabel = "#+=";
                    break;

                case ' ':
                    pcLabel = "spc";
                    break;

                case uiKEY_DELETE:
                    pcLabel = "Del";
                    break;

                case uiKEY_NEXT:
                    pcLabel = "Next";
                    break;

                default:
                    pcLabel = cSingleKey;
                    break;
            }

            prvDrawButton( usColumn * uiKEY_WIDTH, uiKEYBOARD_Y + ( usRow * uiKEY_HEIGHT ),
                           uiKEY_WIDTH - uiBORDER, uiKEY_HEIGHT - uiBORDER, uiKEY_COLOR, pcLabel );
        }
    }
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * random
**************************************************************************************************************/
static uint8_t prvFieldCheck( void )
{
uint8_t ucFilled = 1U;
uint8_t ucField;

    for( ucField = 0U; ucField < uiFIELD_COUNT; ucField++ )
    {
        if( cNewUserFields[ ucField ][ 0 ] == '\0' )
        {
            ucFilled = 0U;
        }
    }

    return ucFilled;
}
/*-----------------------------------------------------------*/
