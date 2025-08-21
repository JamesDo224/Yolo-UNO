#include "TaskMotor.h"

void InitMotor() {
    pinMode(MOTOR_PIN, OUTPUT);
    xTaskCreate(TaskMotor, "TaskMotor", 2048,  NULL, 1, NULL);
    Serial.println("Motor initialized.");
} 

void TaskMotor(void* pvParameter) {
    while(true)
    {
        digitalWrite(MOTOR_PIN, HIGH); // Turn on the motor
        vTaskDelay (MOTOR_DELAY/ portTICK_PERIOD_MS);
        digitalWrite(MOTOR_PIN, LOW);  // Turn off the motor
        vTaskDelay (MOTOR_DELAY/ portTICK_PERIOD_MS);
    }
}
