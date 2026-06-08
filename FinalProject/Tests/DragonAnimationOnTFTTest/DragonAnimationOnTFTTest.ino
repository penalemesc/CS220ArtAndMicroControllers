// Base code from https://www.youtube.com/watch?v=XGBhlo3DI4E

// Include required libraries
#include <TFT_eSPI.h>
//#include "Dragon.h"

TFT_eSPI tft = TFT_eSPI();
//TFT_eSprite dragonSprite = TFT_eSprite(&tft);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  delay(1000);
  Serial.print("init");
  tft.init();
  tft.setTextColor(TFT_PURPLE);
  Serial.println("Hello2");
  
  //dragonSprite.createSprite(96,96);
  //dragonSprite.pushImage(20,20,96,96,LongDragonAnimation);
  
  //dragonSprite.pushSprite(40,40);
}

void loop() {
  // put your main code here, to run repeatedly:
  //Serial.println("RED");
}
