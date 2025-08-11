#include "LCD.h"
#include <avr/delay.h>
#include <stdlib.h>
#include "gpio.h"
#include "common_macros.h"


void LCD_sendCommand(uint8 command)
{
	GPIO_writePin(LCD_RS_PORT_ID,LCD_RS_PIN_ID,LOGIC_LOW); /* Instruction Mode RS=0 */
	_delay_ms(1); /* delay for processing Tas = 50ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_HIGH); /* Enable LCD E=1 */
	_delay_ms(1); /* delay for processing Tpw - Tdws = 190ns */

#if (LCD_BITS_MODE == 4)
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN4_ID,GET_BIT(command,4));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN5_ID,GET_BIT(command,5));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN6_ID,GET_BIT(command,6));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN7_ID,GET_BIT(command,7));

	_delay_ms(1); /* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_HIGH); /* Enable LCD E=1 */
	_delay_ms(1); /* delay for processing Tpw - Tdws = 190ns */

	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN4_ID,GET_BIT(command,0));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN5_ID,GET_BIT(command,1));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN6_ID,GET_BIT(command,2));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN7_ID,GET_BIT(command,3));

	_delay_ms(1); /* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */

#elif (LCD_BITS_MODE == 8)
	GPIO_writePort(LCD_DISPLAY_PORT_ID,command); /* out the required command to the data bus D0 --> D7 */
	_delay_ms(1); /* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */
#endif
}




void LCD_displayCharacter(uint8 character)
{
	GPIO_writePin(LCD_RS_PORT_ID,LCD_RS_PIN_ID,LOGIC_HIGH); /* Data Mode RS=1 */
	_delay_ms(1); /* delay for processing Tas = 50ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_HIGH); /* Enable LCD E=1 */
	_delay_ms(1); /* delay for processing Tpw - Tdws = 190ns */

#if (LCD_BITS_MODE == 4)
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN4_ID,GET_BIT(character,4));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN5_ID,GET_BIT(character,5));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN6_ID,GET_BIT(character,6));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN7_ID,GET_BIT(character,7));

	_delay_ms(1);/* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_HIGH); /* Enable LCD E=1 */
	_delay_ms(1); /* delay for processing Tpw - Tdws = 190ns */


	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN4_ID,GET_BIT(character,0));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN5_ID,GET_BIT(character,1));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN6_ID,GET_BIT(character,2));
	GPIO_writePin(LCD_DISPLAY_PORT_ID ,LCD_PIN7_ID,GET_BIT(character,3));

	_delay_ms(1); /* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */

#elif (LCD_BITS_MODE == 8)
	GPIO_writePort(LCD_DISPLAY_PORT_ID,character); /* out the required command to the data bus D0 --> D7 */
	_delay_ms(1); /* delay for processing Tdsw = 100ns */
	GPIO_writePin(LCD_E_PORT_ID,LCD_E_PIN_ID,LOGIC_LOW); /* Disable LCD E=0 */
	_delay_ms(1); /* delay for processing Th = 13ns */
#endif
}




void LCD_init(void)
{
	/* Configure the direction for RS and E pins as output pins */
	GPIO_setupPinDirection(LCD_RS_PORT_ID,LCD_RS_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_E_PORT_ID,LCD_E_PIN_ID,PIN_OUTPUT);

	_delay_ms(20); /* LCD Power ON delay always > 15ms */
#if (LCD_BITS_MODE == 4)
	/* Configure 4 pins in the data port as output pins */
	GPIO_setupPinDirection(LCD_DISPLAY_PORT_ID,LCD_PIN4_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DISPLAY_PORT_ID,LCD_PIN5_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DISPLAY_PORT_ID,LCD_PIN6_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(LCD_DISPLAY_PORT_ID,LCD_PIN7_ID,PIN_OUTPUT);

	/* Send for 4 bit initialization of LCD  */
	LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE_INIT1);
	LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE_INIT2);

	/* use 2-lines LCD + 4-bits Data Mode + 5*7 dot display Mode */
	LCD_sendCommand(LCD_TWO_LINES_FOUR_BITS_MODE);

#elif (LCD_BITS_MODE == 8)
	/* Configure the data port as output port */
	GPIO_setupPortDirection(PORTC_ID,PORT_OUTPUT);

	/* use 2-lines LCD + 8-bits Data Mode + 5*7 dot display Mode */
	LCD_sendCommand(LCD_TWO_LINES_EIGHT_BITS_MODE);
#endif
	LCD_sendCommand(LCD_CURSOR_OFF); /* cursor off */
	LCD_sendCommand(LCD_CLEAR_COMMAND); /* clear LCD at the beginning */
}




void LCD_displayString(uint8 *str){
	int i=0;
	for(i=0;str[i]!='\0';i++){
		LCD_displayCharacter(str[i]);
	}
}




void LCD_moveCursor(uint8 row,uint8 col)
{
	uint8 lcd_mremory_address;
	/* Calculate the required address in the LCD DDRAM */
	switch(row)
	{
	case 0:
		lcd_mremory_address = col;
		break;
	case 1:
		lcd_mremory_address = col + 0X40;
		break;
	case 2:
		lcd_mremory_address = col + 0X10;
		break;
	case 3:
		lcd_mremory_address = col + 0X50;
		break;
	}
	/* Move the LCD cursor to this specific address */
	LCD_sendCommand(lcd_mremory_address | LCD_SET_CURSOR_LOCATION);
}




void LCD_displayStringRowColumn(uint8 row,uint8 col,uint8 *str)
{
	LCD_moveCursor(row,col); /* go to to the required LCD position */
	LCD_displayString(str); /* display the string */
}




void LCD_integerToString(uint32 data)
{
	uint8 buff[16]; /* String to hold the ascii result */
	itoa(data,buff,10); /* Use itoa C function to convert the data to its corresponding ASCII value, 10 for decimal */
	LCD_displayString(buff); /* Display the string */
}




void LCD_clearScreen(void)
{
	LCD_sendCommand(LCD_CLEAR_COMMAND); /* Send clear display command */
}
