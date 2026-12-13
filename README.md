# Smart-DustBin-using-UNO
Automatic Smart Dustbin using Arduino UNO, HC-SR04 Ultrasonic Sensor and Servo Motor
# Overview
This mini project is an automatic smart dustbin developed using Arduino UNO, an HC-SR04 ultrasonic distance sensor, and a servo motor.
The system detects a person who comes closer to the dustbin and automatically opens the lid without physical contact.
# Components Required
•	Arduino UNO
•	HC-SR04 Ultrasonic Distance Sensor
•	SG90 Servo Motor
•	Jumper Wires
•	Dustbin with movable lid
# Working Principle
1.	The ultrasonic sensor continuously measures the distance.
2.	Arduino UNO processes the distance  information.
3.	When an object is detected within 20 cm, the servo motor opens the lid.
4.	The lid remains open for 3 seconds.
5.	The servo motor automatically closes the lid.
# Circuit Connections
| Component | Arduino UNO Pin |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Servo Control | D6 |
| Servo GND | GND |
| Servo Power | 5V |
## Arduino Source Code

The following Arduino program controls the ultrasonic
sensor and servo motor.

```cpp
#include <Servo.h>

Servo dustbinServo;

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

long duration;
float distance;

void setup()
{
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  dustbinServo.attach(servoPin);
  dustbinServo.write(0);
}

void loop()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration > 0)
  {
    distance = duration * 0.0343 / 2;

    Serial.print("Distance: ");
    Serial.println(distance);

    if (distance <= 15)
    {
      dustbinServo.write(90);
      delay(3000);
      dustbinServo.write(0);
    }
  }

  delay(200);
}
```
## Circuit Diagram
![Smart Dustbin Circuit Diagram](Images/smart-dustbin-using-uno.png)
# Project Outcome
Successfully developed an automatic touch-free smart dustbin prototype using Arduino UNO, an ultrasonic sensor, and a servo motor.
