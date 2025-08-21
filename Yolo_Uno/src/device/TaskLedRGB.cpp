#include "TaskLedRGB.h"

Adafruit_NeoPixel NeoPixel(NUM_PIXELS, LED_RGB_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel NeoLedConfig(1, NeoLed, NEO_GRB + NEO_KHZ800);

TaskHandle_t LedConfigHandle = NULL;
TaskHandle_t LedConnectHandle = NULL;

uint32_t colors[] = {
    NeoPixel.Color(255, 0, 0),      // Red
    NeoPixel.Color(255, 69, 0),     // Orange
    NeoPixel.Color(255, 255, 0),    // Yellow
    NeoPixel.Color(0, 255, 0),      // Green
    NeoPixel.Color(0, 0, 255),      // Blue
    NeoPixel.Color(75, 0, 130),     // Indigo
    NeoPixel.Color(128, 0, 128),    // Purple
    NeoPixel.Color(255, 255, 255),  // White
    NeoPixel.Color(0, 0, 0)         // Black
};

void InitLedRGB() {
    NeoPixel.begin();
    xTaskCreate(TaskLedRGB, "TaskLedRGB", 2048,  NULL, 1, NULL);
    Serial.println("Led RGB initialized.");
} 

void TaskLedRGB(void* pvParameter) {
    const int numColors = sizeof(colors) / sizeof(colors[0]);
    while(true) {
        if (rainbowMode) {
            for(int i = 0; i < numColors; i++) {
                setAllPixels(colors[i]);
                vTaskDelay(RGB_DELAY / portTICK_PERIOD_MS);
                if (!rainbowMode) break; 
            }
        } else {
            vTaskDelay(100 / portTICK_PERIOD_MS); 
        }
    }
}

void setAllPixels(uint32_t color) {
    for(int i = 0 ; i < NUM_PIXELS; i++){
        NeoPixel.setPixelColor(i, color);
    }
    NeoPixel.show();
}

void chooseColorRGB(uint8_t r, uint8_t g, uint8_t b) {
    for(int i = 0; i < NUM_PIXELS; i++) {
        NeoPixel.setPixelColor(i, NeoPixel.Color(r, g, b));
    }
    NeoPixel.show();
}

void LedConfig(void *pvParameters) {
    pinMode(NeoLed, OUTPUT);
    NeoLedConfig.begin();
    bool state = false;
    while(true){
        if (digitalRead(NeoLed) == LOW) 
        {
            state = !state; 
            if (state) {
                NeoLedConfig.setPixelColor(0, NeoLedConfig.Color(255, 255, 255));
            } else {
                NeoLedConfig.setPixelColor(0, NeoLedConfig.Color(0, 0, 0));
            }
            NeoLedConfig.setBrightness(100);
            NeoLedConfig.show();
        }
        vTaskDelay(CONFIG_DELAY / portTICK_PERIOD_MS);
    }
}

void LedConnect(void *pvParameters) {
    pinMode(NeoLed, OUTPUT);
    NeoLedConfig.begin();
    bool state = false;
    while(true){
        if (digitalRead(NeoLed) == LOW) 
        {
            state = !state; 
            if (state) {
                NeoLedConfig.setPixelColor(0, NeoLedConfig.Color(0, 255, 0));
            } else {
                NeoLedConfig.setPixelColor(0, NeoLedConfig.Color(0, 0, 0));
            }
            NeoLedConfig.setBrightness(100);
            NeoLedConfig.show();
        }
        vTaskDelay(CONNECT_DELAY / portTICK_PERIOD_MS);
    }
}

void LedHandle(){
    if(LedConfigHandle != NULL) {
        vTaskDelete(LedConfigHandle);
        LedConfigHandle = NULL;
        NeoLedConfig.setPixelColor(0, NeoLedConfig.Color(0, 0, 0));
        NeoLedConfig.show();
    }
}

