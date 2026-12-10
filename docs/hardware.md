# Hardware: the IR controller build

Parts for Phase 1 of the external-controller plan (see [plan.md](plan.md)): a small
ESP32 box with physical buttons that sends the TV's IR commands, so the TV's own UI
stays out of the way. Everything lives on a breadboard — **no soldering needed** to get
it working. Fully offline; nothing here touches the TV's settings.

## Parts list
All three are enough to build and test the input switcher. Prices are approximate —
verify at checkout (Amazon drifts).

| Part | What it's for | Approx. price |
|------|---------------|---------------|
| **ESP32-WROOM-32 dev board, USB-C** (2-pack) | The brain. Reads/sends IR codes. USB-C so it plugs straight into a USB-C Mac/charger; 2-pack gives a spare. | ~$15 |
| **940nm IR emitter + VS1838B receiver kit** | Receiver *captures* codes off the Samsung remote; LED *sends* them. Standard 5mm parts — driven by a transistor they reach across a room. | ~$7 |
| **Electronics Fun Kit (breadboard, 235 pcs)** | Breadboard, jumper wires, push buttons (for the inputs), PN2222 transistors (drive the IR LED; equivalent to 2N2222), resistors, LEDs. | ~$10 |

**Rough total: ~$32.** Well under the project budget.

## Notes & gotchas
- **USB-C, not micro-USB.** The one spec to double-check on the ESP32 board — micro-USB
  boards would need a different cable.
- **Cable:** a USB-C-to-USB-C **data** cable (not charge-only). Gotcha found on day one:
  Apple's default USB-C cable powered the board (red light on) but the Mac never saw it;
  a third-party Thunderbolt cable worked. If the red light is on but no
  `/dev/cu.usbserial-*` port appears, swap the cable first.
- **Driver:** none needed. macOS's built-in driver handles the CP2102 chip; the board
  shows up as `/dev/cu.usbserial-0001`.
- **Power:** the ESP32 runs off its USB-C port (Mac, charger, or power bank). The Fun
  Kit's power module is not needed (it wants a separate 9V adapter).
- **IR LED range:** if range is ever weak, gang two LEDs or swap in a stronger one
  (e.g. TSAL6200); no re-order of the board needed.
- **Soldering** is only for a later permanent enclosure, not for the working prototype.

## Not needed
- No HDMI cables (that was the dropped streaming-box idea).
- No separate Wi-Fi IR blaster (a Broadlink). The ESP32 both learns and sends IR, so it
  replaces that device — and avoids adding a cloud gadget to an offline project.
