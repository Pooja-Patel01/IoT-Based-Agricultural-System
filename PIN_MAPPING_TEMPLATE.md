
# Pin Mapping Template

The original project presentation does not contain a complete wiring diagram or verified pin assignments.

The following are example pin assignments used by the reconstructed Arduino UNO sketch. These are not verified original connections. Confirm them against the actual hardware before use.

| Module signal | Example Arduino UNO pin | Notes |
|---|---:|---|
| Soil sensor analog output | A0 | Analog input |
| DHT11 data | 2 | Check module wiring |
| HC-SR04 TRIG | 4 | Digital output |
| HC-SR04 ECHO | 12 | Digital input |
| Servo signal | 3 | Use a suitable power supply |
| Pump driver input | A2 | Driver input only; never connect pump directly |
| Buzzer control | A3 | Check buzzer type and current |
| L298N Left motor IN1 | 7 | Example motor control pin |
| L298N Left motor IN2 | 8 | Example motor control pin |
| L298N Left motor ENA | 5 | PWM speed control |
| L298N Right motor IN3 | 9 | Example motor control pin |
| L298N Right motor IN4 | 10 | Example motor control pin |
| L298N Right motor ENB | 6 | PWM speed control |

## Before Uploading

1. Compare this table with the actual hardware wiring.
2. Change the pin constants in `Code/agriculture_system.ino` if required.
3. Record the actual supply voltages and driver polarity.
4. Do not power motors, pump or servo directly from Arduino UNO GPIO pins.
5. Add a verified wiring diagram or photograph when available.

## Verification Status

- Controller: Arduino UNO
- Pin assignments: Example values, not verified
- Original wiring diagram: Not available
- Hardware testing: Pending
