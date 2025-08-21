#ifndef ESP32_AP_H
#define ESP32_AP_H

#include "globals.h"
#define BOOT 0 

extern String WIFI_SSID;
extern String WIFI_PASS;
extern String IO_USERNAME;
extern String IO_KEY;
extern bool resetRequested;

extern const char* ssid;
extern const char* password;    
extern void StartAccessPoint(); 
extern void loadConfigFromFile();
extern const char index_html[];
extern bool checkAvailableConfig();
extern void deleteConfigFile();
extern void restartDevice(void *pvParameters);

#endif