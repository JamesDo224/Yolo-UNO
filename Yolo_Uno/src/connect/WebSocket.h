#ifndef INC_TASKWEBSOCKET_H_
#define INC_TASKWEBSOCKET_H_

#include "globals.h"

extern String getSensorReadings();
extern void InitWebSocket();
extern void notifyClients(String sensorReadings);
extern void handleWebSocketMessage(void *arg, uint8_t *data, size_t len);
extern void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
extern void setup();
extern void LoopWebSocket();
#endif /* INC_TASKWEBSOCKET_H_ */