#include "diagnostics.h"
#include "joint_manager.h"
#include "torque_sensor.h"
#include "safety.h"

FaultCode currentFault = FAULT_NONE;
unsigned long lastLogTime = 0;

void initDiagnostics() {
  Serial.println("[Diagnostics] Module initialized.");
}

void logJointData() {
  unsigned long now = millis();
  if (now - lastLogTime > 100) { // log every 100ms
    Serial.print("[Log] ");
    for (uint8_t i = 0; i < totalJoints; i++) {
      Serial.print(jointArray[i].name);
      Serial.print(": Pos=");
      Serial.print(jointArray[i].currentPos, 2);
      Serial.print(" Torque=");
      Serial.print(jointArray[i].torque, 2);
      Serial.print(" | ");
    }
    Serial.println();
    lastLogTime = now;
  }
}

void checkSystemHealth() {
  for (uint8_t i = 0; i < totalJoints; i++) {
    if (isTorqueUnsafe(jointArray[i].torque)) {
      setFault(FAULT_OVERTORQUE);
      emergencyStopAll();
      break;
    }
  }
}

void setFault(FaultCode code) {
  currentFault = code;
  printFault(code);
}

FaultCode getLastFault() {
  return currentFault;
}

void clearFaults() {
  currentFault = FAULT_NONE;
}

void printFault(FaultCode code) {
  Serial.print("[FAULT] ");
  switch (code) {
    case FAULT_NONE: Serial.println("No Faults"); break;
    case FAULT_OVERTORQUE: Serial.println("Over Torque Detected!"); break;
    case FAULT_COMMS_TIMEOUT: Serial.println("Communication Timeout!"); break;
    case FAULT_SENSOR_ERROR: Serial.println("Sensor Error!"); break;
    case FAULT_EMERGENCY_STOP: Serial.println("Emergency Stop Triggered!"); break;
    default: Serial.println("Unknown Fault!"); break;
  }
}
