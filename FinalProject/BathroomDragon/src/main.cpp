/*
  All code here written by CPL, the best explanation for what each individual aspect of the code does is in the KioskDragon code
  This code was written after it thus unless otherwise specified, that is considered to be a base from which I am working from. 
  This is all to say the knowledge base is the same and thus the references from there were also used here.
*/

// Include the required libraries and animations
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "looping.h"

// Declare the screen object 
TFT_eSPI tft = TFT_eSPI();

// Declare the sprites, they take in a pointer to the screen to which they will be written (i.e. TFT)
TFT_eSprite drSpr = TFT_eSprite(&tft);
TFT_eSprite bg = TFT_eSprite(&tft);
// Define the transparent sprite so that I do not get it mixed up accidentally
int transparente = TFT_BLUE;
// Define the iterator for the animation
int i = 0;

void setup() {
  // put your setup code here, to run once:
  // Begin serial and give it a bit of time to fully initialize
  Serial.begin(115200);
  delay(2000);
  Serial.println("Serial on");
  // Initialize the screen
  tft.init();
  tft.setRotation(2);
  tft.setSwapBytes(true);
  // Create the sprites in memory
  drSpr.createSprite(192,192);
  bg.createSprite(240,240);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available() > 0){
    // Make the screen roughly the same colour as the bathroom's wall
    bg.fillSprite(TFT_DARKGREY);
    bg.pushSprite(0,0, transparente);
    // Small delay so that the ESP can react to the fact that it does not need to draw the dragon in the else case (the pushSprite is very efficient and fast so an extra delay is needed otherwise we will be constantly overwriting the screen with wrong sprites (i.e. the dragon))
    delay(50);
  }
  else {
    // If we are at the end of the animation restart it.
    if (i == 12){
      i = 0;
    }
    bg.fillSprite(TFT_DARKGREY);
    // This function pushes a given sprite (defined by i) from the spritesheet "looping" to the drSpr object that we. I am unsure why I need to remove 192 from the spritesheet, I believe it has to do with the endianess of it, but I have not tested enough to fully know. The idea for how to use this method came from the Carl-o-gotchi project, the 192 is the size of the individual spritesheet
    drSpr.pushImage(-192*i, 0,LOOPING_WIDTH, LOOPING_HEIGHT, looping);

    // We push the drSpr object to the background sprite object (through pointers). This is done because by printing the sprite to a background, we can then redraw the background on top of the previous sprites and prevent the animations from looking all mushed up together because the leftovers of the previous sprite will still be on the screen. 
    // This function also takes in a colour, in this case "TFT_BLUE" What that is doing is its removing the colour (TFT_BLUE) from the sprite. TFT_BLUE is the colour in the background of the spritesheet, it is simply R=0, G=0, B=255. This is a deliberate choice which is done because we do not want to have a bad looking black background around our sprite when we push it to the screen (even if it is supposed to be transparent, the file to c array file converts it into black) and if we removed black (TFT_BLACK), we would also remove the eyes and the outline of my dragon which is not what we want. So we add an outline in some other colour that is not used in the sprite as the outerlayer of the sprite and we make it invisible in this function.
    drSpr.pushToSprite(&bg,20,105, transparente);
    // Move to the next sprite in the animation
    i++;
    bg.pushSprite(0,0, transparente);
  }
  // We need to read whatever is in serial, there are some issues in terms of what we send over serial and how much the ESPs can read at a given point in time, so it is best to be constantly reading Serial, this allows us to flush out all extra writes that come from the python code which makes it so that when we are finally no longer sending data the code does not take 5+ seconds to react
  Serial.read();
  // Add a slight delay, this delay allows for the animation to run at the proper framerate
  delay(100);
}
