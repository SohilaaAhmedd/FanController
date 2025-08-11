/*
 * FanController.c
 *
 *  Created on: Oct 13, 2023
 *      Author: Sohaila Ahmed
 */


#include <util/delay.h>
#include"ADC.h"
#include"lm35_sensor.h"
#include"std_types.h"
#include"LCD.h"
#include"DC_Motor.h"



/*
 * This function is used to set the motor state and speed using the input temperature
 */
void MOTOR_settings(uint8 temperature)
{
	if(temperature >= 120)
	{
		DcMotor_rotate(CW,100);
	}
	else if(temperature >= 90)
	{
		DcMotor_rotate(CW,75);
	}
	else if(temperature >= 60)
	{
		DcMotor_rotate(CW,50);
	}
	else if(temperature >= 30)
	{
		DcMotor_rotate(CW,25);
	}
	else
	{
		DcMotor_rotate(OFF,0);
	}
}



int main()
{
	ADC_ConfigType ADC_Coinfigurations = {INTERNAL_AREF , F_CPU8};/*set the ADC configurations*/
	uint16 temp;
	LCD_init(); /*Initiate the LCD*/
	ADC_init(&ADC_Coinfigurations); /*Initiate the ADC using dynamic configurations*/
	DcMotor_init(); /*Initiate the motor*/

	LCD_moveCursor(1,3); /*move the cursor to the second line*/
	LCD_displayString("TEMP =     C");


	while(1)
	{
		temp = LM35_getTemperature(); /*receive the sensor value in temp variable*/
		MOTOR_settings(temp); /*set the motor*/

		LCD_moveCursor(0,3); /*move the cursor to the first line*/


		/*
		 * for temp less than 30:the motor is OFF
		 * for temp greater than or equal 30:the motor is ON
		 */
		if(temp >= 30)
		{
			LCD_displayString("FAN is ON ");
		}
		else
		{
			LCD_displayString("FAN is OFF");
		}



		LCD_moveCursor(1,10);/*move the cursor to the second line*/


		/*show the temp on the LCD*/
		if(temp >= 100)
		{
			LCD_integerToString(temp);
		}
		else
		{
			LCD_integerToString(temp);
			LCD_displayCharacter(' ');
		}

	}
}
