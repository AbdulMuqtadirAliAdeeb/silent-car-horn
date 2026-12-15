// Pedestrian unit: vibrates after 3 alerts close together (filters stray packets).
// Library: RadioHead. Default pins: RX data 11, TX data 12.
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK radio;
const int MOTOR = 3;                      // drive through a transistor
const unsigned long GAP_MS = 400, ON_MS = 1000;
unsigned long lastHit = 0, onSince = 0;
int hits = 0;

void setup() {
  pinMode(MOTOR, OUTPUT);
  radio.init();
}

void loop() {
  uint8_t buf[8], len = sizeof(buf);
  if (radio.recv(buf, &len) && len == 4 && memcmp(buf, "HORN", 4) == 0) {
    hits = (millis() - lastHit < GAP_MS) ? hits + 1 : 1;
    lastHit = millis();
    if (hits >= 3) {
      onSince = millis();
      radio.send((const uint8_t *)"ACK", 3);
      radio.waitPacketSent();
      hits = 0;
    }
  }
  digitalWrite(MOTOR, onSince && millis() - onSince < ON_MS);
}
