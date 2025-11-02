#pragma once
#include <Arduino.h>
#include "joint_manager.h"

// === Data Structures ===
struct Pose {
  float x;
  float y;
  float z;
  float roll;
  float pitch;
  float yaw;
};

// === Function Prototypes ===
// Initialization
void initKinematics(uint8_t numJoints);

// Forward Kinematics: joint angles → end-effector position
Pose computeForwardKinematics(float jointAngles[], uint8_t numJoints);

// Inverse Kinematics: desired position → joint angles
bool computeInverseKinematics(Pose target, float jointAnglesOut[], uint8_t numJoints);

// Motion Planning
void moveLimbToPose(Pose targetPose);
void updateLimbMotion();
