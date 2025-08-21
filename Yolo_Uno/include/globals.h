#ifndef GLOBALS_H
#define GLOBALS_H


// delay times for tasks
#define LCD_DELAY 5000
#define LIGHT_SENSOR_DELAY 5000
#define SOIL_MOS_DELAY 5000
#define TEMP_DELAY 5000
#define HUMI_DELAY 5000
#define RGB_DELAY 2000
#define CONFIG_DELAY 100
#define CONNECT_DELAY 500
#define MOTOR_DELAY 1000
#define RELAY_DELAY 1000
#define ULTRASONIC_DELAY 5000
#define AP_DELAY 100

// include libraries
#include <Wire.h>
#include <WiFi.h>
#include <DFRobot_DHT20.h>
#include <PubSubClient.h>
#include <WebServer.h>
#include <Ultrasonic.h>
#include <Adafruit_NeoPixel.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "LittleFS.h"
#include <ArduinoJson.h>
#include <Adafruit_Sensor.h>
#include <ElegantOTA.h>
// #include <ESP_Google_Sheet_Client.h>
#include "time.h"
#include <GS_SDHelper.h> 

//
#include "../src/connect/TaskConnect.h"
#include "../src/connect/TaskWifi.h"
#include "../src/connect/TaskMQTT.h"
#include "../src/connect/WebSocket.h"
#include "../src/connect/ESP32_AP.h"
// #include "../src/connect/SheetClient.h"
#include "../src/connect/TaskWebserver.h"

#include "../src/device/TaskDevice.h"
#include "../src/device/TaskDHT20.h"
#include "../src/device/TaskLCD.h"
#include "../src/device/TaskSoilMosSensor.h"
#include "../src/device/TaskLightSensor.h"
#include "../src/device/TaskLedRGB.h"
#include "../src/device/TaskMotor.h"
#include "../src/device/TaskRelay.h"
#include "../src/device/TaskUltrasonic.h"
#include "../src/device/RS485.h"

#endif