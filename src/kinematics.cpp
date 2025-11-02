#include "kinematics.h"
#include "joint_manager.h"
#include <math.h>

void initKinematics(uint8_t numJoints) {
  Serial.println("[Kinematics] Initialized for " + String(numJoints) + " joints.");
}

// Simple Forward Kinematics for 2-DOF planar arm
Pose computeForwardKinematics(float jointAngles[], uint8_t numJoints) {
  Pose pose = {0, 0, 0, 0, 0, 0};

  if (numJoints >= 2) {
    float L1 = 100.0; // mm
    float L2 = 100.0; // mm
    float theta1 = radians(jointAngles[0]);
    float theta2 = radians(jointAngles[1]);

    pose.x = L1 * cos(theta1) + L2 * cos(theta1 + theta2);
    pose.y = L1 * sin(theta1) + L2 * sin(theta1 + theta2);
  }

  return pose;
}

// Simple Inverse Kinematics for 2-DOF planar arm
bool computeInverseKinematics(Pose target, float jointAnglesOut[], uint8_t numJoints) {
  if (numJoints < 2) return false;

  float L1 = 100.0, L2 = 100.0;
  float x = target.x, y = target.y;

  float D = (x * x + y * y - L1 * L1 - L2 * L2) / (2 * L1 * L2);
  if (fabs(D) > 1.0) return false; // unreachable position

  float theta2 = atan2(sqrt(1 - D * D), D);
  float theta1 = atan2(y, x) - atan2(L2 * sin(theta2), L1 + L2 * cos(theta2));

  jointAnglesOut[0] = degrees(theta1);
  jointAnglesOut[1] = degrees(theta2);
  return true;
}

void moveLimbToPose(Pose targetPose) {
  float jointAngles[2];
  if (computeInverseKinematics(targetPose, jointAngles, 2)) {
    setJointTarget(0, jointAngles[0]);
    setJointTarget(1, jointAngles[1]);
    Serial.println("[Kinematics] Moving limb to pose.");
  } else {
    Serial.println("[Kinematics] Target unreachable!");
  }
}

void updateLimbMotion() {
  updateAllJoints();
}
