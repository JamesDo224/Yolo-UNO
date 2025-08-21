#include "TaskSoilMosSensor.h"

void InitSoilMosSensor() {
    pinMode(SOIL_MOS_SENSOR_PIN, INPUT);
    xTaskCreate(TaskSoilMosSensor, "TaskSoilMosSensor", 2048, NULL, 1, NULL);
    Serial.println("Soil moisture sensor initialized.");
}

void TaskSoilMosSensor(void *pvParameters) {
    while (true)
    {
        int sensorValue = analogRead(SOIL_MOS_SENSOR_PIN);
        //publishData("feed_soil_mos", String(sensorValue));
        vTaskDelay(SOIL_MOS_DELAY / portTICK_PERIOD_MS);
    }
}

int ReadSoilMosSensor() {
    int sensorValue = analogRead(SOIL_MOS_SENSOR_PIN) * 100 / 1100; // Convert to percentage
    return sensorValue; 
}