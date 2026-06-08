/*
  All of the code in this file was created by CPL. David Muscicant helped with making the code simpler
  during his friday office hours. 
*/

//// NEW COMMENT : For this assingment I copy pasted my code for the assignment due tuesday 7th and edited it to include the servos, the only thing that 
// I removed was the RickRoll because the appeal of it for this part of the assingment was removed, I was going to add it to
// part 2 but I didn't think it would be as interesting as the first one

// Include servo libraries 
#include <Servo.h>

// Define all the pins and required objects
int beeperPin = 9;
int ledPin = 11;
Servo posServo;
Servo crServo;

void setup() {
  //Begin serial for debuggin purposes
  Serial.begin(9600);

  //Attach servos to their pins
  posServo.attach(12);  
  crServo.attach(37);

  //Define output modes
  pinMode(ledPin, OUTPUT);
  pinMode(beeperPin, OUTPUT);
}

int brightness = 0;
// The following is a better way of doing the same thing that I was before, but much prettier, David Muscicant 
// helped me with it during the friday office hours
int incrementDir = 1;
void loop() {
  // Brightness varies depending on the direction that we want the light to take.
  brightness += incrementDir;
  if (brightness == 180){
    // Change the direction the brightness goes in where it changes from increasing to decreasing again
    incrementDir  = -1;
    // Play the beeper tones
    tone(beeperPin, 440);
    delay(250);
    tone(beeperPin, 220);
    delay(250);
    tone(beeperPin, 523);
    noTone(beeperPin);
  }

  else if (brightness == 0){
    //Change the direction the brightness goes in where it changes from decreasing to increasing again
    incrementDir = 1;
    // Play a tone when we are at 0
    tone(beeperPin, 116.5);
    delay(250);
    tone(beeperPin, 659.3);
    delay(300);
    tone(beeperPin, 349.2);

    noTone(beeperPin);// look it up, David introduced me to it, I looked it up on the documentation and yeah it just works
  }

  // Serial print adds enough of a delay that the LED looks natural when it increases and decreases its brightness, 
  // it is an interesting problem to have I think for now I just added an extra delay of 5 for every time it attempts to do anything 
  // and it makes it pretty similar to the serial.print delay,
  // but it is interesting that that was the case, good to know for future projects that serial print causes as much of a delay
  //Serial.println(brightness);
  delay(5);
  analogWrite(ledPin, brightness);
  posServo.write(brightness);
  crServo.write(brightness);
  
}