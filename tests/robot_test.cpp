// SPDX-License-Identifier: MIT
#include <cassert>
#include <iostream>
#include <vector>

const int LOW = 0;
const int HIGH = 1;
const int INPUT = 0;
const int OUTPUT = 1;
const int A0 = 14;
const int A1 = 15;

int pinValues[16] = {};
int pinModes[16] = {};
int sensorValues[16] = {};
unsigned long echoValue = 0;
int echoCalls = 0;
std::vector<unsigned int> triggerDelays;

struct {
  void begin(int baud) { assert(baud == 9600); }
  void print(const char*) {}
  void println(const char*) {}
  void println(int) {}
} Serial;

void pinMode(int pin, int mode) { pinModes[pin] = mode; }
void digitalWrite(int pin, int value) { pinValues[pin] = value; }
int analogRead(int pin) { return sensorValues[pin]; }
void delayMicroseconds(unsigned int duration) {
  assert(pinValues[11] == (duration == 10 ? HIGH : LOW));
  triggerDelays.push_back(duration);
}
void delay(unsigned long duration) { assert(duration >= 60); }
unsigned long pulseIn(int pin, int value, unsigned long timeout) {
  assert(pin == 12 && value == HIGH && timeout == 30000UL);
  assert(pinValues[11] == LOW);
  ++echoCalls;
  return echoValue;
}

#include "../line-follower-obstacle-avoidance.ino"

void expectMotors(int leftForward, int rightForward,
                  int leftReverse, int rightReverse) {
  assert(pinValues[5] == leftForward);
  assert(pinValues[6] == rightForward);
  assert(pinValues[8] == leftReverse);
  assert(pinValues[9] == rightReverse);
}

void runLoop(unsigned long echo, int rightIR, int leftIR) {
  echoValue = echo;
  sensorValues[A0] = rightIR;
  sensorValues[A1] = leftIR;
  echoCalls = 0;
  triggerDelays.clear();
  loop();
  assert(echoCalls == 1);
  assert((triggerDelays == std::vector<unsigned int>{2, 10}));
}

int main() {
  setup();
  expectMotors(LOW, LOW, LOW, LOW);
  for (int pin : {5, 6, 8, 9, 11}) {
    assert(pinModes[pin] == OUTPUT);
  }
  for (int pin : {12, A0, A1}) {
    assert(pinModes[pin] == INPUT);
  }

  runLoop(26UL * 58, 299, 299);
  expectMotors(HIGH, HIGH, LOW, LOW);
  runLoop(26UL * 58, 299, 300);
  expectMotors(HIGH, LOW, LOW, HIGH);
  runLoop(26UL * 58, 300, 299);
  expectMotors(LOW, HIGH, HIGH, LOW);
  runLoop(26UL * 58, 300, 300);
  expectMotors(LOW, LOW, LOW, LOW);

  // Obstacle detection must override even a valid line reading.
  for (unsigned long echo : {1UL, 8UL * 58, 25UL * 58}) {
    runLoop(echo, 299, 299);
    expectMotors(LOW, HIGH, HIGH, LOW);
  }
  runLoop(0, 299, 299);
  expectMotors(LOW, LOW, LOW, LOW);
  runLoop(26UL * 58, 299, 299);
  expectMotors(HIGH, HIGH, LOW, LOW);
  runLoop(0, 299, 299);
  expectMotors(LOW, LOW, LOW, LOW);
  std::cout << "Robot checks passed\n";
}
