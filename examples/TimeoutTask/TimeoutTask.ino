#include <TimeoutTask.h>

// Read a small complete packet. A byte buffer avoids board-dependent int sizes.
const size_t packetBytes = 10;
byte packet[packetBytes];
bool packetReady() { return Serial.available() >= static_cast<int>(packetBytes); }
void readPacket() { Serial.readBytes(packet, packetBytes); }
void timedOut() { Serial.println("No complete packet within 50 ms"); }

TimeoutTask task(50000UL, packetReady, readPacket, timedOut);

void setup() {
  Serial.begin(115200);
  task.Run();
}

void loop() {}
