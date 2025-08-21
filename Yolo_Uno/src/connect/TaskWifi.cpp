#include "TaskWifi.h"

void InitWiFi()
{
    Serial.println("Connecting to WIFI ...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    LedHandle();
    xTaskCreate(LedConnect, "LedConnect", 4096, NULL, 1, &LedConnectHandle);
    Serial.println("Connected to WIFI!");
}

bool Wifi_reconnect()
{
    const wl_status_t status = WiFi.status();
    if (status == WL_CONNECTED)
    {
        return true;
    }
    InitWiFi();
    return true;
}