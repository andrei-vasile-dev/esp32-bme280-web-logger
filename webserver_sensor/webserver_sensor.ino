#include <Wire.h>
#include <Adafruit_BME280.h>
#include <LittleFS.h>
#include <ESP32Time.h>
#include <WiFi.h>
#include <WebServer.h>
#define HALT for(;;);

Adafruit_BME280 bme;
unsigned long lastLog = 0;

const char* const SSID = "YOUR_WIFI_NETWORK";
const char* const PASSWORD = "YOUR_WIFI_PASSWORD";

ESP32Time rtc(3600);

WebServer server(80);

void setup() {
  Serial.begin(115200);
  rtc.setTime(30, 19, 19, 12, 12, 2025); //ne alegem noi o ora si o data

  // MOUNT LITTLEFS
  Serial.println("Init...");

  if (!LittleFS.begin()) { // init LittleFS
    Serial.println("LittleFS mount failed... trying to format...");
    if (!LittleFS.format()) {
      Serial.println("LittleFS format failed!\nSystem halted!");
      HALT;
    }
    if(!LittleFS.begin()) {
      Serial.println("Could not mount LittleFS even after formatting!\nSystem halted!");
      HALT;
    }
  }
  Serial.println("LittleFS mounted successfully");


  Wire.setPins(21, 22); //setam pinii doriti)
  Wire.begin();

  // for BME280 sensor
  if(!bme.begin(0x76)){
    Serial.println("Nu s-a gasit BME280!");
    HALT;
  }

  // Connect to WiFi as client
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to " + String(SSID) + ".");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to " + String(SSID) + " having IP: " + WiFi.localIP().toString());

  server.on("/", HTTP_GET, serveIndex);
  server.on("/data", HTTP_GET, sendData); //endpoint care trimite datele catre pagina web
  server.on("/log", handleLogFile); //endpoint care incarca fisierul de log si il trimite browser-ului
  server.begin();
}

void handleLogFile() { //functie pentru a vizualiza si fisierul de log din browser, ex: http://192.168.43.150/log
  if (!LittleFS.exists("/log.txt")) {
    server.send(404, "text/plain", "log.txt not found");
    return;
  }

  File file = LittleFS.open("/log.txt", "r");
  server.streamFile(file, "text/plain");
  file.close();
}



void serveIndex() {
  File file = LittleFS.open("/index.html", "r"); // try get the `index.html` page
  if (!file) {
    server.send(500, "text/plain", "HTML file not found!");
    return;
  }
  server.streamFile(file, "text/html"); // set the `index.html` page
  file.close();
}

//==================================================================================================================================

//functie pentru trimiterea datelor
void sendData() {
  File file = LittleFS.open("/log.txt", "r");
  if (!file) {
    server.send(500, "application/json", "{\"error\":\"log not found\"}");
    return;
  }

  String json = "[";
  bool first = true;

  while (file.available()) {
    String line = file.readStringUntil('\n'); //citim cate o linie din fisier
    line.trim(); //eliminam spatiile albe de la inceputul si de la sfarsitul string-ului

    if (line.length() == 0) continue; //daca linia este goala trece la urmatoarea linie din fisier, sare peste cod-ul iteratiei curente

    // EXPECTED FORMAT: "2025:12:15 15:24:30 23.50"
    int spaceIndex = line.lastIndexOf(' '); //cauta ultima aparitie a caracterului ' ' in string
    String timestamp = line.substring(0, spaceIndex); //obtinem partea de la inceputul stringului pana inainte de ULTIMUL spatiu
    String temp = line.substring(spaceIndex + 1); //separam si temperatura

    if (!first) json += ",";
    first = false;

    json += "{\"time\":\"" + timestamp + "\",\"temp\":" + temp + "}";
  }

  json += "]";
  file.close();

  server.send(200, "application/json", json);
}
//=================================================================================================================================================

// functie pentru scrierea in fisier
void writeLog(float temp, String timestamp) {
  File file = LittleFS.open("/log.txt", FILE_APPEND);
  if (!file) return;

  file.printf("%s %.2f\n", timestamp.c_str(), temp);
  file.close();
}

void loop() {
  server.handleClient();

  unsigned long now = millis();

  if (now - lastLog >= 10000) {  
    lastLog = now;

    float temp = bme.readTemperature();
    String timestamp  = rtc.getTime("%Y:%m:%d %H:%M:%S");

    // Serial.print(timestamp);
    // Serial.print(" ");
    // Serial.println(temp);
   
    writeLog(temp, timestamp); // scriem temperatura in fisier
  }
}
