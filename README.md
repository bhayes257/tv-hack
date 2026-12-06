# tv-hack

Experiments in making a 2025 Samsung Tizen smart TV behave like a fast, simple "dumb" TV:
quick access to inputs and settings, no ads or clutter, and ideally no internet connection.

## Status
Planning. See [docs/plan.md](docs/plan.md) for the approach options and hardware list.

## Ground rules
- Don't commit device identifiers (serial numbers, MAC addresses, IPs, auth tokens).
- Prefer reversible changes. Nothing here should risk bricking the TV.

## Layout
- `docs/` – plan, research notes, and findings
  - [`plan.md`](docs/plan.md) – approach and options
  - [`hardware.md`](docs/hardware.md) – parts list for the IR controller
  - [`ir-notes.md`](docs/ir-notes.md) – Samsung IR protocol, codes, and the control plan
  - [`progress.md`](docs/progress.md) – running log
- `notes/` – scratch notes (`notes/private/` is gitignored)
