// /*
//   Rui Santos
//   Complete project details at https://RandomNerdTutorials.com/esp32-datalogging-google-sheets/
  
//   Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
//   The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
//   Adapted from the examples of the Library Google Sheet Client Library for Arduino devices: https://github.com/mobizt/ESP-Google-Sheet-Client
// */

// #include "SheetClient.h"

// #define PROJECT_ID  "myproject-466808"
// #define CLIENT_EMAIL  "myproject@myproject-466808.iam.gserviceaccount.com"
// const char PRIVATE_KEY[] = "-----BEGIN PRIVATE KEY-----\nMIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQC+xWLfq1t+UG5q\nVKrjqEvDAmE21A1/S5N05PPwpxoWdCk6hDU2WdhqA/jcx/rQ45Q3PPlczuVgnsiD\nGWzlXPElA0aqtAQLGzm5JlEcJqR53tOESFoYaSiKu4w38hsLu8IfOsZPOmWm6TSg\n6ozAmUOvq+G+iwULC4PgOFCwcGQyME3WjVDXdt+OFiNkjS/2A+Ft7U+iaL6bQHoP\nKSXlpGtBpFZHtq61dwedSgDVKKvreh+9XVc8H2NPfbE3RMei+XwTxM2iOEnZvsd3\n1euZ+Ik40GBgkcaeJb4fHWMJ8pb7Qt0PwCj4Oci+nbFFY+d19S6s+F1gKIHls7G2\nFSBj9fIrAgMBAAECggEAL6R999wEonwVxypT7z0FhrMeciHtKQBH2CahoVUqF7d0\n4G9KFsPDX16UlRbAVdCwIEdzAzGMaV/eNZdw8asPci3qRRFl/RwUg1/FW+FurBzw\n+BVVoskIXfVOpF4rUPfYGBKGmhy8bD3LbfCFrEfadpHXc82mOcbrbWDDDf1TmJC2\nuGnvkpYySzMwZpcRzNJskEw3cioMk3zsPQkbIvhSlgYh+CfFO5V34Szrg7lazELg\n6Tm3lnzV2XpTH3YKWGsGseW9+B+tQNtZFCP0Xz6JqWwgKjzwBaSvdZhnGRdV+RIr\nF4Gg9qC+/sfXDVnL4agRxgr8FVr1x2xguFAww+6NCQKBgQD08YZrMr4BZRO/v0Ts\nd0mLcxWh18zne/Ez5AXYJtqlqgggtB84aeU0k/HCViF9YzfHaX43ATt8dVQB85tP\nxW1ANypgnxYzWNUjAd3qhPhtK3bbIyNG1Zw0YhhzzVeTzf8SVO4vg2rgKGlXrGvt\nTrs6BzM3Sg4y8i1duq5ZV9ZtzwKBgQDHYd1urwiHzHvhg5lvftl4tS4NwpO6AW1X\nP9ds5sKNc0+xR0w8wt61mvO5CQBaoYJYo4nGTi9Vik/G+tF3Q43X1lcDo64mMvKH\nFDXneWcjy5DlmZKQUptiEVvjj4dNr23NPMmdW1FMurKz1CxPH/w6h+ItSqgYE2or\n7f+TUeTI5QKBgFr5Xbhw5zszZGtiSeIdx/YAL3el5BfR49snBLisbab8CPrEi5fz\nVMr7a96HCPc+I5hv6Q3a6lImbaYv6W5uYE5qbtXmIGO/yaGv7tFMw8wgSYvIeDC1\n48dc68IO8UkXSHZxjumcwNQyjjWe95LzG/zIcdBGNBHd+tWGIX1Tb3PnAoGAGOIC\n05RumRwQ/dUBqiOHmoPqCneVHiqdbb0e8o1eDG8uq+48+nxLdRiwgBA6hhUQAmXu\nhNwvFhrb1/Zne93nbt9mHqMn0cab8/W2wHurPpFiNPVUkERu9e86q4y3Ex/osSt7\n8fJ6k/vc34qEOR/Bx8A7nvFpRw/tOSxLsCQRTG0CgYEArnatws3qV1H+WJKJeoIa\np4VfraiR+4Kz0EbcfFq4LcpWKAs5Ajqj+Unwt4FeOpyUc2mMB8eZGAYf1zM91tbH\nxVTV8SbgT55oAamTOvjMWsRp+X3djjMLCQA1dvCdEA/SQN+yzh4RCqR/Pw8UesaA\nD4vB0pd/xnpT1jAb3911148=\n-----END PRIVATE KEY-----\n";
// const char spreadsheetId[] = "1sZ9BQ8jsimuGSZ7oTrg6JEjf4XQX6IBP-LF2gIhJdgU";

// // Timer variables
// unsigned long lastTime_2 = 0;  
// unsigned long timerDelay_2 = 120000;

// // Variables to hold sensor readings
// float temp;
// float hum;
// void tokenStatusCallback(TokenInfo info);

// const char* ntpServer = "pool.ntp.org";

// unsigned long epochTime; 

// time_t getTimeCallback(){
//   time_t now;
//   struct tm timeinfo;
//   if (!getLocalTime(&timeinfo)) {
//     Serial.println("Failed to obtain time");
//     return 0;
//   }
//   time(&now);
//   return now;
// }

// String formatEpochTime(time_t rawTime){
//   struct tm * timeinfo = localtime(&rawTime);
//   char buffer[20];
//   if (timeinfo == nullptr) return String("N/A");
//   strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
//   return String(buffer);
// }


// void InitSheetClient(){
//     configTime(7 * 3600, 0, "pool.ntp.org");
    
//     GSheet.setSystemTime(getTimeCallback());
//     GSheet.printf("ESP Google Sheet Client v%s\n\n", ESP_GOOGLE_SHEET_CLIENT_VERSION);
//     GSheet.setTokenCallback(tokenStatusCallback);
//     GSheet.setPrerefreshSeconds(10 * 60);
//     GSheet.begin(CLIENT_EMAIL, PROJECT_ID, PRIVATE_KEY);

//     Serial.print("Waiting for Google Auth…");
//     while (!GSheet.ready()) {
//         delay(100);
//         Serial.print(".");
//     }
//     Serial.println("\nGoogle Auth OK!");
//     lastTime_2 = millis();
// }

// void LoopSheetClient(){
//     bool ready = GSheet.ready();
//     unsigned long now = millis();

//     if (ready && now - lastTime_2 > timerDelay_2){

//         lastTime_2 = now;
        
//         Serial.println("\nAppend spreadsheet values...");
//         Serial.println("----------------------------");

//         FirebaseJson response;
//         FirebaseJson valueRange;

//         temp = 30;
//         hum = 90;
//         epochTime = getTimeCallback();
//         String formattedTime = formatEpochTime(epochTime);

//         valueRange.add("majorDimension", "ROWS");
//         valueRange.set("values/[0]/[0]", formattedTime);
//         valueRange.set("values/[0]/[1]", String(temp));
//         valueRange.set("values/[0]/[2]", String(hum));

//         valueRange.toString(Serial, true);

//         bool success = GSheet.values.append(&response, spreadsheetId, "Sheet1!A1", &valueRange);
//         if (success){
//             Serial.println("Writing data successully!");
//             response.toString(Serial, true);
//         }
//         else{
//             Serial.println(GSheet.errorReason());
//         }
//         valueRange.clear();
//         Serial.println(ESP.getFreeHeap());
//     }
// }

// void tokenStatusCallback(TokenInfo info){
//     if (info.status == token_status_error){
//         GSheet.printf("Token info: type = %s, status = %s\n", GSheet.getTokenType(info).c_str(), GSheet.getTokenStatus(info).c_str());
//         GSheet.printf("Token error: %s\n", GSheet.getTokenError(info).c_str());
//     }
//     else{
//         GSheet.printf("Token info: type = %s, status = %s\n", GSheet.getTokenType(info).c_str(), GSheet.getTokenStatus(info).c_str());
//     }
// }