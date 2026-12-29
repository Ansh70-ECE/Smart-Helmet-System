# Smart Helmet System

An ESP32-based smart helmet safety system designed to monitor helmet usage, detect smoke and identify crash conditions, with wireless communication and automatic ignition supply control.

## 1. Project Overview

The Smart Helmet System is an embedded safety project developed using two separate controller units: a Helmet Unit and a Bike Unit.

The system monitors helmet wearing status, smoke detection and crash conditions. When any of the defined safety fault conditions occurs, the bike-side supply is disconnected.

A DC motor is used as a demonstration load to represent the motorcycle ignition/supply system.

## 2. System Architecture

The project consists of two independent units:

### Helmet Unit
- ESP32 microcontroller
- Helmet wearing detection
- MQ-2 smoke detection sensor
- MPU6500 motion sensor for crash detection
- HC-12 wireless communication module
- Dedicated power supply

### Bike Unit
- ESP32 microcontroller
- HC-12 wireless communication module
- Motor control circuit
- Dedicated power supply

## 3. Safety Logic

The system monitors three safety conditions:

1. Helmet must be worn for normal operation.
2. Smoke detection triggers supply disconnection.
3. Crash detection triggers supply disconnection.

If any one of these conditions triggers a fault, the motor is switched OFF and the system enters a latched fault state.

Normal operation can resume only after both the Helmet Unit and Bike Unit are reset.

## 4. Power Supply Design

- Three lithium cells connected in series (3S configuration).
- Fully charged battery voltage: 12.6V.
- Battery Management System (BMS) for battery protection.
- DC-DC buck converter for voltage regulation.
- Separate power supply arrangements for the Helmet Unit and Bike Unit.

## 5. Demonstration Setup

A DC motor is used as a representative load to demonstrate the bike ignition/supply control mechanism.

- Motor ON: Represents ignition/supply enabled.
- Motor OFF: Represents ignition/supply disconnected.

The demonstration motor is not an actual motorcycle engine.

## 6. Project Objectives

- Monitor helmet wearing status.
- Detect smoke conditions.
- Detect crash-related motion conditions.
- Establish wireless communication between helmet and bike units.
- Implement latched safety fault protection.
- Demonstrate automatic supply disconnection.

## 7. Hardware Documentation

Circuit diagrams, PCB details, hardware photographs and firmware will be added to this repository.

## 8. Project Status

Hardware and control-system demonstration documentation is being developed.

## 9. Future Scope and Improvements

The current project is a working prototype that demonstrates helmet-based safety monitoring and automatic supply control using a DC motor as a representative load. The following improvements are planned for future development:

### 1. Real Motorcycle Integration
- Integrate the developed safety system with an actual motorcycle ignition or electrical supply control interface.
- Replace the demonstration DC motor with an appropriate motorcycle supply control arrangement.
- Further test and validate the system under real operating conditions.

### 2. GPS-Based Accident Location Tracking
- Integrate a GPS module to obtain the geographical location of the motorcycle during an accident.
- Send the accident location to registered family members through a suitable wireless communication network.
- Provide an emergency notification containing the accident location so that family members can reach the accident site as quickly as possible.

### 3. Additional Improvements
- Improve wireless communication reliability between the Helmet Unit and Bike Unit.
- Enhance crash detection accuracy.
- Improve overall system reliability and safety.
- Perform extensive hardware testing and validation.

## 10. Project Status

The project currently demonstrates the safety monitoring and supply cut-off mechanism using a DC motor.

Actual motorcycle integration and GPS-based emergency location notification are planned as future developments.

## 11. System Block Diagrams

### 11.1 Helmet Unit Block Diagram

![Helmet Unit Block Diagram](helmet_unit_circuit.png)

### 11.2 Bike Unit Block Diagram

![Bike Unit Block Diagram](bike_unit_circuit.png)


## 12. Project Documentation

This section contains the block diagrams of the Helmet Unit and Bike Unit, showing the overall architecture and functional organization of the Smart Helmet System.

## 13. Project Status

- Hardware Implementation: Completed
- Helmet Unit: Completed
- Bike Unit: Completed
- System Integration: Completed
- System Testing: Completed


## 14. Source Code

The complete source code of the Smart Helmet System is available below:

- [Helmet Unit Code](Code/Helmet-Sender.ino)
- [Bike Unit Code](Code/Bike-Receiver.ino)

## 15. Key Features

- Helmet Wearing Detection
- Smoke Detection using MQ-2 Sensor
- Accident Detection using MPU6500
- GPS Location Tracking
- Emergency Alert through SIM800L GSM Module
- Wireless Communication between Helmet Unit and Bike Unit
- Bike Ignition Control

## 16. Applications

- Rider Safety Monitoring
- Accident Detection and Emergency Response
- Smart Transportation Systems

## 17. Project Gallery

### Smart Helmet System
![Smart Helmet System Video](smart_helmet_video.mp4)

### Helmet Unit
![Helmet Unit](helmet_unit.png)

### Bike Unit
![Bike Unit](bike_unit.png)

## 18. Technologies Used

- Embedded C / Arduino Programming
- Microcontroller-based Embedded System
- Sensor Interfacing
- GSM Communication (SIM800L)
- GPS Module Integration
- Wireless Communication
- Power Supply Management
- Hardware Circuit Design and Testing



