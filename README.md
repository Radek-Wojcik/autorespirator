# AutoRespirator

Remote-controlled mechanical ventilator for first-aid and CPR training: an ESP32 board and two stepper drivers squeeze a standard Ambu bag so instructors can stay focused on the students.

![License](https://img.shields.io/badge/license-MIT-blue) ![MCU](https://img.shields.io/badge/MCU-ESP32-informational)

<img src="docs/assets/side-view.jpg" alt="Side view of the AutoRespirator mechanism that compresses an Ambu bag" width="800">

## Key features

- **Hands-free, repeatable ventilation** — the mechanism compresses an Ambu bag the same way every stroke, so training scenarios do not depend on a person squeezing the bag.
- **Tidal volume of about 450 ml per stroke** — measured for the needs of a paramedic running training courses.
- **Wireless remote control** — two receiver channels, wired to the ESP32 as digital inputs, let the instructor trigger a stroke or toggle continuous ventilation from a distance.
- **Two operating modes in the current firmware** — a single stroke (down to the lower end-stop, then up to the upper one) and a continuous loop of strokes, with a travel timeout as a safety net. [DO POTWIERDZENIA: czy istnieje nowszy firmware z regulacją częstotliwości? W folderze jest tylko Test_v2.]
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

The ESP32 firmware (Arduino C++, `firmware/autorespirator_test_v2/`) steps both motors until an end-stop is hit or a 2.5 s timeout expires, waits 3 s after power-up before accepting any input, and reads the two remote channels with edge detection. This is the latest version in the project files (test version 2).

## Project structure

```
autorespirator/
├── firmware/    # ESP32 firmware (Arduino C++)
├── pcb/         # Altium project, schematic, board, Gerber files
└── docs/assets/ # photos and schematic
```

[DO POTWIERDZENIA: model CAD mechanizmu (.f3z/STEP) — nie znalazłem go w „Projekty moje”.]

## My role

Designed and built the device (mechanism, PCB, firmware) together with a paramedic who defined what the training needs.

## License

Distributed under the MIT License. See [LICENSE](LICENSE).

## Author

**Radosław Wójcik** — [GitHub](https://github.com/Radek-Wojcik)
