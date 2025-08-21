#ifndef INC_TASKMQTT_H_
#define INC_TASKMQTT_H_

#include "globals.h"

extern void initMQTT();
extern void InitMQTT();
extern void reconnectMQTT();
extern void publishData(String feed, String data);
extern void callback(char *topic, byte *payload, unsigned int length);

#endif /* INC_TASKMQTT_H_ */