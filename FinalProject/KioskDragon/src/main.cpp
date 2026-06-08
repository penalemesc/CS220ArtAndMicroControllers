/* 
  All code here written by CPL after a lot of testing 
  I learnt how to do the base code for the screen
  from the makerspace Carl-o-gotchi project 
  (https://github.com/CC-IS/24-001-Carlogotchi)
  as well as the following Youtube Videos: 
  https://www.youtube.com/watch?v=U4jOFLFNZBI
  https://www.youtube.com/watch?v=-h9Vm0Ow_Is
  https://www.youtube.com/watch?v=sRGXQg7028A

  I learnt how to use the LED Ring that I have from the 
  following youtube video: 
  https://www.youtube.com/watch?v=zj3sa5HV2Bg
*/
#include <Arduino.h>
#include <FastLED.h>
#include <TFT_eSPI.h>
#include "kiosk.h"
#include "walking.h"

// Declare the screen object 
TFT_eSPI tft = TFT_eSPI();

// Declare the sprites, they take in a pointer to the screen to which they will be written (i.e. TFT)
TFT_eSprite drSpr = TFT_eSprite(&tft);
TFT_eSprite bg = TFT_eSprite(&tft);

/* 
  Define the colour that will be transparent in our TFT. 
  Spritesheets typically have a non black colour* that they use to set up
  transparency around the sprite. 
  * Typically it is not black because many sprites use black as an outline
  lineart. In the case of my sprites this is the case, thus I used 255 blue for
  the background of all the sprites (I have been doing pixelart for a couple of months which is how I know all of this)
 */ 
int transparent = TFT_BLUE;

// Define the number of leds and the pin to which the leds are connected to
#define numLeds 12
#define ledPin 3
// Create the leds array
CRGB leds[numLeds];

// Create the colours array, from which we will randomly display a colour in the ring LEDs. It stores values in CRGB which makes it easier to know which colours are which (we could also store them in the form of CRGB::<Colour>, store them as their hex values but I do not know hex values that well).
CRGB colours[10] = {CRGB:: White, CRGB:: Red, CRGB:: Green, CRGB:: Blue, CRGB:: Orange1, CRGB:: Purple, CRGB:: Pink, CRGB::Black, CRGB::Cyan1, CRGB:: Magenta};

void lightShow(){
  fill_solid(leds, numLeds, colours[random(10)]);
  //delay(75);
  FastLED.show();
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(2000); // Slight delay so that serial can begin
  Serial.println("Begin");
  // Make make the ring actually work by setting up the FastLED library with it
  // Defining the chip, pin its connected to, color scheme (this chip uses GRB)
  // the array that we are using and however many leds we have in the ring.
  FastLED.addLeds<WS2812B, ledPin, GRB>(leds, numLeds);
  // Set the brightness to be at a point where I enjoy it (max is 255 but that was too much for me)
  FastLED.setBrightness(50);

  // Initialize the screen and set up its rotation 
  tft.init();
  //tft.setRotation(1);
  // We swap the bytes of the TFT, this (according to google AI at least, as I got the idea from the transparent sprites video) swaps the bytes of the screen aroung which makes it so that we have the correct colours, according to google AI it also swaps around the endianness of the sprite, I tried building the sprite with little endian in mind, it did not work so I resolved with using this function which comes with the tft_espi library
  tft.setSwapBytes(true);

  // Create the sprites in memory at the correct sizes
  drSpr.createSprite(192,192); // Each individual sequence in the sprite is 192x192
  bg.createSprite(240,240); // Max size of screen (also the size of the sprite for the background)
}

void loop() {
  // put your main code here, to run repeatedly:
  // If we are reading data (i.e. the state of the button is 1, read the hub.py file for a better reason for this )
  if (Serial.available() > 0){
    // Turn the LEDs off
    fill_solid(leds, numLeds, CRGB::Black);
    delay(100);
    FastLED.show();
  
    // Make the screen black when we are not supposed to be interacting with it
    bg.fillSprite(TFT_BLACK);
    bg.pushSprite(0,0,transparent);
  }
  else {
    // Check if we want to show the dragon walking by
    if (random(99) > 70)
    {
      int i = 0;
      // This pauses the execution 
      for (int pos = -80; pos <= 240; pos += 10){
        bg.pushImage(0,0, KIOSK_WIDTH, KIOSK_HEIGHT, kiosk);
        if (i > 6){
          i = 0;
        }
        lightShow();
        delay(10);
        drSpr.pushImage(-192*i, 0, WALKING_WIDTH, WALKING_HEIGHT, walking);
        //drSpr.pushToSprite(&bg, pos, 60, transparent);
        drSpr.pushToSprite(&bg, pos, 105, transparent);    
        i++;
        bg.pushSprite(0,0,transparent);
      }
    }
    // Light flashing code, it picks a random colour from the colours array and displays it. We add a slight so that we are not constantly overwhelming the audience (i.e. it made me dizzy as I was testing it)
    lightShow();
    delay(75);
    // Push the background into the screen (I am going to add something with the dragon but I have not finished it yet which is why I am already using the transparent variable).
    //bg.pushImage(0, 0, KIOSK_WIDTH, KIOSK_HEIGHT, kiosk);
    bg.pushSprite(0,0,transparent);
  }
  // We need to read whatever is in serial, there are some issues in terms of what we send over serial and how much the ESPs can read at a given point in time, so it is best to be constantly reading Serial, this allows us to flush out all extra writes that come from the python code which makes it so that when we are finally no longer sending data the code does not take 5+ seconds to react
  Serial.read();
  // Add a slight delay, this delay allows for the leds to not flash when we do not want them to flash (i.e. when the magnet is not activated) as otherwise the code gets confused with itself
  delay(100); 
}

