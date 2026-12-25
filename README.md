# Czochralski Crystal Growth System — Arduino Control

Embedded control code for a Czochralski crystal-growth semiconductor simulator, built at the University of Idaho. The system simulates single-crystal silicon growth: a seed crystal is dipped into molten silicon and slowly pulled upward while rotating, growing a cylindrical ingot.

![Arduino Mega controller board with relay shield and sensor wiring](images/controller-board.jpg)

*Arduino Mega 2560 controller board with relay shield, terminal breakout, and thermocouple/sensor wiring.*

## What it does

- **Multi-axis stepper motion control** (TMC2209 drivers) for crystal pull and rotation, with torque/velocity calibration
- **Temperature sensing and display** — MAX31865 RTD and MLX90614 IR sensors, thermocouple readout on LCD
- **DC motor control** (TB6612) and relay switching for heating/cooling elements
- Custom firmware on **Arduino Mega 2560** with a proto-shield circuit and SolidWorks-designed enclosure

## Layout

- `Main/` — current integrated firmware
- `Codes/` — subsystem sketches developed along the way (stepper, DC motor, sensors, LCD, relay)
- `Archive/` — earlier integrated version
- `images/` — hardware photos

## Roadmap

Move past breadboarding into an instrument–cable–controller configuration: wire-mapping and schematics, dual-screen output (temperatures, heater/fan status, strain-gauge mass tracking, turning rate, pull speed), and a stacked-shield architecture on the Mega.

## Author

Supreme Sharma — Honors B.S. Mechanical Engineering, University of Idaho (2028)
