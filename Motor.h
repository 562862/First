#ifndef __MOTOR_H
#define __MOTOR_H

#include "bsp_system.h"
typedef enum {
    MOTOR_STOP=0,
    MOTOR_FORWARD,
    MOTOR_BACKWARD
}Motor_State;
void MotorA_Control(Motor_State state);
void MotorB_Control(Motor_State state);
void SetMotorSpeedLeft(float speed);
void SetMotorSpeedRight(float speed);

#endif

