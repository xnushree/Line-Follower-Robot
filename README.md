# Line Following Robot

An Arduino Uno robot that follows a black track on its own. Two infrared sensors watch the floor, and the Arduino steers by changing how each motor turns. The project covers the whole build: firmware, circuit design, PCB files, CAD drawings and a working prototype.

![The robot following a track](media/demo.gif)

▶ [Watch the demo clip](media/demo.mp4)

## Contents
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Getting started](#getting-started)
- [PCB](#pcb)
- [CAD model](#cad-model)
- [Repository layout](#repository-layout)
- [Documentation](#documentation)
- [Future improvements](#future-improvements)

## How it works

A dark line reflects much less infrared light than a white surface. Each sensor turns that difference into a simple digital signal, and the robot reacts to the pair of readings:

| Left sensor | Right sensor | What the robot does |
|:-----------:|:------------:|---------------------|
| Light | Light | Drives forward, with the line between the sensors |
| Light | Dark | Pivots right to get back over the line |
| Dark | Light | Pivots left to get back over the line |
| Dark | Dark | Stops |

To pivot, one wheel runs forward while the other runs in reverse, which helps on tight curves.

## Hardware

| Part | Role |
|------|------|
| Arduino Uno | Reads the sensors and controls the motors |
| IR sensor modules | Detect the line |
| Motor driver (L298N in the schematic) | Supplies the current the motors need |
| DC geared motors and wheels | Move the robot |
| DC-DC buck converter (LM2596 type) | Regulates the supply voltage |
| Battery | Powers everything |
| Custom PCB and chassis | Hold it all together |

More detail is in [docs/hardware.md](docs/hardware.md).

## Getting started

1. Clone or download this repository.
2. Wire the robot, following [docs/wiring.md](docs/wiring.md).
3. Open `firmware/line_follower/line_follower.ino` in the Arduino IDE.
4. Select **Arduino Uno** and your port, then upload.
5. Lift the wheels off the ground and test the sensors and motor directions.
6. Put the robot on the track with the line between the two sensors.

No external libraries are needed.

## PCB

The board is about 130 × 80 mm and was designed in EasyEDA.

![3D render of the PCB](media/pcb-3d-render.jpg)

Upload [gerbers-fabrication.zip](hardware/gerbers-fabrication.zip) to a PCB manufacturer to order it. The firmware matches its pin layout.

![Gerber viewer](media/pcb-gerber-view.jpg)

### Circuit diagram
![Circuit diagram](hardware/schematic/circuit-diagram.jpg)

## CAD model

![CAD assembly](cad/model-assembly.jpg)

This is the design model; the built prototype differs from it in layout. Dimensioned drawings:

| | |
|:-:|:-:|
| ![Arduino Uno](cad/arduino-uno.jpg) Arduino Uno | ![Motor driver](cad/motor-driver.jpg) Motor driver |
| ![IR sensor](cad/ir-sensor.jpg) IR sensor | ![Geared motor](cad/dc-geared-motor.jpg) Geared motor |
| ![Wheel](cad/wheel.jpg) Wheel | ![Battery](cad/battery.jpg) Battery |

[View the full drawing sheet](cad/full-drawing-sheet.jpg)

## Repository layout

```
.
├── firmware/line_follower/   Arduino sketch
├── hardware/
│   ├── schematic/            Circuit diagram
│   ├── gerbers/              PCB layers and drill files
│   └── gerbers-fabrication.zip
├── cad/                      Drawings and assembly renders
├── media/                    Demo and PCB images
└── docs/                     Detailed guides
```

## Documentation
- [Hardware overview](docs/hardware.md)
- [Wiring and pin mapping](docs/wiring.md)
- [Firmware explained](docs/firmware.md)
- [Testing and troubleshooting](docs/troubleshooting.md)

## Future improvements
- Use a third sensor (the schematic already has one) for smoother tracking
- Add proportional or PID control to reduce zig-zagging
- Search for the line when it is lost, and handle junctions
- Move ENB to a PWM pin in the next PCB revision
