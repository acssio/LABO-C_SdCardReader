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
#include "dma.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LCD_BMP.h"
#include "LCD_Driver.h"
#include "LCD_GUI.h"
#include "stm32f7xx_hal.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

int __io_putchar(int ch)
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

extern char f0[];
extern char f1[];
extern char f2[];
extern char f3[];
extern char f4[];
extern char f5[];
extern char f6[];
extern char f7[];

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


// Callback for SPI DMA transfer complete
volatile uint8_t DMA_Finished = 1;

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
  
  DMA_Finished = 1;
}

    #pragma pack(1) 
    struct Color_Byte{
      uint8_t blue;
      uint8_t green;
      uint8_t red;
      uint8_t ua;
    };
    #pragma pack() 



uint32_t DrawBmp(BMP_STRUCT *bmpHeader, uint32_t posX, uint32_t posY,
                 uint16_t *displayBuffer) {


  uint8_t *bmp_data;
  bmp_data = ((uint8_t *)bmpHeader) + bmpHeader->bfOffBits;

  if (((0 + bmpHeader->biWidth) > LCD_WIDTH) || ((0 + bmpHeader->biHeight) > LCD_HEIGHT))
  {
    return 1;
  }

  if (bmpHeader->biCompression == 0)
  {
    for (uint32_t y = posY; y < posY + bmpHeader->biHeight; y++) {
      if (y >= LCD_HEIGHT) {
        break;
      }

      for (uint32_t x = posX; x < posX + bmpHeader->biWidth; x++) {
        if (x < LCD_WIDTH) {
          displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_data[2], bmp_data[1], bmp_data[0]);
        }
        bmp_data += 3;
      } 
      bmp_data += ((4 - ((bmpHeader->biWidth * 3) %4))%4);
    }
  } else
  {
    struct Color_Byte *bmp_color;
    bmp_color = (struct Color_Byte *)((uint8_t*)(bmpHeader) + 54);

    uint32_t x = posX;
    uint32_t y = posY;

    while (x < bmpHeader->biWidth && y < bmpHeader->biHeight)
    {
      if (bmp_data[0] > 0) {
        for (uint16_t i = 0; i < bmp_data[0]; i ++)
        {
          displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_color[bmp_data[1]].red, bmp_color[bmp_data[1]].green, bmp_color[bmp_data[1]].blue);
          x++;
          if (x >= bmpHeader->biWidth)
          {
            x = posX;
            y++;
          }
        }

        bmp_data += 2;
      //LCD_DrawBuffer(displayBuffer, U2D_L2R);

      } else if (bmp_data[1] > 2){
        for (uint16_t i = 0; i < bmp_data[1]; i ++)
        {
          displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_color[bmp_data[i+2]].red, bmp_color[bmp_data[i+2]].green, bmp_color[bmp_data[i+2]].blue);
          x++;
          if (x >= bmpHeader->biWidth)
          {
            x = posX;
            y++;
          }

        }
        if (bmp_data[1] % 2 == 0)
        {
          bmp_data += (2 + bmp_data[1]);
        } else
        {
          bmp_data += (3 + bmp_data[1]);
        }
      //LCD_DrawBuffer(displayBuffer, U2D_L2R);

      } else if (bmp_data[1] == 0){
        if (x != 0)
        {
          while (x < bmpHeader->biWidth)
          {
            displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_color[0].red, bmp_color[0].green, bmp_color[0].blue);
            x++;
          }
          y++;
          x = posX;
        }

        bmp_data += 2;
      //LCD_DrawBuffer(displayBuffer, U2D_L2R);

      } else if (bmp_data[1] == 1){
        while (x < bmpHeader->biWidth && y < bmpHeader->biHeight)
        {
          displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_color[0].red, bmp_color[0].green, bmp_color[0].blue);
          x++;
          if (x >= bmpHeader->biWidth)
          {
            x = posX;
            y++;
          }
        }
      //LCD_DrawBuffer(displayBuffer, U2D_L2R);
      
      } else if (bmp_data[1] == 2){

        uint16_t nbPixel = bmp_data[2] + (bmp_data[3] * bmpHeader->biWidth) ;

        for (uint16_t i = 0; i < nbPixel; i++)
        {
          displayBuffer[(y * LCD_WIDTH) + x] = RGB2COLOR(bmp_color[0].red, bmp_color[0].green, bmp_color[0].blue);
          x++;
          if (x >= bmpHeader->biWidth)
          {
            x = posX;
            y++;
          }
        }

        bmp_data += 4;
      //LCD_DrawBuffer(displayBuffer, U2D_L2R);

      }
    }
  }

  return 0;
}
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
  MX_DMA_Init();
  MX_SPI2_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  LCD_Init(D2U_R2L);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  SCB_EnableICache();
  SCB_EnableDCache();

  setvbuf(stdout, NULL, _IONBF, 0);
  printf("Hello World !\r\n");

  //uint16_t buffer[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer0[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer1[LCD_HEIGHT][LCD_WIDTH];
  /*uint16_t buffer2[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer3[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer4[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer5[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer6[LCD_HEIGHT][LCD_WIDTH];
  uint16_t buffer7[LCD_HEIGHT][LCD_WIDTH];//*/

  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer0[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer1[0][0]);
  /*LCD_Clear(RGB2COLOR(0, 0, 0), &buffer2[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer3[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer4[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer5[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer6[0][0]);
  LCD_Clear(RGB2COLOR(0, 0, 0), &buffer7[0][0]);//*/

  LCD_DrawBuffer(&buffer0[0][0], U2D_L2R);

  /*awBmp((BMP_STRUCT *)f2, 0, 0, &buffer2[0][0]);
  DrawBmp((BMP_STRUCT *)f3, 0, 0, &buffer3[0][0]);
  DrawBmp((BMP_STRUCT *)f4, 0, 0, &buffer4[0][0]);
  DrawBmp((BMP_STRUCT *)f5, 0, 0, &buffer5[0][0]);
  DrawBmp((BMP_STRUCT *)f6, 0, 0, &buffer6[0][0]);
  DrawBmp((BMP_STRUCT *)f7, 0, 0, &buffer7[0][0]);//*/


  while (1) {
    

      uint32_t time = HAL_GetTick();
      

      DrawBmp((BMP_STRUCT *)f0, 0, 0, &buffer0[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

		  HAL_GPIO_WritePin(nCS_LCD_GPIO_Port,nCS_LCD_Pin,GPIO_PIN_RESET);

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer0[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f1, 0, 0, &buffer1[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;
      
      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer1[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f2, 0, 0, &buffer0[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer0[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f3, 0, 0, &buffer1[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

      
      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer1[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f4, 0, 0, &buffer0[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer0[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f5, 0, 0, &buffer1[0][0]);

      while (DMA_Finished == 0){}  
      DMA_Finished = 0;

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer1[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f6, 0, 0, &buffer0[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer0[0], LCD_HEIGHT * LCD_WIDTH * 2);
      DrawBmp((BMP_STRUCT *)f7, 0, 0, &buffer1[0][0]);

      while (DMA_Finished == 0){}
      DMA_Finished = 0;

      HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *) buffer1[0], LCD_HEIGHT * LCD_WIDTH * 2);

      /*LCD_DrawBuffer(&buffer0[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer1[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer2[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer3[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer4[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer5[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer6[0][0], U2D_L2R);
      LCD_DrawBuffer(&buffer7[0][0], U2D_L2R);
      //*/


      uint32_t fps = 8000 / (HAL_GetTick() - time);
      printf("FPS : %d\r\n", fps);
      //HAL_Delay(200);


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 64;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
  while (1) {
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
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
     line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
