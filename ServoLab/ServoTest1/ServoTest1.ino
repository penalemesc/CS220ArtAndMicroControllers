#include <Servo.h>

Servo crServo;
Servo posServo;

void setup() {
  // put your setup code here, to run once:
  posServo.attach(21);
  crServo.attach(37);
}

void loop() {
  // put your main code here, to run repeatedly:
  posServo.write(5);
  delay(1000);
  posServo.write(120);
  delay(1000);
  crServo.write(180);
  delay(1000);
  crServo.write(20);
}
