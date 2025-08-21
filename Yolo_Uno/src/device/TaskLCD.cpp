#include "TaskLCD.h"
#define MY_SDA 11
#define MY_SCL 12
LiquidCrystal_I2C lcd(0x21, 16, 2); // I2C address 0x27, 16 columns and 2 rows

void InitLCD() {
  lcd.init(MY_SDA, MY_SCL);                     
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Hello World!");
  Serial.println("LCD initialized successfully.");
  xTaskCreate(UpdateLCD, "UpdateLCD", 2048, NULL, 1, NULL);
}

void UpdateLCD(void* pvParameter) {
  while(true) {
    // Display temperature and humidity on the LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(getTemperature());
    lcd.print(" *C");
    lcd.setCursor(0, 1);
    lcd.print("Humi: ");
    lcd.print(getHumidity());
    lcd.print(" %");
    vTaskDelay(LCD_DELAY / portTICK_PERIOD_MS);
    // Display soil moisture and light sensor values
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Soil: ");
    lcd.print(ReadSoilMosSensor());
    lcd.print(" %");
    lcd.setCursor(0, 1);
    lcd.print("Light: ");
    lcd.print(ReadLightSensor());
    lcd.print(" lux");
    vTaskDelay(LCD_DELAY / portTICK_PERIOD_MS);
    // Display ultrasonic sensor distance
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Dist: ");
    lcd.print(readDistance());
    lcd.print(" cm");
    vTaskDelay(LCD_DELAY / portTICK_PERIOD_MS);
  }
}

