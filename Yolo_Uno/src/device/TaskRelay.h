#ifndef INC_TASK_RELAY_H_
#define INC_TASK_RELAY_H_

#include "globals.h"
#define RELAY_PIN 10

extern void InitRelay();
extern void TaskRelay(void* pvParameters);

#endif /*INC_TASK_RELAY_H_*/

