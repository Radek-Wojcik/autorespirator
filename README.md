# AutoRespirator

Remote-controlled mechanical ventilator for first-aid and CPR training: an ESP32 board and two stepper drivers squeeze a standard Ambu bag so instructors can stay focused on the students.

![License](https://img.shields.io/badge/license-All%20rights%20reserved-red) ![MCU](https://img.shields.io/badge/MCU-ESP32-informational)

<img src="docs/assets/side-view.jpg" alt="Side view of the AutoRespirator mechanism that compresses an Ambu bag" width="800">

## Key features

- **Hands-free, repeatable ventilation** — the mechanism compresses an Ambu bag the same way every stroke, so training scenarios do not depend on a person squeezing the bag.
- **Tidal volume of about 450 ml per stroke** — measured for the needs of a paramedic running training courses.
- **Wireless remote control** — two receiver channels, wired to the ESP32 as digital inputs, let the instructor trigger a stroke or toggle continuous ventilation from a distance.
- **Two operating modes in firmware 1.0** — a single stroke (down to the lower end-stop, then up to the upper one) and a continuous loop of strokes, with a travel timeout as a safety net.
- **Custom PCB** — ESP32, two stepper-motor drivers and end-stop inputs on one board.
- **Designed with a paramedic** — built together with a practicing paramedic to match what a first-aid course needs.

## Hardware

<table>
<tr>
<td><img src="docs/assets/front-view.jpg" alt="Front view of the AutoRespirator" width="400"></td>
<td><img src="docs/assets/pcb.jpg" alt="Assembled AutoRespirator control board" width="400"></td>
<td><img src="docs/assets/schematic.png" alt="Schematic of the AutoRespirator control board" width="400"></td>
</tr>
<tr>
<td><img src="docs/assets/rear-view.jpg" alt="Rear view of the AutoRespirator housing with ventilation slots" width="400"></td>
<td></td>
<td></td>
</tr>
</table>

| Subsystem | Implementation |
|---|---|
| Controller | ESP32 on a custom PCB |
| Actuation | Two stepper motors driven in parallel (shared step signal, opposite direction), two end-stop switches |
| Load | Standard Ambu bag |
| Control | Radio receiver channels read as digital inputs; single-stroke and continuous modes |

## Firmware

The ESP32 firmware (Arduino C++, `firmware/autorespirator_v1_0/`) steps both motors until an end-stop is hit or a 2.5 s timeout expires, waits 3 s after power-up before accepting any input, and reads the two remote channels with edge detection. This is the official release, version 1.0.

## Project structure

```
autorespirator/
├── cad/         # STEP model of the mechanism
├── firmware/    # ESP32 firmware (Arduino C++)
├── pcb/         # Altium project, schematic, board, Gerber files
└── docs/assets/ # photos and schematic
```

The CAD model of the mechanism (Fusion 360, exported as STEP) is in [`cad/`](cad/).

## My role

Designed and built the device (mechanism, PCB, firmware) together with a paramedic who defined what the training needs.

## License

Copyright (c) 2026 Radosław Wójcik. All rights reserved. No use, copying, modification or distribution without the author's written permission. See [LICENSE](LICENSE).

## Author

**Radosław Wójcik** — [GitHub](https://github.com/Radek-Wojcik)
