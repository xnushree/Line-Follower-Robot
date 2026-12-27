# Testing and Troubleshooting

## Test in this order
1. With the wheels raised, confirm both motors spin forward when both sensors see white.
2. Hold dark tape under one sensor at a time and check the pivot direction.
3. Adjust each sensor's potentiometer until its indicator changes reliably between white and black.
4. Test on a straight line before trying curves.

## Common problems

| Problem | Likely cause and fix |
|---------|----------------------|
| Nothing moves | Check power, common ground and that pins match your wiring |
| One motor runs backwards | Swap that motor's two wires |
| Turns away from the line | Swap the two sensor pin numbers in the sketch |
| Stops immediately | Both sensors read dark; adjust sensitivity or spacing |
| Overshoots curves | Lower `MOTOR_SPEED` |
| Arduino resets when motors start | Check battery charge and supply voltage |
