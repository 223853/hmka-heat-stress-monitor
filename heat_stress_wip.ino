/*
 * Project: IoT-Based Heat Stress Monitoring System for Engineering Students
 * Course:  ECC3313 - Embedded Systems Design (Group HMKA, UPM)
 * Status:  Work-in-Progress (WIP) Firmware Skeleton
 *
 * Logic matches the preliminary programming flowchart in the Progress Report:
 *   - Reads DHT22 (Temperature & Humidity) and MAX30102 (IR, HR, SpO2)
 *   - Calculates Heat Stress Index (HSI) via Steadman & Rothfusz formulas
 *   - Evaluates riskLevel: 0 (Safe) -> 1 (Caution) -> 2 (Danger) -> 3 (Critical)
 *   - Triggers LED Matrix, Piezo Buzzer, and Telegram alert (5000 ms interval)
 */

#include <Wire.h>
#include <WiFiS3.h>
#include <DHT.h>
#include "MAX30105.h"
#include "Arduino_LED_Matrix.h"

// ---- Pin Definitions ----
#define DHTPIN     2       // Digital pin for DHT22 data
#define DHTTYPE    DHT22
#define BUZZER_PIN 8       // Digital pin for Piezo Buzzer

// ---- Wi-Fi & Telegram Placeholders ----
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* botToken = "YOUR_TELEGRAM_BOT_TOKEN";
const char* chatID   = "YOUR_TELEGRAM_CHAT_ID";

// ---- Objects ----
DHT dht(DHTPIN, DHTTYPE);
MAX30105 particleSensor;
ArduinoLEDMatrix matrix;

// ---- Global Variables ----
float T = 0.0;             // Ambient temperature (°C)
float RH = 0.0;            // Relative humidity (%)
float HSI = 0.0;           // Heat Stress Index (°C)
long irValue = 0;          // Raw IR value from MAX30102
int HR = 0;                // Heart rate (BPM)
int SpO2 = 0;              // Blood oxygen saturation (%)
int riskLevel = 0;         // 0=Safe, 1=Caution, 2=Danger, 3=Critical

unsigned long lastUpdate = 0;
const unsigned long updateInterval = 5000; // 5000 ms Telegram interval

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);

  // Initialise DHT22
  dht.begin();

  // Initialise MAX30102 (I2C)
  Wire.begin();
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found. Check wiring.");
  } else {
    particleSensor.setup();
  }

  // Initialise built-in 12x8 LED Matrix
  matrix.begin();

  // Connect to Wi-Fi (Telegram)
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi setup finished.");
}

void loop() {
  // 1. Read DHT22
  T = dht.readTemperature();
  RH = dht.readHumidity();

  // 2. Read MAX30102
  irValue = particleSensor.getIR();
  if (irValue < 50000) {
    // No finger detected
    HR = 0;
    SpO2 = 0;
  } else {
    // WIP: Replace with beat-detection & SpO2 buffer calculation during hardware testing
    HR = getHeartRatePlaceholder();
    SpO2 = getSpO2Placeholder();
  }

  // 3. Calculate Heat Index (Steadman & Rothfusz)
  if (!isnan(T) && !isnan(RH)) {
    HSI = calculateHeatIndexC(T, RH);
  }

  // 4. Determine Heat-Stress Risk Level (Matches Flowchart)
  if (HSI < 27.0 && HR < 100 && SpO2 >= 95) {
    riskLevel = 0; // Safe
    displayMatrix("SAFE");
    noTone(BUZZER_PIN);
  } 
  else if ((HSI >= 27.0 && HSI < 32.0) || (HR >= 100 && HR < 120)) {
    riskLevel = 1; // Caution
    displayMatrix("CAUTION");
    shortBeep();
  } 
  else if ((HSI >= 32.0 && HSI < 41.0) || (HR >= 120 && HR < 130) || SpO2 < 95) {
    riskLevel = 2; // Danger
    displayMatrix("DANGER");
    tone(BUZZER_PIN, 1000); // Continuous beep
  } 
  else if (HSI >= 41.0 || HR >= 130 || SpO2 < 92) {
    riskLevel = 3; // Critical
    displayMatrix("CRITICAL");
    tone(BUZZER_PIN, 2000); // Faster / higher continuous beep
  }

  // 5. Check Update Interval for Telegram Alert (5000 ms)
  if (millis() - lastUpdate >= updateInterval) {
    lastUpdate = millis();
    if (riskLevel >= 1) {
      sendTelegramAlert(T, RH, HSI, HR, SpO2, riskLevel);
    }
  }
}

// ---- Helper Functions ----

float calculateHeatIndexC(float tempC, float humidity) {
  float Tf = (tempC * 1.8) + 32.0;
  float HIs = 0.5 * (Tf + 61.0 + ((Tf - 68.0) * 1.2) + (humidity * 0.094));
  float HI;

  if ((HIs + Tf) / 2.0 < 80.0) {
    HI = HIs;
  } else {
    // 9-term Rothfusz regression polynomial
    HI = -42.379 + 2.04901523 * Tf + 10.14333127 * humidity
         - 0.22475541 * Tf * humidity - 0.00683783 * Tf * Tf
         - 0.05481717 * humidity * humidity
         + 0.00122874 * Tf * Tf * humidity
         + 0.00085282 * Tf * humidity * humidity
         - 0.00000199 * Tf * Tf * humidity * humidity;
  }

  return (HI - 32.0) / 1.8;
}

void displayMatrix(const char* statusText) {
  // WIP: Map statusText to Arduino_LED_Matrix scrolling/static frames
  Serial.print("LED Matrix: ");
  Serial.println(statusText);
}

void shortBeep() {
  // Non-blocking or brief caution chirp
  tone(BUZZER_PIN, 1000, 150);
}

void sendTelegramAlert(float tempC, float hum, float hi, int hr, int spo2, int level) {
  // WIP: HTTPS POST to Telegram Bot API
  Serial.print("[Telegram Alert] T="); Serial.print(tempC);
  Serial.print("C, RH="); Serial.print(hum);
  Serial.print("%, HSI="); Serial.print(hi);
  Serial.print("C, HR="); Serial.print(hr);
  Serial.print(", SpO2="); Serial.print(spo2);
  Serial.print("%, riskLevel="); Serial.println(level);
}

int getHeartRatePlaceholder() {
  return 0; // To be implemented with MAX30102 beat-detection algorithm
}

int getSpO2Placeholder() {
  return 0; // To be implemented with MAX30102 Red/IR ratio algorithm
}
