# Plan: use a 2025 Samsung Tizen TV as a plain display

## What I actually want
The TV is used **only** as a display for a few HDMI sources. Its own software is in
the way: it throws me around menus, and every few months it interrupts to complain
about having no Wi-Fi (the Wi-Fi has been off for a long time; it's faster, but the
software is still hostile). The goal is to touch the TV's UI as little as possible.

Priorities, in order:
1. **Switch inputs fast** — one press per source, no on-screen source list.
2. **Adjust brightness** without digging through menus (nice-to-have).
3. Volume is fine from the button on the TV; no need to solve it.

### The input layout
There are 4 HDMI ports, but only 3 are ever *switched to*:
- HDMI1, HDMI2, HDMI4 — the three video sources I actually swap between.
- HDMI3 — permanently the soundbar over ARC. ARC audio passes through no matter
  which video input is showing, so HDMI3 never needs a "switch to" button.

So the daily job is really a 3-way input switch.

## The approach: control the TV from the outside
The input picker and the picture menu are the TV's low-level on-screen displays, not
the Smart Hub app layer — so removing apps/ads (what a debloat or root would do)
wouldn't change the part that frustrates me. The fix is to take the TV's UI out of the
loop by sending its commands from an external controller (the "Harmony idea", but
Harmony itself was discontinued in 2021, so build/borrow the equivalent).

### Phase 1 — one-press input switching (the real win)
Samsung TVs accept **discrete IR codes** that jump straight to a specific input with a
single press (no source menu, no OSD scrolling). Fully offline, zero risk to the TV,
nothing changed on the TV itself. Three buttons: HDMI1, HDMI2, HDMI4.
- Unknown to test on the actual panel: whether a discrete **HDMI4** code works
  (HDMI1/HDMI2 are reliable across models; HDMI4 is model-dependent).

### Phase 2 — brightness (harder, optional)
There is **no** discrete "set brightness" IR code — brightness is a menu setting. Two
ways to reach it, both with trade-offs:
- **IR macro:** a recorded button sequence that walks the menu and nudges the slider.
  Works, but briefly flashes the OSD and is fragile if Samsung changes the menu.
- **Isolated-LAN network control** (`samsungtvws` over WebSocket): can set picture
  values more directly, but re-introduces networking that I'm happy to be without.

Plan: get Phase 1 solid, prototype the brightness macro, and only consider the network
route if the macro isn't good enough.

### Hardware to build/buy (verify prices at purchase time)
| Item | Role | Rough price (Dec 2026) | Notes |
|------|------|------------------------|-------|
| Broadlink RM4 mini | Capture + test discrete IR codes; optional phone control | ~$26 (US ~$26–42) | Itself a Wi-Fi/cloud gadget — ironic for an offline project, so treat as a test tool, not the final device. |
| ESP32 + IR LED + 3–4 pushbuttons | **The real build:** an offline physical-button box | ~$10–15 in parts | Dedicated buttons, instant, no phone, no network. A coding/maker project to do together. |
| Flipper Zero | Alternative capture/send IR handheld | ~$170 | Fun but overkill for this. |
| Learning universal remote (One For All, etc.) | No-code physical alternative | ~$15–30 | Can store discrete codes; no build, less flexible. |

## Options considered (and why we're not doing most of them)
| # | Approach | Verdict |
|---|----------|---------|
| A | Configure as a "dumb TV" in settings | **Skip as the fix.** Doesn't remove the menu-wrangling or the Wi-Fi nag; already mostly done by being offline. |
| B | External streaming box + launcher | **Out of scope.** Streaming is already handled by the Apple TV; not the problem. |
| C | **External controller (IR, + optional LAN)** | **Chosen.** Targets the actual pain, offline, reversible, no brick risk. |
| D | Developer mode + sideloaded web app | Skip. Can't replace the system home screen; needs network; unreliable on this generation. |
| E | Root / custom firmware | Skip. Now *technically possible* on some 2025/2026 models via Developer-Mode SDB injection, but: (1) it changes the app layer, not the input/picture OSD I actually use; (2) boot persistence is not possible on this generation without an external re-injector; (3) needs the TV networked again; (4) brick/warranty risk. High cost, ~zero payoff for my goal. The one thing it *would* fix is the Wi-Fi nag — not worth it. |

## To confirm on the actual TV
- Whether a discrete **HDMI4** IR code works on this panel.
- Which exact discrete codes HDMI1/HDMI2 respond to (capture from the real remote).
- Whether a brightness IR macro is stable enough to live with.
- Current prices at purchase time (per my rule to verify before buying).

## Details in their own docs
- [hardware.md](hardware.md) — the parts list for the ESP32 IR box.
- [ir-notes.md](ir-notes.md) — Samsung IR protocol, known codes, and the two-tier plan.

## Next steps
1. Capture/identify discrete HDMI1/2/4 IR codes and confirm each switches the TV
   directly (using a borrowed/cheap IR tool to test before committing to a build).
2. Design the ESP32 button box (3 input buttons; maybe brightness +/- later).
3. Prototype a brightness macro and decide if Phase 2 stays IR-only or adds LAN.
