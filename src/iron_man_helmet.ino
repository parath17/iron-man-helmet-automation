
#include <Servo.h>

// Servo motor objects
Servo servo1;
Servo servo2;

// Pin configuration
const int buttonPin = 2;
const int servo1Pin = 9;
const int servo2Pin = 10;

// Servo positions
// Adjust these according to your helmet mechanism
const int servo1Closed = 20;
const int servo1Open   = 100;

const int servo2Closed = 160;
const int servo2Open   = 80;

// Button control variables
bool helmetOpen = false;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {

  // Attach servo motors
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Configure push button
  pinMode(buttonPin, INPUT_PULLUP);

  // Start with helmet closed
  servo1.write(servo1Closed);
  servo2.write(servo2Closed);

  delay(500);
}

void loop() {

  int reading = digitalRead(buttonPin);

  // Detect button state changes
  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  // Debounce the button
  if ((millis() - lastDebounceTime) > debounceDelay) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      // Button pressed
      if (stableButtonState == LOW) {

        helmetOpen = !helmetOpen;

        if (helmetOpen) {
          openHelmet();
        }
        else {
          closeHelmet();
        }
      }
    }
  }

  lastButtonReading = reading;
}

void openHelmet() {

  servo1.write(servo1Open);
  servo2.write(servo2Open);
}

void closeHelmet() {

  servo1.write(servo1Closed);
  servo2.write(servo2Closed);
}
