#include "TaskUltrasonic.h"

void InitUltrasonic() {
    pinMode(TRIGGER_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    xTaskCreate(TaskUltrasonic, "TaskUltrasonic", 2048, NULL, 1, NULL);
    Serial.println("Ultrasonic sensor initialized.");
}

void TaskUltrasonic(void* pvParameter) {
    Ultrasonic ultrasonic(TRIGGER_PIN, ECHO_PIN);
    while(true){
        int distance = ultrasonic.read(CM);
        //publishData("feed_ultrasonic", String(distance));
        vTaskDelay(ULTRASONIC_DELAY / portTICK_PERIOD_MS);
    }
}

float readDistance() {
    Ultrasonic ultrasonic(TRIGGER_PIN, ECHO_PIN);
    int distance = ultrasonic.read(CM);
    return distance;
}