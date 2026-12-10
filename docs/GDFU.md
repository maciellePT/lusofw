# GDFU radio updates in lusoFW (unofficial, Black Sky)

> Unofficial work by maciellePT / Black Sky. This is **not** part of the official GDFU project by João Brázio.
> GDFU bootloader: https://github.com/jbrazio/gdfu-bootloader · DUAL fork: https://github.com/maciellePT/gdfu-bootloader (branch `black-sky-dual`)

## What this adds
1. **`start gdfu`** (CLI / Remote Admin, nRF52): the node reboots into the GDFU bootloader for a radio (GFSK) update. It replies with `OK: 0x<target id>`, or `Error: needs a GDFU bootloader`.
2. **GDFU proxy inside the companion** (and in the Heltec V3 repeater): a normal MeshCore companion that, at boot, can turn into a GDFU proxy for the GDFU Android app (`pt.meshcore.gdfu`). You don't need a separate proxy device.
3. **Black Sky Bridge** board variants.

## Proxy mode

| Board | Build env | How to enter |
|---|---|---|
| Heltec T114 | `Heltec_t114_companion_radio_ble`, `Heltec_t114_without_display_companion_radio_ble` | RESET, then USER within 3 s |
| RAK4631 | `RAK_4631_companion_radio_ble` | RESET, wait 1-2 s, then RESET again within 3 s |
| Seeed Wio Tracker L1 / L1 Pro | `WioTrackerL1_companion_radio_ble` | RESET, then the menu/back button within 3 s |
| Heltec V3 (ESP32-S3) | `Heltec_v3_companion_radio_ble`, `Heltec_v3_repeater` | RST, then PRG within 3 s |

The default GDFU profile is set per variant. You can override it with `-D GDFU_PROXY_PROFILE=1` (433.175 MHz) or `=2` (864.1 MHz). Exit with RESET; the proxy also returns to the companion after 20 min with no app.

## Files
- `src/helpers/gdfu/gdfu_frame.c/.h`, and parts of `GdfuRadio.cpp`: from the GDFU bootloader (MIT, © João Brázio), see `LICENSE-GDFU-MIT.txt`.
- `src/helpers/gdfu/GdfuProxy.cpp/.h`: a clean-room implementation of the proxy's BLE GATT protocol, written from the published docs. No code from the GPL `gdfu-proxy`.

## Radio regulations
Use transmit power and duty cycle within your local limits. EU SRD examples: 433.05-434.79 MHz is 10 mW e.r.p. at ≤10 % duty cycle; 863-865 MHz is 25 mW e.r.p. at ≤0.1 %.
`LUSOFW_NO_RADIO_LIMITS` is **off** by default. Only enable it for bench testing.
