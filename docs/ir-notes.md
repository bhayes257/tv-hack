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
| Button | Code |
|--------|------|
| Power (toggle) | `E0E040BF` |
| Source / Input | `E0E0807F` |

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

## The catch: the real remote has no discrete input buttons
The physical Samsung remote has a single **Source** button (opens the on-screen list),
not per-HDMI buttons. So capturing from the remote yields Power, Source, and the
arrow/enter keys — **not** a direct HDMI4 code. Discrete per-input codes come from the
published database; the ESP32 can send them whether or not any remote has that button.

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
- Does a discrete HDMI4 code register? (and HDMI1/HDMI2)
- Is the Source→navigate macro stable enough as a fallback?
- Capture Power + Source off the real remote to confirm it's standard `E0E0` SAMSUNG32.
