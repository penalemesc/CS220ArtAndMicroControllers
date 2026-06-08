// All code here created by CPL

// Add the required Libraries
#include <Servo.h>

// Define pin for the Light sensor
int lightSPin = A11;

// Define servos from the servo library
Servo servo1;

// Define direction, position, max brightness, max position, flag and old maxes variables
int pos = 0;
int dir = 1;
// I am unsure what the maximum read for lack of light is, but from putting my hand 
//in front of the sensor 1000 seemed like a good number
int maxBr = 1000;
int maxPos = 0;
int flag = 0;
int oldMaxBr = 0;
int oldMaxPos = 0;

void setup() {
  // put your setup code here, to run once:
  // Define the pins for the servo and the light sensor to work as an input
  servo1.attach(37);
  pinMode(lightSPin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:

  // We update the position of our servo based on whichever direction we are currently going towards
  pos += dir;

  // Define current brightness variable
  int currBr = analogRead(lightSPin);

  // If the current brightness is "lower" (i.e. there is more light), then we change our maximum position
  if (currBr < maxBr){
    oldMaxBr = maxBr;
    oldMaxPos = maxPos;
    maxBr = currBr;
    maxPos = pos;
  }
  // If the position that we are on now is less bright than the one we had previously, go back to it and stay there for a bit (by changing flag to 1)
  else if (currBr > oldMaxBr){
    flag = 1;
    maxBr = oldMaxPos;
    maxPos = oldMaxPos;
  }

  // If we have reached the maximum degree of rotation, change the direction that we are turning in
  // 175 and 5 chosen because 1 and 180 appear to be out of the rotational range
  if (pos == 175){
    dir = -1;
  }
  else if (pos == 5)
  {
    dir = 1;
  }

  // The flag works as a ... flag, if flag is 1 (i.e. we have reached the maximum degree for that sweep)
  // then we want to move the servo to the maximum position, delay for 3 seconds and reset the maximum
  // brightness so that we do not always go to the first result that we find is good. Reset the flag
  // and make the position be the position we are in so that we do not start from the beggining again
  if (flag == 1){
    servo1.write(maxPos);
    delay(3000);
    maxBr = 1000; 
    pos = maxPos;
    flag = 0;
  }

  // Write the new degree that the servo is supposed to be in to the servo and add a small delay so that
  // we actually move there without serial.print
  servo1.write(pos);
  delay(5);
}