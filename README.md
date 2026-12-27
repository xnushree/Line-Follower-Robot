# Line Following Robot

An autonomous Arduino Uno robot that follows a black track using infrared sensing and differential steering, supported by mechanical design in SolidWorks.

<a href="media/demo.mp4"><img src="media/demo.gif" alt="The robot following the track" width="100%"></a>

## Contents
- [About the project](#about-the-project)
- [SolidWorks design](#solidworks-design)
- [Electronics and build](#electronics-and-build)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [PCB design and circuit](#pcb-design-and-circuit)
- [Getting started](#getting-started)
- [Repository layout](#repository-layout)
- [Documentation](#documentation)
- [Future improvements](#future-improvements)

## About the project

This was an academic project consisting of a student team of 5 members. The repository contains only the parts of the work that were available to me, so it is not a complete record of everything the team designed, built and tested.

The aim was a robot that can follow a winding track without any remote control. It brings together mechanical design, electronics and embedded programming.

## SolidWorks design

Mechanical modelling in SolidWorks was a central part of this project. Each main component was modelled and then brought together in a robot assembly, so that size, placement and fit could be studied in 3D.

| Model | What the drawing captures | Drawing |
|-------|---------------------------|---------|
| Arduino Uno | Board outline, about 66.04 x 53.34 mm | [View](cad/arduino-uno.jpg) |
| Motor driver | Shield-style board, about 66.71 x 53.08 mm | [View](cad/motor-driver.jpg) |
| IR sensor | Module body, about 31.24 x 14.22 mm, with emitter and receiver | [View](cad/ir-sensor.jpg) |
| DC geared motor | Gearbox, shaft and motor can | [View](cad/dc-geared-motor.jpg) |
| Wheel | 32.5 mm outer radius, spoked hub and a section view of the bore | [View](cad/wheel.jpg) |
| Battery | Body and terminals | [View](cad/battery.jpg) |

The work covered:

- **Part modelling:** building 3D models of the electronic and mechanical components.
- **Assembly:** combining the parts with the chassis into a [four-wheel robot model](cad/model-assembly.jpg).
- **Engineering drawings:** producing dimensioned orthographic, isometric and section views, collected on a [drawing sheet](cad/full-drawing-sheet.jpg).

The assembly is the design model. The prototype in the video differs from it in layout.

## Electronics and build

### Circuit
The schematic connects the IR sensors and an L298N motor driver to the Arduino Uno, with a DC-DC buck converter in the power path. It allows for three sensors, while the firmware uses two.

### Prototype
For the working robot, we soldered the connections by hand onto a PCB board.

### PCB design exercise
Separately, designing a custom board in EasyEDA and generating its Gerber files was a learning exercise in PCB making. The files show the design process and are not presented as the board used on the prototype.

### Firmware
The Arduino sketch reads two sensors continuously and chooses between driving forward, pivoting left, pivoting right and stopping, with PWM setting motor speed. Its pin mapping follows the schematic and has not been tested on the pictured prototype.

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
| Soldered PCB board and chassis | Hold the connections and parts together |

More detail is in [docs/hardware.md](docs/hardware.md).

## PCB design and circuit

![3D render of the PCB](media/pcb-3d-render.jpg)

The design files from the learning exercise are packaged in [gerbers-fabrication.zip](hardware/gerbers-fabrication.zip). Review them before ordering a board.

![Gerber viewer](media/pcb-gerber-view.jpg)

![Circuit diagram](hardware/schematic/circuit-diagram.jpg)

## Getting started

1. Clone or download this repository.
2. Wire the robot, following [docs/wiring.md](docs/wiring.md).
3. Open `firmware/line_follower/line_follower.ino` in the Arduino IDE.
4. Select **Arduino Uno** and your port, then upload.
5. Lift the wheels off the ground and test the sensors and motor directions.
6. Put the robot on the track with the line between the two sensors.

No external libraries are needed.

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
