# 🤖 Humanoid Robot: Embedded Joint Flexibility & Force Feedback

![Humanoid Robot Joint Flexibility](./image/The-shadow-dexterous-hand.png)

## Overview

This project implements an embedded control system for humanoid robot joints with real-time force feedback and torque-based safety control. Each joint includes a local MCU (ESP32) managing torque sensors, motor control, and communication with a central CPU for coordinated motion.

The goal is to provide human-like joint flexibility, collision safety, and smooth adaptive movements — essential for safe human-robot interaction.

## 🧩 System Architecture

Main CPU (High-Level Controller):
Runs kinematics, gait, and posture planning. Sends target joint angles to the ESP32 joint controllers.

ESP32 Joint Controller:
Handles real-time torque feedback, PID position control, and communication with the main CPU.

Sensors & Actuators:

Torque/strain sensors for force measurement.

Servo/DC motors with feedback.

Optional IMUs for limb balance.

## 🪛 Hardware Components

| Component                             | Description                     |
| ------------------------------------- | ------------------------------- |
| ESP32                                 | Main MCU for each joint cluster |
| Motor Driver (e.g., Cytron / BTS7960) | Controls torque output          |
| Torque Sensor / Strain Gauge          | Measures joint load             |
| UART / CAN Bus                        | Communication with main CPU     |
| Power Supply (12V–24V)                | Motor and logic power           |
| Optional IMU                          | Balance and gait control        |

## ⚙️ Firmware Modules

| Module            | File                     | Description                         |
| ----------------- | ------------------------ | ----------------------------------- |
| **Joint Control** | `joint_control.h / .cpp` | PID control for position and torque |
| **Torque Sensor** | `torque_sensor.h / .cpp` | Reads strain or torque sensor data  |
| **Motor Driver**  | `motor_driver.h / .cpp`  | Sends PWM and direction signals     |
| **Comms**         | `comms.h / .cpp`         | UART or CAN communication layer     |
| **Safety**        | `safety.h / .cpp`        | Torque and position safety handling |
| **Config**        | `config.h`               | Pin mappings and constants          |
| **Joint Manager** | `joint_manager.h / .cpp` | Coordinates multiple joints         |
| **Kinematics**    | `kinematics.h / .cpp`    | Calculates limb motion and posture  |
| **Diagnostics**   | `diagnostics.h / .cpp`   | Logs performance and fault codes    |

## 🧠 Control Loop

Loop Frequency: 1–2 kHz

Feedback: Torque and position

Protection: Immediate stop on overload or communication loss

## 🔁 Control Flow Diagram

```
                ┌───────────────────────────────────────┐
                │               SYSTEM START            │
                │ (ESP32 Power ON / Firmware Boot)      │
                └───────────────────────────────────────┘
                                   │
                                   ▼
                ┌───────────────────────────────────-─┐
                │        INITIALIZATION PHASE         │
                │-------------------------------------│
                │ • initTorqueSensor()                │
                │ • initMotorDriver()                 │
                │ • initComms()                       │
                │ • initSafety()                      │
                │ • initJointManager(numJoints)       │
                │ • initKinematics(numJoints)         │
                │ • initDiagnostics()                 │
                └───────────────────────────────────-─┘
                                   │
                                   ▼
                        ┌────────────────────┐
                        │ MAIN CONTROL LOOP  │
                        │ (runs every 0.5ms) │
                        └────────────────────┘
                                   │
                                   ▼
       ┌─────────────────────────────────────────────────────┐
       │                 JOINT MANAGER LOOP                  │
       │-----------------------------------------------------│
       │ For each joint:                                     │
       │   1. Read joint position (encoder)                  │
       │   2. Read torque sensor                             │
       │   3. updateControlLoop() → PID torque/position ctrl │
       │   4. Safety check per joint                         │
       │   5. Update jointArray[i] (position, torque)        │
       └─────────────────────────────────────────────────────┘
                                 │
                                 ▼
       ┌─────────────────────────────────────────────────────┐
       │                 KINEMATICS MODULE                   │
       │-----------------------------------------------------│
       │  • computeForwardKinematics(jointAngles[]) → Pose   │
       │  • computeInverseKinematics(Pose target) → Angles   │
       │  • moveLimbToPose() updates joint targets           │
       └─────────────────────────────────────────────────────┘
                                 │
                                 ▼
       ┌─────────────────────────────────────────────────────┐
       │                 COMMUNICATION MODULE                │
       │-----------------------------------------------------│
       │  • sendJointData() → Transmit angles & torque       │
       │  • receiveCommands() → Target positions or Pose     │
       │  • Optional: link to main CPU via UART / CAN        │
       └─────────────────────────────────────────────────────┘
                                 │
                                 ▼
       ┌─────────────────────────────────────────────────────┐
       │                 SAFETY & DIAGNOSTICS                │
       │-----------------------------------------------------│
       │  • checkSafetyLimits()                              │
       │  • If over-torque → stopMotor() & setFault()        │
       │  • logJointData() to Serial/SD                      │
       │  • checkSystemHealth() for sensor/comms faults      │
       └─────────────────────────────────────────────────────┘
                                 │
                                 ▼
       ┌─────────────────────────────────────────────────────┐
       │               FAULT HANDLING ROUTINE                │
       │-----------------------------------------------------│
       │  IF Fault Detected:                                 │
       │    → emergencyStopAll()                             │
       │    → printFault(code)                               │
       │    → Wait for reset or clearFaults()                │
       └─────────────────────────────────────────────────────┘
                                 │
                                 ▼
                  ┌───────────────────────────────┐
                  │ RETURN TO MAIN CONTROL LOOP   │
                  │  (Real-time repeat, 1–2 kHz)  │
                  └───────────────────────────────┘
```

## 📡 Communication Interface

| Protocol     | Purpose                         |
| ------------ | ------------------------------- |
| UART / CAN   | Command + Feedback              |
| CMD → Joint  | Desired position or torque      |
| DATA ← Joint | Actual torque, position, status |

## 🧩 Advanced Features

- Force Feedback (Haptics): Smooth interaction, e.g., handshake or gripping.

- Adaptive Gait: Adjusts leg joints dynamically based on load.

- Safety Cutoff: Immediate motor stop when unsafe torque detected.

- Calibration Mode: Torque sensor and position offset learning.

## 🧾 Logging & Diagnostics

Diagnostics module provides:

- Real-time joint data logging.

- Fault code tracking.

- Sensor and actuator health monitoring.

Logs can be sent over UART or stored to SPIFFS/SD for analysis.

## 🧪 Testing

| Test Type       | Purpose                             |
| --------------- | ----------------------------------- |
| Mechanical Test | Verify durability and load capacity |
| Human Safety    | Validate emergency response         |
| Motion Accuracy | Ensure smooth coordinated movement  |

## 🚀 Deployment

Flash ESP32 using Arduino IDE.

Calibrate sensors (calibrateTorqueSensor(), calibrateJoint()).

Connect to main CPU via UART/CAN.

Tune PID gains for stable torque response.

## 🧰 Tools Used

Arduino IDE (ESP32 core)

Proteus / Gazebo for simulation

GitHub / GCP Cloud Run for deployment & data management

## 📜 License

Open-source under MIT License.
You may use or modify this project for educational or research purposes.
