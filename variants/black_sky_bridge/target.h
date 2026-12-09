#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <BSBridgeBoard.h>
#if defined(USE_SX1268)
  #include <helpers/radiolib/CustomSX1268Wrapper.h>   // side A: E22-400M22S = SX1268
#else
  #include <helpers/radiolib/CustomSX1262Wrapper.h>   // side B: E22-900M22S = SX1262
#endif
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/SensorManager.h>

extern BSBridgeBoard board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern SensorManager sensors;

bool radio_init();
mesh::LocalIdentity radio_new_identity();
