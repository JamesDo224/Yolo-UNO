#include "TaskLightSensor.h"

void InitLightSensor() {
    pinMode(LIGHT_SENSOR_PIN, INPUT);
    xTaskCreate(TaskLightSensor, "TaskLightSensor", 2048,  NULL, 1, NULL);
    Serial.println("Light sensor initialized.");
} 

void TaskLightSensor(void* pvParameter) {
    while(true)
    {
        int sensorValue = ReadLightSensor(); 
        //publishData("feed_light_sensor", String(sensorValue));
        vTaskDelay (LIGHT_SENSOR_DELAY/ portTICK_PERIOD_MS);
    }
}

int ReadLightSensor() {
    int sensorValue = analogRead(LIGHT_SENSOR_PIN) * 100 / 4095; // Convert to percentage (0-100%)
    return sensorValue;
}
