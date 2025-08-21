#ifndef INC_TASK_LED_RGB_H_
#define INC_TASK_LED_RGB_H_

#include "globals.h"
#define LED_RGB_PIN 6
#define NUM_PIXELS 4
#define NeoLed 45

extern TaskHandle_t LedConfigHandle;
extern TaskHandle_t LedConnectHandle;
extern bool rainbowMode; 

extern void InitLedRGB();
extern void TaskLedRGB(void* pvParameters);
extern void chooseColorRGB(uint8_t r, uint8_t g, uint8_t b);
extern void setAllPixels(uint32_t color);
extern void LedConfig(void *pvParameters);
extern void LedConnect(void *pvParameters);
extern void LedHandle();

#endif /*INC_TASK_LED_RGB_H_*/