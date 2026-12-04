

/*
  PROJECT: IoT-Based Agricultural System
  CONTROLLER: Arduino UNO

  RECONSTRUCTED STARTER FIRMWARE
  This is not the recovered original project code.
  It has not been tested on the physical hardware.

  COMPONENTS:
  1. Arduino UNO
  2. Soil Moisture Sensor
  3. DHT11 Temperature and Humidity Sensor
  4. HC-SR04 Ultrasonic Sensor
  5. Servo Motor
  6. Water Pump with external driver
  7. Buzzer
  8. Four DC Motors
  9. L298N Motor Driver

  REQUIRED LIBRARIES:
  - DHT sensor library by Adafruit
  - Adafruit Unified Sensor
  - Servo (included with Arduino IDE)

  IMPORTANT:
  Pin numbers and calibration values are examples.
  Verify actual wiring before connecting hardware.
*/

// ================= LIBRARIES =================

#include <Arduino.h>
#include <DHT.h>
#include <Servo.h>

// ================= PIN CONFIGURATION =================

// Soil Moisture Sensor
#define SOIL_PIN A0

// DHT11 Sensor
#define DHT_PIN 2
#define DHT_TYPE DHT11

// HC-SR04 Ultrasonic Sensor
#define TRIG_PIN 4
#define ECHO_PIN 12

// Servo Motor
#define SERVO_PIN 3

// Water Pump Driver
#define PUMP_PIN A2

// Buzzer
#define BUZZER_PIN A3

// L298N Left Motor
#define LEFT_IN1 7
#define LEFT_IN2 8
#define LEFT_ENA 5

// L298N Right Motor
#define RIGHT_IN3 9
#define RIGHT_IN4 10
#define RIGHT_ENB 6

// ================= PROJECT SETTINGS =================

// Example soil calibration values.
// Calibrate using actual dry and wet readings.
const int SOIL_DRY_VALUE = 800;
const int SOIL_WET_VALUE = 350;

const int MOISTURE_THRESHOLD = 35;
const int MOISTURE_HYSTERESIS = 5;

// Pump driver polarity
const bool PUMP_ACTIVE_HIGH = true;

// Keep rover disabled until wiring is verified
const bool ENABLE_ROVER = false;

// Rover settings
const int MOTOR_SPEED = 170;
const int TURN_SPEED = 170;
const int OBSTACLE_DISTANCE = 25;

// Sensor interval
const unsigned long SENSOR_INTERVAL = 2000UL;

// ================= OBJECTS AND VARIABLES =================

DHT dht(DHT_PIN, DHT_TYPE);
Servo scannerServo;

bool pumpRunning = false;

unsigned long previousSensorTime = 0;

float temperatureC = NAN;
float humidityPercent = NAN;
float distanceCm = -1;

int soilMoisturePercent = 0;

// ================= SOIL MOISTURE SENSOR =================

int readSoilMoisture() {

  int rawValue = analogRead(SOIL_PIN);

  int moisture = map(
    rawValue,
    SOIL_DRY_VALUE,
    SOIL_WET_VALUE,
    0,
    100
  );

  moisture = constrain(moisture, 0, 100);

  return moisture;
}

// ================= WATER PUMP CONTROL =================

void setPump(bool state) {

  pumpRunning = state;

  if (PUMP_ACTIVE_HIGH) {
    digitalWrite(PUMP_PIN, state ? HIGH : LOW);
  }
  else {
    digitalWrite(PUMP_PIN, state ? LOW : HIGH);
  }
}

void controlIrrigation(int moisture) {

  if (!pumpRunning && moisture < MOISTURE_THRESHOLD) {

    setPump(true);

    Serial.println(F("Soil is dry: Water pump ON"));
  }

  else if (
    pumpRunning &&
    moisture >= MOISTURE_THRESHOLD + MOISTURE_HYSTERESIS
  ) {

    setPump(false);

    Serial.println(F("Soil moisture sufficient: Pump OFF"));
  }
}

// ================= ULTRASONIC SENSOR =================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000UL
  );

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// ================= SERVO MOTOR CONTROL =================

void moveServo(int angle) {

  angle = constrain(angle, 0, 180);

  scannerServo.write(angle);

  delay(250);
}

float scanDirection(int angle) {

  moveServo(angle);

  return readDistance();
}

// ================= BUZZER CONTROL =================

void buzzerOn() {
  digitalWrite(BUZZER_PIN, HIGH);
}

void buzzerOff() {
  digitalWrite(BUZZER_PIN, LOW);
}

void beep(int durationMs) {

  buzzerOn();

  delay(durationMs);

  buzzerOff();
}

// ================= L298N MOTOR DRIVER =================

void stopMotors() {

  analogWrite(LEFT_ENA, 0);
  analogWrite(RIGHT_ENB, 0);

  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, LOW);

  digitalWrite(RIGHT_IN3, LOW);
  digitalWrite(RIGHT_IN4, LOW);
}

void moveForward(int speedValue) {

  speedValue = constrain(speedValue, 0, 255);

  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);

  digitalWrite(RIGHT_IN3, HIGH);
  digitalWrite(RIGHT_IN4, LOW);

  analogWrite(LEFT_ENA, speedValue);
  analogWrite(RIGHT_ENB, speedValue);
}

void moveBackward(int speedValue) {

  speedValue = constrain(speedValue, 0, 255);

  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, HIGH);

  digitalWrite(RIGHT_IN3, LOW);
  digitalWrite(RIGHT_IN4, HIGH);

  analogWrite(LEFT_ENA, speedValue);
  analogWrite(RIGHT_ENB, speedValue);
}

void turnLeft(int speedValue) {

  speedValue = constrain(speedValue, 0, 255);

  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, HIGH);

  digitalWrite(RIGHT_IN3, HIGH);
  digitalWrite(RIGHT_IN4, LOW);

  analogWrite(LEFT_ENA, speedValue);
  analogWrite(RIGHT_ENB, speedValue);
}

void turnRight(int speedValue) {

  speedValue = constrain(speedValue, 0, 255);

  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);

  digitalWrite(RIGHT_IN3, LOW);
  digitalWrite(RIGHT_IN4, HIGH);

  analogWrite(LEFT_ENA, speedValue);
  analogWrite(RIGHT_ENB, speedValue);
}

// ================= OBSTACLE AVOIDANCE =================

void avoidObstacle() {

  stopMotors();

  Serial.println(F("Obstacle detected!"));

  beep(150);

  // Reverse briefly
  moveBackward(MOTOR_SPEED);
  delay(350);

  stopMotors();
  delay(150);

  // Scan left
  float leftDistance = scanDirection(150);

  // Scan right
  float rightDistance = scanDirection(30);

  // Return servo to front
  moveServo(90);

  // Choose direction with more free space
  if (leftDistance < 0 && rightDistance >= 0) {

    turnRight(TURN_SPEED);
    delay(500);
  }

  else if (rightDistance < 0 && leftDistance >= 0) {

    turnLeft(TURN_SPEED);
    delay(500);
  }

  else if (leftDistance > rightDistance) {

    Serial.println(F("Turning left"));

    turnLeft(TURN_SPEED);
    delay(500);
  }

  else {

    Serial.println(F("Turning right"));

    turnRight(TURN_SPEED);
    delay(500);
  }

  stopMotors();
}

// ================= ROVER CONTROL =================

void controlRover() {

  if (!ENABLE_ROVER) {
    stopMotors();
    return;
  }

  moveServo(90);

  float frontDistance = readDistance();

  if (
    frontDistance > 0 &&
    frontDistance < OBSTACLE_DISTANCE
  ) {

    avoidObstacle();
  }

  else if (frontDistance < 0) {

    stopMotors();
  }

  else {

    moveForward(MOTOR_SPEED);
  }
}

// ================= DHT11 SENSOR =================

void readDHTSensor() {

  temperatureC = dht.readTemperature();

  humidityPercent = dht.readHumidity();
}

// ================= SERIAL MONITOR OUTPUT =================

void displaySensorData() {

  Serial.println();
  Serial.println(F("================================"));
  Serial.println(F("   AGRICULTURAL SYSTEM STATUS"));
  Serial.println(F("================================"));

  Serial.print(F("Soil Moisture: "));
  Serial.print(soilMoisturePercent);
  Serial.println(F("%"));

  if (!isnan(temperatureC)) {

    Serial.print(F("Temperature: "));
    Serial.print(temperatureC);
    Serial.println(F(" C"));
  }
  else {

    Serial.println(F("Temperature: Sensor Error"));
  }

  if (!isnan(humidityPercent)) {

    Serial.print(F("Humidity: "));
    Serial.print(humidityPercent);
    Serial.println(F("%"));
  }
  else {

    Serial.println(F("Humidity: Sensor Error"));
  }

  Serial.print(F("Distance: "));

  if (distanceCm >= 0) {

    Serial.print(distanceCm);
    Serial.println(F(" cm"));
  }
  else {

    Serial.println(F("Invalid reading"));
  }

  Serial.print(F("Water Pump: "));
  Serial.println(pumpRunning ? F("ON") : F("OFF"));

  Serial.print(F("Rover: "));
  Serial.println(ENABLE_ROVER ? F("Enabled") : F("Disabled"));

  Serial.println(F("================================"));
}

// ================= SETUP =================

void setup() {

  Serial.begin(9600);

  // Sensor pins
  pinMode(SOIL_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Pump and buzzer
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Motor driver pins
  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(LEFT_ENA, OUTPUT);

  pinMode(RIGHT_IN3, OUTPUT);
  pinMode(RIGHT_IN4, OUTPUT);
  pinMode(RIGHT_ENB, OUTPUT);

  // Initial safe output states
  setPump(false);

  buzzerOff();

  stopMotors();

  // Start DHT11
  dht.begin();

  // Start servo
  scannerServo.attach(SERVO_PIN);

  scannerServo.write(90);

  Serial.println();

  Serial.println(F("IoT Agricultural System Started"));

  Serial.println(F("Arduino UNO Initialization Complete"));
}

// ================= MAIN LOOP =================

void loop() {

  unsigned long currentTime = millis();

  // Periodic sensor readings
  if (
    currentTime - previousSensorTime >= SENSOR_INTERVAL
  ) {

    previousSensorTime = currentTime;

    soilMoisturePercent = readSoilMoisture();

    readDHTSensor();

    distanceCm = readDistance();

    // Automatic irrigation
    controlIrrigation(soilMoisturePercent);

    // Display sensor readings
    displaySensorData();
  }

  // Rover obstacle avoidance
  if (ENABLE_ROVER) {

    controlRover();
  }

  else {

    stopMotors();
  }
}
