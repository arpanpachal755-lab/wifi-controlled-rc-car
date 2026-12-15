#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

// L298N Motor Driver Pins
#define ENA 22
#define IN1 16
#define IN2 17

#define ENB 23
#define IN3 18
#define IN4 19

WebServer server(80);

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void handleRoot() {
  String page = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 RC Car</title>
  <style>
  body { text-align: center; font-family: Arial, sans-serif; margin-top: 30px; }
  button { width: 100px; height: 65px; margin: 8px; font-size: 18px; cursor: pointer; }
  </style>
  </head>
  <body>
  <h2>ESP32 Wi-Fi RC Car</h2>
  <button onclick="cmd('F')">Forward</button><br>
  <button onclick="cmd('L')">Left</button>
  <button onclick="cmd('S')">Stop</button>
  <button onclick="cmd('R')">Right</button><br>
  <button onclick="cmd('B')">Backward</button>
  <script>
  function cmd(c) {
    fetch('/move?dir=' + c);
  }
  </script>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", page);
}

void handleMove() {
  String direction = server.arg("dir");

  if (direction == "F") forward();
  else if (direction == "B") backward();
  else if (direction == "L") left();
  else if (direction == "R") right();
  else stopCar();

  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();

  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("Control URL: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/move", handleMove);

  server.begin();
}

void loop() {
  server.handleClient();
}
