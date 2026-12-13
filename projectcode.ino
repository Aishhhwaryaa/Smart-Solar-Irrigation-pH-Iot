#define BLYNK_TEMPLATE_ID "TMPL3v5lynh_x"
#define BLYNK_TEMPLATE_NAME "agriculture project"
#define BLYNK_AUTH_TOKEN "0q4BzjmlIGqJpEang5cZK4jlIOFHRxQQ"

#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// ==========================================
// WIFI
// ==========================================
char ssid[] = "YOUR WIFI";
char pass[] = "YOUR PASSWORD";

// ==========================================
// LCD
// ==========================================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==========================================
// SERVO
// ==========================================
Servo solarServo;
#define SERVO_PIN 18

// ==========================================
// LDR SENSORS
// ==========================================
#define EAST_LDR 35
#define WEST_LDR 34

// ==========================================
// PH SENSOR
// ==========================================
#define PH_PIN 32

// ==========================================
// DHT11
// ==========================================
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

float temperatureC = 0.0;
float humidity = 0.0;

// ==========================================
// SOIL MOISTURE
// ==========================================
#define SOIL_PIN 33

// ==========================================
// PUMP RELAY
// ==========================================
#define RELAY_PIN 26

#define RELAY_ON LOW
#define RELAY_OFF HIGH

// ==========================================
// SOLAR TRACKER SETTINGS
// ==========================================
int servoAngle = 90;
int minAngle = 20;
int maxAngle = 160;

int tolerance = 40;
int stepSize = 3;
int moveDelay = 80;

// ==========================================
// PH VARIABLES
// ==========================================
float phVoltage = 0.0;
float pHValue = 0.0;
int phRaw = 0;

// ==========================================
// SOIL VARIABLES
// ==========================================
int soilRaw = 0;
int soilMoisture = 0;

int soilDryValue = 4095;
int soilWetValue = 1500;

bool pumpState = false;

// ==========================================
// LCD PAGE CONTROL
// ==========================================
int lcdPage = 0;
unsigned long lastLCDChange = 0;
const unsigned long lcdInterval = 2500;

// ==========================================
// SETUP
// ==========================================
void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  analogSetPinAttenuation(PH_PIN, ADC_11db);
  analogSetPinAttenuation(EAST_LDR, ADC_11db);
  analogSetPinAttenuation(WEST_LDR, ADC_11db);
  analogSetPinAttenuation(SOIL_PIN, ADC_11db);

  // ========================================
  // LCD SETUP
  // ========================================
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Solar Tracker");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();

  // ========================================
  // DHT11 SETUP
  // ========================================
  dht.begin();

  // ========================================
  // RELAY SETUP
  // ========================================
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // ========================================
  // SERVO SETUP
  // ========================================
  solarServo.attach(SERVO_PIN);
  solarServo.write(servoAngle);

  delay(1000);

  // ========================================
  // BLYNK CONNECTION
  // ========================================
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Blynk Connected");
  delay(1000);
  lcd.clear();

  Serial.println("======================================");
  Serial.println("SOLAR TRACKER + WATER MONITORING");
  Serial.println("DHT11 TEMPERATURE & HUMIDITY");
  Serial.println("AUTOMATIC PUMP CONTROL");
  Serial.println("PUMP ON NOTIFICATION ENABLED");
  Serial.println("======================================");
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {

  Blynk.run();

  // ========================================
  // 1. LDR READINGS
  // ========================================
  int eastValue = analogRead(EAST_LDR);
  int westValue = analogRead(WEST_LDR);

  // ========================================
  // 2. SOLAR TRACKER
  // ========================================
  Serial.print("East LDR: ");
  Serial.print(eastValue);

  Serial.print(" | West LDR: ");
  Serial.print(westValue);

  Serial.print(" | Servo Angle: ");
  Serial.println(servoAngle);

  if (eastValue > westValue + tolerance) {

    if (servoAngle < maxAngle) {

      servoAngle += stepSize;

      if (servoAngle > maxAngle)
        servoAngle = maxAngle;

      solarServo.write(servoAngle);
      delay(moveDelay);
    }

    Serial.println("Tracking EAST");
  }

  else if (westValue > eastValue + tolerance) {

    if (servoAngle > minAngle) {

      servoAngle -= stepSize;

      if (servoAngle < minAngle)
        servoAngle = minAngle;

      solarServo.write(servoAngle);
      delay(moveDelay);
    }

    Serial.println("Tracking WEST");
  }

  else {
    Serial.println("SUN CENTERED - STOP");
  }

  // ========================================
  // 3. PH SENSOR
  // ========================================
  long phSum = 0;

  for (int i = 0; i < 20; i++) {
    phSum += analogRead(PH_PIN);
    delay(10);
    Blynk.run();
  }

  phRaw = phSum / 20;

  phVoltage = phRaw * (3.3 / 4095.0);

  pHValue = 7.0 + ((2.5 - phVoltage) / 0.18);

  pHValue = constrain(pHValue, 0.0, 14.0);

  String waterStatus;

  if (pHValue > 8.0) {
    waterStatus = "ALKALINE";
  }
  else if (pHValue < 5.7) {
    waterStatus = "ACIDIC";
  }
  else {
    waterStatus = "NORMAL";
  }

  // ========================================
  // 4. DHT11 TEMPERATURE + HUMIDITY
  // ========================================
  float newHumidity = dht.readHumidity();
  float newTemperature = dht.readTemperature();

  if (!isnan(newHumidity) && !isnan(newTemperature)) {
    humidity = newHumidity;
    temperatureC = newTemperature;
  }
  else {
    Serial.println("DHT11 READ ERROR");
  }

  // ========================================
  // 5. SOIL MOISTURE
  // ========================================
  soilRaw = analogRead(SOIL_PIN);

  soilMoisture = map(
    soilRaw,
    soilDryValue,
    soilWetValue,
    0,
    100
  );

  soilMoisture = constrain(soilMoisture, 0, 100);

  String soilStatus;

  if (soilMoisture < 30) {
    soilStatus = "DRY";
  }
  else if (soilMoisture < 60) {
    soilStatus = "MODERATE";
  }
  else {
    soilStatus = "WET";
  }

  // ========================================
  // 6. AUTOMATIC PUMP CONTROL
  // ========================================

  // PUMP ON
  if (soilMoisture < 30 && pumpState == false) {

    pumpState = true;
    digitalWrite(RELAY_PIN, RELAY_ON);

    Serial.println("PUMP ON - SOIL DRY");

    // BLYNK NOTIFICATION
    Blynk.logEvent(
      "pump_on",
      "Soil is dry! Pump ON. Soil moisture: " +
      String(soilMoisture) + "%"
    );
  }

  // PUMP OFF
  else if (soilMoisture >= 40 && pumpState == true) {

    pumpState = false;
    digitalWrite(RELAY_PIN, RELAY_OFF);

    Serial.println("PUMP OFF - MOISTURE SUFFICIENT");
  }

  // ========================================
  // 7. LCD DISPLAY
  // ========================================
  if (millis() - lastLCDChange >= lcdInterval) {

    lastLCDChange = millis();

    lcdPage++;

    if (lcdPage > 2)
      lcdPage = 0;

    lcd.clear();

    // PAGE 1: pH
    if (lcdPage == 0) {

      lcd.setCursor(0, 0);
      lcd.print("pH:");
      lcd.print(pHValue, 2);

      lcd.setCursor(0, 1);
      lcd.print("Water:");
      lcd.print(waterStatus);
    }

    // PAGE 2: TEMPERATURE + SOIL
    else if (lcdPage == 1) {

      lcd.setCursor(0, 0);
      lcd.print("Temp:");
      lcd.print(temperatureC, 1);
      lcd.print((char)223);
      lcd.print("C");

      lcd.setCursor(0, 1);
      lcd.print("Soil:");
      lcd.print(soilMoisture);
      lcd.print("% ");
      lcd.print(soilStatus);
    }

    // PAGE 3: PUMP + HUMIDITY
    else if (lcdPage == 2) {

      lcd.setCursor(0, 0);
      lcd.print("Pump:");
      lcd.print(pumpState ? "ON" : "OFF");

      lcd.setCursor(0, 1);
      lcd.print("Humidity:");
      lcd.print(humidity, 0);
      lcd.print("%");
    }
  }

  // ========================================
  // 8. SERIAL MONITOR
  // ========================================
  Serial.println();
  Serial.println("========== SENSOR DATA ==========");

  Serial.print("pH ADC        : ");
  Serial.println(phRaw);

  Serial.print("pH Voltage    : ");
  Serial.print(phVoltage, 3);
  Serial.println(" V");

  Serial.print("pH Value      : ");
  Serial.println(pHValue, 2);

  Serial.print("Water Status  : ");
  Serial.println(waterStatus);

  Serial.print("Temperature   : ");
  Serial.print(temperatureC, 1);
  Serial.println(" C");

  Serial.print("Humidity      : ");
  Serial.print(humidity, 1);
  Serial.println(" %");

  Serial.print("Soil ADC      : ");
  Serial.println(soilRaw);

  Serial.print("Soil Moisture : ");
  Serial.print(soilMoisture);
  Serial.println(" %");

  Serial.print("Soil Status   : ");
  Serial.println(soilStatus);

  Serial.print("Pump Status   : ");
  Serial.println(pumpState ? "ON" : "OFF");

  Serial.print("Servo Angle   : ");
  Serial.println(servoAngle);

  Serial.println("==============================");

  delay(1000);
  Blynk.run();
}