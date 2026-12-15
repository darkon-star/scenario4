
#include <Mouse.h>

const int threshold = 80;

// EMG sensor pins
const int sensor1 = A0;
const int sensor2 = A1;
const int sensor3 = A2;
const int sensor4 = A3;
const int sensor5 = A4;

// Kill switch pin
const int killSwitch = 7;

void setup() {

  pinMode(killSwitch, INPUT);

  Mouse.begin();

  Serial.begin(9600);
}

void loop() {

  // Check kill switch
  if (digitalRead(killSwitch) == LOW) {
    Mouse.release(MOUSE_LEFT);
    return;  // Stop mouse actions
  }

  // Sensor 1: Move UP
  if (analogRead(sensor1) > threshold) {
    Mouse.move(0, -5, 0);
  }

  // Sensor 2: Move DOWN
  if (analogRead(sensor2) > threshold) {
    Mouse.move(0, 5, 0);
  }

  // Sensor 3: Move LEFT
  if (analogRead(sensor3) > threshold) {
    Mouse.move(-5, 0, 0);
  }

  // Sensor 4: Move RIGHT
  if (analogRead(sensor4) > threshold) {
    Mouse.move(5, 0, 0);
  }

  // Sensor 5: LEFT CLICK
  if (analogRead(sensor5) > threshold) {
    Mouse.click(MOUSE_LEFT);
    delay(300);
  }

  delay(20);
}
