/*
 * BLACK SKY BRIDGE v1.0 - lusoFW / MeshCore variant
 * One side = Ebyte E73-2G4M08S1CX (nRF52840) + Ebyte E22-xxxM22S (SX1262, 22 dBm, TCXO).
 * Both sides (433 A / 868 B) use the same pin map. Arduino pin N == nRF GPIO N (P1.xx = 32 + xx).
 * Supply: VDDH = VSYS (battery), VDD = REG0 3.3 V (UICR set by the BLACK SKY BRIDGE bootloader).
 */
#pragma once
#include "WVariant.h"

#define VARIANT_MCK          (64000000ul)
#define USE_LFRC             // E73-2G4M08S1C(X) has no 32.768 kHz crystal

// Pins count (identity map 0..47)
#define PINS_COUNT           (48)
#define NUM_DIGITAL_PINS     (48)
#define NUM_ANALOG_INPUTS    (1)
#define NUM_ANALOG_OUTPUTS   (0)

// Battery: VBAT -> 300k -> P0.31 (AIN7) -> 100k -> GND  (x4). Node shared by both sides.
#define BATTERY_PIN          (31)
#define PIN_A0               (31)
#define ADC_RESOLUTION       12
static const uint8_t A0 = PIN_A0;

// UART1 = serial bridge to the other side (TX -> 1k -> other RX)
#define PIN_SERIAL1_TX       (15)   // P0.15
#define PIN_SERIAL1_RX       (17)   // P0.17

// SPI -> E22
#define SPI_INTERFACES_COUNT 1
#define PIN_SPI_SCK          (5)    // P0.05
#define PIN_SPI_MISO         (3)    // P0.03
#define PIN_SPI_MOSI         (2)    // P0.02
#define PIN_SPI_NSS          (45)   // P1.13
static const uint8_t SS   = PIN_SPI_NSS;
static const uint8_t MOSI = PIN_SPI_MOSI;
static const uint8_t MISO = PIN_SPI_MISO;
static const uint8_t SCK  = PIN_SPI_SCK;

// I2C: nothing on the board. Pins point at unconnected GPIOs; Wire is never started.
#define WIRE_INTERFACES_COUNT 1
#define PIN_WIRE_SDA         (26)   // P0.26 (n.c.)
#define PIN_WIRE_SCL         (27)   // P0.27 (n.c.)

// LED: D7 blue (433 A) / D8 yellow (868 B), active high
#define PIN_LED              (41)   // P1.09
#define LED_PIN              PIN_LED
#define LED_BLUE             PIN_LED
#define LED_BUILTIN          PIN_LED
#define LED_STATE_ON         1

// USER button (USR A / USR B), to GND
#define PIN_BUTTON1          (32)   // P1.00
#define BUTTON_PIN           PIN_BUTTON1

// Cross reset: P0.20 -> 1k -> other side's nRESET. Never driven by the firmware.
#define PIN_XRST_OTHER       (20)

// LoRa (E22-400M22S = SX1268 on side A, E22-900M22S = SX1262 on side B)
#define P_LORA_NSS                (45)  // P1.13
#define P_LORA_DIO_1              (13)  // P0.13
#define P_LORA_RESET              (42)  // P1.10
#define P_LORA_BUSY               (43)  // P1.11
#define P_LORA_MISO               (3)
#define P_LORA_SCLK               (5)
#define P_LORA_MOSI               (2)
#define SX126X_RXEN               (30)  // P0.30 -> E22 RXEN
#define SX126X_TXEN               (-1)  // E22 TXEN is tied to DIO2 on the PCB
#define SX126X_DIO2_AS_RF_SWITCH  true
#define SX126X_DIO3_TCXO_VOLTAGE  (1.8f)
