/*
 * Line Following Robot - Arduino Uno
 *
 * Two digital IR sensors steer two DC motors so the robot stays on a
 * dark line over a light surface.
 *
 * Sensor reading: LOW = light surface, HIGH = dark line.
 *
 * Pin numbers follow hardware/schematic/. See docs/wiring.md.
 */

// IR sensor inputs and PWM duty (0-255)
#define IR_SENSOR_RIGHT 4
#define IR_SENSOR_LEFT 2
#define MOTOR_SPEED 180

// Right motor: enable (PWM) and direction pins
const int enableRightMotor = 5;
const int rightMotorPin1 = 6;
const int rightMotorPin2 = 7;

// Left motor: D8 has no PWM, so it is held HIGH and the speed
// is set on the direction pins (D9 and D10, both PWM)
const int enableLeftMotor = 8;
const int leftMotorPin1 = 9;
const int leftMotorPin2 = 10;

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed);

void setup()
{
    pinMode(enableRightMotor, OUTPUT);
    pinMode(rightMotorPin1, OUTPUT);
    pinMode(rightMotorPin2, OUTPUT);

    pinMode(enableLeftMotor, OUTPUT);
    pinMode(leftMotorPin1, OUTPUT);
    pinMode(leftMotorPin2, OUTPUT);

    pinMode(IR_SENSOR_RIGHT, INPUT);
    pinMode(IR_SENSOR_LEFT, INPUT);

    digitalWrite(enableLeftMotor, HIGH);
    rotateMotor(0, 0);
}

// Read both sensors and pick a movement
void loop()
{
    int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
    int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);

    if (rightIRSensorValue == LOW && leftIRSensorValue == LOW)
    {
        rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
    }
    else if (rightIRSensorValue == HIGH && leftIRSensorValue == LOW)
    {
        rotateMotor(-MOTOR_SPEED, MOTOR_SPEED);
    }
    else if (rightIRSensorValue == LOW && leftIRSensorValue == HIGH)
    {
        rotateMotor(MOTOR_SPEED, -MOTOR_SPEED);
    }
    else
    {
        rotateMotor(0, 0);
    }
}

// Sign sets direction, magnitude sets speed, zero stops
void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
    if (rightMotorSpeed < 0)
    {
        digitalWrite(rightMotorPin1, LOW);
        digitalWrite(rightMotorPin2, HIGH);
    }
    else if (rightMotorSpeed > 0)
    {
        digitalWrite(rightMotorPin1, HIGH);
        digitalWrite(rightMotorPin2, LOW);
    }
    else
    {
        digitalWrite(rightMotorPin1, LOW);
        digitalWrite(rightMotorPin2, LOW);
    }

    analogWrite(enableRightMotor, abs(rightMotorSpeed));

    analogWrite(leftMotorPin1, leftMotorSpeed > 0 ? leftMotorSpeed : 0);
    analogWrite(leftMotorPin2, leftMotorSpeed < 0 ? -leftMotorSpeed : 0);
}
