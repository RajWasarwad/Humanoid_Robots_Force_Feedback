#include "torque_sensor.h"
#include "config.h"
#include <Arduino.h>

float torqueOffset = 0;

void initTorqueSensor() {
  // e.g., HX711 or analog input initialization
  pinMode(TORQUE_SENSOR_PIN, INPUT);
}

float getTorque() {
  int raw = analogRead(TORQUE_SENSOR_PIN);
  float torque = (raw - torqueOffset) * TORQUE_SCALE;
  return torque;
}

void calibrateTorqueSensor() {
  // Take multiple samples at rest to find offset
  long sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += analogRead(TORQUE_SENSOR_PIN);
    delay(10);
  }
  torqueOffset = sum / 100;
}
