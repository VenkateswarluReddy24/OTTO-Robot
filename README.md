# OTTO Robot — Biped Obstacle-Avoidance Walker

A four-servo educational biped built for robotics demonstrations. The robot measures the forward distance with an HC-SR04 ultrasonic sensor, walks when a valid reading indicates a clear path, and performs a buzzer, reverse and turn sequence when an obstacle is detected.

This repository contains **two independent firmware variants** supplied by Robotics Lab. Choose the sketch that matches your hardware and wiring. They are alternatives, not one combined program.

## Features

- Four independently controlled hip/leg and foot servos.
- Forward movement, reverse movement and turning with neutral/rest poses.
- Ultrasonic distance sensing with bounded echo timeout and invalid-measurement stop.
- Audible obstacle warning and serial diagnostic messages.
- Preserved movement directions, calibrated angles, timing and wiring from each original sketch.

## Hardware

| Component | Quantity |
|---|---:|
| Arduino Nano (classic ATmega328P; includes A6) or compatible board | 1 |
| Small positional hobby servo, e.g. SG90 | 4 |
| HC-SR04 ultrasonic module | 1 |
| Suitable buzzer (variant-specific; see below) | 1 |
| Suitable regulated servo supply, matching servo ratings | 1 |
| Biped chassis, legs, mounting hardware, wires | As needed |

Use a stable regulated supply rated for the servos' peak current. For typical 5 V servos use a suitable regulated 5 V servo supply, connect its ground to Arduino ground, and do not feed servo power from an Arduino I/O pin or directly from a 12 V adapter. Avoid binding the mechanism. Disconnect power before rewiring.

## Firmware variants and wiring

| Signal | Otto9 walker | Direct-servo walker |
|---|---|---|
| Left leg / hip | D2 | D2 |
| Right leg / hip | D3 | D3 |
| Left foot | D4 | D4 |
| Right foot | D5 | D5 |
| Buzzer | D6 | D10 |
| Ultrasonic TRIG | D7 | D8 |
| Ultrasonic ECHO | D8 | D9 |
| A6 argument to Otto9 initialization | A6 (requires compatible board) | Not used |
| Obstacle threshold | 20 cm | 15 cm |
| Turn sequence | Left (baseline calibration) | Right (baseline calibration) |
| Buzzer command | `tone()` (passive tone-capable buzzer) | Digital HIGH/LOW (appropriate active buzzer) |

### Install and upload

1. Install Arduino IDE and the board support for your exact controller. Select the board and correct serial port.
2. Choose one of the following sketches: `firmware/Otto9_Walker/Otto9_Walker.ino` or `firmware/DirectServo_Walker/DirectServo_Walker.ino`.
3. For the Otto9 variant, install the compatible Otto9 library that provides `Otto9.h`, its nine-argument `init`, `walk`, `turn`, `home`, and `setTrims`. The original library version is unspecified; do not assume other Otto library generations are drop-in replacements. For the direct-servo variant, install the Arduino Servo library.
4. Wire the selected variant exactly as above, and confirm voltage, ground, servo horn alignment and neutral standing position.
5. Verify the sketch in Arduino IDE; then upload. Test with the robot supported above the ground, gradually check motion on a level floor, and adjust trim only after confirming direction.
6. Open Serial Monitor at 9600 baud and observe distance and movement logs.

## Behavior and limitations

```mermaid
flowchart TD
  A[Read front ultrasonic distance] --> B{Valid reading?}
  B -- No --> C[Neutral pose and wait]
  B -- Yes --> D{Obstacle within threshold?}
  D -- No --> E[Advance one movement cycle]
  D -- Yes --> F[Stop and sound buzzer]
  F --> G[Reverse, turn, settle]
  C --> A
  E --> A
  G --> A
```

The sensor monitors the front only. There is no rear sensing or cliff detection; reverse and turn are timed, blocking motion sequences. Supervise the robot on a clear, level floor with adequate space; never use on a tabletop edge, staircase, or unattended near people. A missed echo stops forward motion rather than assuming the path is clear. Obstacle avoidance is a demo behavior, not a certified collision-prevention system.

## Validation

Static source review and regression checks are included. Arduino compilation and physical testing of the revised versions are pending. See [review and test plan](docs/REVIEW_AND_TEST_PLAN.md) and run `python3 tests/static_check.py`.

## Attribution

Firmware variants supplied by Robotics Lab / VenkateswarluReddy24. Otto9 and Arduino Servo are external dependencies, not copied into this repository; they retain their own licenses. The project license is pending owner selection; no new redistribution license is granted here.
