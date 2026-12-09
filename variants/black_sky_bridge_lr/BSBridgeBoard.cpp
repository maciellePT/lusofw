#include <Arduino.h>
#include "BSBridgeBoard.h"

void BSBridgeBoard::begin() {
  NRF52Board::begin();
  btn_prev_state = HIGH;
  pinMode(PIN_VBAT_READ, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIN_XRST_OTHER, INPUT);      // keep the cross-reset line released
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, !LED_STATE_ON);
}
