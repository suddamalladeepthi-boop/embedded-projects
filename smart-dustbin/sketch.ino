#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;
const int threshold = 20; // cm

Servo lid;

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  lid.attach(servoPin);
  lid.write(0);
}

void loop() {
  long d = readDistanceCm();
  Serial.println(d);
  if (d > 0 && d < threshold) {
    lid.write(90);
    delay(3000);
    lid.write(0);
  }
  delay(100);
}
