# Repository instructions

- Keep this an Arduino Uno sketch with no external libraries. Prefer small, readable changes.
- The main sketch must match the directory name: `line-follower-obstacle-avoidance.ino`.
- Preserve the documented pin assignments unless a hardware change is requested. Update README wiring and calibration instructions when behavior changes.
- Stop both motors on lost line or missing ultrasonic echo. Keep the echo timeout and the HC-SR04 trigger interval.
- Keep the MIT license and copyright attribution.
- Add regression checks for changes to motor commands or sensor decisions in `tests/robot_test.cpp`.
- Run `g++ -std=c++11 -Wall -Wextra -Werror -pedantic tests/robot_test.cpp -o /tmp/line-follower-test && /tmp/line-follower-test`. When Arduino CLI is available, also run `arduino-cli compile --fqbn arduino:avr:uno .`.
- Use Conventional Commits, such as `fix: stop motors when the line is lost` or `docs: clarify sensor calibration`.
