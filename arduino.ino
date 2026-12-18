
#include <Mouse.h> // Includes mouse library so Arduino can control computer mouse

// Setting thresholds
const int clickthreshold = 220; // Sets EMG activation threshold for click
const int thresholdRight = 60; // Sets EMG activation threshold for right
const int thresholdLeft = 40; // Sets EMG activation threshold for left
const int thresholdUp = 60; // Sets EMG activation threshold for up
const int thresholdDown = 60; // Sets EMG activation threshold for down

// Pin assignments
const int sensor0 = A0; // Assigns pin A0 on Arduino to click sensor
const int sensor1 = A1; // Assigns pin A1 on Arduino to left sensor
const int sensor2 = A2; // Assigns pin A2 on Arduino to right sensor
const int sensor3 = A3; // Assigns pin A3 on Arduino to up sensor
const int sensor4 = A4; // Assigns pin A4 on Arduino to down sensor

const int killSwitch = 7; // Assigns pin 7 on Arduino to kill switch

const int moveSpeed = 20; // Sets how far/quick mouse moves each time movement is triggered

// Setup
void setup() { // Starts setup function to run when Arduino turns on
  pinMode(killSwitch, INPUT); // Sets pin 7 on Ardunino as input to read kill switch

  Serial.begin(115200); // Starts serial communication so readings can be displayed
  Mouse.begin(); // Activates Arduino mouse control function
} // Ends setup function

// Kill switch
void loop() { // Starts main loop to repeat while Arduino is on

  while (digitalRead(killSwitch) == LOW) { // If kill switch reads low pause mouse control
    Mouse.release(MOUSE_LEFT); // Ensures left mouse button is not held down
    delay(50); // Waits 50 milliseconds before checking kill switch again
  } // Ends main loop

  // Sensor readings
  int clickvalue = analogRead(sensor0); // Reads EMG signal from click sensor
  int leftvalue = analogRead(sensor1); // Reads EMG signal from left sensor
  int rightvalue = analogRead(sensor2); // Reads EMG signal from right sensor
  int upvalue = analogRead(sensor3); // Reads EMG signal from up sensor
  int downvalue = analogRead(sensor4); // Reads EMG signal from down sensor

  Serial.println(clickvalue); // Displays click sensor reading

  // Click control
  if (clickvalue > clickthreshold) { // Checks whether click sensor reading exceeds threshold

    Mouse.click(MOUSE_LEFT); // Performs left mouse click
    delay(1000); // Waits one second before continuing

  } // Ends click condition

  // Cursor movement
  else { // If no click has been detected runs movement controls

    if (leftvalue > thresholdLeft && upvalue < 40) { // Checks whether left sensor reading exceeds threshold and up sensor is inactive
      Mouse.move(-moveSpeed, 0, 0); // Moves mouse left
    } // Ends left condition

    else if (rightvalue > thresholdRight && upvalue < 40) { // Checks whether right sensor reading exceeds threshold
      Mouse.move(moveSpeed, 0, 0); // Moves mouse right
    } // Ends down condition

    else if (upvalue > thresholdUp) { // Checks whether up sensor reading exceeds threshold
      Mouse.move(0, -moveSpeed, 0); // Moves mouse up
    } // Ends up condition

    else if (downvalue > thresholdDown) { // Checks whether down sensor reading exceeds threshold
      Mouse.move(0, moveSpeed, 0); // Moves mouse down
    } // Ends down condition
  } // Ends movement conditions

  // Loop delay
  delay(20); // Waits 20 milliseconds before repeating loop
} // Ends main loop
