/*
 * LCD.h
 *
 *  Created on: Sep 30, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef LCD_H_
#define LCD_H_

#include "std_types.h"

/* LCD Data bits mode configuration, its value should be 4 or 8*/
#define LCD_BITS_MODE 8


#if((LCD_BITS_MODE != 4) && (LCD_BITS_MODE != 8))
#error "Number of Data bits should be equal to 4 or 8"
#endif



/* LCD HW Ports and Pins IDs */
#define LCD_RS_PORT_ID  PORTD_ID
#define LCD_RS_PIN_ID  PIN0_ID

#define LCD_E_PORT_ID  PORTD_ID
#define LCD_E_PIN_ID  PIN2_ID

#define LCD_DISPLAY_PORT_ID  PORTC_ID



#if (LCD_BITS_MODE == 4)
#define LCD_PIN4_ID  PIN3_ID
#define LCD_PIN5_ID  PIN4_ID
#define LCD_PIN6_ID  PIN5_ID
#define LCD_PIN7_ID  PIN6_ID
#endif




/* LCD Commands */
#define LCD_CLEAR_COMMAND  0x01
#define LCD_GO_TO_HOME  0x02
#define LCD_TWO_LINES_EIGHT_BITS_MODE  0x38
#define LCD_TWO_LINES_FOUR_BITS_MODE  0x28
#define LCD_TWO_LINES_FOUR_BITS_MODE_INIT1  0x33
#define LCD_TWO_LINES_FOUR_BITS_MODE_INIT2  0x32
#define LCD_CURSOR_OFF  0x0C
#define LCD_CURSOR_ON   0x0E
#define LCD_SET_CURSOR_LOCATION  0x80



/*
 * Initialize the LCD:
 * 1. Setup the LCD pins directions by use the GPIO driver.
 * 2. Setup the LCD Data Mode 4-bits or 8-bits.
 */
void LCD_init(void);

/*
 * Send the required command to the screen
 */
void LCD_sendCommand(uint8 command);

/*
 * Display the required character on the screen
 */
void LCD_displayCharacter(uint8 character);

/*
 * Display the required string on the screen
 */
void LCD_displayString(uint8 *str);

/*
 * Move the cursor to a specified row and column index on the screen
 */
void LCD_moveCursor(uint8 row,uint8 col);

/*
 * Display the required string in a specified row and column index on the screen
 */
void LCD_displayStringRowColumn(uint8 row,uint8 col,uint8 *str);

/*
 * Display the required decimal value on the screen
 */
void LCD_integerToString(uint32 data);

/*

 * Send the clear screen command
 */
void LCD_clearScreen(void);


#endif /* LCD_H_ */
