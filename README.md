# Ground Drone

Autonomous-ready local Wi-Fi controlled ground drone platform with real-time video streaming, browser-based control interface, embedded motor control, and server-side recording/logging.

Designed as a multi-domain engineering project combining embedded systems, networking, backend development, real-time communication, and hardware integration.

---

# Overview

Ground Drone is a custom-built robotic vehicle developed to explore real-time remote control systems using embedded hardware and Java backend technologies.

The project consists of:

- ESP32-CAM for live video streaming
- ESP32 controller for low-level motor and servo control
- Java Spring Boot server for communication and video handling
- Browser-based control interface using WebSockets and virtual joysticks
- Server-side logging and video recording support

The system is designed with modular architecture in mind and can be extended in the future with:

- telemetry
- autonomous navigation
- sensors
- custom PCB
- RTSP/WebRTC streaming
- computer vision

---

# Demo

<div>
    <img style="max-height: 300px" src="pictures/prototype1.png" alt="">
    <img style="max-height: 300px" src="pictures/render1.png" alt="">
    <img style="max-height: 300px" src="pictures/render2.png" alt="">
    <img style="max-height: 300px" src="pictures/render3.png" alt="">
    <img style="max-height: 300px" src="pictures/render4.png" alt="">
    <img style="max-height: 300px" src="pictures/render5.png" alt="">
    <img style="max-height: 300px" src="pictures/render6.png" alt="">
    <img style="max-height: 400px" src="pictures/screenshot1.png" alt="">

</div>
## Planned Demo Content

- Live driving demo
- Real-time video streaming
- Browser control interface
- Embedded electronics overview
- Hardware assembly
- 3D model preview

---

# Features

## Real-Time Remote Control

- Low-latency browser-based control
- Dual joystick interface using nipple.js
- PWM motor control
- Servo steering angle control

## Live Video Streaming

- HTTP video stream from ESP32-CAM
- Real-time monitoring through browser UI
- Local network operation

## Embedded Systems

- ESP32-based controller
- PWM motor driver control
- Servo integration
- UDP communication with server

## Backend Infrastructure

- Java 25
- Spring Boot backend
- WebSocket communication
- File-based logging
- Stream handling and processing

## Engineering & Architecture

- Distributed architecture
- Separation between video, control, and backend systems
- Modular project structure
- Expandable hardware/software design

---

# Project Structure

```text
ground-drone/
│
├── drone3d/
│   └── 3D drone model created in 3ds Max and early prototype
│
├── esp32-cam/
│   └── ESP32-CAM firmware for HTTP video streaming
│
├── esp32-controller/
│   └── ESP32 firmware for motor PWM and servo control
│
├── java-server/
│   └── Spring Boot backend, WebSocket server, logging and UI
│
└── README.md
```

---

# System Architecture

```text
┌─────────────────────┐      ┌─────────────────────┐                              
│     Web Browser     │ <--  │     ESP32-CAM       │                                
│  HTML + nipple.js   │      │   HTTP Video Stream │                                       
└─────────┬───────────┘      └─────────────────────┘                                               
          │ WebSocket
          ▼
┌─────────────────────┐
│   Java Spring Boot  │
│       Server        │
└─────────┬───────────┘
          │ UDP
          ▼
┌─────────────────────┐
│   ESP32 Controller  │
│ PWM + Servo Control │
└─────────────────────┘
```

---

# Technologies Used

## Backend

- Java 25
- Spring Boot
- WebSocket
- UDP Networking

## Embedded

- ESP32
- PWM Motor Control
- Servo Control

## Frontend

- HTML
- JavaScript
- nipple.js

## Networking

- HTTP Streaming
- WebSocket Communication
- UDP Protocol

## Tools

- 3ds Max
- Git
- Linux

---

# Hardware Components

- ESP32-CAM with antenna
- ESP32d 
- DC Motors
- Micro Servo Motor sg90
- Motor Driver MX1508
- 2x 18650 3.7V Battery System
- 3x Step-Up / Power Regulation Modules
- Ceramic/Electrolytics capacitors 
- Custom Chassis composite material
- Custom Chassis
---

# Engineering Challenges Solved

- Real-time browser-to-hardware communication
- Low-latency vehicle control
- Video streaming over local network
- Embedded PWM motor control
- Servo steering synchronization
- Hardware power stability
- Multi-device communication architecture
- File-based server logging

---

# Future Improvements

- Custom PCB design
- Battery telemetry
- Autonomous navigation
- Sensor integration
- Mobile application
- ROS integration
- OTA firmware updates

---

# Why This Project Matters

This project demonstrates practical experience in:

- Embedded systems engineering
- Real-time communication
- Backend development
- Networking protocols
- Hardware/software integration
- Robotics architecture
- System debugging
- Distributed applications

Unlike tutorial-based projects, Ground Drone was designed and integrated as a complete working system combining electronics, firmware, networking, backend infrastructure, and real-world hardware debugging.

---

# Planned Repository Improvements

- Professional PCB schematic
- Custom hardware board
- Improved UI/UX
- Advanced telemetry
- Modular firmware architecture
- Performance optimization

---

# Author

Danylo Diachenko

Backend / Robotics Enthusiast

---

# License

This project is licensed under the MIT License.

