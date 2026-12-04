
# Testing and Safety Checklist

This project uses an Arduino UNO controller.

The reconstructed firmware has not been tested on the physical hardware.

Perform tests with the pump and motors disconnected first.

## Sensor Checks

- [ ] Select Arduino UNO board and verify the sketch.
- [ ] Upload the sketch only after confirming the actual wiring.
- [ ] Open Serial Monitor at 9600 baud.
- [ ] Check soil sensor readings in dry soil and wet soil.
- [ ] Update `SOIL_DRY_VALUE` and `SOIL_WET_VALUE` using measured readings.
- [ ] Check DHT11 readings; investigate `nan` values before proceeding.
- [ ] Check HC-SR04 distance readings.
- [ ] Confirm servo movement using a suitable external supply.

## Output Checks

- [ ] Test buzzer separately.
- [ ] Test pump driver with a safe test load before connecting the pump.
- [ ] Confirm whether the driver input is active HIGH or active LOW.
- [ ] Verify pump supply voltage/current and provide suitable protection.
- [ ] Test L298N and each motor pair separately.
- [ ] Record actual IN and ENA wiring.

## Safety

- Never power a pump, motor or servo directly from Arduino UNO GPIO pins.
- Use a regulated supply rated for the connected loads.
- Use a suitable driver for the pump and motors.
- Keep water away from exposed electronics.
- Use insulated connections.
- Add a physical emergency disconnect for pump/motor power during testing.
- Connect the external supply ground and Arduino ground appropriately where required by the driver circuit.

## Testing Status

- Firmware: Reconstructed starter code
- Compilation: Verify with Arduino UNO selected
- Hardware testing: Not performed
- Sensor calibration: Pending
- Pin mapping: Example values; physical wiring must be verified
