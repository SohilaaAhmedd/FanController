/*
 * DC_Motor.h
 *
 *  Created on: Oct 13, 2023
 *      Author: eng
 */

#ifndef DC_MOTOR_H_
#define DC_MOTOR_H_

#include"std_types.h"


/*Definitions*/
#define DC_MOTOR_PORT    PORTB_ID
#define DC_MOTOR_IN_1    PIN0_ID
#define DC_MOTOR_IN_2    PIN1_ID


/*
 This enum is used to choose the motor state
 */
typedef enum
{
	OFF,CW,A_CW
}DcMotor_State;



/*
 *Initialize the motor:
 *1. Setup the motor pins directions by use the GPIO driver.
 *2. stop the motor at first
 */
void DcMotor_init(void);

/*
 *1. set up the motor state
 *2. set up the motor speed using PWM from Timer0
 */
void DcMotor_rotate(DcMotor_State state,uint8 speed);


#endif /* DC_MOTOR_H_ */
