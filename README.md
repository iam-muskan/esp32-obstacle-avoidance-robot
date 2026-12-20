# ESP32 obstacle-avoidance robot

An autonomous obstacle-avoidance robot on an ESP32, built during a one-month robotics internship at The Neotia University, Sarisha, West Bengal, in June 2025.

## What it does

The robot drives forward on two stepper-driven wheels until the ultrasonic sensor in front of it reports an obstacle closer than 50 cm. It then stops, sweeps a servo-mounted sensor across four headings, picks the clearest one, pivots towards it, recentres the sensor and drives on.

## Hardware

| Part | ESP32 pin |
| --- | --- |
| Left stepper DIR / PUL / EN | 13 / 27 / 15 |
| Right stepper DIR / PUL / EN | 26 / 14 / 4 |
| HC-SR04 TRIG / ECHO | 12 / 25 |
| Servo signal (sensor head) | see note below |

The drive is two stepper motors through DIR/PUL/EN driver boards, so speed and distance are set by step count and step delay rather than by PWM duty.

## How the code works

- `setup()` puts the six motor pins and the ultrasonic pins into the right modes, enables both drivers (EN low), attaches the servo and centres it at 90 degrees, and opens serial at 9600 baud.
- `loop()` reads the front distance. Above 50 cm it calls `moveForward(200)`: both drivers get the same direction and 200 pulses with an 800 us half-period, so the robot advances one fixed increment.
- Below 50 cm it scans: `scanAtAngle()` moves the servo to each of {45, 0, 180, 135} degrees, waits 500 ms for the head to settle, and reads the distance.
- It takes the index of the largest of the four distances and pivots: a small turn (25 steps) for the two near-side headings, a large turn (50 steps) for the two extremes. `turnInPlace()` drives the two wheels in opposite directions so the robot rotates on the spot.
- The servo is recentred, and the robot advances one increment.

`getDistance()` is the standard HC-SR04 sequence: 2 us low, 10 us high pulse on TRIG, then `pulseIn(ECHO)` and distance in centimetres as `duration * 0.034 / 2`.

## Building it

1. Arduino IDE with ESP32 board support; select the ESP32 Dev Module.
2. Install the `ESP32Servo` library (Library Manager).
3. Wire per the table above.
4. Upload `PROJECT_MARIA.ino` and open the serial monitor at 9600 baud.

## State of this code

This is the sketch as it ran on the robot, recovered from Google Drive. Two things to know before you compile it:

- `SERVO_PIN` is not defined in this copy. The `#define` line under the "Servo Pin for Head" comment is missing, so add `#define SERVO_PIN <your pin>` before `headServo.attach(SERVO_PIN)` will compile.
- The comment on the scan array says "Left 45, Left 90, Right 90, Right 45" but the values are {45, 0, 180, 135}; 0 and 180 are the two extremes of the sweep, not the mid angles the comment names.

No wiring photograph or schematic is in this repo yet.
