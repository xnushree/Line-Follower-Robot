# Firmware Explained

Source: [`line_follower.ino`](../firmware/line_follower/line_follower.ino)

**`setup()`** sets the motor pins as outputs and the sensor pins as inputs, then stops both motors so the robot does not jump at power-on.

**`loop()`** reads both sensors over and over and chooses forward, pivot left, pivot right or stop.

**`rotateMotor(right, left)`** takes a signed speed for each motor. A positive value runs it forward, a negative value runs it in reverse and zero stops it. The size of the number sets the PWM duty.

## Tuning
`MOTOR_SPEED` is 180 out of 255, about 71% duty. Lower it if the robot overshoots curves. Raise it if the motors struggle to start.

## Limitations
The control is on/off, so the robot can wobble. It also stops whenever both sensors see dark, including at wide crossings.
