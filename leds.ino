#include <Arduino.h>
#include <Arduino_RouterBridge.h>

const int LED1_PIN = 2; // D2 - Temperatura (> 22.0)
const int LED2_PIN = 3; // D3 - Humedad Ambiente (> 50.0)
const int LED3_PIN = 4; // D4 - Luminosidad LDR (> 250.0)
const int LED4_PIN = 5; // D5 - Humedad Suelo (> 200.0)

void set_leds(bool l1, bool l2, bool l3, bool l4) {
  digitalWrite(LED1_PIN, l1 ? HIGH : LOW);
  digitalWrite(LED2_PIN, l2 ? HIGH : LOW);
  digitalWrite(LED3_PIN, l3 ? HIGH : LOW);
  digitalWrite(LED4_PIN, l4 ? HIGH : LOW);
}

void setup() {
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  pinMode(LED4_PIN, OUTPUT);

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  digitalWrite(LED3_PIN, LOW);
  digitalWrite(LED4_PIN, LOW);

  Bridge.begin();
  Bridge.provide("set_leds", set_leds);
}

void loop() {
  delay(100);
}