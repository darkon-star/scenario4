
#include <Mouse.h>

const int clickthreshold = 220;
const int thresholdRight = 70;
const int thresholdLeft = 40;

const int sensor0 = A0; // click
const int sensor1 = A1; // left
const int sensor2 = A2; // right
const int killSwitch = 7;

void setup() {
  pinMode(killSwitch, INPUT);

  Serial.begin(115200);
  Mouse.begin();
}

void loop() {

  // Check if kill switch is enabled - needs to be connected pin 7 to GND
  while (digitalRead(killSwitch) == LOW) {
    Mouse.release(MOUSE_LEFT);
    delay(50);
  }

  int leftvalue = analogRead(sensor1);
  int rightvalue = analogRead(sensor2);
  Serial.println(leftvalue);

  // Sensor 2: Move LEFT
  if (analogRead(sensor1) > thresholdLeft) {
    Mouse.move(-20, 0, 0);
  }

  // Sensor 3: Move RIGHT
  if (analogRead(sensor2) > thresholdRight) {
    Mouse.move(20, 0, 0);
  }

  delay(20); // delay before the next loop: ~50 reading per second
}
