/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include "aes.h"

#include "usbd_hid_keyboard.h"
#include "keyboard_lut.h"
#include "UI.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
//hier geplaatst ipv PTD doordat gebruik maakt van FLASH_INPUT_SIZE
typedef struct
{
    char cSite[ mainINPUT_SIZE ];
    char cEmail[ mainINPUT_SIZE ];
    char cPassword[ mainINPUT_SIZE ];
    uint8_t ucIv[ AES_BLOCKLEN ];
} Account_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define mainFLASH_ADDRESS       ( 0x080C0000UL )
#define mainFLASH_SECTOR_SIZE   ( 0x00040000UL )
#define mainFLASH_SECTOR        ( FLASH_SECTOR_7 )
#define mainFLASH_VOLTAGE       ( FLASH_VOLTAGE_RANGE_3 )
#define mainERASED_BYTE         ( 0xFFU )
#define mainBYTES_PER_WORD      ( sizeof( uint32_t ) )
#define mainWORDS_PER_ACCOUNT   ( sizeof( Account_t ) / mainBYTES_PER_WORD )
#define mainMAX_ACCOUNTS        ( mainFLASH_SECTOR_SIZE / sizeof( Account_t ) )

#define mainHID_REPORT_SIZE     ( 8U )
#define mainHID_MODIFIER_BYTE   ( 0U )
#define mainHID_KEYCODE_BYTE    ( 2U )
#define mainHID_NO_MODIFIER     ( 0U )
#define mainHID_KEY_ENTER       ( 0x28U )
#define mainHID_KEY_TAB         ( 0x2BU )
#define mainHID_KEY_SPACE       ( 0x2CU )
#define mainKEY_DELAY_MS        ( 20U )
#define mainASCII_MASK          ( 0x7FU )

#define mainLOOP_DELAY_MS       ( 20U )
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

DMA2D_HandleTypeDef hdma2d;

LTDC_HandleTypeDef hltdc;

RNG_HandleTypeDef hrng;

UART_HandleTypeDef huart1;

SDRAM_HandleTypeDef hsdram1;

/* USER CODE BEGIN PV */
extern USBD_HandleTypeDef hUsbDeviceFS;
uint32_t ulMainAccountCount = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LTDC_Init(void);
static void MX_DMA2D_Init(void);
static void MX_FMC_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_RNG_Init(void);
/* USER CODE BEGIN PFP */
//encryptie
static void prvCryptAccount( Account_t *pxAccount );   // encrypts of decrypts

//hid keyboard
static void prvPressKey( uint8_t ucModifier, uint8_t ucKeycode );
static void prvTypeString( const char *pcText );

//mem functions
static HAL_StatusTypeDef prvWriteAccount( const Account_t *pxAccount );
static Account_t prvReadAccount( uint32_t ulIndex );
static const Account_t *prvGetStoredAccount( uint32_t ulIndex );
static uint32_t prvCountAccounts( void );

//testing & verificatie
static void prvTypeAllAccounts( void );
static void prvTestAccs(uint32_t ulMainAccountCount); //voegt 3 accounts aan voor om testing simpeler te maken
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/*-----------------------------------------------------------*/
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  MX_LTDC_Init();
  MX_DMA2D_Init();
  MX_FMC_Init();
  MX_USART1_UART_Init();
  MX_RNG_Init();
  /* USER CODE BEGIN 2 */
  //runned maar 1 keer (void setup)
  //zie embedded project file.txt
  ulMainAccountCount = prvCountAccounts();
  prvTestAccs(ulMainAccountCount);
  vUiInitialize();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    vUiTouchCheck();
    HAL_Delay( mainLOOP_DELAY_MS );
}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 400;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 12;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_6) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LTDC|RCC_PERIPHCLK_CLK48;
  PeriphClkInitStruct.PLLSAI.PLLSAIN = 192;
  PeriphClkInitStruct.PLLSAI.PLLSAIR = 5;
  PeriphClkInitStruct.PLLSAI.PLLSAIQ = 2;
  PeriphClkInitStruct.PLLSAI.PLLSAIP = RCC_PLLSAIP_DIV4;
  PeriphClkInitStruct.PLLSAIDivQ = 1;
  PeriphClkInitStruct.PLLSAIDivR = RCC_PLLSAIDIVR_4;
  PeriphClkInitStruct.Clk48ClockSelection = RCC_CLK48SOURCE_PLLSAIP;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief DMA2D Initialization Function
  * @param None
  * @retval None
  */
static void MX_DMA2D_Init(void)
{

  /* USER CODE BEGIN DMA2D_Init 0 */

  /* USER CODE END DMA2D_Init 0 */

  /* USER CODE BEGIN DMA2D_Init 1 */

  /* USER CODE END DMA2D_Init 1 */
  hdma2d.Instance = DMA2D;
  hdma2d.Init.Mode = DMA2D_M2M;
  hdma2d.Init.ColorMode = DMA2D_OUTPUT_ARGB8888;
  hdma2d.Init.OutputOffset = 0;
  hdma2d.LayerCfg[1].InputOffset = 0;
  hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_ARGB8888;
  hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
  hdma2d.LayerCfg[1].InputAlpha = 0;
  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_DMA2D_ConfigLayer(&hdma2d, 1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DMA2D_Init 2 */

  /* USER CODE END DMA2D_Init 2 */

}

/**
  * @brief LTDC Initialization Function
  * @param None
  * @retval None
  */
static void MX_LTDC_Init(void)
{

  /* USER CODE BEGIN LTDC_Init 0 */

  /* USER CODE END LTDC_Init 0 */

  LTDC_LayerCfgTypeDef pLayerCfg = {0};
  LTDC_LayerCfgTypeDef pLayerCfg1 = {0};

  /* USER CODE BEGIN LTDC_Init 1 */

  /* USER CODE END LTDC_Init 1 */
  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  hltdc.Init.HorizontalSync = 40;
  hltdc.Init.VerticalSync = 9;
  hltdc.Init.AccumulatedHBP = 53;
  hltdc.Init.AccumulatedVBP = 11;
  hltdc.Init.AccumulatedActiveW = 533;
  hltdc.Init.AccumulatedActiveH = 283;
  hltdc.Init.TotalWidth = 565;
  hltdc.Init.TotalHeigh = 285;
  hltdc.Init.Backcolor.Blue = 0;
  hltdc.Init.Backcolor.Green = 255;
  hltdc.Init.Backcolor.Red = 0;
  if (HAL_LTDC_Init(&hltdc) != HAL_OK)
  {
    Error_Handler();
  }
  pLayerCfg.WindowX0 = 0;
  pLayerCfg.WindowX1 = 480;
  pLayerCfg.WindowY0 = 0;
  pLayerCfg.WindowY1 = 272;
  pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_ARGB1555;
  pLayerCfg.Alpha = 0;
  pLayerCfg.Alpha0 = 0;
  pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_PAxCA;
  pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_PAxCA;
  pLayerCfg.FBStartAdress = 0;
  pLayerCfg.ImageWidth = 480;
  pLayerCfg.ImageHeight = 272;
  pLayerCfg.Backcolor.Blue = 0;
  pLayerCfg.Backcolor.Green = 0;
  pLayerCfg.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK)
  {
    Error_Handler();
  }
  pLayerCfg1.WindowX0 = 0;
  pLayerCfg1.WindowX1 = 480;
  pLayerCfg1.WindowY0 = 0;
  pLayerCfg1.WindowY1 = 272;
  pLayerCfg1.PixelFormat = LTDC_PIXEL_FORMAT_ARGB1555;
  pLayerCfg1.Alpha = 0;
  pLayerCfg1.Alpha0 = 0;
  pLayerCfg1.BlendingFactor1 = LTDC_BLENDING_FACTOR1_PAxCA;
  pLayerCfg1.BlendingFactor2 = LTDC_BLENDING_FACTOR2_PAxCA;
  pLayerCfg1.FBStartAdress = 0;
  pLayerCfg1.ImageWidth = 480;
  pLayerCfg1.ImageHeight = 272;
  pLayerCfg1.Backcolor.Blue = 0;
  pLayerCfg1.Backcolor.Green = 0;
  pLayerCfg1.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg1, 1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LTDC_Init 2 */

  /* USER CODE END LTDC_Init 2 */

}

/**
  * @brief RNG Initialization Function
  * @param None
  * @retval None
  */
static void MX_RNG_Init(void)
{

  /* USER CODE BEGIN RNG_Init 0 */

  /* USER CODE END RNG_Init 0 */

  /* USER CODE BEGIN RNG_Init 1 */

  /* USER CODE END RNG_Init 1 */
  hrng.Instance = RNG;
  if (HAL_RNG_Init(&hrng) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RNG_Init 2 */

  /* USER CODE END RNG_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/* FMC initialization function */
static void MX_FMC_Init(void)
{

  /* USER CODE BEGIN FMC_Init 0 */

  /* USER CODE END FMC_Init 0 */

  FMC_SDRAM_TimingTypeDef SdramTiming = {0};

  /* USER CODE BEGIN FMC_Init 1 */

  /* USER CODE END FMC_Init 1 */

  /** Perform the SDRAM1 memory initialization sequence
  */
  hsdram1.Instance = FMC_SDRAM_DEVICE;
  /* hsdram1.Init */
  hsdram1.Init.SDBank = FMC_SDRAM_BANK1;
  hsdram1.Init.ColumnBitsNumber = FMC_SDRAM_COLUMN_BITS_NUM_8;
  hsdram1.Init.RowBitsNumber = FMC_SDRAM_ROW_BITS_NUM_12;
  hsdram1.Init.MemoryDataWidth = FMC_SDRAM_MEM_BUS_WIDTH_16;
  hsdram1.Init.InternalBankNumber = FMC_SDRAM_INTERN_BANKS_NUM_4;
  hsdram1.Init.CASLatency = FMC_SDRAM_CAS_LATENCY_1;
  hsdram1.Init.WriteProtection = FMC_SDRAM_WRITE_PROTECTION_DISABLE;
  hsdram1.Init.SDClockPeriod = FMC_SDRAM_CLOCK_DISABLE;
  hsdram1.Init.ReadBurst = FMC_SDRAM_RBURST_DISABLE;
  hsdram1.Init.ReadPipeDelay = FMC_SDRAM_RPIPE_DELAY_0;
  /* SdramTiming */
  SdramTiming.LoadToActiveDelay = 16;
  SdramTiming.ExitSelfRefreshDelay = 16;
  SdramTiming.SelfRefreshTime = 16;
  SdramTiming.RowCycleDelay = 16;
  SdramTiming.WriteRecoveryTime = 16;
  SdramTiming.RPDelay = 16;
  SdramTiming.RCDDelay = 16;

  if (HAL_SDRAM_Init(&hsdram1, &SdramTiming) != HAL_OK)
  {
    Error_Handler( );
  }

  /* USER CODE BEGIN FMC_Init 2 */

  /* USER CODE END FMC_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOJ_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOK_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOK, GPIO_PIN_3, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_DISP_GPIO_Port, LCD_DISP_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : PK3 */
  GPIO_InitStruct.Pin = GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOK, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_Pin LCD_DISP_Pin */
  GPIO_InitStruct.Pin = LED_Pin|LCD_DISP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pin : usr_button_Pin */
  GPIO_InitStruct.Pin = usr_button_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(usr_button_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * encryption
**************************************************************************************************************/
static void prvCryptAccount( Account_t *pxAccount )          // encrypts OR decrypts
{
static const uint8_t ucKey[ AES_KEYLEN ] =
{
    0x12U, 0x8AU, 0x3FU, 0xC1U, 0x57U, 0x09U, 0xE4U, 0x6BU,
    0xD2U, 0x71U, 0x0CU, 0x95U, 0xAEU, 0x48U, 0xF3U, 0x2DU
};
struct AES_ctx xContext;

    AES_init_ctx_iv( &xContext, ucKey, pxAccount->ucIv );
    AES_CTR_xcrypt_buffer( &xContext, ( uint8_t * ) pxAccount->cEmail, sizeof( pxAccount->cEmail ) );
    AES_CTR_xcrypt_buffer( &xContext, ( uint8_t * ) pxAccount->cPassword, sizeof( pxAccount->cPassword ) );
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * HID keyboard functions
**************************************************************************************************************/
static void prvPressKey( uint8_t ucModifier, uint8_t ucKeycode )
{
uint8_t ucReport[ mainHID_REPORT_SIZE ] = { 0U };

    ucReport[ mainHID_MODIFIER_BYTE ] = ucModifier;
    ucReport[ mainHID_KEYCODE_BYTE ] = ucKeycode;
    ( void ) USBD_HID_KBD_SendReport( &hUsbDeviceFS, ucReport, mainHID_REPORT_SIZE );   // press
    HAL_Delay( mainKEY_DELAY_MS );

    memset( ucReport, 0, sizeof( ucReport ) );
    ( void ) USBD_HID_KBD_SendReport( &hUsbDeviceFS, ucReport, mainHID_REPORT_SIZE );   // release
    HAL_Delay( mainKEY_DELAY_MS );
}
/*-----------------------------------------------------------*/

static void prvTypeString( const char *pcText )
{
uint32_t ulIndex;
AsciiHidKey_t xKey;

    for( ulIndex = 0U; ( ulIndex < mainINPUT_SIZE ) && ( pcText[ ulIndex ] != '\0' ); ulIndex++ )
    {
        xKey = xLutKeys[ ( uint8_t ) pcText[ ulIndex ] & mainASCII_MASK ];
        prvPressKey( xKey.ucModifier, xKey.ucKeycode );

        if( xKey.ucDeadKey != 0U )
        {
            prvPressKey( mainHID_NO_MODIFIER, mainHID_KEY_SPACE );   // space after ` or ~
        }
    }
}
/*-----------------------------------------------------------*/

void vMainTypeAccount( uint32_t ulIndex )
{
Account_t xAccount;

    if( ulIndex < ulMainAccountCount )   // empty row
    {
        xAccount = prvReadAccount( ulIndex );   // reads and decrypts

        prvTypeString( xAccount.cEmail );   // your "username" field
        prvPressKey( mainHID_NO_MODIFIER, mainHID_KEY_TAB );   // Tab
        prvTypeString( xAccount.cPassword );
        prvPressKey( mainHID_NO_MODIFIER, mainHID_KEY_ENTER );   // Enter

        memset( &xAccount, 0, sizeof( xAccount ) );   // wipe the plain text from RAM
    }
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * SAVE function
**************************************************************************************************************/
void vMainSaveAccount( const char *pcSite, const char *pcEmail, const char *pcPassword )
{
Account_t xAccount = { 0 };

    if( ( ulMainAccountCount < mainMAX_ACCOUNTS ) && ( pcSite[ 0 ] != '\0' ) )   // return without a value
    {
        strncpy( xAccount.cSite, pcSite, mainINPUT_SIZE - 1U );
        strncpy( xAccount.cEmail, pcEmail, mainINPUT_SIZE - 1U );
        strncpy( xAccount.cPassword, pcPassword, mainINPUT_SIZE - 1U );

        ( void ) prvWriteAccount( &xAccount );
    }
}
/*-----------------------------------------------------------*/

/*************************************************************************************************************
 * MEM functions
**************************************************************************************************************/
static HAL_StatusTypeDef prvWriteAccount( const Account_t *pxAccount )
{
HAL_StatusTypeDef xStatus = HAL_OK;
Account_t xEncrypted = *pxAccount;
uint32_t ulWords[ mainWORDS_PER_ACCOUNT ] = { 0U };
uint32_t ulRandom = 0U;
uint32_t ulAddress;
uint32_t ulIndex;

    // encrypt a copy, with a new random IV
    for( ulIndex = 0U; ( ulIndex < ( AES_BLOCKLEN / mainBYTES_PER_WORD ) ) && ( xStatus == HAL_OK ); ulIndex++ )
    {
        xStatus = HAL_RNG_GenerateRandomNumber( &hrng, &ulRandom );
        memcpy( &xEncrypted.ucIv[ ulIndex * mainBYTES_PER_WORD ], &ulRandom, mainBYTES_PER_WORD );
    }

    if( ( xStatus == HAL_OK ) && ( ulMainAccountCount == 0U ) )
    {
        xStatus = xMainEraseFlash();
    }

    if( xStatus == HAL_OK )
    {
        prvCryptAccount( &xEncrypted );
        memcpy( ulWords, &xEncrypted, sizeof( xEncrypted ) );
        ulAddress = mainFLASH_ADDRESS + ( ulMainAccountCount * sizeof( Account_t ) );

        xStatus = HAL_FLASH_Unlock();

        for( ulIndex = 0U; ( ulIndex < mainWORDS_PER_ACCOUNT ) && ( xStatus == HAL_OK ); ulIndex++ )   // 112 / 4 = 28 words
        {
            xStatus = HAL_FLASH_Program( FLASH_TYPEPROGRAM_WORD, ulAddress + ( ulIndex * mainBYTES_PER_WORD ), ulWords[ ulIndex ] );
        }

        ( void ) HAL_FLASH_Lock();

        if( xStatus == HAL_OK )
        {
            ulMainAccountCount++;
        }
    }

    return xStatus;
}
/*-----------------------------------------------------------*/

static const Account_t *prvGetStoredAccount( uint32_t ulIndex )
{
    return ( const Account_t * ) ( mainFLASH_ADDRESS + ( ulIndex * sizeof( Account_t ) ) );   // look at the flash as a Data
}
/*-----------------------------------------------------------*/

static Account_t prvReadAccount( uint32_t ulIndex )
{
Account_t xAccount = *prvGetStoredAccount( ulIndex );   // copy all 96 bytes to RAM

    prvCryptAccount( &xAccount );

    return xAccount;
}
/*-----------------------------------------------------------*/

HAL_StatusTypeDef xMainEraseFlash( void )
{
FLASH_EraseInitTypeDef xEraseInit = { 0 };
uint32_t ulSectorError = 0U;
HAL_StatusTypeDef xStatus;

    xEraseInit.TypeErase = FLASH_TYPEERASE_SECTORS;
    xEraseInit.Sector = mainFLASH_SECTOR;
    xEraseInit.NbSectors = 1U;
    xEraseInit.VoltageRange = mainFLASH_VOLTAGE;

    xStatus = HAL_FLASH_Unlock();

    if( xStatus == HAL_OK )
    {
        __HAL_FLASH_CLEAR_FLAG( FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |
                                FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_ERSERR );
        xStatus = HAL_FLASHEx_Erase( &xEraseInit, &ulSectorError );
        ( void ) HAL_FLASH_Lock();
    }

    if( xStatus == HAL_OK )
    {
        ulMainAccountCount = 0U;
    }

    return xStatus;
}
/*-----------------------------------------------------------*/

static uint32_t prvCountAccounts( void )
{
uint32_t ulCount = 0U;

    //tellen hoeveel accounts er in mem zitten
    while( ( ulCount < mainMAX_ACCOUNTS ) &&   // 2730 fit in 256K
           ( ( uint8_t ) prvGetStoredAccount( ulCount )->cSite[ 0 ] != mainERASED_BYTE ) &&   // 0xFF = leeg, geen data
           ( prvGetStoredAccount( ulCount )->cSite[ 0 ] != '\0' ) )
    {
        ulCount++;
    }

    return ulCount;
}
/*-----------------------------------------------------------*/

const char *pcMainGetAccountName( uint32_t ulIndex )
{
const char *pcName = NULL;   // no account here

    if( ulIndex < ulMainAccountCount )
    {
        pcName = prvGetStoredAccount( ulIndex )->cSite;
    }

    return pcName;
}
/*-----------------------------------------------------------*/



/*************************************************************************************************************
 * test en verification
**************************************************************************************************************/
static void prvTypeAllAccounts( void )
{
uint32_t ulIndex;
Account_t xAccount;

    for( ulIndex = 0U; ulIndex < ulMainAccountCount; ulIndex++ )
    {
        xAccount = prvReadAccount( ulIndex );

        prvTypeString( xAccount.cSite );
        prvPressKey( mainHID_NO_MODIFIER, mainHID_KEY_TAB );
        vMainTypeAccount( ulIndex );
    }

    memset( &xAccount, 0, sizeof( xAccount ) );
}

static void prvTestAccs(uint32_t ulMainAccountCount) //voegt 3 accounts aan voor om testing simpeler te maken
{
	if(ulMainAccountCount == 0)
	{
        vMainSaveAccount( "github.com", "test.user@example.com", "Azerty123!" );
        vMainSaveAccount( "google.com", "jan.peeters@example.com", "qwm-AZQWM_456?" );
        vMainSaveAccount( "canvas.example.be", "student01", "P@ss#{[|]}789" );
	}
	else return;
	return;
}

/*-----------------------------------------------------------*/
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
