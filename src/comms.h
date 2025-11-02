#pragma once

// === Communication Layer ===
void initComms();
void sendJointData(float currentPos, float currentTorque);
void receiveCommands();

// Optional: structure for organized data
struct JointData {
  float position;
  float torque;
};
