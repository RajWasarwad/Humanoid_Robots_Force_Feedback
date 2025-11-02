#include "config.h"
#include "joint_control.h"
#include "comms.h"
#include "safety.h"
#include "torque_sensor.h"
#include "motor_driver.h"

#include "joint_manager.h"
#include "kinematics.h"
#include "diagnostics.h"

void setup()
{
  Serial.begin(115200);

  initTorqueSensor();
  initMotorDriver();
  initComms();
  initSafety();

  initJointManager(2); // Example: 2 joints
  initKinematics(2);
  initDiagnostics();

  calibrateJoint(); // Zero position, torque offset, etc.
}

void loop()
{
  receiveCommands(); // Listen for new commands from master

  Pose target = {150, 80, 0, 0, 0, 0};
  moveLimbToPose(target);
  updateLimbMotion();
  checkSystemHealth();
  logJointData();

  delayMicroseconds(500); // ~2 kHz loop rate
}
