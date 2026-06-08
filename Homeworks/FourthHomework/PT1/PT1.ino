// All code here created by CPL

// Add the required Libraries
#include <Servo.h>

// Define pin for the Light sensor
int lightSPin = A11;

// Define servos from the servo library
Servo servo1;

// Define direction and position variables
int pos = 0;
int dir = 1;

void setup() {
  // put your setup code here, to run once:
  // Include serial for PT1
  Serial.begin(9600);

  // Define the pins for the servos and the light sensor to work as an input
  servo1.attach(37);
  pinMode(lightSPin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:

  // We update the position of our servo based on whichever direction we are currently going towards
  pos += dir;

  // If we have reached the maximum degree of rotation, change the direction that we are turning in
  if (pos == 180){
    dir = -1;
  }
  else if (pos == 0)
  {
    dir = 1;
  }
  // Write the new degree that the servo is supposed to be in to the servo and read from the 
  // light sensor. No delay used because Serial.print adds one that is big enough that I find 
  // even a delay of 1 to be too much.
  servo1.write(pos);
  Serial.println(analogRead(lightSPin));
}
