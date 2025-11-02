#pragma once
#include <Arduino.h>
#include "joint_control.h"
#include "comms.h"
#include "safety.h"

// === Configuration ===
#define MAX_JOINTS 6   // Example: up to 6 joints per limb

// === Data Structures ===
struct Joint {
  String name;
  float targetPos;
  float currentPos;
  float torque;
  bool enabled;
};

// === Function Prototypes ===
void initJointManager(uint8_t numJoints);
void updateAllJoints();
void setJointTarget(uint8_t jointID, float pos);
float getJointPosition(uint8_t jointID);
float getJointTorque(uint8_t jointID);
void stopAllJoints();
void emergencyStopAll();

// === Variables ===
extern Joint jointArray[MAX_JOINTS];
extern uint8_t totalJoints;
