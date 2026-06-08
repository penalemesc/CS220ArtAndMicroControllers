/*
  With the exeption of the Rick Rolling code, all of the code in this file was created by CPL. David Muscicant helped with making the code simpler
  during his friday office hours. 
  The Rick Rolling code "RickRoll.ino" (which is this file's companion) was found online and can be looked at the original by using the following link:
  https://projecthub.arduino.cc/rowan07/rickroll-piezo-buzzer-b3d9fd
  It was created by Rowan Packard, so all code credits go to them, and as they say, the song "Never Gonna Give you up" is the Creative Property of 
  Rick Astley. I am using this beeper version because I thought it would be an interesting artistic choice that there is a small chance of the song 
  playing whenever the LED is at its brightest 
*/

int beeperPin = 9;
int ledPin = 11;
void setup() {
  Serial.begin(9600);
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
  if (brightness == 255){
    // Change the direction the brightness goes in where it changes from increasing to decreasing again
    incrementDir  = -1;
    // Play the beeper tones
    tone(beeperPin, 440);
    delay(250);
    tone(beeperPin, 220);
    delay(250);
    tone(beeperPin, 523);
    noTone(beeperPin);

    // Check if random chance condition is met (random number is less than 10), if it is, play the Rick Roll
    if (random(0,99) < 10)
    {
      // Prepare RickRoll to be played at the desired starting point
      rollSetup();
      // Play the Rick Roll (28 was chosen after a bit of testing as being a great part to end it at)
      for (int i = 0; i <= 28; i++){
        rollLoop();
      }
    }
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
  
}