/*
  All code in this project was created by CPL. Some of the methods used here were created
  with the help of me looking at the Makerspace Carl-o-Gotchi. Its code can be found here: 
  https://github.com/CC-IS/24-001-Carlogotchi
  Also the idea of using platformio to build this code was given to me by the Makerspace's 
  fifth year as I spent 4 hours trying to get the code to run from the Arduino IDE and it 
  was not possible 
  Additionally I spent a lot of hours looking at the Bodmer/TFT_eSPI github issues section
  where I found some good solutions to my problems (like why my sprite was getting smeared
  with the previous sprites in the animation). All credits for the TFT_eSPI library goes to 
  them. Their github page for this library can be found here: https://github.com/Bodmer/TFT_eSPI
*/
#include <Arduino.h>
#include <FastLED.h>
#include <TFT_eSPI.h>
#include "looping.h"
// Declare the screen object 
TFT_eSPI tft = TFT_eSPI();

// Declare the sprites, they take in a pointer to the screen to which they will be written (i.e. TFT)
TFT_eSprite drSpr = TFT_eSprite(&tft);
TFT_eSprite bg = TFT_eSprite(&tft);

#define numLeds 12
#define ledPin 3
// Create the leds array
CRGB leds[numLeds];
uint8_t startHue = 0;
uint8_t deltaHue = 0;

void setup() {
  // put your setup code here, to run once:
  FastLED.addLeds<WS2812B, ledPin, GRB>(leds, numLeds);
  FastLED.setBrightness(50);
  tft.init();
  tft.setRotation(1);
  tft.setSwapBytes(true);
  drSpr.createSprite(192,192); // Each individual sequence in the sprite is 192x192
  bg.createSprite(240,240); // Max size of screen
}

void loop() {
  // put your main code here, to run repeatedly:
  fill_solid(leds, numLeds, CRGB::Bisque);
  delay(1000);
  //fill_rainbow(leds, numLeds, startHue, 255/numLeds);
  FastLED.show();
  fill_solid(leds, numLeds, CRGB::Black);
  startHue += 20;
  delay(1000);
  FastLED.show();
  //deltaHue++;
  for(int i=0;i<=12;i++)
  {
    // Make the background of the screen be the rough color of the surface the screen is attached to
    bg.fillSprite(TFT_DARKGREY); 
    // This function pushes a given sprite (defined by i) from the spritesheet "looping" to the drSpr object that we. I am unsure why I need to remove 192 from the spritesheet, I believe it has to do with the endianess of it, but I have not tested enough to fully know. The idea for how to use this method came from the Carl-o-gotchi project, the 192 is the size of the individual spritesheet
    drSpr.pushImage(-192*i, 0,LOOPING_WIDTH, LOOPING_HEIGHT, looping);

    // We push the drSpr object to the background sprite object (through pointers). This is done because by printing the sprite to a background, we can then redraw the background on top of the previous sprites and prevent the animations from looking all mushed up together because the leftovers of the previous sprite will still be on the screen. 
    // This function also takes in a colour, in this case "TFT_BLUE" What that is doing is its removing the colour (TFT_BLUE) from the sprite. TFT_BLUE is the colour in the background of the spritesheet, it is simply R=0, G=0, B=255. This is a deliberate choice which is done because we do not want to have a bad looking black background around our sprite when we push it to the screen (even if it is supposed to be transparent, the file to c array file converts it into black) and if we removed black (TFT_BLACK), we would also remove the eyes and the outline of my dragon which is not what we want. So we add an outline in some other colour that is not used in the sprite as the outerlayer of the sprite and we make it invisible in this function.
    drSpr.pushToSprite(&bg,25,20, TFT_BLUE);
    // Push the background sprite (which now also has the dragon sprite on it) onto the screen, sometimes a little extra blue makes onto the sprite creating a bit of a second outline around the dragon sprite, so we remove that from the screen. A best approach would be to set up a variable so that I do not have to remember that I need to remove the specific colour from all pushes, but since I only use 2 in this code, the complexity for that is not required (if I remove the comments the code is much easier to look at)
    bg.pushSprite(0,0,TFT_BLUE);
    // Add a slight delay so that we can actually see the shift in the sprites 
    delay(90);
  }
}