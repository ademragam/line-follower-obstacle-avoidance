// SPDX-License-Identifier: MIT

const int LEFT_MOTOR_FORWARD_PIN = 5;
const int RIGHT_MOTOR_FORWARD_PIN = 6;
const int LEFT_MOTOR_REVERSE_PIN = 8;
const int RIGHT_MOTOR_REVERSE_PIN = 9;
const int ULTRASONIC_TRIGGER_PIN = 11;
const int ULTRASONIC_ECHO_PIN = 12;
const int RIGHT_IR_PIN = A0;
const int LEFT_IR_PIN = A1;

// Calibrate these values on the assembled robot; lower IR readings mean black.
const int IR_LINE_THRESHOLD = 300;
const int OBSTACLE_DISTANCE_CM = 25;
const unsigned long ECHO_TIMEOUT_US = 30000UL;

void stopMotors() {
  digitalWrite(LEFT_MOTOR_FORWARD_PIN, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD_PIN, LOW);
  digitalWrite(LEFT_MOTOR_REVERSE_PIN, LOW);
  digitalWrite(RIGHT_MOTOR_REVERSE_PIN, LOW);
}

void moveForward() {
  digitalWrite(LEFT_MOTOR_REVERSE_PIN, LOW);
  digitalWrite(RIGHT_MOTOR_REVERSE_PIN, LOW);
  digitalWrite(LEFT_MOTOR_FORWARD_PIN, HIGH);
  digitalWrite(RIGHT_MOTOR_FORWARD_PIN, HIGH);
}

void turnLeft() {
  digitalWrite(LEFT_MOTOR_FORWARD_PIN, LOW);
  digitalWrite(RIGHT_MOTOR_REVERSE_PIN, LOW);
  digitalWrite(LEFT_MOTOR_REVERSE_PIN, HIGH);
  digitalWrite(RIGHT_MOTOR_FORWARD_PIN, HIGH);
}

void turnRight() {
  digitalWrite(LEFT_MOTOR_REVERSE_PIN, LOW);
  digitalWrite(RIGHT_MOTOR_FORWARD_PIN, LOW);
  digitalWrite(LEFT_MOTOR_FORWARD_PIN, HIGH);
  digitalWrite(RIGHT_MOTOR_REVERSE_PIN, HIGH);
}

void lineFollower() {
  const int rightIR = analogRead(RIGHT_IR_PIN);
  const int leftIR = analogRead(LEFT_IR_PIN);

  Serial.print("Right IR: ");
  Serial.println(rightIR);
  Serial.print("Left IR: ");
  Serial.println(leftIR);

  if (rightIR < IR_LINE_THRESHOLD && leftIR < IR_LINE_THRESHOLD) {
    moveForward();
  } else if (rightIR < IR_LINE_THRESHOLD) {
    turnRight();
  } else if (leftIR < IR_LINE_THRESHOLD) {
    turnLeft();
  } else {
    stopMotors();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LEFT_MOTOR_FORWARD_PIN, OUTPUT);
  pinMode(RIGHT_MOTOR_FORWARD_PIN, OUTPUT);
  pinMode(LEFT_MOTOR_REVERSE_PIN, OUTPUT);
  pinMode(RIGHT_MOTOR_REVERSE_PIN, OUTPUT);
  stopMotors();

  pinMode(ULTRASONIC_TRIGGER_PIN, OUTPUT);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);
  pinMode(LEFT_IR_PIN, INPUT);
}

void loop() {
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);

  const unsigned long echoDuration =
      pulseIn(ULTRASONIC_ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (echoDuration == 0) {
    stopMotors();
    Serial.println("Distance: no echo");
  } else {
    const unsigned int distanceCm = echoDuration / 58UL;
    Serial.print("Distance (cm): ");
    Serial.println(distanceCm);
    if (distanceCm <= OBSTACLE_DISTANCE_CM) {
      turnLeft();
    } else {
      lineFollower();
    }
  }

  // The HC-SR04 needs at least 60 ms between trigger pulses.
  delay(60);
}
