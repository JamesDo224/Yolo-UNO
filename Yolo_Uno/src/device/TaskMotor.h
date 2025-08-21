#ifndef INC_TASK_MOTOR_H_
#define INC_TASK_MOTOR_H_

#include "globals.h"
#define MOTOR_PIN 8

extern void InitMotor();
extern void TaskMotor(void* pvParameters);

#endif /*INC_TASK_MOTOR_H_*/