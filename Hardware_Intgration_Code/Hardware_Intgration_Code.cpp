#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- 1. YOUR WI-FI CREDENTIALS ----
const char* ssid = "YOUR-WIFI-NAME"; 
const char* password = "WIFI-PASSWORD";

// ---- 2. YOUR EXPRESS SERVER URL ----
const char* mongoUrl = "https://water-waste-detection.onrender.com/api/data";

// ---- LCD CONFIGURATION ----
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ---- PIN CONFIGURATION ----
const int sensorPin = 4; 
const int buzzerPin = 5; 

// ---- SENSOR & BUZZER VARIABLES ----
volatile long pulseCount = 0;
float flowRate = 0.0;
unsigned int flowMilliLitres = 0;
unsigned long totalMilliLitres = 0;
unsigned long oldTime = 0;
unsigned long lastUploadTime = 0;
float calibrationFactor = 4.5;

// New Timer Variables
bool hasBeeped1L = false;
bool limitExceededHandled = false;
bool buzzerActive = false;
unsigned long buzzerStartTime = 0;

void IRAM_ATTR pulseCounter() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);

  pinMode(sensorPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(sensorPin), pulseCounter, RISING);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi.");

  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWi-Fi connected!");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected!");
  delay(2000); 
  lcd.clear();
}

void loop() {
  // 1. SENSOR CALCULATION & LCD UPDATE
  if ((millis() - oldTime) > 1000) {
    noInterrupts();
    long currentPulses = pulseCount;
    pulseCount = 0;
    interrupts();

    flowRate = ((1000.0 / (millis() - oldTime)) * currentPulses) / calibrationFactor;
    oldTime = millis();
    flowMilliLitres = (flowRate / 60) * 1000;
    totalMilliLitres += flowMilliLitres;

    if (totalMilliLitres >= 2000) {
      lcd.setCursor(0, 0);
      lcd.print("LIMIT EXCEEDED! ");
      lcd.setCursor(0, 1);
      lcd.print("Used: ");
      lcd.print(totalMilliLitres / 1000.0, 2);
      lcd.print(" L   ");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Rate: ");
      lcd.print(flowRate, 1);
      lcd.print(" L/m  ");
      lcd.setCursor(0, 1);
      lcd.print("Vol:  ");
      lcd.print(totalMilliLitres / 1000.0, 2);
      lcd.print(" L   ");
    }
  }

  // 2. SMART BUZZER TIMER LOGIC
  // If we hit 2 Liters, trigger the 15-second timer ONCE
  if (totalMilliLitres >= 2000 && !limitExceededHandled) {
    buzzerActive = true;
    buzzerStartTime = millis(); // Start the stopwatch
    limitExceededHandled = true; // Lock it so it doesn't restart the timer
  }

  // Check the stopwatch continuously
  if (buzzerActive) {
    if (millis() - buzzerStartTime <= 15000) { // If it has been less than 15 seconds
      tone(buzzerPin, 3500); // Blast the loudest frequency
    } else {
      noTone(buzzerPin);     // Time is up, turn it off!
      buzzerActive = false;
    }
  } 
  // 1-Liter Warning (Only happens if 2L limit hasn't been hit yet)
  else if (totalMilliLitres >= 1000 && totalMilliLitres < 2000 && !hasBeeped1L) {
    tone(buzzerPin, 3500);
    delay(300);
    noTone(buzzerPin);
    hasBeeped1L = true;
  }

  // 3. CLOUD UPLOAD (Runs every 10 seconds)
  if ((millis() - lastUploadTime) > 10000) {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.begin(mongoUrl);
      http.addHeader("Content-Type", "application/json");

      String payload;
      JsonDocument doc;
      doc["room"] = "311";
      doc["total_Liters"] = totalMilliLitres / 1000.0;
      doc["flowRate_L_min"] = flowRate;
      
      serializeJson(doc, payload);

      int httpResponseCode = http.POST(payload);
      
      if (httpResponseCode > 0) {
        Serial.print("Cloud Success! Code: ");
        Serial.println(httpResponseCode);
      } else {
        Serial.print("Cloud Error: ");
        Serial.println(httpResponseCode);
      }
      http.end();
    }
    lastUploadTime = millis();
  }
}