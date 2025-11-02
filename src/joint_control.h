#pragma once

// === Control Parameters ===
extern float targetPos;
extern float currentPos;
extern float currentTorque;
extern float controlOutput;

// === PID Parameters ===
extern float Kp, Ki, Kd;

// === Function Prototypes ===
void updateControlLoop();
void calibrateJoint();
float getJointPosition();  // (Stub for encoder reading)
