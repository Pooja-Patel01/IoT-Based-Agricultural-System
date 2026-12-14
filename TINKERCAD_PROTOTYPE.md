# Tinkercad Simulation Prototype

## 1. Overview

This project demonstrates an IoT-Based Agricultural System using an Arduino UNO in the Tinkercad simulation environment.

The simulation is designed to demonstrate soil-moisture monitoring, automatic motor control, distance measurement, alerts, and servo positioning.

## 2. Simulation Components

| Component | Purpose |
|---|---|
| Arduino UNO | Main controller |
| Potentiometer | Simulates soil-moisture sensor readings |
| HC-SR04 | Measures distance |
| L293D | Motor driver IC |
| DC Motor | Demonstrates the water-pump output |
| Servo Motor | Demonstrates angular position control |
| Piezo Buzzer | Provides audio alerts |
| LED | Provides visual alerts |
| Breadboard | Circuit connections |

## 3. Working Principle

1. The potentiometer provides an analog value to Arduino UNO to simulate soil moisture.
2. Arduino converts the analog value into a percentage.
3. If the moisture percentage falls below the configured threshold, the motor demonstration turns ON.
4. When the moisture level is above the threshold, the motor turns OFF.
5. The HC-SR04 measures the distance of an object.
6. If an object is detected within the configured distance, the system identifies an obstacle.
7. The LED and buzzer provide alerts when the soil is dry or an obstacle is detected.
8. The servo moves to a selected angle based on the obstacle condition.
9. Sensor readings and component statuses are displayed in the Serial Monitor.

## 4. Prototype Pin Mapping

| Component | Arduino Pin |
|---|---|
| Potentiometer middle pin | A0 |
| HC-SR04 TRIG | D4 |
| HC-SR04 ECHO | D12 |
| Servo signal | D3 |
| Buzzer positive | A3 |
| LED | D13 through 220-ohm resistor |
| L293D Enable 1,2 | D5 |
| L293D Input 1 | D7 |
| L293D Input 2 | D8 |

The L293D motor supply and logic supply must be connected according to the IC pinout. All circuit grounds must be common.

## 5. Simulation Logic

- Moisture threshold: 35%
- Obstacle detection threshold: 20 cm
- Dry soil: motor demonstration ON
- Wet soil: motor demonstration OFF
- Dry soil or detected obstacle: LED and buzzer ON
- Obstacle detected: servo moves to 0 degrees
- No obstacle detected: servo moves to 90 degrees

## 6. Testing

The potentiometer is adjusted to change the simulated moisture level.

The Serial Monitor is used to observe:
- Soil moisture percentage
- Soil condition
- Distance measurement
- Obstacle detection status
- Motor demonstration status
- LED and buzzer status
- Servo angle

## 7. Simulation Limitations

- The potentiometer is a substitute for a real soil-moisture sensor.
- The DC motor is used to demonstrate the pump output; it is not a real water pump.
- The current simulation does not include the DHT11 temperature and humidity sensor.
- The current circuit does not implement the complete four-wheel rover.
- Wi-Fi, cloud connectivity, and mobile application integration are not implemented in this simulation.
- The pin mapping in this document describes the Tinkercad prototype, not verified original hardware wiring.

## 8. Future Improvements

- Integrate a real soil-moisture sensor.
- Add temperature and humidity monitoring using DHT11.
- Implement the four-wheel rover using suitable motor drivers.
- Add wireless monitoring and remote alerts.
- Integrate a real pump with a suitable external driver and power supply.

## 9. Safety Note

Motors, pumps, and servos should not be powered directly from Arduino GPIO pins. Use suitable motor drivers and external power supplies for physical hardware implementation.
