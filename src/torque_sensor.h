#pragma once

// === Function Prototypes ===
void initTorqueSensor();
float getTorque();
void calibrateTorqueSensor();

// === Variables ===
extern float torqueOffset;
