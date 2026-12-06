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
