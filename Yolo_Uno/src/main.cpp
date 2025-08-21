#include "globals.h"

void setup()
{
  Serial.begin(115200);
  if (!LittleFS.begin(true))
  {
    Serial.println("An Error has occurred while mounting LittleFS");
  }
  if(checkAvailableConfig())
  {
    InitWiFi();
    InitTaskConnect();
  } else{  
    InitWiFi();
  }
  InitTaskDevice();
}

void loop()
{
  if (!Wifi_reconnect())
  {
    return;
  }
  // LoopSheetClient();
  LoopWebSocket();
  // WebSeverloop();
  reconnectMQTT();

}