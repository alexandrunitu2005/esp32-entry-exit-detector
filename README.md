# ESP32 Entry/Exit Direction Detector

An ESP32 project that detects which way a person passes through a doorway, using two infrared (IR) obstacle sensors. An entry lights the green LED, an exit lights the red LED, and every event is reported over the serial port.

University project for *Applied Informatics – Project*, Faculty of Electronics, Telecommunications and Information Technology (ETTI), National University of Science and Technology POLITEHNICA Bucharest, 2025.

![Prototype on a breadboard: ESP32, two IR sensors and an RGB LED](images/setup.jpg)

## How it works

The two sensors are placed one after the other along the path, so the order in which they trigger gives the direction of movement:

- **Sensor A, then sensor B** within 2 s → **entry**: the green LED lights for 1.5 s and `>> INTRARE detectata` is printed.
- **Sensor B, then sensor A** within 2 s → **exit**: the red LED lights for 1.5 s and `<< IESIRE detectata` is printed.
- If the second sensor does not trigger within 2 s, the detection is cancelled.

This is implemented as a small state machine, checked every 50 ms:

| State | Meaning | Next |
|---|---|---|
| 0 | Idle | A triggers → 1, B triggers → 2 |
| 1 | A triggered, waiting for B | B within 2 s → entry, back to 0 |
| 2 | B triggered, waiting for A | A within 2 s → exit, back to 0 |

Any state returns to 0 after the 2 s timeout. The sensor outputs are active-low: `LOW` means an obstacle is detected.

## Hardware

- ESP32 development board
- 2 × IR obstacle sensor modules, powered from 3.3 V
- RGB LED, common cathode (red and green channels used)
- Breadboard and jumper wires

## Wiring

| Component | Pin | ESP32 |
|---|---|---|
| IR sensor A | OUT | GPIO 34 |
| IR sensor B | OUT | GPIO 35 |
| IR sensors A and B | VCC / GND | 3V3 / GND |
| RGB LED | Red | GPIO 25 |
| RGB LED | Green | GPIO 27 |
| RGB LED | Blue | GPIO 26 (wired, not used in the code) |
| RGB LED | Common cathode | GND |

GPIO 34 and 35 are input-only pins on the ESP32, which suits the sensor outputs.

## Running it

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the ESP32 board package.
2. Open `esp32 entry-exit project/sketch_may15a/sketch_may15a.ino`.
3. Select your ESP32 board and port, then upload.
4. Open the Serial Monitor at **115200 baud** and walk past the sensors.

## Possible improvements

- Replace the blocking `delay()` calls with `millis()`-based timing, so that a second person passing during the 1.5 s LED signal is not missed.
- Keep a count of the people inside (entries minus exits) and show it on a display.
