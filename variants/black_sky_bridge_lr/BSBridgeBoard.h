#pragma once

#include <MeshCore.h>
#include <Arduino.h>
#include <helpers/NRF52Board.h>

// VBAT divider 300k / 100k (x4), SAADC default reference 3.6 V, 12 bit:
// mV = raw * 3600 / 4096 * 4 = raw * 3.515625
#define PIN_VBAT_READ    BATTERY_PIN
#define ADC_MULTIPLIER   (3.515625f)

#ifndef BSB_SIDE_NAME
  #define BSB_SIDE_NAME "BSBridge"
#endif

// nRF52840 in high-voltage mode (VDDH = VSYS, VDD = REG0 = 3.3 V set by the bootloader UICR).
// No DC/DC (NRF52BoardDCDC not used): DCCH is not connected on the board.
class BSBridgeBoard : public NRF52Board {
protected:
  uint8_t btn_prev_state;
  float adc_mult = ADC_MULTIPLIER;

public:
  BSBridgeBoard() : NRF52Board((char*)BSB_SIDE_NAME "_OTA") {}
  void begin();

  #define BATTERY_SAMPLES 8

  uint16_t getBattMilliVolts() override {
    analogReadResolution(12);
    analogSampleTime(40);   // 75 kOhm source impedance -> long acquisition time
    uint32_t raw = 0;
    for (int i = 0; i < BATTERY_SAMPLES; i++) raw += analogRead(PIN_VBAT_READ);
    raw /= BATTERY_SAMPLES;
    return (uint16_t)(adc_mult * raw);
  }

  bool setAdcMultiplier(float multiplier) override {
    adc_mult = (multiplier == 0.0f) ? ADC_MULTIPLIER : multiplier;
    return true;
  }
  float getAdcMultiplier() const override {
    return (adc_mult == 0.0f) ? ADC_MULTIPLIER : adc_mult;
  }

#if defined(P_LORA_TX_LED)
  void onBeforeTransmit() override { digitalWrite(P_LORA_TX_LED, HIGH); }
  void onAfterTransmit() override  { digitalWrite(P_LORA_TX_LED, LOW); }
#endif

  const char* getManufacturerName() const override {
    return "BLACK SKY BRIDGE " BSB_SIDE_NAME;
  }

  int buttonStateChanged() {
    uint8_t v = digitalRead(BUTTON_PIN);
    if (v != btn_prev_state) {
      btn_prev_state = v;
      return (v == LOW) ? 1 : -1;
    }
    return 0;
  }
};
