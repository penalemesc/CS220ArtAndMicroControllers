/*
  All code was created by CPL, the following paragraph specifies how and why I ended with the wiring
  diagram that I ended since it uses things that we have not talked about in class.

  From this Youtube video: https://www.youtube.com/watch?v=AwRJsze_9m4 it was recommended that I put 
  a couple of resistances between the arduino and the mosfet so that we prevent
  the current from the other power supply (that is not the arduino) from frying the Arduino.
  I am unsure on how likely that is to happen since the Arduino starter project does not use them,
  and I trust them to some degree, but I can see how in general that is a good practice to do since
  we might not always have smallish voltages and the less boards we fry the better.
  The diode was an idea from the Arduino project book, however I find the way that it works to be 
  really cool! I did not know what they did before and now I do and that is cool!
  The IR sensor that is used as a flame detector, mosfet, cables on the protoboard that do not look 
  like the ones here, protoboard, Arduino UNO, and the fan are mine.
*/

// Define pins
// Because I am using a Fan (DC motor), we do not actually need the servo library, it's either going
// or not. We can control that with the mosfet, so we define the pin that it uses and we are 
// good to go. Do make sure to wire the mosfet correctly, I am using an ngate mosfet for this project.
int mos = 12; 
int fireDetect = 9;

void setup() {
  // put your setup code here, to run once:
  // Serial is needed for finding a place to place the work, read the comments in the loop for
  // a more in depth explation
  Serial.begin(9600);
  // Define the inputs and outputs
  pinMode(mos, OUTPUT);
  pinMode(fireDetect, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:

  // Read the "fire" sensor
  int fire = digitalRead(fireDetect);

  // Because I do not have a flame sensor, and the "fire" sensor I am using is an IR sensor,
  // the serial function is unfortunately needed to set up the project in a proper place. 
  // You want to set it up somewhere that it does not detect a random IR signal from any of the 17
  // million sources of IR signals that exist (the sun unfortunately is also one of them).
  // We use the Serial.print then to see where "fire" is not a constant stream of 1's (high),
  // and instead we get a constant stream of 0's.
  Serial.print("Fire: ");
  Serial.println(fire);

  // Logic for how the fire sensor influences the fan
  if (fire == 1){
    digitalWrite(mos, HIGH);
  }
  else {
    digitalWrite(mos, LOW);
  }
}
