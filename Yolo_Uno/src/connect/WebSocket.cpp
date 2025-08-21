/*********
  Rui Santos & Sara Santos - Random Nerd Tutorials
  Complete instructions at https://RandomNerdTutorials.com/esp32-websocket-server-sensor/
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*********/
#include "WebSocket.h"

AsyncWebServer server(80);

AsyncWebSocket ws("/ws");

unsigned long lastTime_1 = 0;
unsigned long timerDelay_1 = 30000;

// Get Sensor Readings and return JSON object
String getSensorReadings() {
    DynamicJsonDocument doc(256);
    doc["temperature"] = String(temperature);
    doc["humidity"] = String(humidity);
    doc["pressure"] = String(pressure);
    doc["sound"] = String(sound);
    doc["pm2p5"] = String(pm2p5);
    doc["PM10"] = String(PM10);
    doc["light"] = String(light);
    String output;
    serializeJson(doc, output);
    return output;
}

void notifyClients(String sensorReadings) {
  ws.textAll(sensorReadings);
}

void handleWebSocketMessage(void *arg, uint8_t *data, size_t len) {
  AwsFrameInfo *info = (AwsFrameInfo*)arg;
  if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
    String sensorReadings = getSensorReadings();
    Serial.print(sensorReadings);
    notifyClients(sensorReadings);

  }
}

void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  switch (type) {
    case WS_EVT_CONNECT:
      Serial.printf("WebSocket client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
      break;
    case WS_EVT_DISCONNECT:
      Serial.printf("WebSocket client #%u disconnected\n", client->id());
      break;
    case WS_EVT_DATA:
      handleWebSocketMessage(arg, data, len);
      break;
    case WS_EVT_PONG:
    case WS_EVT_ERROR:
      break;
  }
}

void InitWebSocket() {
    ws.onEvent(onEvent);
    server.addHandler(&ws);
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(LittleFS, "/index.html", "text/html");
    });
    // server.on("/reset", HTTP_GET, [](AsyncWebServerRequest *request){
    //     resetRequested = true; 
    //     request->send(200, "text/plain", "OK");
    // });
    server.serveStatic("/", LittleFS, "/");

    server.begin();
    ElegantOTA.begin(&server);
}

void LoopWebSocket() {
  if ((millis() - lastTime_1) > timerDelay_1) {
    ES35_sensor(); 
    String sensorReadings = getSensorReadings();
    Serial.println(sensorReadings);
    notifyClients(sensorReadings);
    lastTime_1 = millis();
  }
  ws.cleanupClients();
  ElegantOTA.loop();
}