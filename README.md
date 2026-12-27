# Line Following Robot

An Arduino Uno robot that follows a black track on its own, using infrared sensors to see the line and two DC motors to steer.

<a href="media/demo.mp4"><img src="media/demo.gif" alt="The robot following the track" width="100%"></a>

## Contents
- [About the project](#about-the-project)
- [How it was made](#how-it-was-made)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [PCB and circuit](#pcb-and-circuit)
- [Getting started](#getting-started)
- [Repository layout](#repository-layout)
- [Documentation](#documentation)
- [Future improvements](#future-improvements)

## About the project

This was a group project. The repository contains only the parts of the work that were available to me, so it is not a complete record of everything the team designed, built and tested.

The aim was a small robot that can follow a winding track without any remote control. It brings together mechanical design, electronics and embedded programming.

## How it was made

### 1. Mechanical design
The components and the robot assembly were modelled in SolidWorks, including the Arduino, motor driver, IR sensor, geared motor, wheel and battery. The drawings record their dimensions, which helps in planning where each part sits. They are kept in the [`cad/`](cad) folder. The design model differs in layout from the prototype in the video.

### 2. Circuit design
The circuit connects the IR sensors and an L298N motor driver to the Arduino Uno, with a DC-DC buck converter in the power path. The schematic allows for three sensors, while the current firmware uses two.

### 3. PCB design
A board of about 130 x 80 mm was laid out in EasyEDA to carry these connections more neatly than loose wiring. The Gerber and drill files needed for manufacturing are included.

### 4. Firmware
The Arduino sketch reads the two sensors continuously and chooses between driving forward, pivoting left, pivoting right and stopping. PWM sets the motor speed.

### 5. Prototype
The assembled robot was run on a white board with a curved black track, as shown above. The pin mapping in this repository follows the schematic and has not been tested on the pictured prototype.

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

## PCB and circuit

![3D render of the PCB](media/pcb-3d-render.jpg)

Upload [gerbers-fabrication.zip](hardware/gerbers-fabrication.zip) to a PCB manufacturer to order the board.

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
