# Line Follower & Obstacle Avoidance Robot

An Arduino Uno robot that follows a black line with two analog IR sensors and turns away from nearby obstacles using an HC-SR04 ultrasonic sensor. The sketch uses only the Arduino core; no external libraries are required.

<img width="316" height="423" alt="The assembled line follower robot" src="https://github.com/user-attachments/assets/759d0a5e-d4d3-4ec9-9aaa-b122c815132d" />

## Hardware and wiring

- Arduino Uno
- L298N motor driver and two DC motors
- Two IR sensors with analog outputs
- HC-SR04 ultrasonic sensor
- Battery or power supply suitable for the motors and driver, plus a chassis

| Component connection | Arduino pin |
| --- | --- |
| Left motor driver IN1 (forward) | D5 |
| Left motor driver IN2 (reverse) | D8 |
| Right motor driver IN3 (forward) | D6 |
| Right motor driver IN4 (reverse) | D9 |
| Right IR sensor analog output | A0 |
| Left IR sensor analog output | A1 |
| HC-SR04 TRIG | D11 |
| HC-SR04 ECHO | D12 |

Connect the sensors to 5 V and GND. All components, including the motor supply, must share ground. Connect the motors to the driver's outputs and use its ENA/ENB jumpers to enable both channels. Power the motors through the driver from a suitable supply, not from an Arduino I/O pin or its 5 V output. Check your L298N module's regulator and power-jumper instructions before connecting its logic supply.

## Build and upload

1. Clone or download this repository. Keep the sketch inside a directory named `line-follower-obstacle-avoidance`.
2. Open `line-follower-obstacle-avoidance.ino` in the Arduino IDE. The filename matches the directory, as required by Arduino.
3. Select **Arduino Uno** and the connected serial port.
4. Verify the sketch, then upload it with the wheels lifted off the ground.
5. Open the Serial Monitor at **9600 baud** to read labeled IR values and distance in centimeters.

Alternatively, with [Arduino CLI](https://arduino.github.io/arduino-cli/) installed, run these commands from the repository directory:

```sh
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli board list
# Replace the example port with the port reported above.
arduino-cli upload --fqbn arduino:avr:uno --port /dev/cu.usbmodemXXXX .
```

## Behavior

Obstacle detection takes priority over line following. The ultrasonic sensor is measured once per loop with a 30 ms echo timeout and at least 60 ms between triggers. Echo duration is converted to centimeters.

| Sensor reading | Motor command |
| --- | --- |
| No ultrasonic echo before timeout | Stop both motors |
| Obstacle at 25 cm or closer | Pivot left until the distance is clear |
| Clear distance, both IR sensors on black | Move forward |
| Clear distance, only right IR sensor on black | Pivot right |
| Clear distance, only left IR sensor on black | Pivot left |
| Clear distance, neither IR sensor on black | Stop both motors |

These are motor commands, not guaranteed physical movements: wheel orientation and motor wiring must be checked during calibration. Stopping sets all four driver inputs LOW. On an enabled L298N channel this commands braking; check the actual stopping distance on your assembled robot.

This is basic reactive avoidance. It does not plan a route around an obstacle or guarantee that it will find the line again. A missing echo also occurs when nothing is within the sensor's range; the robot deliberately stops in that case.

## Calibration and first run

1. With the wheels lifted, verify that both wheels move forward on a forward command, and that left/right commands pivot in the expected direction. If a motor runs backward, disconnect power and swap that motor's two output wires.
2. Read each IR sensor over the black line and the background. The default assumes black produces a value below `IR_LINE_THRESHOLD` (300). Adjust sensor mounting, sensor trims, and the threshold to separate those readings. If black produces higher readings, reverse the comparisons in `lineFollower()` and update the tests.
3. Position the sensors so both can detect the line when centered. Check that moving the line under only one sensor produces a turn toward that side. If readings overlap or the sensors cannot both see the line, change the mounting or track width.
4. Check the displayed distance against a measured object position. Adjust `OBSTACLE_DISTANCE_CM` (25) for your robot's speed, sensor position, and stopping distance. Check timeout behavior by disconnecting the echo wire with power off, then powering up again.
5. Test on the floor at low speed with clear space and a reachable power switch. The sketch runs the motors at the driver's enabled speed; it does not provide PWM speed control.

## Development checks

Run the sensor and motor regression checks with a C++ compiler; no Arduino hardware or additional packages are needed:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -pedantic tests/robot_test.cpp -o /tmp/line-follower-test
/tmp/line-follower-test
```

The test compiles the actual sketch against fake Arduino inputs and checks startup, motor directions, line loss, threshold boundaries, obstacle priority, echo timeout, and trigger timing. GitHub Actions runs this test and compiles the sketch for the Uno on pushes and pull requests. These checks do not replace a physical calibration run.

Use [Conventional Commits](https://www.conventionalcommits.org/), for example `fix: stop motors when the line is lost`. Repository instructions are in [AGENTS.md](AGENTS.md).

## License and author

Copyright (c) 2026 Adem Ragam. Released under the [MIT License](LICENSE).
