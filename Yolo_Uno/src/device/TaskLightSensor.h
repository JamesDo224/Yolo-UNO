#ifndef INC_TASK_LIGHT_SENSOR_H_
#define INC_TASK_LIGHT_SENSOR_H_

#include "globals.h"
#define LIGHT_SENSOR_PIN 2


extern void InitLightSensor();
extern void TaskLightSensor(void* pvParameters);
extern int ReadLightSensor();

#endif /*INC_TASK_LIGHT_SENSOR_H_*/