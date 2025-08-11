/*
 * ADc.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Sohaila Ahmed
 */

#include <avr/io.h>
#include "common_macros.h"
#include "ADC.h"



void ADC_init(const ADC_ConfigType *ConfigType_Ptr)
{
	ADCSRA |= (1<<ADEN);  /*ADEN  = 1 Enable ADC*/
	ADCSRA = (ADCSRA & 0XF8) | (ConfigType_Ptr -> prescalar); /*setting the prescalar*/
	ADMUX = (ADMUX & 0X3F) | ((ConfigType_Ptr -> ref_volt) << 6); /*setting the reference voltage*/
}


uint16 ADC_readChannel(uint8 analog_data)
{
	ADMUX = (ADMUX & 0XE0) | (analog_data & 0x07);

	/* Input channel number must be from 0 --> 7 *
	 *Clear first 5 bits in the ADMUX (channel number MUX4:0 bits) before set the required channel
	 *Choose the correct channel by setting the channel number in MUX4:0 bits
	 */
	SET_BIT(ADCSRA,ADSC); /* Start conversion write '1' to ADSC */
	while(BIT_IS_CLEAR(ADCSRA,ADIF)); /* Wait for conversion to complete, ADIF becomes '1' */
	SET_BIT(ADCSRA,ADIF); /* Clear ADIF by write '1' to it :) */
	return ADC; /* Read the digital value from the data register */
}

