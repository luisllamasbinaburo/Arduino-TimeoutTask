#include <TimeoutTask.h>

#ifdef LED_BUILTIN
const int ledPin = LED_BUILTIN;
#else
const int ledPin = 2; // Generic ESP32: choose a suitable output for your board.
#endif

// Demonstrates a bounded input check with the built-in LED as the output.
// Connect digital pin 4 to GND to satisfy the condition; otherwise it times out.
const int inputPin = 4;
bool pressed() { return digitalRead(inputPin) == LOW; }
void success() { digitalWrite(ledPin, HIGH); }
void timedOut() { digitalWrite(ledPin, LOW); }

void setup() {
  pinMode(inputPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  TimeoutTask::Run(10000UL, pressed, success, timedOut);
}

void loop() {}
