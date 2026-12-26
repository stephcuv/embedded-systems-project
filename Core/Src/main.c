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
#include "usbd_hid_keyboard.h"
#include "keyboard_lut.h"
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define FLASH_BASE_ADRESS 0x080C0000
#define FLASH_INPUT_SIZE 32U
#define FLASH_SECTOR_ID   FLASH_SECTOR_7
#define FLASH_VOLTAGE_RNG FLASH_VOLTAGE_RANGE_3

//hier geplaatst ipv PTD doordat gebruik maakt van FLASH_INPUT_SIZE
typedef struct {
	  char email[FLASH_INPUT_SIZE];
	  char username[FLASH_INPUT_SIZE];
	  char password[FLASH_INPUT_SIZE];

}Data;

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
extern USBD_HandleTypeDef hUsbDeviceFS;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
HAL_StatusTypeDef writeToFlash_safeUser(Data *completeDataSet,uint32_t *ofset, uint8_t sector_written);
Data readFlash_searchUser(uint32_t index);
uint32_t accAmount(void);


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */
  //runned maar 1 keer (void setup)
  uint8_t report[8] = {0};
  GPIO_PinState previous = GPIO_PIN_RESET;
//zie embedded project file.txt

uint32_t accCount =  accAmount();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */



	GPIO_PinState now = HAL_GPIO_ReadPin(usr_button_GPIO_Port, usr_button_Pin);
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, now);
    Data currentData;

    if (now == GPIO_PIN_SET && previous == GPIO_PIN_RESET)
    {
      Data test = { "test@mail.com", "user", "pass123" };
      writeToFlash_safeUser(&test, &accCount, accCount > 0);


      report[0] = LUT[accCount].modifier;
      report[2] = LUT[accCount].keycode;


      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // press
      HAL_Delay(20);
      report[0] = 0;
      report[2] = 0;
      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // release

      for(uint32_t i = 0; i < accCount; i++)
      {
    	  Data tempAcc = readFlash_searchUser(i);
    	  for(uint32_t y = 0; y < 32; y++)
    	  {
    	      report[0] = LUT[tempAcc.email[y]].modifier;
    	      report[2] = LUT[tempAcc.email[y]].keycode;


    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // press
    	      HAL_Delay(20);
    	      report[0] = 0;
    	      report[2] = 0;
    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // release
    	  }
    	  for(uint32_t y = 0; y < 32; y++)
    	  {
    	      report[0] = LUT[tempAcc.username[y]].modifier;
    	      report[2] = LUT[tempAcc.username[y]].keycode;

    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // press
    	      HAL_Delay(20);
    	      report[0] = 0;
    	      report[2] = 0;
    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // release
    	  }
    	  for(uint32_t y = 0; y < 32; y++)
    	  {
    	      report[0] = LUT[tempAcc.password[y]].modifier;
    	      report[2] = LUT[tempAcc.password[y]].keycode;

    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // press
    	      HAL_Delay(20);
    	      report[0] = 0;
    	      report[2] = 0;
    	      USBD_HID_KBD_SendReport(&hUsbDeviceFS, report, 8);   // release
    	  }
      }
    }

    accCount = accAmount();
    previous = now;
    HAL_Delay(20);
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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : usr_button_Pin */
  GPIO_InitStruct.Pin = usr_button_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(usr_button_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

HAL_StatusTypeDef writeToFlash_safeUser(Data *completeDataSet,uint32_t *ofset, uint8_t sector_written)
{
	  HAL_StatusTypeDef flashStatus = HAL_OK;
	  uint32_t cAdress = FLASH_BASE_ADRESS + (*ofset * (3*FLASH_INPUT_SIZE));

	  flashStatus = HAL_FLASH_Unlock();

    if(!sector_written)
    {
  	  FLASH_EraseInitTypeDef eraseInit = {0};
  	  uint32_t sectorError = 0;

  	  eraseInit.TypeErase    = FLASH_TYPEERASE_SECTORS;
  	  eraseInit.Sector       = FLASH_SECTOR_ID;
  	  eraseInit.NbSectors    = 1;
  	  eraseInit.VoltageRange = FLASH_VOLTAGE_RNG;

  	  flashStatus = HAL_FLASHEx_Erase(&eraseInit,&sectorError);

  	  if(flashStatus != HAL_OK)
  	  {
  		  HAL_FLASH_Lock();
  		  return flashStatus;
  	  }

  	  *ofset = 0;
  	  cAdress = FLASH_BASE_ADRESS;
    }
    //word = 4 bytes
    const uint32_t *words = (const uint32_t *)completeDataSet;

    for (uint32_t i = 0; i < sizeof(Data) / 4; i++)      // 96 / 4 = 24 words
    {
        flashStatus = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, //vaste waarde van een word
                                        cAdress + (i * 4),   // 1 word verder (4bytes)
                                        words[i]);           // val van words i
        if (flashStatus != HAL_OK)
        {
            break;
        }
    }
    if(flashStatus == HAL_OK) (*ofset)++;

    HAL_FLASH_Lock();
    return flashStatus;
}




Data readFlash_searchUser(uint32_t index)
{
    Data cReadUser = {0};
    uint32_t cAdress = FLASH_BASE_ADRESS + (index * sizeof(Data));

    const Data *stored = (const Data *)cAdress;   // look at the flash as a Data

    if ((uint8_t)stored->email[0] != 0xFF)        // 0xFF = leeg, geen data
    {
        cReadUser = *stored;                      // copy all 96 bytes to RAM
    }

    return cReadUser;
}



uint32_t accAmount(void)
{
	  //tellen hoeveel accounts er in mem zitten
	  uint32_t count = 0;
	  while (count < 2730 && readFlash_searchUser(count).email[0] != '\0')   // 2730 fit in 256K
	  {
	      count++;
	  }
	  return count;
}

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
