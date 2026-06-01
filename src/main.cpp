#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Pins assignments
const int relayPin = 12;
const int moistureSensorPin = A2;
const int trigPin = 9;
const int echoPin = 10;

float distance = -1;
bool pumpOn = false;
int moistureSensorRead = 0;
long lastCheck = 0;

const long checkInterval = 2000;
const float emptyWaterLevel = 7.8;
const float lowWaterLevel = 6.5;
const float mediumWaterLevel = 5.0;
const float fullWaterLevel = 2.2;
const int wetThreshold = 350;


long startupTime; // give 5 seconds before start of measurements

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Function to read water level distance
float rawDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); 

  if (duration == 0) return -1;

  return (duration * 0.0343) / 2;
}

// Read distance twice for more stable reading
float readDistance() { 
  float d1 = rawDistance();
  delay(15);
  float d2 = rawDistance();

  // both invalid -> return -1
  if (d1 == -1 && d2 == -1) return -1;

  // one valid - use it
  if (d1 == -1) return d2;
  if (d2 == -1) return d1;

  // both valid - return average
  return (d1 + d2) / 2.0;
}

// Text for OLED based on soil moisture
const char* getMoistureLevel(int m) {
  if (m < 250) return "VERY WET";
  if (m < 300) return "WET";
  if (m < 350) return "OPTIMAL";
  if (m < 450) return "DRY";
  return "VERY DRY";
}

// Text for OLED based on water level
const char* getWaterLevel(float d) {
  if (d == -1) return "NO SIGNAL";
  if (d >= emptyWaterLevel) return "Empty!";
  if (d >= lowWaterLevel) return "LOW";
  if (d >= mediumWaterLevel) return "MEDIUM";
  if (d >= fullWaterLevel) return "FULL";
  return "FULL";
}

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // off by default
  u8g2.begin();
  startupTime = millis();
}

void loop() {

  if (millis() - startupTime < 5000) {

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(40, 30, "Starting");
  u8g2.drawStr(15, 45, "watering system...");
  u8g2.sendBuffer();

  return; // skip all measurements
}

  // moisture sensor check every 2 secs
  if (millis() - lastCheck >= checkInterval) {
    lastCheck = millis();
    moistureSensorRead = analogRead(moistureSensorPin);
    Serial.print("Moisture: ");
    Serial.println(moistureSensorRead);
    float newDistance = readDistance(); // also check water distance

    // If there are impossible spikes in distance -> return -1
    if (newDistance > 200 || newDistance < 0) {
      newDistance = -1;
    }
    distance = newDistance;

    Serial.print("Distance: ");
    Serial.println(distance);

    // If soil is dry -> turn on water pump if there is enough water
    if (moistureSensorRead > wetThreshold && distance != -1 && distance < emptyWaterLevel) {
      digitalWrite(relayPin, LOW);   // if moisture low - turn water pump on
      pumpOn = true;
    } else {
      digitalWrite(relayPin, HIGH);  // if moisture ok - turn water pump off
      pumpOn = false;
    }
  }

// OLED disply setup and update
u8g2.clearBuffer();
u8g2.setFont(u8g2_font_ncenB08_tr);

// Display moisture reading
u8g2.drawStr(0, 15, "Moisture:");
u8g2.setCursor(60, 15);
u8g2.print(getMoistureLevel(moistureSensorRead));

// Display water level in tank
u8g2.drawStr(0, 35, "Water:");
u8g2.setCursor(50, 35);
u8g2.print(getWaterLevel(distance));

// Warning if water tank is empty
if (distance != -1 && distance >= emptyWaterLevel) {
  u8g2.drawStr(0, 60, "REFILL WATER TANK!");
}

u8g2.sendBuffer();
}
