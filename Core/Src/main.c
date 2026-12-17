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
#include "fatfs.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LCD_Driver.h"
#include "LCD_GUI.h"
#include "LCD_BMP.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

SD_HandleTypeDef hsd1;
DMA_HandleTypeDef hdma_sdmmc1_rx;
DMA_HandleTypeDef hdma_sdmmc1_tx;

SPI_HandleTypeDef hspi2;
DMA_HandleTypeDef hdma_spi2_tx;

/* USER CODE BEGIN PV */
uint16_t buffer[LCD_HEIGHT*LCD_WIDTH];
uint16_t buffer2[LCD_HEIGHT*LCD_WIDTH];
uint8_t testDMA[] = "testing dma"; 
BMP_STRUCT bmp_struct; 
extern char plane[]; 
extern char logo[]; 
extern char angryRle[];
extern char f0[]; 
extern char f1[]; 
extern char f2[]; 
extern char f3[]; 
extern char f4[]; 
extern char f5[]; 
extern char f6[];
extern char f7[]; 

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI2_Init(void);
static void MX_SDMMC1_SD_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint32_t DrawBmp(BMP_STRUCT * bmpHeader, uint32_t posX, uint32_t posY, uint16_t * displayBuffer)
{
	uint32_t width = bmpHeader->biWidth ;
	uint32_t height = bmpHeader->biHeight; 	
	
	LCD_Init(SCAN_DIR_DFT); 
	
	//variables for image read 
	uint8_t *pixel = 0; 								
	pixel = (uint8_t *) bmpHeader;	 					//pointer to bmpheader struct
	pixel = pixel+bmpHeader->bfOffBits; 			//offset to where the bit pixel starts 
	uint32_t rowsize = ((width * 3 + 3)/4)*4; //calculate num bytes per row 
	
	if (bmpHeader->bfType != 0x4D42)					//check if bitmap type
	{
		return -1; 
		//error 
	}
	else if (height>LCD_HEIGHT || width>LCD_WIDTH)	//check bitmap size 
	{
		return -1; 
		//code error 
	}
		else if (bmpHeader->biCompression != 0 )	
	{
		return -1; 
	}
	else{
		for (int y = 0; y<height; y++)							//fill line 
		{
			//uint8_t *currentRow = pixel + y;				//not including padding
			uint8_t *currentRow = pixel + y*rowsize;	//including padding 
			for (int x = 0; x<width; x++)							//fill colum 
			{
				uint8_t *currentPixel = currentRow + x*3; 
				uint32_t index = (posY + y) * LCD_WIDTH + (posX + x); 
				
				displayBuffer[index] = RGB2COLOR(currentPixel[0],currentPixel[1],currentPixel[2]);  //fill buffer with color translation 
			}
		}
	}
	return 0;
}

uint32_t DrawBmpFast(BMP_STRUCT * bmpHeader,uint16_t posX,uint16_t posY, uint16_t * display)
{
	uint32_t index;
	uint32_t x=0;
	uint32_t y=0;
  uint8_t  * pictPtr;
  uint8_t  padding;
  uint16_t lineLengthInBytes;
  uint16_t color,jumpColor;
	uint8_t * colorTblPtr;
	uint32_t jumpCount;
	uint8_t pixelCount;
	uint8_t endOfImage = 0;
	index = 0;
	/*------------------------------------------------------------------*/
    pictPtr = (uint8_t *)bmpHeader + bmpHeader->bfOffBits;
	/*------------------------------------------------------------------*/
	if(bmpHeader->bfType != 0x4D42) return -1;	/* not a BMP file		*/
	if((bmpHeader->biWidth + posX) > 128) return -1;	/* too width	*/
	if((bmpHeader->biHeight + posY) > 128) return -1;	/* too height	*/
	if(bmpHeader->biBitCount == 24) goto bmp24;	// is 24 bit/pixel		
	if(bmpHeader->biBitCount != 8) return -1;		// not 8 bits color
	if(bmpHeader->biCompression != 1) return -1;	// not RLE_8 mode
	//==============================================================
	//	LCD_SetWindows(posX,posY,posX+bmpHeader->biWidth,posY+bmpHeader->biHeight);
	//bmp_RLE_8:
	colorTblPtr = (uint8_t *)bmpHeader + 54;
	jumpColor = RGB2COLOR(colorTblPtr[2],colorTblPtr[1],colorTblPtr[0]);
	do
	{
		if(pictPtr[0] == 0)
		{
			switch(pictPtr[1])
			{
				//------------------------------------------------------------
				case 0:		// next line
          pictPtr += 2;                // increment image pointer
					if(x==0)
					{
						break;
					}
					
					
					for(uint32_t i = 0; i < bmpHeader->biWidth - x; i++) {
						display[index] = jumpColor;
						index++;
					}					
					x = 0;
					y++;
				break;
					//------------------------------------------------------------
        case 1:                       // end of image
					x = 0;
					//y++;
          for(uint32_t i=0;i<(bmpHeader->biHeight - y )*bmpHeader->biWidth;i++) // and others lines
          {
						display[index] = jumpColor;
						index++;
						x++;
						if(x == bmpHeader->biWidth)
						{
							x = 0;
							y++;
						}
          }
          endOfImage = 1;             // set flag
        break;
					//--------------------------------------------------------------
        case 2:                       // jump to (entry 0 for color is used)
          jumpCount = pictPtr[2] + pictPtr[3] * bmpHeader->biWidth;
				
          for(uint32_t i=0;i<jumpCount;i++)
          {
						display[index] = jumpColor;
						index++;
						x++;
						if(x == bmpHeader->biWidth)
						{
							x = 0;
							y++;
						}          
					}
          pictPtr += 4;
        break;
        default:                      // not coded pixels
          pixelCount = pictPtr[1];     // get number of following pixels
          for(uint32_t i=0;i < pixelCount;i++)
          {
						color = RGB2COLOR(colorTblPtr[2 + (pictPtr[2+i]*4)],
							colorTblPtr[1 + (pictPtr[2+i]*4)],colorTblPtr[0 +(pictPtr[2+i]*4)]);
						display[index] = color;
						index++;						
						x++;
						if(x == bmpHeader->biWidth)
						{
							x = 0;
							y++;
						}     
          }
          if(pixelCount < 255)
          {
            pixelCount = (pixelCount+1) & 0xFE; // to upper even (RLE defs)
            pictPtr+=pixelCount+2;       // increment image pointer
          }
          else
          {
              pictPtr += 258;
          }
        break;
      }
    }
    else                              // coded pixels
    {
      pixelCount = pictPtr[0];         // number of same pixels
			color = RGB2COLOR(colorTblPtr[2 + pictPtr[1]*4],
							colorTblPtr[1 + pictPtr[1]*4],colorTblPtr[0 +pictPtr[1]*4]);
      for(uint32_t i=0;i < pixelCount;i++)
      {
						display[index] = color;
						index++;
				x++;
				if(x == bmpHeader->biWidth)
				{
					x = 0;
					y++;
				}    
      }
      pictPtr+=2;                      // increment image pointer
    }					
	}while(endOfImage == 0);

	return 0;
//=======================================================================	
bmp24:
	lineLengthInBytes = ((bmpHeader->biWidth * 3) + 3) & ~0x3;
	padding = lineLengthInBytes - (bmpHeader->biWidth * 3);
	/*------------------------------------------------------------------*/
    for(y=0;y<bmpHeader->biHeight;y++)			/* for height			*/
    {
    	for(x=0;x<bmpHeader->biWidth;x++)		/* for width			*/
    	{
    		color = RGB2COLOR(pictPtr[2],pictPtr[1],pictPtr[0]);
				display[x+128*y] = color;
    		pictPtr += 3;
    	}
    	pictPtr = pictPtr + padding;
    }
    return 0;
}

	// DMA transmit complete callback
	void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI2) {
        // Transmission complete
    }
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
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
		LCD_Init(SCAN_DIR_DFT); 
		LCD_Clear(RGB2COLOR(0,0,0), &buffer[0]);
		
		//DrawBmp((BMP_STRUCT*)angryRle,20,40,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);
		//setvbuf(stdout, NULL, _IONBF, 0); 
		SCB_EnableICache(); // Enable Instruction cache
		SCB_EnableDCache(); // Enable Data cache
		
		//uint32_t start = HAL_GetTick();
		//DrawBmp((BMP_STRUCT*)logo,0,0,&buffer[0]); 
		//LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);
		//uint32_t finish = HAL_GetTick();
		//uint32_t result = finish-start; 
		DrawBmpFast((BMP_STRUCT*)f1,0,0,&buffer2[0]); 
		DrawBmpFast((BMP_STRUCT*)f0,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);		
		
		//HAL_DMA_PollForTransfer(&hdma_spi2_tx, , 1000); //verify if previous transfer done 
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		HAL_SPI_Transmit_DMA(&hspi2,testDMA, 128);
		uint32_t start = HAL_GetTick();
		//drawing loop
		DrawBmpFast((BMP_STRUCT*)f0,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		//get fps
		uint32_t finish = HAL_GetTick();
		uint32_t result = finish-start; 
		
		DrawBmpFast((BMP_STRUCT*)f1,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f2,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f3,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f4,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f5,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f6,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		DrawBmpFast((BMP_STRUCT*)f7,0,0,&buffer[0]); 
		LCD_DrawBuffer(&buffer[0], SCAN_DIR_DFT);	
		
		printf("FPS: %d\r\n", result); 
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
  RCC_OscInitStruct.PLL.PLLN = 50;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockBypass = SDMMC_CLOCK_BYPASS_DISABLE;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_1B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 0;
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream4_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);
  /* DMA2_Stream3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream3_IRQn);
  /* DMA2_Stream6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream6_IRQn);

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
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(DC_LCD_GPIO_Port, DC_LCD_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, nCS_LCD_Pin|JOY_RIGHT_Pin|nRST_LCD_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : DC_LCD_Pin */
  GPIO_InitStruct.Pin = DC_LCD_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DC_LCD_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PB9 JOY_CENTER_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_9|JOY_CENTER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : uSD_Detect_Pin */
  GPIO_InitStruct.Pin = uSD_Detect_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(uSD_Detect_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : JOY_LEFT_Pin */
  GPIO_InitStruct.Pin = JOY_LEFT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(JOY_LEFT_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : nCS_LCD_Pin JOY_RIGHT_Pin nRST_LCD_Pin */
  GPIO_InitStruct.Pin = nCS_LCD_Pin|JOY_RIGHT_Pin|nRST_LCD_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pin : JOY_DOWN_Pin */
  GPIO_InitStruct.Pin = JOY_DOWN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(JOY_DOWN_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
