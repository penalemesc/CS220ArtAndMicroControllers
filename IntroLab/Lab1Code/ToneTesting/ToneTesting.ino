int ourPin = 12;
void setup() {
  pinMode(ourPin, OUTPUT);
}


void loop() {
  tone(ourPin, 440);
  delay(250);
  tone(ourPin, 220);
  delay(250);
  tone(ourPin, 523);
  delay(250);
  tone(ourPin, 116.5);
  delay(250);
  tone(ourPin, 659.3);
  delay(300);
  tone(ourPin, 349.2);
  delay(200);
}