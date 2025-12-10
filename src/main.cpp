#include <Arduino.h>
#include <WiFiManager.hpp>

WiFiManager wifi;

void setup() {
  Serial.begin(115200);
  wifi.begin();
}

void loop() {
  wifi.printStatus();
  delay(2000);
}
