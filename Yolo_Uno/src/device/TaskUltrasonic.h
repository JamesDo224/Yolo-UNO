#ifndef INC_TASKULTRASONIC_H_
#define INC_TASKULTRASONIC_H_

#include "globals.h"
#define TRIGGER_PIN  18
#define ECHO_PIN     21

extern void InitUltrasonic();
extern void TaskUltrasonic(void* pvParameter);
extern float readDistance();
#endif /* INC_TASKULTRASONIC_H_*/


