// /*
//   Rui Santos & Sara Santos - Random Nerd Tutorials
//   https://RandomNerdTutorials.com/esp32-web-server-beginners-guide/
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
//   The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
// */
// #include "TaskWebserver.h"
// // Rainbow mode variable
// bool rainbowMode = false;

// // Username and password for web page access
// const char *http_username = "admin";
// const char *http_password = "admin";

// // Create a web server object
// WebServer server(80);

// // Function to authenticate user
// bool isAuthenticated()
// {
//     if (!server.authenticate(http_username, http_password))
//     {
//         server.requestAuthentication();
//         return false;
//     }
//     return true;
// }

// // Function to handle the root URL and show the current states
// void handleRoot()
// {
//     if (!isAuthenticated())
//         return;

//     String html = "<!DOCTYPE html><html><head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
//     html += "<link rel=\"icon\" href=\"data:,\">";
//     html += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}";
//     html += ".rainbow-btn { width: 220px; height: 56px; font-size: 24px; border: none; border-radius: 8px; margin: 2px; cursor: pointer; color: #fff; background: #4CAF50; transition: background 0.2s; }";
//     html += "</style></head>";
//     html += "<body><h1>ESP32 WEB SERVER</h1>";

//     // Add RGB LED control section
//     html += "<img src='https://i.postimg.cc/h4XKCP4v/Logo-dai-hoc-Bach-Khoa-TP-HCM.webp' alt='HCMUT_Logo' width='160' height='160'><br>";
//     html += "<div style='display:flex;justify-content:center;align-items:flex-start;margin-bottom:20px;'>";
//     html += "  <div style='border:2px solid #333; border-radius:16px; padding:32px 32px 32px 32px; display:flex; flex-direction:row; background:#fafbfc;'>";
//     html += "    <div style='display:flex;flex-direction:column;align-items:flex-end;min-width:260px;'>";
//     html += "      <label>Color-control: <input type='range' min='0' max='360' value='0' id='hueSlider' oninput='updateHSV()'></label><span id='hueVal'>0</span>";
//     html += "      <label>Saturation: <input type='range' min='0' max='100' value='100' id='satSlider' oninput='updateHSV()'></label><span id='satVal'>100</span>";
//     html += "      <label>Brightness: <input type='range' min='0' max='100' value='100' id='valSlider' oninput='updateHSV()'></label><span id='valVal'>100</span>";
//     html += "      <div style='display:flex;flex-direction:column;align-items:center;'>";
//     html += "        <div style='width:120px;height:120px;margin-top:24px;border-radius:50%;border:2px solid #000;display:flex;align-items:center;justify-content:center;' id='colorBox'></div>";
//     html += "        <button id='rainbowBtn' class='rainbow-btn' onclick='toggleRainbow()' style='margin-top:24px;'>ON AUTO-MODE</button>";
//     html += "      </div>";
//     html += "      <script>";
//     html += "var rainbowMode = false;";
//     html += "var ledOffMode = false;";
//     html += "var rainbowColors = ['#4CAF50', '#FF0000', '#888888'];"; // Green, Red, Gray
//     html += "var rainbowLabels = ['ON AUTO-MODE', 'OFF AUTO-MODE', 'OFF RGB-LED'];";
//     html += "var modeIndex = 0;";
//     html += "window.onload = function() {"; 
//     html += "  document.getElementById('rainbowBtn').innerText = rainbowLabels[modeIndex];";
//     html += "  document.getElementById('rainbowBtn').style.backgroundColor = rainbowColors[modeIndex];";
//     html += "};";
//     html += "function toggleRainbow() {";
//     html += "  modeIndex = (modeIndex + 1) % 3;";
//     html += "  document.getElementById('rainbowBtn').innerText = rainbowLabels[modeIndex];";
//     html += "  document.getElementById('rainbowBtn').style.backgroundColor = rainbowColors[modeIndex];";
//     html += "  if(modeIndex === 0) {"; // ON AUTO-MODE
//     html += "    rainbowMode = true; ledOffMode = false;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/rainbow?mode=on', true);";
//     html += "    xhttp.send();";
//     html += "  } else if(modeIndex === 1) {"; // OFF AUTO-MODE
//     html += "    rainbowMode = false; ledOffMode = false;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/rainbow?mode=off', true);";
//     html += "    xhttp.send();";
//     html += "  } else {"; // OFF LED
//     html += "    rainbowMode = false; ledOffMode = true;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/setrgb?r=0&g=0&b=0', true);";
//     html += "    xhttp.send();";
//     html += "  }";
//     html += "}";
//     html += "</script>";
//     html += "    </div>";
//     html += "    <div style='display:flex;flex-direction:column;align-items:flex-start;min-width:220px;margin-left:48px;margin-top:-24px;'>";
//     html += "      <h3 style='margin-bottom:12px;'>Sensor Dashboard</h3>";
//     html += "      <p>Temperature: <span id='tempVal'>--</span> &deg;C</p>";
//     html += "      <p>Humidity: <span id='humiVal'>--</span> %</p>";
//     html += "      <p>Light Intensity: <span id='lightVal'>--</span> lux</p>";
//     html += "      <p>Soil Moisture: <span id='soilVal'>--</span> %</p>";
//     html += "      <p>Distance: <span id='distVal'>--</span> cm</p>";
//     html += "    </div>";
//     html += "  </div>";
//     html += "</div>";
//     html += "<script>";
//     html += "function hsvToRgb(h, s, v) {";
//     html += "s /= 100; v /= 100;";
//     html += "let c = v * s;";
//     html += "let x = c * (1 - Math.abs((h / 60) % 2 - 1));";
//     html += "let m = v - c;";
//     html += "let r=0,g=0,b=0;";
//     html += "if (h < 60) {r = c; g = x; b = 0;} else if (h < 120) {r = x; g = c; b = 0;} else if (h < 180) {r = 0; g = c; b = x;} else if (h < 240) {r = 0; g = x; b = c;} else if (h < 300) {r = x; g = 0; b = c;} else {r = c; g = 0; b = x;}";
//     html += "r = Math.round((r + m) * 255);";
//     html += "g = Math.round((g + m) * 255);";
//     html += "b = Math.round((b + m) * 255);";
//     html += "return [r, g, b];";
//     html += "}";
//     html += "function updateHSV(){";
//     html += "var h=document.getElementById('hueSlider').value;";
//     html += "var s=document.getElementById('satSlider').value;";
//     html += "var v=document.getElementById('valSlider').value;";
//     html += "document.getElementById('hueVal').innerText=h;";
//     html += "document.getElementById('satVal').innerText=s;";
//     html += "document.getElementById('valVal').innerText=v;";
//     html += "var rgb=hsvToRgb(h,s,v);";
//     html += "document.getElementById('colorBox').style.backgroundColor='rgb('+rgb[0]+','+rgb[1]+','+rgb[2]+')';";
//     html += "var xhttp=new XMLHttpRequest();";
//     html += "xhttp.open('GET','/setrgb?r='+rgb[0]+'&g='+rgb[1]+'&b='+rgb[2],true);";
//     html += "xhttp.send();";
//     html += "}";
//     html += "</script>";
//     // Add rainbow mode button
//     html += "<script>";
//     html += "var rainbowMode = false;";
//     html += "var ledOffMode = false;";
//     html += "var rainbowColors = ['#4CAF50', '#FF0000', '#888888'];"; // Green, Red, Gray
//     html += "var rainbowLabels = ['ON AUTO-MODE', 'OFF AUTO-MODE', 'OFF RGB-LED'];";
//     html += "var modeIndex = 0;";
//     html += "window.onload = function() {"; 
//     html += "  document.getElementById('rainbowBtn').innerText = rainbowLabels[modeIndex];";
//     html += "  document.getElementById('rainbowBtn').style.backgroundColor = rainbowColors[modeIndex];";
//     html += "};";
//     html += "function toggleRainbow() {";
//     html += "  modeIndex = (modeIndex + 1) % 3;";
//     html += "  document.getElementById('rainbowBtn').innerText = rainbowLabels[modeIndex];";
//     html += "  document.getElementById('rainbowBtn').style.backgroundColor = rainbowColors[modeIndex];";
//     html += "  if(modeIndex === 0) {"; // ON AUTO-MODE
//     html += "    rainbowMode = true; ledOffMode = false;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/rainbow?mode=on', true);";
//     html += "    xhttp.send();";
//     html += "  } else if(modeIndex === 1) {"; // OFF AUTO-MODE
//     html += "    rainbowMode = false; ledOffMode = false;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/rainbow?mode=off', true);";
//     html += "    xhttp.send();";
//     html += "  } else {"; // OFF LED
//     html += "    rainbowMode = false; ledOffMode = true;";
//     html += "    var xhttp = new XMLHttpRequest();";
//     html += "    xhttp.open('GET', '/setrgb?r=0&g=0&b=0', true);";
//     html += "    xhttp.send();";
//     html += "  }";
//     html += "}";
//     html += "</script>";
//     // Sensor dashboard
//     html += "<div style='display:inline-block; text-align:left; margin: 0 auto;'>";
//     html += "</div>";
//     html += "<script>";
//     html += "function updateDashboard(){";
//     html += "var xhttp=new XMLHttpRequest();";
//     html += "xhttp.onreadystatechange=function(){";
//     html += "if(this.readyState==4&&this.status==200){";
//     html += "var data=JSON.parse(this.responseText);";
//     html += "document.getElementById('tempVal').innerText=data.temp;";
//     html += "document.getElementById('humiVal').innerText=data.humi;";
//     html += "document.getElementById('lightVal').innerText=data.light;";
//     html += "document.getElementById('soilVal').innerText=data.soil;";
//     html += "document.getElementById('distVal').innerText=data.dist;";
//     html += "}};";
//     html += "xhttp.open('GET','/sensor',true);";
//     html += "xhttp.send();";
//     html += "}";
//     html += "setInterval(updateDashboard,2000);";
//     html += "updateDashboard();";
//     html += "</script>";
//     // Add a link to the GitHub repository
//     html += "</body></html>";
//     server.send(200, "text/html", html);
// }

// // Function to handle setting RGB color
// void handleSetRGB()
// {
//     if (!isAuthenticated())
//         return;
//     int r = server.hasArg("r") ? server.arg("r").toInt() : 0;
//     int g = server.hasArg("g") ? server.arg("g").toInt() : 0;
//     int b = server.hasArg("b") ? server.arg("b").toInt() : 0;

//     if (!rainbowMode && r == 0 && g == 0 && b == 0) {
//         chooseColorRGB(0, 0, 0); 
//     } else if (!rainbowMode) {
//         chooseColorRGB(r, g, b); 
//     }
//     server.send(200, "text/plain", "OK");
// }
// // Rainbow mode
// void handleRainbow()
// {
//     if (!isAuthenticated())
//         return;
//     if (server.hasArg("mode"))
//     {
//         String mode = server.arg("mode");
//         rainbowMode = (mode == "on");
//     }
//     server.send(200, "text/plain", "OK");
// }
// // Function to handle sensor data
// void handleSensor()
// {
//     if (!isAuthenticated())
//         return;
//     String json = "{";
//     json += "\"temp\":" + String(getTemperature()) + ",";
//     json += "\"humi\":" + String(getHumidity()) + ",";
//     json += "\"light\":" + String(ReadLightSensor()) + ",";
//     json += "\"soil\":" + String(ReadSoilMosSensor()) + ",";
//     json += "\"dist\":" + String(readDistance());
//     json += "}";
//     server.send(200, "application/json", json);
// }
// // Function to initialize the web server
// void InitWebsever()
// {
//     // Connect to Wi-Fi network
//     Serial.print("Connecting to ");
//     Serial.println("ACLAB");
//     Serial.println("");
//     Serial.println("WiFi connected.");
//     Serial.println("IP address: ");
//     Serial.println(WiFi.localIP());

//     // Start the web server
//     server.begin();
//     Serial.println("HTTP server started");
//     // Set up routes
//     server.on("/", handleRoot);
//     server.on("/setrgb", handleSetRGB);
//     server.on("/rainbow", handleRainbow);
//     server.on("/sensor", handleSensor);
// }

// void WebSeverloop()
// {
//     // Handle incoming client requests
//     if (WiFi.status() != WL_CONNECTED)
//     {
//         return;
//     }
//     server.handleClient();
// }
