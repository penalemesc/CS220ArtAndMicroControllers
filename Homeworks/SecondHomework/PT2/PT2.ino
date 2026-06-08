// Code is identical to first part except for the inclusion of the servo code

#include <Servo.h>

// Define output pins
int beeperPin = 9;
int ledPin = 11;

// Define input pins (you can save an analog pin as an int, I did not know that until I tried compiling it and it compiled, its interesting that you can)
int sw = 32;
int xPin = A1;

// Extra definitions
int brightness = 0;

Servo posServo;
Servo crServo;

void setup() {
  // put your setup code here, to run once:
  //Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(beeperPin, OUTPUT);

  posServo.attach(12);
  crServo.attach(37);

  // The _PULLUP  is from the Arduino documentation: https://docs.arduino.cc/learn/microcontrollers/digital-pins/ 
  // as in my testing (i.e. a series of serial prints) the switch was giving me mainly 0 as its value, with a random amount of 1s, through the _PULLUP 
  // the input is a stable 1 when not pressed and 0 when pressed 
  pinMode(sw, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  int btnState = digitalRead(sw);
  int x = analogRead(xPin);
  if(btnState == LOW) {
    tone(beeperPin, x);
  }
  else {
    noTone(beeperPin);
  }

  // Again, a lot of testing with Serial prints (that were removed at time of submission) lead me to see that at least for 
  // this switch on its x axis the variation at resting is somewhere between 490 and 515, on average 498 and 487 seemed to
  // be the most common at least when using serial monitor.
  // It is weird however that when I removed the serial monitor the average range seemed to increase
  // (which is why the "dead" range is so large as I could not find exactly where it was supposed to be).
  // By having this range where there "is no input" or "input is dead" we can prevent brightness increasing without our 
  // control.
  if (x > 515 && brightness <= 180){
    brightness ++;
    
  }
  else if (x < 490 && brightness > 0){
    brightness --;
  }
 
  delay(5);
  posServo.write(brightness);
  crServo.write(brightness);
  analogWrite(ledPin, brightness);

}
