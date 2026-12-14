
#include <Servo.h>

// Sensor pins
const int moisturePin = A0;
const int trigPin = 4;
const int echoPin = 12;

// Output pins
const int servoPin = 3;
const int buzzerPin = A3;
const int ledPin = 13;

// L293D motor driver pins
const int enablePin = 5;
const int input1Pin = 7;
const int input2Pin = 8;

Servo myServo;

const int moistureThreshold = 35;
const int obstacleThreshold = 20;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  pinMode(enablePin, OUTPUT);
  pinMode(input1Pin, OUTPUT);
  pinMode(input2Pin, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(90);

  Serial.println("IoT-Based Agricultural System");
  Serial.println("System Started");
  Serial.println("-----------------------------");
}

void loop() {
  // Read simulated soil moisture from potentiometer
  int moistureValue = analogRead(moisturePin);
  int moisturePercent = map(moistureValue, 0, 1023, 0, 100);

  // Measure distance using HC-SR04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  float distance = -1;
  if (duration > 0) {
    distance = duration * 0.0343 / 2;
  }

  bool soilDry = moisturePercent < moistureThreshold;
  bool obstacleDetected =
    (distance > 0 && distance < obstacleThreshold);

  // Control motor as a pump demonstration
  if (soilDry) {
    digitalWrite(enablePin, HIGH);
    digitalWrite(input1Pin, HIGH);
    digitalWrite(input2Pin, LOW);
  } else {
    digitalWrite(enablePin, LOW);
    digitalWrite(input1Pin, LOW);
    digitalWrite(input2Pin, LOW);
  }

  // LED and buzzer alert
  if (soilDry || obstacleDetected) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);
  } else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
  }

  // Servo demonstration
  int servoAngle = obstacleDetected ? 0 : 90;
  myServo.write(servoAngle);

  // Display readings and component status
  Serial.println("----- SYSTEM STATUS -----");

  Serial.print("Soil Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");

  Serial.print("Soil Condition: ");
  Serial.println(soilDry ? "DRY" : "WET");

  Serial.print("HC-SR04 Sensor: ");
  Serial.println("ACTIVE");

  Serial.print("Distance: ");
  if (distance < 0) {
    Serial.println("No Echo");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  Serial.print("Obstacle: ");
  Serial.println(obstacleDetected ? "DETECTED" : "NOT DETECTED");

  Serial.print("DC Motor / Pump Demo: ");
  Serial.println(soilDry ? "ON" : "OFF");

  Serial.print("LED: ");
  Serial.println((soilDry || obstacleDetected) ? "ON" : "OFF");

  Serial.print("Buzzer: ");
  Serial.println((soilDry || obstacleDetected) ? "ON" : "OFF");

  Serial.print("Servo: ");
  Serial.print(servoAngle);
  Serial.println(" degrees");

  Serial.println("-------------------------");

  delay(2000);
}
