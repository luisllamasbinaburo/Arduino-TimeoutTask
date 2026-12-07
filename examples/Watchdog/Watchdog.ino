#include <TimeoutTask.h>

// Demonstrates a bounded input check with the built-in LED as the output.
// Connect digital pin 4 to GND to satisfy the condition; otherwise it times out.
const int inputPin = 4;
bool pressed() { return digitalRead(inputPin) == LOW; }
void success() { digitalWrite(LED_BUILTIN, HIGH); }
void timedOut() { digitalWrite(LED_BUILTIN, LOW); }

void setup() {
  pinMode(inputPin, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  TimeoutTask::Run(10000UL, pressed, success, timedOut);
}

void loop() {}
