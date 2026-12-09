#include "variant.h"
#include "wiring_constants.h"
#include "wiring_digital.h"

// Identity map: Arduino pin N = nRF52840 GPIO N (P0.00..P0.31 = 0..31, P1.00..P1.15 = 32..47)
const uint32_t g_ADigitalPinMap[] = {
   0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15,
  16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
  32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47
};

void initVariant() {
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, !LED_STATE_ON);
  pinMode(PIN_XRST_OTHER, INPUT);   // high-Z: never reset the other side by accident
}
