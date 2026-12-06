# Plan: simplify a 2025 Samsung Tizen TV

## What I actually want
1. TV turns on straight to my main HDMI input, fast.
2. One-press access to inputs and a few settings (picture mode, sound output).
3. No ads, no home-screen clutter, ideally no internet.
4. Streaming handled by something I control.

## Approach options (least risk → most risk)

| # | Approach | Effort | Risk | Needs network? | Notes |
|---|----------|--------|------|----------------|-------|
| A | **Configure as a "dumb TV"** in settings | Low | None | No | Power-on to last/specific HDMI, rename/hide inputs, Anynet+ (HDMI-CEC), disable auto-launch, ads, and Smart Hub suggestions, then take the TV offline. |
| B | **External streaming box + custom launcher** | Low–Med | None | Box only | TV stays offline; Apple TV or a Google TV box does streaming. On Google TV, a replacement launcher (e.g. Projectivy) gives a fully custom home screen. |
| C | **Custom remote over the local network** | Medium | Low | LAN only (can block internet) | TV exposes a local WebSocket remote API (port 8001/8002). A small Python script or web page on the Mac/iPhone can switch inputs, launch apps, send keys. Fun coding project; fully reversible. |
| D | **Tizen developer mode + sideloaded web app** | High | Low–Med | LAN | Build a Tizen web app (HTML/JS) as a custom launcher, install via Tizen Studio / `sdb`. Reported unreliable on 2025 models; it can't replace the system home screen. |
| E | **Root / custom firmware** | Very high | **High** (brick, warranty) | — | Public root exploits target older Tizen versions; not recommended. Research only. |

**Recommendation:** Do A first (an evening), then B for streaming, then C as the
real "hack" project for learning. Treat D as a stretch goal and skip E.

## Hardware shopping list (verify prices before buying)

| Item | Needed for | Must-have? | Notes |
|------|-----------|------------|-------|
| Ultra High Speed HDMI cable (certified, 48 Gbps) | B | Yes (if box) | Needed for 4K120 / eARC. Short length (3–6 ft). |
| Streaming box: Apple TV 4K *or* Google TV Streamer / onn 4K Pro | B | Yes (for B) | Apple TV fits the iPhone/iPad ecosystem; Google TV allows a custom launcher. |
| USB thumb drive (USB-A, 16–64 GB, FAT32/exFAT) | A, D | Nice to have | Offline firmware updates (download from Samsung on the Mac, install via USB so the TV never goes online), plus playing local media. |
| USB-C to USB-A adapter | — | If drive is USB-A | MacBook Air has only USB-C ports. |
| Ethernet cable (Cat6) | C, D | Optional | Wired LAN is more reliable for the remote API and developer mode than Wi-Fi. |
| Router feature or cheap travel router | C, D | Optional | Lets the TV reach the Mac on a LAN with internet blocked (parental controls/firewall rule or a separate isolated network). |

No special cables or serial adapters are needed unless we pursue option E.

## Next steps
1. Option A checklist: walk through the TV settings together and record what was changed in `docs/settings-log.md`.
2. Decide on a streaming box (Apple TV vs Google TV).
3. Option C spike: on the Mac, set up a Python venv, use the `samsungtvws` library to pair with the TV and switch inputs.

## To confirm
- Exact menu names on the 2025 Tizen version (they change each year).
- Whether "power-on to specific input" exists on this model or only "last input" + CEC.
- Current prices for the streaming box and cables.
- Whether developer mode works on the current firmware.
