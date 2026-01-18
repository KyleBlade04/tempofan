#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include "web_dashboard.h"

/**
 * Smart Fan Dashboard (CALIBRATION MODE)
 */

// --- WIFI SETTINGS ---
const char* ssid = "Tempo-Fan";
const char* password = "password123";

// --- PINS ---
const int sensorPin = A0;
const int IN1 = 14; // D5
const int IN2 = 12; // D6

#ifndef LED_BUILTIN
#define LED_BUILTIN 2 
#endif

// --- GLOBALS ---
float currentTemp = 0.0;
int motorPWM = 0;
bool isManualMode = false;
int manualPWM = 0;
bool wasOff = true;
bool fanIsActive = false;

// Calibration Thresholds
float tempOn = 32.0;
float tempOff = 31.5;

ESP8266WebServer server(80);

void handleRoot() { 
  server.sendHeader("Connection", "close");
  server.send_P(200, "text/html", INDEX_HTML); 
}

void handleData() {
  server.sendHeader("Connection", "close");
  String json = "{\"temp\":" + String(currentTemp, 1) + ",";
  json += "\"pwm\":" + String(motorPWM) + ",";
  json += "\"on\":" + String(tempOn, 1) + ",";
  json += "\"off\":" + String(tempOff, 1) + ",";
  json += "\"mode\":\"" + String(isManualMode ? "manual" : "auto") + "\"}";
  server.send(200, "application/json", json);
}

void handleControl() {
  if (server.hasArg("mode")) {
    String mode = server.arg("mode");
    if (mode == "auto") isManualMode = false;
    else if (mode == "manual") isManualMode = true;
  }
  
  if (server.hasArg("pwm")) {
    manualPWM = server.arg("pwm").toInt();
    isManualMode = true; 
  }
  
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain", "OK");
}

void handleCalibrate() {
  // Take current temp and set it as the "OFF" point.
  // Set "ON" to temp + 2 degrees.
  tempOff = currentTemp - 0.5;
  tempOn = currentTemp + 2.0;
  
  Serial.print("\n--- CALIBRATED ---");
  Serial.print("Baseline: "); Serial.println(currentTemp);
  Serial.print("New ON: "); Serial.println(tempOn);
  Serial.print("New OFF: "); Serial.println(tempOff);
  
  String json = "{\"on\":" + String(tempOn, 1) + ",\"off\":" + String(tempOff, 1) + "}";
  server.sendHeader("Connection", "close");
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  analogWriteRange(1023); 
  analogWriteFreq(20000); 
  
  digitalWrite(IN2, LOW);
  analogWrite(IN1, 0);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  if (MDNS.begin("tempfan")) MDNS.addService("http", "tcp", 80);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/control", handleControl);
  server.on("/calibrate", handleCalibrate);
  server.begin();
  
  Serial.println("Tempo Fan Started!");
}

void loop() {
  MDNS.update();
  server.handleClient();

  // Heartbeat
  static unsigned long lastHeartbeat = 0;
  if (millis() - lastHeartbeat >= 500) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    lastHeartbeat = millis();
  }

  // Logic every 1s
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck >= 1000) {
    int rawValue = analogRead(sensorPin);
    currentTemp = (rawValue * 3300.0) / 1024.0 / 10.0;
    
    int targetPWM = 0;

    if (isManualMode) {
      targetPWM = manualPWM;
    } else {
      // AUTO LOGIC (using dynamic thresholds)
      if (currentTemp >= tempOn) {
        fanIsActive = true;
      } else if (currentTemp < tempOff) {
        fanIsActive = false;
      }

      if (fanIsActive) {
        // Maps current temp from Threshold_OFF up to (Threshold_ON + 5)
        targetPWM = map(currentTemp * 10, tempOff * 10, (tempOn + 5.0) * 10, 750, 1023);
        targetPWM = constrain(targetPWM, 700, 1023);
      } else {
        targetPWM = 0;
      }
    }

    // Apply Motor Power
    if (targetPWM > 0) {
      if (wasOff) {
        digitalWrite(IN1, HIGH);
        delay(200);
        wasOff = false;
      }
      analogWrite(IN1, targetPWM);
      digitalWrite(IN2, LOW);
      motorPWM = targetPWM;
    } else {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      motorPWM = 0;
      wasOff = true;
    }

    lastCheck = millis();
  }
}
