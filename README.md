
# IoT-Based Agricultural System
## Project Overview

The Arduino UNO acts as the main controller. The soil-moisture sensor provides soil readings, and the water pump can be controlled according to a configurable moisture threshold.

A DHT11 measures temperature and humidity. An HC-SR04 ultrasonic sensor measures distance, a servo motor provides position control, and a buzzer provides an audible indication.

The project also includes a four-wheel robotic chassis and an L298N motor driver. The exact original rover movement logic and wiring have not been recovered.

## Hardware Components

- Arduino UNO
- Soil Moisture Sensor
- DHT11 Temperature and Humidity Sensor
- HC-SR04 Ultrasonic Sensor
- Servo Motor
- DC Water Pump with suitable external driver
- Buzzer
- Four-wheel robotic chassis and DC motors
- L298N Motor Driver
- External power supply and jumper wires

**Safety:** Never connect a water pump, DC motor, or servo power supply directly to Arduino UNO GPIO pins. Use suitable external power and driver circuits.

## Firmware Features

The reconstructed starter firmware includes:

- Soil moisture sensor readings
- Configurable irrigation threshold with hysteresis
- DHT11 temperature and humidity readings
- HC-SR04 distance measurement
- Servo motor control
- Buzzer alert for low soil moisture
- Pump control output through a suitable external driver
- Basic rover motor-control logic, disabled by default until wiring is verified

The firmware does not currently send data to a cloud service or mobile application. Wi-Fi or cloud connectivity is not implemented because the Arduino UNO version does not provide built-in Wi-Fi.

## Repository Structure

```text
IoT-Based-Agricultural-System/
├── Code/
│   └── agriculture_system.ino
├── Documentation/
│   ├── WORKING_PRINCIPLE.md
│   └── TESTING_AND_SAFETY.md
├── Hardware/
│   ├── COMPONENTS.md
│   └── PIN_MAPPING_TEMPLATE.md
├── Images/
│   ├── 1.jpg
│   ├── 2.jpg
│   └── 3.jpg
├── .gitignore
└── README.md
```

## Software and Libraries

1. Install Arduino IDE.
2. Select Arduino UNO as the board.
3. Install the following libraries through Library Manager:
   - DHT sensor library by Adafruit
   - Adafruit Unified Sensor
   - Servo library (Arduino)

4. Open `Code/agriculture_system.ino`.
5. Verify the pin definitions and sensor calibration values before uploading.
6. Select the correct COM port when an Arduino UNO is connected.

## Setup Checklist

- [ ] Confirm the actual Arduino UNO connections.
- [ ] Verify all sensor and actuator pin assignments.
- [ ] Calibrate the soil moisture sensor using dry and wet soil readings.
- [ ] Confirm the pump driver's type and active HIGH/LOW behavior.
- [ ] Use a suitable external supply for the pump and motors.
- [ ] Test sensors individually before enabling the pump.
- [ ] Verify the L298N motor connections before enabling rover movement.
- [ ] Add a verified circuit diagram when available.

## Team

The presentation lists the team as:

- Banshita Rai
- Pooja Patel
- Khushbu Patel
- Pragya Singh

## My Individual Contribution – Pooja Patel

My primary responsibilities in this project included:

- **Hardware Connections:** Worked on connecting the Arduino UNO with different sensors and hardware modules.
- **Microcontroller Programming:** Worked on programming the controller for sensor data acquisition and controlling connected components.
- **Sensor Integration:** Worked on integrating the Soil Moisture Sensor, DHT11, and HC-SR04 ultrasonic sensor.

My focus was on hardware interfacing, microcontroller programming, and sensor integration.

## Future Improvements

- Add wireless monitoring using a Wi-Fi-enabled module.
- Develop a web or mobile dashboard for sensor monitoring.
- Log soil moisture, temperature, and humidity over time.
- Add calibrated irrigation scheduling and water-level monitoring.
- Verify and document the rover's L298N motor-control behavior.
- Add a verified circuit diagram and project demonstration video.

## Credits and Source

This repository is reconstructed from the team's presentation, **"IOT-BASED AGRICULTURAL SYSTEM PROJECT"**, and available project photographs.

Implementation details not present in the original presentation are explicitly marked as reconstructed, configurable, or pending verification.

## Project Gallery

### Hardware Wiring Setup

[![Wiring Setup](1.jpg)](1.jpg)

### Agricultural Rover

[![Rover Setup](2.jpg)](2.jpg)

### Rover Prototype

[![Project Prototype](3.jpg)](3.jpg)

## Tinkercad Simulation

A simulation prototype of the IoT-Based Agricultural System was developed using Tinkercad and Arduino UNO.

### Simulation Features
- Soil moisture simulation using a potentiometer.
- Automatic motor control based on a moisture threshold.
- Distance measurement using HC-SR04.
- Obstacle detection demonstration.
- LED and buzzer alerts.
- Servo motor position control.
- Real-time readings through the Serial Monitor.

### Simulation Screenshots

**Circuit Diagram**

![Tinkercad Circuit](Images/tinkercad_circuit.png)

**Serial Monitor Output**

![Serial Monitor](Images/serial_monitor.png)

### Simulation Code

The Arduino simulation code is available in [`tinkercad_prototype.ino`](tinkercad_prototype.ino).

### Simulation Documentation

See [`TINKERCAD_PROTOTYPE.md`](TINKERCAD_PROTOTYPE.md) for component details, pin mapping, working principle, testing, and limitations.

**Note:** The Tinkercad prototype uses a potentiometer to simulate soil moisture and a DC motor to demonstrate the pump output. It does not yet implement the complete original hardware system.
