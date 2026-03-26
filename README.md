# Semi-Automated Blind Control System (Embedded Systems)

## Overview

This project consists of the design and implementation of a semi-automated blind control system based on a PIC32 microcontroller.

The system combines manual control, automatic behavior based on environmental conditions, and remote interaction via UART communication, creating a robust embedded solution that integrates hardware and software components.

---

## Objective

The goal of this project is to:

* Develop a real-time embedded system for controlling blinds
* Maintain manual control while adding automation capabilities
* Integrate sensor-based decision making
* Enable communication with external devices via UART
* Design a complete hardware + software architecture

---

## System Description

The system controls a motorized blind and operates under several states:

* Opening
* Closing
* Open
* Closed
* Stopped 

Transitions between states are determined by:

* User input (buttons)
* Light sensor readings
* Limit switches
* UART commands

---

## Key Features

### Manual Control

* Up and down buttons allow direct control
* Logic ensures safe transitions between states

### Automatic Control (Light-Based)

* Light sensor enables automatic opening/closing
* Configurable activation via button
* Threshold-based behavior:

  * Light → open
  * Darkness → close 

### Safety Mechanisms

* Limit switches prevent mechanical overrun
* System stops automatically at upper/lower bounds

### UART Communication

* Real-time monitoring of system state
* Remote command execution:

  * `SUBIR` (open)
  * `BAJAR` (close)
  * Unknown commands handled safely 

---

## Hardware Architecture

The system is built around the **PIC32MX230F064D** microcontroller and includes:

* **Motor driver (L298N)**

  * Direction control (RC6)
  * PWM speed control (RC7)

* **Buttons**

  * Up, Down, Sensor activation

* **Limit switches**

  * Detect end positions (top and bottom)

* **Light sensor (LDR)**

  * Analog input with ADC conversion

* **UART interface**

  * TX (RB7), RX (RB13)

* **LED indicators**

  * System state visualization (opening, closing, light status, etc.) 

---

## Software Architecture

The system follows a modular embedded design:

* `main.c` → Core logic and state machine
* `PWM.c` → Motor control (speed and direction)
* `sensor.c` → Light sensor processing (ADC)
* `UART1.c` → Communication handling
* `Timer4.c` → LED state updates and timing
* `Pic32Ini.c` → System initialization 

### State Machine

The system is driven by a state machine that:

* Processes inputs (buttons, sensors, UART)
* Updates system state
* Controls motor behavior
* Notifies changes via UART

This ensures deterministic and reliable operation in real time.

---

## Control Logic

The system continuously:

1. Reads inputs (buttons, sensors, UART)
2. Detects changes (edge detection)
3. Updates the state machine
4. Controls the motor accordingly
5. Updates LEDs and sends UART messages 

---

## Key Technical Concepts

* Embedded systems programming (C)
* Real-time event handling
* Interrupt-driven design (ADC, UART, Timers)
* PWM motor control
* ADC signal processing
* Finite State Machines (FSM)
* Hardware-software co-design

---

## Limitations

* No persistent state after reset
* No fault detection for sensor failures
* No feedback from motor movement
* UART commands are not secured 

---

## Possible Improvements

* Add non-volatile memory for state persistence
* Implement fault detection and error handling
* Include motor feedback (encoder)
* Develop a wireless interface (IoT integration)
* Improve security for remote commands

---

## Technologies

* C (Embedded)
* MPLAB X IDE
* PIC32 Microcontroller
* UART Communication
* PWM / Timers / ADC

---

## Author

Hugo Raggini Paternain and 
Javier Muñoz Magro
