#include "ESP32_AP.h"
String WIFI_SSID;
String WIFI_PASS;   
String IO_USERNAME;
String IO_KEY;

// Define the SSID and password for the ESP32 Access Point
const char* ssid = "My-AccessPoint";
const char* password = "123456789";
bool resetRequested = false;

AsyncWebServer apServer(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>ESP32 Access Point</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body {
            background: #f0f2f5;
            font-family: 'Segoe UI', Arial, sans-serif;
            height: 100vh;
            margin: 0;
            display: flex;
            align-items: center;
            justify-content: center;
        }
        .center-box {
            background: #fff;
            padding: 32px;
            border-radius: 16px;
            box-shadow: 0 4px 24px rgba(0,0,0,0.10);
            width: calc(100% - 40px);
            max-width: 600px;
            box-sizing: border-box;
        }
        h1 {
            color: #1976d2;
            text-align: center;
            margin-bottom: 24px;
        }
        .input-group {
            margin-bottom: 18px;
        }
        label {
            display: block;
            margin-bottom: 6px;
            color: #333;
            font-weight: 500;
        }
        input[type="text"], input[type="password"] {
            width: 100%;
            padding: 12px;
            height: 44px;
            border: 1px solid #ccc;
            border-radius: 8px;
            font-size: 16px;
            box-sizing: border-box;
            transition: border 0.2s, box-shadow 0.2s;
        }
        input[type="text"]:focus, input[type="password"]:focus {
            border-color: #1976d2;
            box-shadow: 0 0 0 3px rgba(25,118,210,0.2);
            outline: none;
        }
        #status-message {
            margin: 16px 0;
            padding: 8px 12px;
            background-color: #e8f5e9;
            border: 1px solid #388e3c;
            border-radius: 4px;
            color: #388e3c;
            font-weight: 600;
            text-align: center;
            display: none;
        }
        .confirm-btn {
            width: 100%;
            padding: 12px 0;
            background: #1976d2;
            color: #fff;
            border: none;
            border-radius: 6px;
            font-size: 18px;
            font-weight: 600;
            cursor: pointer;
            transition: background 0.2s;
        }
        .confirm-btn:hover {
            background: #43a047;
        }
    </style>
</head>
<body>
    <div class="center-box">
        <h1>ESP32 WiFi & MQTT Config</h1>
        <form id="config-form" action="/save" method="POST">
            <div class="input-group">
                <label for="ssid">WiFi Name (SSID):</label>
                <input type="text" id="ssid" name="ssid" required>
            </div>
            <div class="input-group">
                <label for="password">WiFi Password:</label>
                <input type="password" id="password" name="password" required>
            </div>
            <div class="input-group">
                <label for="mqtt_user">MQTT Username:</label>
                <input type="text" id="mqtt_user" name="mqtt_user" required>
            </div>
            <div class="input-group">
                <label for="mqtt_key">MQTT Key:</label>
                <input type="password" id="mqtt_key" name="mqtt_key" required>
            </div>
            <div id="status-message"></div>
            <button class="confirm-btn" type="submit">Confirm</button>
        </form>
    </div>
    <script>
        const form = document.getElementById('config-form');
        const statusEl = document.getElementById('status-message');
        form.addEventListener('submit', function(e) {
            e.preventDefault();
            const ssid = document.getElementById('ssid').value.trim();
            const password = document.getElementById('password').value.trim();
            const mqttUser = document.getElementById('mqtt_user').value.trim();
            const mqttKey = document.getElementById('mqtt_key').value.trim();
            if (!ssid || !password || !mqttUser || !mqttKey) {
                statusEl.textContent = 'CONFIGURATION FAILED';
                statusEl.style.display = 'block';
                return;
            }

            statusEl.textContent = 'CONFIGURATION SUCCESSFULLY';
            statusEl.style.display = 'block';
            fetch(this.action, {
                method: this.method,
                body: new FormData(this)
            }).then(response => {
                if (!response.ok) {
                    statusEl.textContent = 'CONFIGURATION FAILED';
                }
            }).catch(() => {
                statusEl.textContent = 'CONFIGURATION FAILED';
            });
        });
    </script>
</body>
</html>
)rawliteral";

bool checkAvailableConfig()
{
    pinMode(BOOT, INPUT_PULLUP);
    xTaskCreate(restartDevice, "RestartDevice", 4096, NULL, 1, NULL); // Press BOOT button for 5 seconds to restart device
    loadConfigFromFile();
    if(WIFI_SSID.isEmpty() || WIFI_PASS.isEmpty() || IO_USERNAME.isEmpty() || IO_KEY.isEmpty())
    {
        xTaskCreate(LedConfig, "LedConfig", 4096, NULL, 1, &LedConfigHandle); // Blinky white LED
        Serial.println("No configuration found, please connect to the Access Point to configure WiFi!");
        StartAccessPoint();
        return false;
    }
    Serial.println("Configuration loaded successfully:");
    Serial.println("SSID: " + WIFI_SSID);
    Serial.println("Password: " + WIFI_PASS);
    Serial.println("IO Username: " + IO_USERNAME);
    Serial.println("IO Key: " + IO_KEY);
    return true;
}

void StartAccessPoint(){
    Serial.println("Initialing Access Point...");
    WiFi.softAP(ssid, password);
    IPAddress IP = WiFi.softAPIP();
    Serial.print("Access Point IP address: ");
    Serial.println(IP);
    apServer.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
                { request->send(200, "text/html", index_html); });

    apServer.on("/save", HTTP_POST, [](AsyncWebServerRequest *request)
                {
                    String ssid = request->arg("ssid");
                    String password = request->arg("password");
                    String mqtt_user = request->arg("mqtt_user");
                    String mqtt_key = request->arg("mqtt_key");
                    WIFI_SSID = ssid;
                    WIFI_PASS = password;
                    IO_USERNAME = mqtt_user;
                    IO_KEY = mqtt_key;

                    DynamicJsonDocument doc(512);
                    doc["WIFI_SSID"] = WIFI_SSID;
                    doc["WIFI_PASS"] = WIFI_PASS;
                    doc["IO_USERNAME"] = IO_USERNAME;
                    doc["IO_KEY"] = IO_KEY;

                    File configFile = LittleFS.open("/config.txt", "w");
                    if (configFile) {
                        serializeJson(doc, configFile);
                        configFile.close();
                        request->send(200, "text/html", "Configuration has been saved. ESP32 will restart...");
                        delay(1000);
                        ESP.restart();
                    } else {
                        request->send(500, "text/html", "Unable to save the configuration.");
                    } });
            
    apServer.begin();
}

void loadConfigFromFile()
{
    File file = LittleFS.open("/config.txt", "r");
    if (!file)
    {
        Serial.println("Cannot open file for reading");
        return;
    }
    DynamicJsonDocument doc(512);
    DeserializationError error = deserializeJson(doc, file);
    if (error)
    {
        Serial.print(F("deserializeJson() failed: "));
    }
    else
    {
        WIFI_SSID = strdup(doc["WIFI_SSID"]);
        WIFI_PASS = strdup(doc["WIFI_PASS"]);
        IO_USERNAME = strdup(doc["IO_USERNAME"]);
        IO_KEY = strdup(doc["IO_KEY"]);

    }
    file.close();
}

void deleteConfigFile()
{
    if (LittleFS.exists("/config.txt"))
    {
        LittleFS.remove("/config.txt");
        Serial.println("Configuration file deleted.");
    }
    else
    {
        Serial.println("No configuration file found to delete.");
    }
}

void restartDevice(void *pvParameters)
{   
    unsigned long buttonPressStartTime = 0;
    while (true)
    {
        if (digitalRead(BOOT) == LOW)
        {
            if (buttonPressStartTime == 0)
            {
                buttonPressStartTime = millis();
            }
            else if (millis() - buttonPressStartTime > 5000)
            {
                deleteConfigFile();
                ESP.restart();
                vTaskDelete(NULL);
            }
        }
        if(resetRequested)
        {
            deleteConfigFile();
            ESP.restart();
            vTaskDelete(NULL);
        }
        vTaskDelay(AP_DELAY / portTICK_PERIOD_MS);
    }
}

