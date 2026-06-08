/* 
  Unless otherwise specified in this header, all code was done by CPL.
  My word was "Frustrated", I wanted to make the code as frustrating to look at. However I was strongly recommended 
  to make the code with the best practices I could since it would not be a part of the presentation and rather simply 
  something that the grader will deal with, which seems like a reasonable thing to consider in retrospect.
  With that in mind, I tried to get the code to be as simple and good as I could, however some leftovers from the original idea
  might have been left.

  The Rick Rolling code "RickRoll.ino" (which is this file's companion) was found online and can be looked at the original by using the following link:
  https://projecthub.arduino.cc/rowan07/rickroll-piezo-buzzer-b3d9fd
  It was created by Rowan Packard, so all code credits go to them, and as they say, the song "Never Gonna Give you up" is the Creative Property of 
  Rick Astley. 
*/
#include <Servo.h>

// Define LED pins
int led1 = 11;
int led2 = 7;
int led3 = 4;

// Define Button pins
int btn1 = 3;
int btn2 = 38;
int btn3 = 34;
int touch = 16;

// Define Servos
Servo pos1;
Servo pos2;

// Define Potentiometer pins
int pot1 = A11;
int pot2 = A8;

// Define Beeper pins
int beeper = 9;

// Define Global Variables
int flag1 = 0;
int flag2 = 0;
int flag3 = 0;
int music = 1;

void setup() {
  // put your setup code here, to run once:
  // Servo pins setup
  pos1.attach(12);
  pos2.attach(21);

  // Define outputs
  pinMode(beeper, OUTPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  //Define inputs
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(touch, INPUT_PULLUP);

  while (digitalRead(touch) == 1){
    // Do nothing until we receive a signal from the touch sensor, just so that it is frustrating
    // to not know what to do with everything in there
  }
  rollSetup();
}

void loop() {
  // put your main code here, to run repeatedly:
  long p1Val = analogRead(pot1); //longs because the fake map does not work if they are integers
  long p2Val = analogRead(pot2);
  // This is doing the same thing as the map function, this is becauase this is the math behind the map 
  // function as per Arduino's documentation: https://docs.arduino.cc/language-reference/en/functions/math/map/
  // The reason for why I do this instead of map is because I wanted to figure out how map worked
  // I think it is a very useful function that many programming languages have, but I did not love
  // that I did not understand how it worked, so I built this to make sure that I do. It is kind of fun 
  p1Val = ((p1Val-1023)*(0-180)/(0-1023))+180;
  p2Val = ((p2Val-1023)*(0-180)/(0-1023))+180;
  //Reverse values to make sure that the Servo moves in the same direction as the potentiometer
  p1Val = 180-p1Val;
  p2Val = 180-p2Val;
  
  // If we are attempting to shut it off, then play the song. If we have already done it 
  // and would like to try again, try again!
  if (music == 1){
    rollLoop();
  }
  else if (music == 0 && digitalRead(touch) == LOW){
    rollSetup();
    music = 1;
  }

  // Sequence Handler, they all have the "music" case so that we can make sure that we are 
  // handling sequences when we are actually trying to get it to turn off
  if (digitalRead(btn1) == LOW && flag1 != 1 && music == 1){
    flag1 = 1;
  }
  else if (digitalRead(btn2) == LOW && p1Val > 70 && p1Val < 110 && flag1==1 && music == 1){ 
    flag2 = 1;
  }
  else if (digitalRead(btn3) == LOW && (p2Val > 170 || p2Val < 10) && flag2==1 && music == 1){
    flag3 = 1;
  }
  // The following is a somewhat longer if case, it restarts the flags to 0 if the wrong sequence
  // is done at the wrong time.
  else if ((digitalRead(btn2) == LOW && (p1Val < 70 || p1Val > 110||flag1!=1)) || /**/
  (digitalRead(btn3) == LOW && ((p2Val < 170 && p2Val > 10)||flag2!=1))
  ){
    flag1 = 0;
    flag2 = 0;
    flag3 = 0;
  }

  // If the correct flag/s is met, we want to make sure that whatever we need to do with that
  // flag up is done
  if (flag1 == 1){
    pos1.write(p1Val); // Write to the servo the position of the potentiometer associated with it
  }
  if (flag2 == 1){
    pos2.write(p2Val); // Write to the servo the position of the potentiometer associated with it
  }
  if (flag1 == 1 && flag2 == 1 && flag3 == 1 && digitalRead(touch) == LOW)
  {
    // Simple led off led on led off sequence
    digitalWrite(led1, 0);
    digitalWrite(led2, 0);
    digitalWrite(led3, 0);
    delay(100);
    digitalWrite(led1, 1);
    digitalWrite(led2, 1);      
    digitalWrite(led3, 1);
    delay(100);

    // Make sure the leds don't turn back on either and servos cant move
    // so that the user is not confused about what the flashing meant
    flag1 = 0;
    flag2 = 0;
    flag3 = 0;
    music = 0;
  }

  // Write whatever value the flags have to the LEDs
  digitalWrite(led1, flag1);
  digitalWrite(led2, flag2);
  digitalWrite(led3, flag3);
}
