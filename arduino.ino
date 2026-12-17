
#include <Mouse.h>

const int clickthreshold = 220;
const int thresholdRight = 60;
const int thresholdLeft = 40;
const int thresholdUp = 60;
const int thresholdDown = 60;

const int sensor0 = A0; // Click
const int sensor1 = A1; // Left
const int sensor2 = A2; // Right
const int sensor3 = A3; // Up
const int sensor4 = A4; // Down

const int killSwitch = 7;

const int moveSpeed = 20; // Smaller number = smoother movement

void setup() {
  pinMode(killSwitch, INPUT);

  Serial.begin(115200);
  Mouse.begin();
}

void loop() {

  // Kill switch
  while (digitalRead(killSwitch) == LOW) {
    Mouse.release(MOUSE_LEFT);
    delay(50);
  }

  // Read sensors once
  int clickvalue = analogRead(sensor0);
  int leftvalue = analogRead(sensor1);
  int rightvalue = analogRead(sensor2);
  int upvalue = analogRead(sensor3);
  int downvalue = analogRead(sensor4);

  Serial.println(clickvalue);

  // CLICK HAS PRIORITY
  if (clickvalue > clickthreshold) {

    Mouse.click(MOUSE_LEFT);
    delay(1000);

  }

  // Only move if NOT clicking
  else {

    if (leftvalue > thresholdLeft && upvalue < 40) {
      Mouse.move(-moveSpeed, 0, 0);
    }

    elseif (rightvalue > thresholdRight && upvalue < 40) {
      Mouse.move(moveSpeed, 0, 0);
    }

    elseif (upvalue > thresholdUp) {
      Mouse.move(0, -moveSpeed, 0);
    }

    elseif (downvalue > thresholdDown) {
      Mouse.move(0, moveSpeed, 0);
    }
  }

  delay(20);
}
