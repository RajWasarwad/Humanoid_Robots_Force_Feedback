#pragma once
#include <Arduino.h>
#include "joint_manager.h"
#include "torque_sensor.h"
#include "safety.h"

// === Enumerations ===
enum FaultCode {
  FAULT_NONE = 0,
  FAULT_OVERTORQUE,
  FAULT_COMMS_TIMEOUT,
  FAULT_SENSOR_ERROR,
  FAULT_EMERGENCY_STOP
};

// === Function Prototypes ===
void initDiagnostics();
void logJointData();
void checkSystemHealth();
void setFault(FaultCode code);
FaultCode getLastFault();
void clearFaults();
void printFault(FaultCode code);

// === Variables ===
extern FaultCode currentFault;
extern unsigned long lastLogTime;
