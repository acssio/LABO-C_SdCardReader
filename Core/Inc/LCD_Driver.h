#ifndef __LCD_DRIVER_H
#define __LCD_DRIVER_H

#include <stdint.h>

#include "fonts.h"

/********************************************************************************/
// Usage of module 1.44 inch LCD-HAT with STM32Cube IDE
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// To use this module with STM32F746-DISCO:
// ========================================
// - SPI2 must be enabled (PI1 and PB15)
//   * 8MHz max, CPOL low, CPHA first edge
//   * Master transmit only, 8 bits, MSB first, Motorola, no NSS
// - Special pins for LCD are named below, and must be set as output
//   * nCS_LCD (PF6)
//	 * nRST_LCD (PF9)
//   * DC_LCD (PB8)
// - Special pins for the 3 buttons are defined below (as input)
//   * KEY1 (PI2) - parallel with button S1
//	 * KEY2 (PI3) - parallel with button S2
//   * KEY3 (PG7) - parallel with button S3 (causion with same ISR7)
//   * JOY_CENTER (PB14)
//   * JOY_A (PB9)
//   * JOY_B (PF7) (causion with same ISR7)
//   * JOY_C (PA0)
//   * JOY_D (PF10)
//--------------------------------------------------------------------------------
// To use this module with STM32U5G9J-DK2:
// ========================================
// - SPI1 must be enabled  (PA5 and PB5) - change default PA7 to PB5
//   * 8MHz max, CPOL low, CPHA first edge
//   * Master transmit only, 8 bits, MSB first, Motorola, no NSS
// - Special pins for LCD are named below, and must be set as output
//   * nCS_LCD (PG1)
//	 * nRST_LCD (PC1)
//   * DC_LCD (PG14)
// - Special pins for the 3 buttons are defined below (as input)
//   * KEY1 (PB15) - parallel with button S1
//	 * KEY2 (PB14) - parallel with button S2
//   * KEY3 (PA8)  - parallel with button S3
//   * JOY_CENTER (PA6)
//   * JOY_A (PG13)
//   * JOY_B (PG0)
//   * JOY_C (PC2)
//   * JOY_D (PC3)
/********************************************************************************/

#define	COLOR				uint16_t		//The variable type of the color (unsigned short)
#define	POINT				uint16_t		//The type of coordinate (unsigned short)
#define	LENGTH				uint16_t		//The type of coordinate (unsigned short)

/********************************************************************************
function:
		Define the full screen height length of the display
********************************************************************************/
#define LCD_1IN44
//#define LCD_1IN8
#if defined(LCD_1IN44)
	#define LCD_WIDTH  128  //LCD width
	#define LCD_HEIGHT  128 //LCD height
	#define LCD_X	2
	#define LCD_Y	1
#elif defined(LCD_1IN8)
	#define LCD_WIDTH  160  //LCD width
	#define LCD_HEIGHT  128 //LCD height
	#define LCD_X	 1
	#define LCD_Y	 2
#endif

#define LCD_X_MAXPIXEL  132  //LCD width maximum memory
#define LCD_Y_MAXPIXEL  162 //LCD height maximum memory


/********************************************************************************
function:
			scanning method
********************************************************************************/
typedef enum{
	L2R_U2D  = 0,	//The display interface is displayed , left to right, up to down
	L2R_D2U  ,
	R2L_U2D  ,
	R2L_D2U  ,

	U2D_L2R  ,
	U2D_R2L  ,
	D2U_L2R  ,
	D2U_R2L  ,
}LCD_SCAN_DIR;
#define SCAN_DIR_DFT  U2D_L2R  //Default scan direction = L2R_U2D

/********************************************************************************
function:
	Defines the total number of rows in the display area
********************************************************************************/

typedef struct{
	LENGTH LCD_Dis_Column;	//COLUMN
	LENGTH LCD_Dis_Page;	//PAGE
	LCD_SCAN_DIR LCD_Scan_Dir;
	POINT LCD_X_Adjust;		//LCD x actual display position calibration
	POINT LCD_Y_Adjust;		//LCD y actual display position calibration
}LCD_DIS;

/********************************************************************************
function:
			Macro definition variable name
********************************************************************************/
uint16_t RGB2COLOR(uint8_t r, uint8_t g, uint8_t b);
uint32_t LCD_DrawBuffer(uint16_t * display, LCD_SCAN_DIR Scan_dir);
void LCD_Init( LCD_SCAN_DIR Lcd_ScanDir );
void LCD_SetGramScanWay(LCD_SCAN_DIR Scan_dir);

//LCD set cursor + windows + color
void LCD_SetWindows( POINT Xstart, POINT Ystart, POINT Xend, POINT Yend );
void LCD_SetCursor ( POINT Xpoint, POINT Ypoint );
void LCD_SetColor( COLOR Color ,POINT Xpoint, POINT Ypoint);
void LCD_SetPointlColor ( POINT Xpoint, POINT Ypoint, COLOR Color,uint16_t * buffer);
void LCD_SetArealColor ( POINT Xstart, POINT Ystart, POINT Xend, POINT Yend,COLOR  Color, uint16_t * buffer);
void LCD_Clear(COLOR  Color, uint16_t * buffer);
void LCD_WriteData_NLen16Bit(uint16_t Data,uint32_t DataLen);
#endif
