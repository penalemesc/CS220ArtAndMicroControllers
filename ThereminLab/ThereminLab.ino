#include <toneAC.h>
#include <NewPing.h>

#define trigPin1 41  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define echoPin1 40  // Arduino pin tied to echo pin on the ultrasonic sensor.
#define maxDist 200 // Maximum distance we want to ping for (in centimeters). Maximum sensor distance is rated at 400-500cm.

NewPing sonar1(trigPin1, echoPin1, maxDist); // NewPing setup of pins and maximum distance.

#define trigPin2 37  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define echoPin2 36  // Arduino pin tied to echo pin on the ultrasonic sensor.

NewPing sonar2(trigPin2, echoPin2, maxDist);

void setup() {
  Serial.begin(9600); // Open serial monitor at 115200 baud to see ping results.
}
void loop() {
  // Serial.print("Ping1: ");
  // Serial.print(sonar1.ping_cm()); // Send ping, get distance in cm and print result (0 = outside set distance range)
  // Serial.print("cm");
  // Serial.print(" Ping2: ");
  // Serial.print(sonar2.ping_cm()); // Send ping, get distance in cm and print result (0 = outside set distance range)
  // Serial.println("cm");
  long freq = sonar1.ping_cm()*100;
  long vol = sonar2.ping_cm();
  toneAC(freq,vol);
  delay(1);

}
