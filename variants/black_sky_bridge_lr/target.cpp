#include <Arduino.h>
#include "target.h"
#include <helpers/ArduinoHelpers.h>

BSBridgeBoard board;

RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, SPI);
WRAPPER_CLASS radio_driver(radio, board);

// No I2C devices on this board: the RTC auto-discovery is never started, so the
// volatile clock is used (time comes from the mesh / LUSOFW_NETWORK_TIME).
VolatileRTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);
SensorManager sensors;

bool radio_init() {
  return radio.std_init(&SPI);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);
}
