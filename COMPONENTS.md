
# Hardware Components

This list is based on the available project photos, project description and hardware details shared by the team.

| Component | Role |
|---|---|
| Arduino UNO | Main controller used to read sensor data and control connected components |
| 2-pin Soil Moisture Sensor | Measures soil moisture level |
| DHT11 Sensor | Measures temperature and humidity |
| HC-SR04 Ultrasonic Sensor | Measures distance using trigger and echo signals |
| Servo Motor | Controls the position of a mechanical part |
| Water Pump | Moves water from a source to a destination |
| Buzzer | Produces an audible indication |
| Four-wheel Robotic Car | Mobile chassis used in the project |
| L298N Motor Driver | Controls the DC motors of the robotic car |

## Electrical Notes

- Arduino UNO GPIO pins are control pins and must not directly power pumps, motors or servos.
- Use a suitably rated relay module or MOSFET driver to control the water pump.
- Use the L298N motor driver with a suitable external motor supply.
- HC-SR04 Echo output is typically 5V and is compatible with Arduino UNO digital input logic.
- Confirm the voltage and current requirements of the exact servo, pump, motors and modules.
- Connect the external supply ground and Arduino ground appropriately where required by the driver circuit.

## Verification Status

- Main controller: Arduino UNO, based on project photos.
- Component connections: Exact wiring requires verification.
- Pin mapping: Refer to the example mapping; actual connections are not confirmed.
- Hardware testing: Not performed.
