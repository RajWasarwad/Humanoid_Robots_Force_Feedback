#include "motor_driver.h"
#include "config.h"
#include <Arduino.h>

void initMotorDriver() {
  ledcAttach(MOTOR_PWM_PIN, 20000, 10);
}

void setMotorTorque(float torqueCmd) {
  // Map torque command to PWM output
  int pwmVal = constrain(map(torqueCmd, -MAX_TORQUE, MAX_TORQUE, 0, 1023), 0, 1023);
  ledcWrite(0, pwmVal);
}

void stopMotor() {
  ledcWrite(0, 512); // Neutral (no torque)
}
