
# Working Principle

## 1. System Controller

The Arduino UNO is the central controller of the system. It reads data from the connected sensors and controls the output devices according to the programmed conditions.

## 2. Soil Moisture and Irrigation

The soil-moisture sensor measures the moisture level of the soil. In the reconstructed example firmware, the analog reading is converted into a percentage using calibration values.

When the moisture level falls below a configurable threshold, the Arduino UNO activates the external pump driver. A small hysteresis band helps prevent rapid switching around the threshold.

## 3. Temperature and Humidity

The DHT11 sensor measures temperature and relative humidity. It sends the readings to the Arduino UNO, and the example firmware displays them on the Serial Monitor.

## 4. Distance Measurement

The HC-SR04 ultrasonic sensor sends an ultrasonic pulse and measures the time taken for the echo to return. The example firmware uses this time to calculate the distance to an obstacle.

## 5. Servo and Buzzer

The servo motor is controlled using a signal from the Arduino UNO. It is initially positioned at 90 degrees. When rover obstacle-avoidance logic is enabled, the servo scans different directions to help measure available space.

The buzzer provides an audible indication when an obstacle is detected by the rover logic.

## 6. Rover Hardware

The project includes a four-wheel robotic car and an L298N motor driver. The reconstructed example firmware contains basic forward, backward, turning, and obstacle-avoidance functions.

Rover operation is disabled by default. The actual motor wiring and movement sequence must be verified against the physical prototype before enabling rover movement.

## IoT Connectivity

The available project information does not confirm a cloud platform, mobile application, MQTT broker, or dashboard. Therefore, this repository does not claim cloud monitoring as an implemented feature.

Wi-Fi or cloud-based monitoring can be added as a future enhancement if required.
