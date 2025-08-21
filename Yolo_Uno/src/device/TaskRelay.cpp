#include "TaskRelay.h"

void InitRelay() {
    pinMode(RELAY_PIN, OUTPUT);
    xTaskCreate(TaskRelay, "TaskRelay", 2048,  NULL, 1, NULL);
    Serial.println("Light sensor initialized.");
} 

void TaskRelay(void* pvParameter) {
    while(true)
    {
        digitalWrite(RELAY_PIN, HIGH); // Turn on the relay
        vTaskDelay (RELAY_DELAY/ portTICK_PERIOD_MS);
        digitalWrite(RELAY_PIN, LOW);  // Turn off the relay
        vTaskDelay (RELAY_DELAY/ portTICK_PERIOD_MS);
    }
}
