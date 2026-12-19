# ☢ Atomic Oracle

**English** | [Русский](README.ru.md)

[![CI](https://github.com/jfoboss/flipper-atomic-oracle/actions/workflows/ci.yml/badge.svg)](https://github.com/jfoboss/flipper-atomic-oracle/actions/workflows/ci.yml) [![Release](https://img.shields.io/github/v/release/jfoboss/flipper-atomic-oracle)](https://github.com/jfoboss/flipper-atomic-oracle/releases/latest)

Flipper Zero app for the GPIO Geiger counter module: a radiation monitor and an "atomic oracle" with true randomness from radioactive decay, in a retro wasteland-terminal style.

A radiation monitor and a true random number generator in one app:

- **Analog rad meter** with a log scale, a ~2 minute history graph and session dose
- **Yes/No oracle:** the trefoil spins up with every particle, the screen dissolves into static, the LED cycles colours, and the answer appears in big CRT-dot letters
- **Polyhedral dice** D2–D100, each with its own wireframe icon
- **Honest randomness:** 64 MHz hardware timer, only decays after you press OK, von Neumann extraction, no face bias
- **SELF-TEST** to check the dice yourself: bit balance, histogram, χ²

## Features

| Screen | What it does | Buttons |
|---|---|---|
| **RAD MONITOR** | CPM, µSv/h, analog gauge (log scale 0.01–100 µSv/h), ~2 minute history graph, session dose, status SAFE / ELEVATED / HIGH / DANGER | ◀▶ tube type, ▲▼ clicks on/off, OK reset |
| **YES / NO** | Think of a question and press OK. The oracle harvests entropy from decays, blinks the LED and answers **YES — DO IT.** or **NO — NOT NOW.** | OK ask, Back cancel |
| **ATOMIC DIE** | D2, D4, D6, D8, D10, D12, D20, D100, each with its own polyhedron icon. A D6 result is shown as a face with pips | ◀▶ pick a die, OK roll |
| **SELF-TEST** (in Settings) | Rolls a D6 non-stop and shows the share of ones among bits, a face histogram and a χ² test (a fair die stays below 11.07 in 95% of runs; meaningful from 60 rolls) | OK reset, Back exit |
| **SETTINGS** | Tube (J305, M4011, SBM-20, SI-29BG), clicks, LED, vibro, entropy mode, SELF-TEST. Saved to the SD card | ▲▼ item, ◀▶/OK value |

The LED blinks on every particle (green / yellow / red by radiation level, yellow while harvesting entropy). While the answer is revealed it cycles colours, then stays green (YES / a die result) or red (NO).

## Where the randomness comes from

Every pulse on pin A7 gets a timestamp in the interrupt from the 32-bit hardware timer TIM2 (64 MHz). While the app is open, Flipper does not enter deep sleep, so the timer runs continuously and timestamps are real time. Only decays that happen **after** you press OK count.

- **PURE** (default): von Neumann method. Take two adjacent, non-overlapping intervals between decays: t1 < t2 → 0, t1 > t2 → 1, equal ones are dropped. Independent of the interval distribution and source activity, no bias. 1 bit per 2 decays.
- **TURBO**: 4 bits from the middle of the interval length in timer ticks (bits 2–5). Intervals spread over hundreds of millions of ticks, so these bits are uniform. 4 bits per decay.

A number of the right width is assembled from bits and checked: if it is out of range (say, 7 on a D6), it is discarded and drawn again (rejection sampling, no modulo bias). The result screen shows how many decays and bits went into it.

On natural background (J305: roughly 15–30 CPM) in PURE mode a yes/no answer takes about 5–15 seconds, a D20 about a minute. For faster answers, switch to TURBO or bring a source closer.

## Hardware

### Compatible modules

- [Geiger Counter for Flipper Zero (board by @Kasiin)](https://aliexpress.com/item/1005010682209908.html) on AliExpress, **J305** tube (the app's default), [maker's instructions](http://kasiin.cn/archives/15.html). Tested by the author.
- Other modules with the pulse output on **A7** should work too. If you have a different module and it works (or doesn't), please open an issue.

### Connection

- Geiger counter module with the pulse output on **A7** (active low, falling-edge interrupt).
- The app turns on **5V** on the GPIO header and turns it off on exit if it was the one that turned it on.
- The CPM → µSv/h conversion depends on the tube and is approximate. This is not a dosimeter for safety decisions.

## Install

Download the `.fap` from the [latest release](https://github.com/jfoboss/flipper-atomic-oracle/releases/latest) and copy it with qFlipper to `SD Card/apps/GPIO/`.

## Build

```bash
pip install ufbt
```

```bash
ufbt update --channel=release
```

```bash
ufbt
```

The result is `dist/atomic_oracle.fap`. To run it right away on a connected Flipper:

```bash
ufbt launch
```

## Tests

The randomness logic (`oracle_core.c`) has no firmware dependencies and is tested on a PC: edge cases plus simulated decays (200,000 rolls per mode, χ² and bit balance checks).

```bash
make test
```

## Screen emulator

`make screens` renders every screen of the app on a PC with the same u8g2 library and fonts as the firmware (sources are fetched from `flipperzero-firmware`). Images and a contact sheet `sheet.png` go to `build/screens/`. CI attaches them to every PR as the `screens` artifact, so the layout can be reviewed without a Flipper.

## Development and releases

- Changes go through pull requests to `main`. Every PR runs the tests and builds against the release and rc SDKs (`.github/workflows/ci.yml`); the built `.fap` is in the run artifacts.
- **Release** (`.github/workflows/release.yml`) runs after a PR is merged into `main` and from the **Run workflow** button in the Actions tab. It publishes only if `fap_version` from `application.fam` has no tag yet: bump the version and add a `vX.Y:` entry at the top of `docs/changelog.md`. That entry becomes the release notes, and the `.fap` is attached.

## Publishing to the Flipper Apps Catalog

See [docs/CATALOG.md](docs/CATALOG.md) (in Russian).

## Credits

Inspired by [Geiger Counter](https://github.com/nmrr/flipperzero-geigercounter) and [Atomic Dice Roller](https://github.com/nmrr/flipperzero-atomicdiceroller) by nmrr. The code is written from scratch.

## License

MIT
