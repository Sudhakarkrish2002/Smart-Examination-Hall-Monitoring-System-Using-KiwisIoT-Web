#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <SPI.h>
#include <MFRC522.h>
#include <DHT.h>

// ================= WIFI CONFIGURATION =================

const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Dashboard Topic ID
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// ================= RFID CONFIGURATION =================

#define RFID_SS_PIN   D8
#define RFID_RST_PIN  D3

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// ================= DHT11 CONFIGURATION =================

#define DHT_PIN D4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

// ================= PIR CONFIGURATION =================

#define PIR_PIN D1

// ================= ULTRASONIC CONFIGURATION =================

#define TRIG_PIN D2
#define ECHO_PIN D0

// ================= TIMING =================

unsigned long lastSensorUpdate = 0;
const unsigned long SENSOR_INTERVAL = 2000;

// ================= SENSOR VARIABLES =================

float temperature = 0;
float humidity = 0;
float distance = 0;

bool motionDetected = false;

// =====================================================
// READ ULTRASONIC DISTANCE
// =====================================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distanceValue = duration * 0.0343 / 2.0;

  return distanceValue;
}

// =====================================================
// READ DHT11
// =====================================================

void readDHTSensor() {

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (!isnan(temp) && !isnan(hum)) {

    temperature = temp;
    humidity = hum;

    Serial.println();
    Serial.println("===== DHT11 DATA =====");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // KiwisIoT Channels
    kiwisiot.send("0", String(temperature));
    kiwisiot.send("1", String(humidity));

  } else {

    Serial.println("DHT11 reading failed");
  }
}

// =====================================================
// READ ULTRASONIC SENSOR
// =====================================================

void readUltrasonicSensor() {

  distance = readDistance();

  Serial.println();
  Serial.println("===== DISTANCE DATA =====");

  if (distance >= 0) {

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // KiwisIoT Channel 2
    kiwisiot.send("2", String(distance, 2));

  } else {

    Serial.println("Ultrasonic sensor reading failed");
  }
}

// =====================================================
// READ PIR SENSOR
// =====================================================

void readPIRSensor() {

  motionDetected = digitalRead(PIR_PIN);

  Serial.println();
  Serial.println("===== PIR DATA =====");

  if (motionDetected) {

    Serial.println("Motion Detected");

  } else {

    Serial.println("No Motion");
  }

  // KiwisIoT Channel 3
  kiwisiot.send("3", motionDetected ? "1" : "0");
}

// =====================================================
// RFID CARD SCANNING
// =====================================================

void scanRFID() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String cardUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      cardUID += "0";
    }

    cardUID += String(rfid.uid.uidByte[i], HEX);
  }

  cardUID.toUpperCase();

  Serial.println();
  Serial.println("===== RFID CARD SCANNED =====");

  Serial.print("Card UID: ");
  Serial.println(cardUID);

  // KiwisIoT Channel 4
  kiwisiot.send("4", cardUID);

  // Stop RFID communication
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("=================================");
  Serial.println("SMART EXAMINATION HALL MONITORING");
  Serial.println("=================================");

  // Ultrasonic pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // PIR
  pinMode(PIR_PIN, INPUT);

  // DHT11
  dht.begin();

  // RFID
  SPI.begin();
  rfid.PCD_Init();

  Serial.println("RFID Initialized");
  Serial.println("DHT11 Initialized");
  Serial.println("PIR Initialized");
  Serial.println("Ultrasonic Initialized");

  // KiwisIoT initialization
  Serial.println();
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized");

  Serial.println();
  Serial.println("System Ready");
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  // Scan RFID continuously
  scanRFID();

  // Periodic sensor updates
  if (millis() - lastSensorUpdate >= SENSOR_INTERVAL) {

    lastSensorUpdate = millis();

    readDHTSensor();
    readUltrasonicSensor();
    readPIRSensor();

    Serial.println();
    Serial.println("---------------------------------");
  }
