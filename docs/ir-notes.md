# IR control notes

Research for driving a 2025 Samsung Tizen TV over infrared from the ESP32 box
(see [plan.md](plan.md) and [hardware.md](hardware.md)). Offline; the TV is never
touched beyond receiving the same IR it already accepts from its remote.

## Protocol
- Samsung TVs use the **SAMSUNG32** protocol — **not** plain NEC.
- ~**38 kHz** carrier, **32-bit** codes, address prefix **`E0E0`**.
- The `IRremoteESP8266` library (ESP32/Arduino) can both **decode** (capture) and
  **send** SAMSUNG32 natively, so no custom timing work is needed.

## Confirmed codes (short SAMSUNG32 hex)
HDMI1/HDMI2 match a published Samsung table (commands `E9`/`BE` on address `07`, which
convert to the values below). Sent with `IRremoteESP8266`'s `sendSAMSUNG`.

| Button | Code | Status |
|--------|------|--------|
| Power (toggle) | `E0E040BF` | ✅ tested on the TV, Dec 10, 2026 |
| HDMI1 (discrete) | `E0E09768` | ✅ tested: one press, straight to HDMI1 (even from Home) |
| HDMI2 (discrete) | `E0E07D82` | ✅ tested: one press, straight to HDMI2 |
| HDMI4 (discrete) | `E0E0A35C` | ✅ tested: one press, straight to HDMI4 |
| HDMI3 (discrete) | `E0E043BC` | not tested (soundbar ARC port; never needed) |
| Source / Input | `E0E0807F` | not tested (no longer needed as a fallback) |

## Discrete input codes
- A published Samsung code set exists that includes **separate `hdmi1`, `hdmi2`,
  `hdmi3`, `hdmi4`** entries (plus component/video/PC), i.e. one-press "jump straight
  to this input" codes. Good sign that a discrete **HDMI4** code is real, not just 1–3.
- Those values are published in long **Pronto/CCF** (and Broadlink) format. They convert
  to clean `E0E0….` SAMSUNG32 values; do the decode at build time and verify against the
  real TV rather than trusting them blind.
- **Caveat:** these code sets target older Samsung series. Samsung has kept discrete
  codes working for years, but a brand-new 2025 panel is **not guaranteed** to honor
  them — that's the main thing to test.

## The catch: the real remote is mostly Bluetooth, not IR
The TV's remote is a newer Samsung smart remote (no Source button at all; inputs are
reached via Home and the on-screen menus). It talks to the TV mostly over **Bluetooth**.
Tested Dec 10, 2026 with the ESP32 + VS1838B receiver:
- Only **Power** sent any infrared. Volume, Home and the others sent nothing (Bluetooth).
- The Power signal is **not** standard SAMSUNG32: the library reports it as UNKNOWN
  (short ~1.3 ms header, ~0.5 ms pulses, variable gaps). Likely a Samsung smart-remote
  format, not the classic `E0E0` codes.

So nothing useful can be copied off this remote. That's fine: the TV's IR receiver still
accepts the classic SAMSUNG32 codes, so all the codes we send (Power, Source, arrows,
discrete HDMI) come from the published database. The receiver stays useful as a test
tool: aim our own IR LED at it to confirm it actually transmits.

## Build plan: two tiers per input
1. **Discrete code first** — one button → one input, instant, no on-screen menu. Best
   case; now looks likely.
2. **Macro fallback** (if the TV ignores a discrete code, most likely risk is HDMI4) —
   the button sends `Source`, then navigates the list with arrows + enter. Always works;
   briefly flashes the on-screen menu and depends on the list's order.

Three physical buttons → the three switched inputs (HDMI1/2/4; HDMI3 is soundbar ARC and
needs no button). We learn which tier each input lands on the moment we test the panel.

## Sources
- Samsung SAMSUNG32 / `E0E0` protocol and the Power/Source codes: community IR databases
  (Tasmota IR code list; GitHub gists of Samsung AA59-series remote codes).
- Discrete `hdmi1`–`hdmi4` code set: flowolf Home Assistant Samsung TV gist
  (Pronto/CCF + Broadlink formats).

## Still to confirm on the actual TV
- ~~Does a discrete HDMI4 code register? (and HDMI1/HDMI2)~~ **Yes, all three work** (Dec 10, 2026).
  The Source→navigate macro fallback is not needed.
- ~~Capture Power + Source off the real remote~~ Done: the remote is Bluetooth except
  Power, which uses a non-standard IR format. Codes come from the database instead.
