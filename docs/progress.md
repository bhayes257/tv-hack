# Progress log

## Dec 6, 2026: project kickoff
- Created the repo with README, `.gitignore`, and [plan.md](plan.md).
- Compared five approaches (settings-only, streaming box, LAN remote, developer mode, root).
- Decided the order: **A → B → C**, with D as a stretch goal and E skipped (brick/warranty risk).
- Drafted a hardware list (see plan.md). Nothing bought yet; streaming box choice is open
  (Apple TV 4K for the Apple ecosystem vs Google TV for a custom launcher).

**Next:** Option A, configuring the TV as a "dumb TV" step by step and logging each change
in `docs/settings-log.md`.

## Dec 6, 2026: pivot to an external controller
- Revisited the project. Clarified the real use: the TV is only a display, and its own
  software (menu-wrangling + a recurring "no Wi-Fi" nag) is the whole problem.
- Refined the input layout: only **3** inputs are switched between (HDMI1, HDMI2, HDMI4);
  **HDMI3 is the soundbar over ARC** and never needs a "switch to" button.
- Priorities: (1) one-press input switching, (2) brightness, (3) volume is fine as-is.
- Reassessed **root** with current (2026) research: now technically possible on some
  2025/2026 Tizen models via Developer-Mode SDB injection, but it changes the app layer
  (not the input/picture OSD I use), can't persist across reboot on this generation,
  re-networks the TV, and risks the panel. **Declined** — high cost, ~zero payoff here.
  Dropped A and B as the fix too.
- **Chose Option C:** an external controller. Phase 1 = discrete-IR one-press input
  switching (offline, reversible, no brick risk). Phase 2 = brightness via an IR macro,
  with isolated-LAN network control only as a fallback.
- Hardware direction: a custom ESP32 button box as the real build (~$10–15 parts);
  a Broadlink RM4 mini (~$26) as a cheap code-capture/test tool. Nothing bought yet.

**Next:** capture/confirm the discrete HDMI1/2/4 IR codes on the actual TV (esp. whether
HDMI4 has one), then design the ESP32 button box.

## Dec 6, 2026: parts chosen + IR research logged
- Settled the Phase 1 parts (~$32, under budget) and recorded them in
  [hardware.md](hardware.md): a USB-C ESP32-WROOM-32 2-pack, a 940nm IR emitter +
  VS1838B receiver kit, and a 235-pc electronics fun kit (breadboard, buttons,
  transistors, resistors). No soldering needed for the prototype. (Cart verified.)
- Researched Samsung IR and recorded it in [ir-notes.md](ir-notes.md): TVs use the
  **SAMSUNG32** protocol (~38kHz, `E0E0` prefix), which the ESP32's IR library handles
  natively. Confirmed Power (`E0E040BF`) and Source (`E0E0807F`); found a published set
  with discrete `hdmi1`–`hdmi4`, so a one-press HDMI4 looks plausible (must test).
- Noted the key constraint: the real remote has only a **Source** button, so discrete
  per-input codes come from the database, not from capturing the remote.
- Plan per input: **try the discrete code first, fall back to a Source→navigate macro.**

**Next:** when the parts arrive, capture Power/Source off the remote to confirm standard
`E0E0`, then test the discrete HDMI1/2/4 codes on the TV.

## Dec 10, 2026: parts arrived
- Unboxed and checked everything against [hardware.md](hardware.md); all present:
  - ESP32-WROOM-32 dev boards, 2-pack, 30-pin, **USB-C**, CP2102 USB-serial chip.
  - IR kit: 10× 940nm IR emitters (clear), 5× IR photodiodes (black), 5× VS1838B
    receivers (3-pin, metal shield).
  - Electronics Fun Kit: 400-point breadboard, 65 jumper wires, 20 F-M Dupont wires,
    10 buttons, 5× PN2222 NPN transistors, 120 resistors, LEDs, power supply module.
- **Power answered:** no battery or extra supply needed. The ESP32 is powered (and
  programmed) through its USB-C port from the Mac or any USB phone charger. The kit's
  breadboard power module is not used. A USB power bank works if a portable box is
  wanted later, but a wall charger is simpler for an always-on remote.

**Next:** plug one ESP32 into the Mac and confirm it shows up as a serial port; install
`arduino-cli` and flash a blink test; then wire the VS1838B and capture Power/Source
off the Samsung remote.

## Dec 10, 2026: first upload works (blink test)
- Got the Mac talking to the ESP32. The first cable (Apple's) only powered the board;
  a third-party Thunderbolt cable carried data. No driver install needed (details in
  [hardware.md](hardware.md)).
- Installed the toolchain: `arduino-cli` 1.6.0 via Homebrew, plus Espressif's ESP32
  board package (`esp32:esp32` 4.0.0). Board setting (FQBN): `esp32:esp32:esp32`.
- Flashed [firmware/blink](../firmware/blink/blink.ino): blue on-board LED (GPIO 2)
  blinks, and the board reports `LED on / LED off` over serial at 115200 baud.
- Workflow from the repo folder:
  - compile: `arduino-cli compile --fqbn esp32:esp32:esp32 firmware/<sketch>`
  - upload: `arduino-cli upload -p /dev/cu.usbserial-0001 --fqbn esp32:esp32:esp32 firmware/<sketch>`

**Next:** wire the VS1838B receiver to the ESP32 and capture Power/Source off the
Samsung remote to confirm the `E0E0` codes.

## Dec 10, 2026: IR receiver works; the remote is mostly Bluetooth
- Wired the VS1838B receiver to the ESP32 with three female-to-male Dupont wires
  (OUT → D14, GND → GND, VCC → 3V3) through the breadboard, and flashed
  [firmware/ir_capture](../firmware/ir_capture/ir_capture.ino) (IRremoteESP8266 2.9.0).
- Lessons from wiring:
  - The receiver must be pushed **firmly** into the breadboard until it snaps in.
    Half-seated legs gave pure electrical noise.
  - The breadboard's printed row numbers are offset from the holes. Go by what lines
    up visually, not by the numbers.
  - A digital pull-down test of D14 falsely reported "no signal". Measuring the
    voltage (`analogReadMilliVolts`) showed 3.1 V, i.e. the receiver was powered and fine.
  - The Mac once stopped seeing the board until it was plugged into a different
    port/cable again.
- Result: the receiver captures the remote. Only **Power** sends IR (and in a
  non-standard format); everything else on this remote is Bluetooth. Details in
  [ir-notes.md](ir-notes.md).

**Next:** build the sending side. An IR LED driven by a PN2222 transistor, then a
loopback test (our LED → our receiver), then send SAMSUNG32 Power and the discrete
HDMI codes to the real TV.

## Dec 10, 2026: IR sender works (loopback test passes)
- Built the sending side on the breadboard (rows 20–23):
  - PN2222 transistor: E → c20, B → c21, C → c22 (flat side facing you: E, B, C).
  - 1K resistor across the groove e21–f21 (ESP32 D4 → base).
  - IR LED: short leg a22 (to collector), long leg a23.
  - 100 Ω resistor across the groove e23–f23, fed from VIN (5 V), so ~35 mA LED pulses.
  - Wires: blue GND (top row, 2nd pin) → a20; green D4 → j21; orange VIN → j23.
- Kit gotcha: the resistor strips are labeled without units ("100" = 100 Ω, "100K" =
  100,000 Ω). Keep pulled resistors apart; 1K and 100 look nearly identical.
- Flashed [firmware/ir_loopback](../firmware/ir_loopback/ir_loopback.ino): sends a
  harmless Samsung-format test code (`0x111140BF`, made-up address) every 2 s.
  The on-board receiver decoded **every** send as `SAMSUNG 0x111140BF`.

**Next:** take the rig to the TV and try the real codes: Power `E0E040BF`, then the
discrete HDMI codes (values still to confirm from the published code set).

## Dec 10, 2026: first command works on the real TV
- Added [firmware/ir_remote](../firmware/ir_remote/ir_remote.ino) (sends a Samsung code
  when the Mac writes `SEND <hex>`) and [tools/send.py](../tools/send.py) (Mac helper:
  `python3 tools/send.py E0E040BF`). The on-board receiver echoes `HEARD …` as proof
  the LED fired.
- **SAMSUNG32 Power `E0E040BF` turns the 2025 TV off and on.** Classic IR codes work
  on this panel even though its own remote is Bluetooth.
- Aiming lessons (three misses before it worked):
  - The IR sensor is in the small **"SAMSUNG" tab hanging below the screen**, off-center,
    not the middle of the bottom edge.
  - The LED must point straight at it; pointed upward it misses even at 6 inches.
  - The soundbar blocks the bottom edge, so the final box must sit where it can see the
    tab (or the LED goes on a lead near the tab).
- Bug fixed: one attempt fired Power dozens of times (stale/unexpected serial input).
  The firmware now only sends on an exact `SEND ` line, and the helper flushes old
  serial data first.

**Next:** test discrete HDMI1 `E0E09768`, HDMI2 `E0E07D82`, HDMI4 `E0E0A35C`
(HDMI1/2 match a published Samsung table; HDMI3/4 unconfirmed).

## Dec 10, 2026: Phase 1 goal met: one-press input switching works
- Sent the discrete codes at the TV's sensor tab:
  - **HDMI1 `E0E09768`**: switched straight to HDMI1, even from the Home screen.
  - **HDMI2 `E0E07D82`**: switched straight to HDMI2.
  - **HDMI4 `E0E0A35C`**: switched straight to HDMI4 (the uncertain one; it works).
- No on-screen source menu, no navigation: one IR code = one input. The macro fallback
  isn't needed. Codes recorded in [ir-notes.md](ir-notes.md).

**Next:** turn the breadboard into the real thing: three push buttons (HDMI1/2/4) on the
ESP32 so it works without the Mac, powered from a USB charger, placed where the LED can
see the sensor tab. Then Phase 2 (brightness).
