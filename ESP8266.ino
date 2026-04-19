#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <SoftwareSerial.h>

// GM861S Pin 5 (TXD) -> D5, GM861S Pin 4 (RXD) -> D6
#define SCANNER_RX D5
#define SCANNER_TX D6

// DO NOT COMMIT THESE
#define STASSID "WIFIAP"
#define STAPSK "PASSWORD" 

#define SCANAPI "http://165.245.190.93/scan"

// DEVICEID is what we will use to match an ESP8622 to its respective officer machine
#define DEVICEID 1

SoftwareSerial scanner(SCANNER_RX, SCANNER_TX);
bool reading = false;

const char * ssid = STASSID;
const char * password = STAPSK;

void sendToServer(String data) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Not connected to WiFi");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  http.begin(client, SCANAPI);
  http.addHeader("Content-Type", "application/json");

  String payload = "{";
  payload += "\"device_id\":\"" + String(DEVICEID) + "\",";
  payload += "\"qr\":" + data;
  payload += "}";

  int httpCode = http.POST(payload);

  Serial.print("HTTP Code: ");
  Serial.println(httpCode);

  if (httpCode > 0) {
    String response = http.getString();
    Serial.println("Response: ");
    Serial.println(response);
  } else {
    Serial.println("Request failed");
  }
  
  http.end();
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.println("");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  scanner.begin(9600);
  delay(1000);
  Serial.println("\n--- GM861S QR Scanner Ready (Serial Button Trigger) ---");
  Serial.println("Send '1' to start reading, '0' to stop.");
}

void loop() {
  // This is for actual scanning

  // if (Serial.available()) {
  //   char cmd = Serial.read();
  //   if (cmd == '1') {
  //     if (!reading) {
  //       reading = true;
  //       // Flush any stale data in the buffer
  //       while (scanner.available()) scanner.read();
  //       Serial.println("[Reading ON]");
  //     }
  //   } else if (cmd == '0') {
  //     if (reading) {
  //       reading = false;
  //       // Discard any leftover data
  //       while (scanner.available()) scanner.read();
  //       Serial.println("[Reading OFF]");
  //     }
  //   }
  // }

  // if (reading) {
  //   if (scanner.available()) {
  //     String data = "";
  //     unsigned long lastByte = millis();
  //     while (millis() - lastByte < 150) {
  //       if (scanner.available()) {
  //         char c = scanner.read();
  //         if (c >= 0x20 && c <= 0x7E) {
  //           data += c;
  //         }
  //         lastByte = millis();
  //       }
  //     }
  //     if (data.length() > 0) {
  //      Serial.println(data);
  //      sendToServer(data);
  //     }
  //   }
  // }

  // Simulate sending data to server for now
  // Since GM861S QR scanner is broken.
  if (Serial.available()) {
    // In this simulation, we will send data when we press ENTER
    String enter = Serial.readStringUntil('\n');

    String data = "{";
    data += "\"uin\":\"5408602380\",";
    data += "\"name\":\"Yuki Nakashima\",";
    data += "\"dob\":\"1997/09/12\",";
    data += "\"location1\":\"Quezon City\",";
    data += "\"location3\":\"Metropolitan Manila Second District\",";
    data += "\"zone\":\"U.P. Campus\",";
    data += "\"postal_code\":\"11101\",";
    data += "\"address_line1\":\"UP AECH\",";
    data += "\"address_line2\":\"Velasquez St.\",";
    data += "\"address_line3\":\"UP Diliman\"";
    data += "}";

    sendToServer(data);
  }
}