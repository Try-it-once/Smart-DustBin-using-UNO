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

  // Initially close the dustbin
  dustbinServo.write(0);

  delay(500);
}

void loop()
{
  // Generate ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Read echo
  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration > 0)
  {
    distance = duration * 0.0343 / 2;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance <= 20)
    {
      Serial.println("Dustbin OPEN");

      dustbinServo.write(90);

      delay(3000);

      Serial.println("Dustbin CLOSED");

      dustbinServo.write(0);

      delay(1000);
    }
  }
  else
  {
    Serial.println("No object detected");
    dustbinServo.write(0);
  }

  delay(200);
}