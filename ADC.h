/*
 * ADC.h
 *
 *  Created on: Oct 6, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"



/*
 This enum is used to choose the reference voltage
 */
typedef enum
{
	AREF,AVCC,REVERSED,INTERNAL_AREF
}ADC_ReferenceVoltage;


/*
 This enum is used to choose the prescalar value
 */
typedef enum
{
	F_CPU2=1,F_CPU4,F_CPU8,F_CPU16,F_CPU32,F_CPU64,F_CPU128
}ADC_prescalar;


/*
 This struct is used to configure the ADC
 */
typedef struct
{
	ADC_ReferenceVoltage ref_volt;
	ADC_prescalar prescalar;
}ADC_ConfigType;


/*Definitions*/
#define ADC_REF_VOLT_VALUE   2.56
#define ADC_MAXIMUM_VALUE    1023



/*
 * Function responsible for initialize the ADC driver.
 */
void ADC_init(const ADC_ConfigType *ConfigType_Ptr);

/*
 * Function responsible for read analog data from a certain ADC channel
 * and convert it to digital using the ADC driver.
 */
uint16 ADC_readChannel(uint8 analog_data);


#endif /* ADC_H_ */
