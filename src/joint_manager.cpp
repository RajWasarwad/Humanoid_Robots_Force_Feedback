#include "joint_manager.h"
#include "joint_control.h"
#include "safety.h"
#include "torque_sensor.h"

Joint jointArray[MAX_JOINTS];
uint8_t totalJoints = 0;

void initJointManager(uint8_t numJoints) {
  totalJoints = numJoints;
  for (uint8_t i = 0; i < numJoints; i++) {
    jointArray[i].name = "Joint_" + String(i);
    jointArray[i].targetPos = 0;
    jointArray[i].currentPos = 0;
    jointArray[i].torque = 0;
    jointArray[i].enabled = true;
  }
  Serial.println("[JointManager] Initialized with " + String(numJoints) + " joints.");
}

void updateAllJoints() {
  for (uint8_t i = 0; i < totalJoints; i++) {
    if (jointArray[i].enabled) {
      currentPos = getJointPosition();
      currentTorque = getTorque();
      updateControlLoop();
      jointArray[i].currentPos = currentPos;
      jointArray[i].torque = currentTorque;
    }
  }
}

void setJointTarget(uint8_t jointID, float pos) {
  if (jointID < totalJoints) {
    jointArray[jointID].targetPos = pos;
    targetPos = pos;
  }
}

float getJointPosition(uint8_t jointID) {
  return (jointID < totalJoints) ? jointArray[jointID].currentPos : 0.0;
}

float getJointTorque(uint8_t jointID) {
  return (jointID < totalJoints) ? jointArray[jointID].torque : 0.0;
}

void stopAllJoints() {
  for (uint8_t i = 0; i < totalJoints; i++) {
    stopMotor();
    jointArray[i].enabled = false;
  }
}

void emergencyStopAll() {
  stopAllJoints();
  Serial.println("[Safety] Emergency stop triggered!");
}
