#include <Arduino.h>
#include <WiFi.h>
#include "BluetoothSerial.h"

// Check if Bluetooth configs are enabled
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` and enable it
#endif

// Bluetooth Serial object
BluetoothSerial SerialBT;

// GPIO where LED is connected
const int ledPin = 25;

// Variables for messages
String message = "";
char incomingChar;

// Timer variables
unsigned long previousMillis = 0;
const long interval = 10000; // every 10s

void setup() {
  Serial.begin(115200);

  // Show MAC Address
  Serial.print("\nDefault ESP32 MAC Address: ");
  Serial.println(WiFi.macAddress());

  // Setup LED
  pinMode(ledPin, OUTPUT);

  // Start Bluetooth
  SerialBT.begin("ESP32_TP"); // Name of your ESP32
  Serial.println("Bluetooth device started, you can now pair it!");
}

void loop() {
  unsigned long currentMillis = millis();

  // Example: periodic event (every 10 seconds)
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    Serial.println("Timer event (you can add more actions here)");
  }

  // Read received Bluetooth messages
  if (SerialBT.available()) {
    incomingChar = SerialBT.read();
    if (incomingChar != '\n') {
      message += String(incomingChar);
    } else {
      message = "";
    }
    Serial.write(incomingChar);  
  }

  // Control LED according to Bluetooth command
  if (message == "led_on") {
    digitalWrite(ledPin, HIGH);
  }
  else if (message == "led_off") {
    digitalWrite(ledPin, LOW);
  }

  delay(20);
}
