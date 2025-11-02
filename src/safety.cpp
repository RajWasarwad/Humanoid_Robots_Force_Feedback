#include "safety.h"
#include "config.h"
#include <Arduino.h>

bool isTorqueUnsafe(float torque) {
  return (fabs(torque) > MAX_SAFE_TORQUE);
}

void initSafety() {
  pinMode(EMERGENCY_STOP_PIN, INPUT_PULLUP);
}

void checkSafetyLimits() {
  if (digitalRead(EMERGENCY_STOP_PIN) == LOW) {
    stopMotor();
  }
}
