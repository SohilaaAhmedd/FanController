/*
 * DC_Motor.c
 *
 *  Created on: Oct 13, 2023
 *      Author: Sohaila Ahmed
 */

#include"DC_Motor.h"
#include"common_macros.h"
#include"gpio.h"
#include"PWM.h"

void DcMotor_init(void)
{
	/*make the two pins output*/
	GPIO_setupPinDirection(DC_MOTOR_PORT,DC_MOTOR_IN_1,PIN_OUTPUT);
	GPIO_setupPinDirection(DC_MOTOR_PORT,DC_MOTOR_IN_2,PIN_OUTPUT);
	/*stop the motor at fisrt*/
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_1,LOGIC_LOW);
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_2,LOGIC_LOW);
}


void DcMotor_rotate(DcMotor_State state,uint8 speed)
{
	/*state*/
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_1,GET_BIT(state,0));
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_2,GET_BIT(state,1));
	/*speed*/
	PWM_Timer0_Start(speed);
}
