#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <HeltecV3Board.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/SensorManager.h>
#include <helpers/sensors/EnvironmentSensorManager.h>
#ifdef DISPLAY_CLASS
  #include <helpers/ui/SSD1306Display.h>
  #include <helpers/ui/MomentaryButton.h>
#endif

extern HeltecV3Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern EnvironmentSensorManager sensors;

#ifdef DISPLAY_CLASS
  extern DISPLAY_CLASS display;
  extern MomentaryButton user_btn;
#endif

bool radio_init();
mesh::LocalIdentity radio_new_identity();

#ifdef LUSOFW_GDFU_TARGET
// GDFU radio update target ("start gdfu"): { NSS, RESET, BUSY, DIO1, RXEN, reset delay ms,
//   SCK, MISO, MOSI, profile, board ID, LED }. The SX1262 RESET is GPIO12 on the V3.
// Board ID 128: lusoFW Heltec V3 (ESP32-S3), outside the GDFU bootloader's nRF52 list.
  #ifndef GDFU_TARGET_PROFILE
    #define GDFU_TARGET_PROFILE 2
  #endif
  #define GDFU_TARGET_BOARD_CONFIG  { P_LORA_NSS, 12, P_LORA_BUSY, P_LORA_DIO_1, -1, 15, \
                                      P_LORA_SCLK, P_LORA_MISO, P_LORA_MOSI, GDFU_TARGET_PROFILE, 128, P_LORA_TX_LED }
#endif

#ifdef LUSOFW_GDFU_PROXY
// GDFU proxy mode (companion): press PRG within 3 s after power-on/RESET.
// (PRG is GPIO0: holding it *during* RESET enters the ESP32 ROM download mode instead.)
// { NSS, RESET, BUSY, DIO1, RXEN, reset delay ms, profile mask (433|868), default profile,
//   PA gain dB, LED, release string, SCK, MISO, MOSI }
  #ifndef GDFU_PROXY_PROFILE
    #define GDFU_PROXY_PROFILE 2
  #endif
  #define GDFU_PROXY_BTN            PIN_USER_BTN
  #define GDFU_PROXY_WINDOW_MS      3000
  #define GDFU_PROXY_BOARD_CONFIG   { P_LORA_NSS, 12, P_LORA_BUSY, P_LORA_DIO_1, -1, 15, \
                                      0x03, GDFU_PROXY_PROFILE, 0, P_LORA_TX_LED, "lusofw-v3-proxy-1.0", \
                                      P_LORA_SCLK, P_LORA_MISO, P_LORA_MOSI }
#endif
