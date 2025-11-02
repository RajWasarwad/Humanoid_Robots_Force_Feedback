#include "joint_control.h"
#include "torque_sensor.h"
#include "motor_driver.h"
#include "safety.h"
#include "config.h"
#include "comms.h"

float targetPos = 0;
float currentPos = 0;
float currentTorque = 0;
float controlOutput = 0;

// PID parameters
float Kp = 1.2, Ki = 0.0, Kd = 0.05;
float prevError = 0, integral = 0;

void updateControlLoop() {
  currentTorque = getTorque();
  currentPos = getJointPosition();

  sendJointData(currentPos, currentTorque);  // Send joint angle & torque to main CPU


  // Safety check: stop if torque too high
  if (isTorqueUnsafe(currentTorque)) {
    stopMotor();
    return;
  }

  // Compute control error
  float error = targetPos - currentPos;
  integral += error;
  float derivative = error - prevError;

  controlOutput = Kp * error + Ki * integral + Kd * derivative;

  setMotorTorque(controlOutput);
  prevError = error;
}
