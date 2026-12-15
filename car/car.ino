// Car unit: horn button sends alerts; LED lights when the pedestrian unit replies.
// Library: RadioHead. Default pins: RX data 11, TX data 12.
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK radio;
const int BUTTON = 2, ACK_LED = 13;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(ACK_LED, OUTPUT);
  radio.init();
}

void loop() {
  if (digitalRead(BUTTON) == LOW) {
    radio.send((const uint8_t *)"HORN", 4);
    radio.waitPacketSent();
    radio.waitAvailableTimeout(150);  // pause so the reply can be heard
  }
  uint8_t buf[8], len = sizeof(buf);
  static unsigned long lastAck = 0;
  if (radio.recv(buf, &len) && len == 3 && memcmp(buf, "ACK", 3) == 0) lastAck = millis();
  digitalWrite(ACK_LED, lastAck && millis() - lastAck < 1000);
}
