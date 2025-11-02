#pragma once
#include "motor_driver.h"
// === Safety Checks ===
void initSafety();
bool isTorqueUnsafe(float torque);
void checkSafetyLimits();
