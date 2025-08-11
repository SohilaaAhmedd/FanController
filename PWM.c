/*
 * PWM.c
 *
 *  Created on: Oct 13, 2023
 *      Author: Sohaila Ahmed
 */

#include<avr/io.h>
#include"PWM.h"
#include"gpio.h"




/*
 * Initialize Timer0:
 * * Generate a PWM signal with frequency 500Hz
 * Timer0 will be used with pre-scaler F_CPU/8
 * Duty Cycle can be changed by updating the value
 * in The Compare Register
 */
void PWM_Timer0_Start(uint8 duty_cycle)
{
	TCNT0 = 0;
	OCR0 = (((float)duty_cycle / 100.0))*255.0;
	TCCR0 = (1<<WGM00) | (1<<WGM01) | (1<<COM01) | (1<<CS01);
	GPIO_setupPinDirection(PORTB_ID,PIN3_ID,PIN_OUTPUT);
}

