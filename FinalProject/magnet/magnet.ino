/*
  All code here written by CPL, a simple example code that reads one of the magnets and sends it
  to the python program, it is meant as test code but works for the purposes of the oral exam deadline
*/
int mag1 = 17;
int mag2 = 22;
int mag3 = 33;
int beeperPin = 10;
int ledPin = 8;

void setup() {
  // put your setup code here, to run once:
  // Begin serial and set the magnet to input
  Serial.begin(9600);
  pinMode(mag1, INPUT);
  pinMode(mag2, INPUT);
  pinMode(mag3, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(beeperPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.availableForWrite())
  {
    // Read the magnet and send the information to python, adding a slight delay so that we do not 
    // overwhelm the port
    int kioState = digitalRead(mag1);
    //Serial.println(magState);
    delay(100);
    Serial.write(kioState);
    int bathState = digitalRead(mag2);
    delay(100);
    Serial.write(bathState);
  }
  // If we are not detecting the horse near start the "it smells quite a bit" sequence
  int mag3State = digitalRead(mag3);
  if (mag3State == 1){
    tone(beeperPin, 523);
    digitalWrite(ledPin, 1);
    delay(20);
    noTone(beeperPin);
    digitalWrite(ledPin, 0);
  }
}
