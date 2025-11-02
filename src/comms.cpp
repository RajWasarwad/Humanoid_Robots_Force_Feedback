#include "comms.h"
#include "config.h"
#include "joint_control.h"
#include <Arduino.h>

void initComms() {
  Serial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);
}

void sendJointData(float currentPos, float currentTorque) {
  Serial.print(currentPos);
  Serial.print(",");
  Serial.print(currentTorque);
  Serial.println();
}

void receiveCommands() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    targetPos = cmd.toFloat();
  }
}
