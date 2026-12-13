// Created by Michael Simms

#include <ArduinoJson.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "time.h"
#include "arduino_secrets.h"

// The "pin" for the onboard LED.
const int LED = 2;

// These are the pins for the reed sensors.
const int REED_SENSOR1_PIN = 18;
const int REED_SENSOR2_PIN = 19;

int g_reedSensor1State = 0; // default to low
int g_reedSensor2State = 0; // default to low
int g_reedSensor1Count = 0;
int g_reedSensor2Count = 0;

// Eastern US timezone, including daylight saving time
const char* TIMEZONE = "EST5EDT,M3.2.0/2,M11.1.0/2";

// Function prototypes
void blink(int num_blinks);
void connectWiFi();
void update_counts();

/// @function blink
/// Blinks the LED the specified number of times, once per second.
void blink(int num_blinks) {
  for (int i = 0; i < num_blinks; ++i) {
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
  }
}

/// @function connectWiFi
void connectWiFi() {
  Serial.print("[INFO] Connecting to Wi-Fi");
  WiFi.begin(SECRET_SSID, SECRET_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("[INFO] Wi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Get time from NTP.
  configTime(0, 0, "pool.ntp.org");
  Serial.println("[INFO] Time synchronized!");

  // Set local timezone.
  setenv("TZ", TIMEZONE, 1);
  tzset();
}

/// @function send_counts
void send_counts() {
}

/// @function update_counts
void update_counts() {
  // Check reed sensor 1
  int state = digitalRead(REED_SENSOR1_PIN);
  if (state != g_reedSensor1State) {

    // If the state just changed to a closed circuit
    if (state == 1) {
      ++g_reedSensor1Count;
    }
    g_reedSensor1State = state;
  }

  // Check reed sensor 2
  digitalRead(REED_SENSOR2_PIN);
  if (state != g_reedSensor2State) {

    // If the state just changed to a closed circuit
    if (state == 1) {
      ++g_reedSensor2Count;
    }
    g_reedSensor2State = state;
  }
}

void setup() {
  // Initialize the serial port.
  Serial.begin(115200);

  // Connect to Wifi and retrieve the latest settings, if any.
  connectWiFi();
}

void loop() {
  // Check the reed sensors.
  update_counts();

  // Periodically send updates.
  send_counts();

  delay(100);
}
