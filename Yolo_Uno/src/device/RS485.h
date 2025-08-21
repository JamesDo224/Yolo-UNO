#ifndef RS485_H
#define RS485_H
#include "globals.h"

#define BAUD_RATE_2 9600
#define RXD_RS485 17 
#define TXD_RS485 10
extern float temperature;
extern float humidity;
extern float pressure;
extern float sound;
extern float pm2p5;
extern float PM10;
extern float light;


extern void sendRS485Command(byte *command, int commandSize, byte *response, int responseSize);
extern void ES35_sensor();
extern void RS485_begin();


#endif
