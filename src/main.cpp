// Blynk Template Configuration - MUST BE AT THE TOP
#define BLYNK_TEMPLATE_ID           "TMPL6Whpy9KU5"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "XNf3TCNBq54HpnbV4qOFiKDWgxpkUSkA"

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi Credentials
char ssid[] = "D's iPhone";
char pass[] = "blablablacksheep";

// ACS712 Current Sensor Configuration for NodeMCU (ESP8266)
const int ACS712_PIN = A0;
const float VCC = 3.3;
const int ADC_RESOLUTION = 1024;
const float ACS712_SENSITIVITY = 0.185;

// Calibration offset
float zeroCurrentVoltage = VCC / 2;

// Number of samples for averaging
const int NUM_SAMPLES = 100;

// Variables for current and voltage
float current = 0;
float avgVoltage = 0;

// Timer for sending data to Blynk
BlynkTimer timer;

// Function to check WiFi and Blynk connection
void checkConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠ WiFi Disconnected! Reconnecting...");
  }
  if (!Blynk.connected()) {
    Serial.println("⚠ Blynk Disconnected! Reconnecting...");
  }
}

// Function to read current sensor
void readCurrentSensor() {
  float voltageSum = 0;
  
  for(int i = 0; i < NUM_SAMPLES; i++) {
    int adcValue = analogRead(ACS712_PIN);
    float voltage = (adcValue * VCC) / ADC_RESOLUTION;
    voltageSum += voltage;
    delay(1);
  }
  
  avgVoltage = voltageSum / NUM_SAMPLES;
  current = (avgVoltage - zeroCurrentVoltage) / ACS712_SENSITIVITY;
  
  Serial.print("ADC Voltage: ");
  Serial.print(avgVoltage, 3);
  Serial.print(" V | Current: ");
  Serial.print(current, 3);
  Serial.println(" A");
  
  Blynk.virtualWrite(V0, current);
  Blynk.virtualWrite(V1, avgVoltage);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\nACS712 Current Sensor with Blynk & NodeMCU");
  Serial.println("==========================================");
  
  // Connect to WiFi first
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✓ WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    
    // Now connect to Blynk
    Serial.println("Connecting to Blynk...");
    Blynk.config(BLYNK_AUTH_TOKEN, "blynk.cloud", 80);
    Blynk.connect();
    
    if (Blynk.connected()) {
      Serial.println("✓ Blynk Connected!");
    } else {
      Serial.println("✗ Blynk Connection Failed!");
    }
  } else {
    Serial.println("✗ WiFi Connection Failed!");
    Serial.println("Check your WiFi credentials!");
  }
  
  Serial.println("Calibrating zero current offset...");
  Serial.println("Make sure no current is flowing through the sensor!");
  delay(3000);
  
  float sum = 0;
  for(int i = 0; i < NUM_SAMPLES; i++) {
    int adcValue = analogRead(ACS712_PIN);
    float voltage = (adcValue * VCC) / ADC_RESOLUTION;
    sum += voltage;
    delay(10);
  }
  zeroCurrentVoltage = sum / NUM_SAMPLES;
  
  Serial.print("Zero current voltage: ");
  Serial.print(zeroCurrentVoltage, 3);
  Serial.println(" V");
  Serial.println("==========================================");
  Serial.println();
  
  // Setup timers
  timer.setInterval(1000L, readCurrentSensor);
  timer.setInterval(10000L, checkConnection);  // Check connection every 10 seconds
}

void loop() {
  Blynk.run();
  timer.run();
}
