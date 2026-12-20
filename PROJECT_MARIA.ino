#include <ESP32Servo.h>

//Left Motor Pins
#define DIR_LEFT 13
#define PUL_LEFT 27
#define EN_LEFT 15

//Right Motor Pins
#define DIR_RIGHT 26
#define PUL_RIGHT 14
#define EN_RIGHT 4

//Servo Pin for Head

//Ultrasonic Pins
#define TRIG_PIN 12
#define ECHO_PIN 25

//Constants
const int stepDelay = 800;
const int forwardSteps = 200;
const int distanceThreshold = 50;

Servo headServo;

void setup() {
  pinMode(DIR_LEFT, OUTPUT); pinMode(PUL_LEFT, OUTPUT); pinMode(EN_LEFT, OUTPUT);
  pinMode(DIR_RIGHT, OUTPUT); pinMode(PUL_RIGHT, OUTPUT); pinMode(EN_RIGHT, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);

  digitalWrite(EN_LEFT, LOW);
  digitalWrite(EN_RIGHT, LOW);

  headServo.attach(SERVO_PIN);
  headServo.write(90); // Face forward

  Serial.begin(9600);
}

void loop() {
  int frontDist = getDistance();
  Serial.print("Front distance: ");
  Serial.println(frontDist);

  if (frontDist > distanceThreshold) {
    moveForward(forwardSteps);
  } else {
    Serial.println("Obstacle ahead! Scanning...");

    int angles[4] = {45, 0, 180, 135}; // Left 45, Left 90, Right 90, Right 45
    int distances[4];

    for (int i = 0; i < 4; i++) {
      distances[i] = scanAtAngle(angles[i]);
    }

    int maxIndex = 0;
    for (int i = 1; i < 4; i++) {
      if (distances[i] > distances[maxIndex]) {
        maxIndex = i;
      }
    }

    switch (maxIndex) {
      case 0:
        turnInPlace("left", 25);
        break;
      case 1:
        turnInPlace("left", 50);
        break;
      case 2:
        turnInPlace("right", 50);
        break;
      case 3:
        turnInPlace("right", 25);
        break;
    }

    headServo.write(90); // Reset head to center
    delay(500);
    moveForward(forwardSteps);
  }
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}

int scanAtAngle(int angle) {
  headServo.write(angle);
  delay(500);
  return getDistance();
}

void moveForward(int steps) {
  digitalWrite(EN_LEFT, LOW);
  digitalWrite(EN_RIGHT, LOW);
  digitalWrite(DIR_LEFT, LOW);
  digitalWrite(DIR_RIGHT, LOW);

  for (int i = 0; i < steps; i++) {
    digitalWrite(PUL_LEFT, HIGH);
    digitalWrite(PUL_RIGHT, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(PUL_LEFT, LOW);
    digitalWrite(PUL_RIGHT, LOW);
    delayMicroseconds(stepDelay);
  }
}

void turnInPlace(String dir, int steps) {
  digitalWrite(EN_LEFT, LOW);
  digitalWrite(EN_RIGHT, LOW);
  if (dir == "left") {
    digitalWrite(DIR_LEFT, HIGH);
    digitalWrite(DIR_RIGHT, LOW);
  } else {
    digitalWrite(DIR_LEFT, LOW);
    digitalWrite(DIR_RIGHT, HIGH);
  }

  for (int i = 0; i < steps; i++) {
    digitalWrite(PUL_LEFT, HIGH);
    digitalWrite(PUL_RIGHT, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(PUL_LEFT, LOW);
    digitalWrite(PUL_RIGHT, LOW);
    delayMicroseconds(stepDelay);
  }
}
