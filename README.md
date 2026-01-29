# DHT11 LCD Environmental Monitor (FSM-based)

## Overview
This project implements an embedded system using an Arduino, a DHT11
temperature and humidity sensor, and an LCD1602 display.  
The system is structured around a Finite State Machine (FSM) and uses
non-blocking timing based on `millis()`.

Users can navigate through different display modes using push buttons.

## Features
- Temperature, humidity, and heat index measurement
- LCD-based user interface
- Button-controlled menu navigation
- Finite State Machine architecture
- Non-blocking timing (no `delay()`)
- Periodic sensor acquisition

## Hardware Used
- Arduino (Uno or compatible)
- DHT11 temperature and humidity sensor
- LCD1602 (4-bit mode)
- Push buttons
- Breadboard and resistors

## Software Architecture
The firmware is organized as a Finite State Machine with the following states:
- Menu
- Temperature display
- Humidity display
- Heat Index display

State transitions are handled by a dedicated function, while state actions
are executed inside the main loop.

## Timing Strategy
Sensor readings and LCD updates are performed periodically using
`millis()`, ensuring the system remains responsive to user input.

## User Interaction
- Left button: navigate to the previous display mode
- Right button: navigate to the next display mode
- Long press (menu): enter the measurement screens

