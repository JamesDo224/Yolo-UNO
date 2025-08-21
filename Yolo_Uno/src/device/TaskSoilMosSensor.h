#ifndef INC_TASKSOILMOSSENSOR_H_
#define INC_TASKSOILMOSSENSOR_H_

#include "globals.h"
#define SOIL_MOS_SENSOR_PIN 1

extern void InitSoilMosSensor();
extern void TaskSoilMosSensor(void *pvParameters);
extern int ReadSoilMosSensor();

#endif /* INC_TASKSOILMOSSENSOR_H_ */