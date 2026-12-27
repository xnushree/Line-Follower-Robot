# Hardware Overview

## Controller
The Arduino Uno reads the IR sensors as digital inputs and drives the motor driver with direction signals and PWM.

## Sensors
Each IR module has an emitter, a receiver and a comparator with an adjustment potentiometer. It has three connections: VCC, GND and OUT. The firmware uses two modules; the schematic provides for three.

## Motor driver
The schematic uses an L298N dual H-bridge. Each motor gets two direction inputs and one enable input. The CAD drawing shows a shield-style driver, so check which driver you have before wiring.

## Power
The schematic feeds the buck converter output to the motor driver supply and the Arduino VIN pin. Before connecting a battery, measure the converter output and make sure it suits your driver, motors and board. The Uno's VIN is recommended at 7–12 V.

## Mechanical
DC geared motors trade speed for torque, which gives steadier movement on the track. See the drawings in [`cad/`](../cad) for dimensions.
