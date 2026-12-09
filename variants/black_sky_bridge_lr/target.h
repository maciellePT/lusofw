#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <BSBridgeBoard.h>
#include <helpers/radiolib/CustomLR2021Wrapper.h>   // both sides: E80-x00M2212S = LR2021
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/SensorManager.h>

extern BSBridgeBoard board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern SensorManager sensors;

bool radio_init();
mesh::LocalIdentity radio_new_identity();
