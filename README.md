# Smart Dustbin – Waste Segregation Prototype

An Arduino-based dustbin that detects waste and sorts it into wet or dry compartments.

## How it works

1. The HC-SR04 ultrasonic sensor detects waste on the flap (closer than 15 cm).
2. The moisture sensor takes 5 readings.
3. The servo tilts the flap to the wet or dry side, then returns to center.

## Components

- Arduino Uno
- HC-SR04 ultrasonic sensor
- Moisture sensor module (analog output)
- Servo motor (e.g. SG90)
- Jumper wires and power supply

## Wiring

| Component | Arduino pin |
|---|---|
| HC-SR04 TRIG | D7 |
| HC-SR04 ECHO | D6 |
| Moisture sensor AO | A0 |
| Servo signal | D9 |
| All VCC / GND | 5V / GND |

## Setup

1. Open `smart_dustbin.ino` in the Arduino IDE (it uses the `Servo` library).
2. Select **Arduino Uno** and the correct port, then upload.
3. Open the Serial Monitor at 9600 baud.

## Calibration

Note the readings for dry and wet waste, then set `WET_THRESHOLD` (default 700) between them. Adjust `DETECT_CM`, `WET_ANGLE` and `DRY_ANGLE` to fit your build.

## Troubleshooting

If the Arduino resets when the servo moves, power the servo from a separate 5V supply and connect the grounds together.

## Team

B.Tech Mechatronics Engineering, Symbiosis Skills and Professional University (AY 2025-26)

- Krishna Dev M
- Dewank Milind Patil
- Vishal Verma
- Samruddhi Ware
- Manas Ramesh Sapkale
