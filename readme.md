# DIY Quad Drone Flight Controller

> A custom quadcopter built from scratch as a personal embedded systems project. The goal is to design both the hardware and firmware while gaining practical experience in real-time control systems, sensor processing, PCB design, and wireless communication.

## Overview

This project is a DIY quadcopter based on an STM32 flight controller and an ESP32 communication module.

Instead of using existing flight controller firmware such as Betaflight or ArduPilot, the control software is being developed from scratch to better understand every part of the system, from sensor acquisition to motor control.

The project is currently capable of taking off and maintaining basic attitude stabilization. Development is ongoing with the goal of improving flight performance and implementing additional autonomous features.

---

## Features

### Flight Control

* PID attitude controller
* Custom motor mixer
* Madgwick filter
* IMU calibration
* Arming / Disarming logic
* Failsafe implementation
* Stabilization

### Communication

* Wi-Fi communication using ESP32-C3
* UDP control server
* UART communication between ESP32 and STM32
* Remote control through a custom web interface

### Ground Station

The project includes a lightweight web application that allows:

* Arm / Disarm
* Emergency Stop
* IMU Calibration
* Real-time control inputs
* Input logging on the server

---

## Hardware

### Main MCU

* STM32F411CEU6 black pill ( only chip at custom PCB in future) 

### Wireless MCU

* ESP32-C3 (currently Super Mini module)
* Future custom PCB: ESP32-C3-WROOM-02

### Sensors

* BMI160 IMU (Magnitometer in future to control height of drone)

### Power

* 1S LiPo Battery
* Dual ME6211C33 3.3V regulators

### Motors

* 4× Coreless 720 motors
* AO3400 MOSFET motor drivers

---

## Custom PCB (In Progress)

[![Documentation](files/pdf-preview.png)](files/schemeCOLOR.pdf)

The next stage of the project is replacing the development modules with a fully custom PCB designed in KiCad.

The board includes:

* STM32F411CEU
* ESP32-C3-WROOM-02
* BMI160
* Dual voltage regulators
* Programming headers
* Boot and Reset buttons
* External crystal
* Motor driver circuitry
* Schottky diodes (SS14)

The repository will include:

* KiCad project
* Schematic
* PDF schematic
* PCB layout
* 3D renders

---

## Software Architecture

STM32 is responsible for:

* IMU acquisition
* Sensor fusion
* PID control
* Motor mixing
* PWM generation
* Safety logic

ESP32 is responsible for:

* Wi-Fi connectivity
* UDP communication
* UART bridge to STM32

---

## Development Tools

* C
* STM32CubeMX
* GNU Make
* OpenOCD
* ST-Link V2
* KiCad
* Git
* Multimeter 

---

## Current Status

✔ Drone can take off

✔ Horizon stabilization implemented

✔ Wireless control via Wi-Fi

✔ Custom web interface

✔ Custom control firmware

🚧 Custom PCB in development

🚧 Flight tuning and PID optimization

🚧 Improved stabilization algorithms

---

## Project Motivation

This project was started to gain hands-on experience with embedded systems beyond simple microcontroller applications.

It combines firmware development, electronics design, communication protocols, control algorithms, debugging, and hardware integration into one complete system.

The primary goal is learning, experimenting, and continuously improving engineering skills while building a fully functional quadcopter from the ground up.

---

## Skills Demonstrated

* 3d model of drone frame (based on Mark4), from composite material (aluminium on sides, fiberglass with resin between) 3mm
* 3dsMax model convert by edges to CAD
* Embedded C
* STM32 development
* Interrupts, clock, PWM 
* ESP32 development
* FreeRTOS, Wi-Fi
* PCB design with KiCad
* IMU integration
* SPI communication
* UART communication
* PWM motor control
* UDP networking
* PID control
* Real-time debugging
* Hardware bring-up
* Embedded system integration
* Soldering components

---

## Future Plans

* Complete custom PCB
* Improve attitude stabilization
* Add telemetry visualization
* PID tuning interface
* Battery monitoring
* Flight data recording
* Better filtering and control algorithms
* Autonomous flight experiments
* 3d printed plastic frame

---

This project is developed as a learning platform to improve my embedded engineering skills and deepen my understanding of flight control systems, electronics, and real-time firmware development.

## General software parameters
* Crystal resonator(STM32 HSE) 25MHz
* Web page WS 10Hz
* UDP server 10Hz
* PWM 10kHz
* BMI160 500Hz 


## List of all components used now
* STM32F411CEU6 Black Pill
* ESP-32-C3-super-mini board
* BMI160 board
* ME6211C33 sot-23 2x
* AO3400 sot-23 4x
* Coreless motor 720 4x
* Perfboards, sot23 adapters 6x
* Custom drone frame
* 1S LiPo Gaoneng 550mAh 100C HV(4.35V)
* Prop Gemfan 45mm (1mm shaft) 4x
* Capacitors: 470uF 16V
             470uF 16V Low ESR
             100nF ceramic 2x
             47uF 16V  2x
* Resistors: 1k (BMI160 CS pull-up) 
             10k  4x (AO3400 gate pull-down)
* BT2.0 pair connector
* TP4056 module 
* 28 AWG 18 AWG wire cables
* Nylon bolts 16x
* 8 M3x15mm aluminium stands
* Solder iron and etc.

## Album
<img src="files/drone1.jpg">
<img src="files/drone2.jpg">
<img src="files/drone3.jpg">
<img src="files/web_ui1.jpg">
<img src="files/web_ui2.jpg">
<img src="files/3ds.png">
<img src="files/coral.png">
<img src="files/server-record.png">
---
