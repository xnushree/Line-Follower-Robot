# Wiring and Pin Mapping

The firmware follows the circuit diagram and PCB design.

| Signal | Arduino pin |
|--------|:-----------:|
| Left IR sensor | D2 |
| Right IR sensor | D4 |
| Third sensor (not used yet) | D3 |
| Right motor ENA | D5 |
| Right motor IN1, IN2 | D6, D7 |
| Left motor ENB | D8 |
| Left motor IN3, IN4 | D9, D10 |

The schematic does not label left and right. If your robot steers away from the line, swap the two sensor pin numbers in the sketch.

## Why the left motor is driven differently
D8 cannot produce PWM on an Uno. The sketch holds ENB HIGH and applies PWM to IN3 or IN4 instead. The two motors may run at slightly different speeds, so check that the robot drives straight.

## Power and grounds
Connect each sensor's VCC to 5 V and join all grounds. Remove the L298N's ENA and ENB jumpers.
