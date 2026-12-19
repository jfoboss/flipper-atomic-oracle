## Radiation monitor and true random oracle in one app

Atomic Oracle turns the GPIO Geiger counter module into a retro wasteland terminal. It measures background radiation, and it uses the same decays as a **true random number generator**: a yes/no oracle and a set of polyhedral dice. No pseudo-random numbers anywhere in the answers.

## Rad monitor

- **Analog gauge** with a needle on a log scale from 0.01 to 100 uSv/h, heavy ticks in the danger zone
- **CPM** in big digits, **uSv/h**, status SAFE / ELEVATED / HIGH / DANGER (blinks when high)
- **History graph** for the last ~2 minutes and **session dose**
- Geiger **clicks** and an LED blink on every particle, green / yellow / red by level
- Tube presets: J305, M4011, SBM-20, SI-29BG

## Yes / No oracle

Think of a question and press OK. The trefoil spins up with every decay while the oracle **harvests entropy**, then the screen dissolves in static, the LED cycles through colours, and the answer appears in big CRT-dot letters: **YES - DO IT.** or **NO - NOT NOW.** The screen also shows how many decays and bits went into the answer.

## Atomic die

**D2, D4, D6, D8, D10, D12, D20, D100**, each with its own wireframe polyhedron icon. The D6 result is shown as a die face with pips.

## Honest randomness

- Every pulse is timestamped by a **64 MHz hardware timer**, and only decays that happen **after** you press OK count
- **PURE** mode (default): von Neumann comparison of two intervals between decays, unbiased for any source. **TURBO** mode: 4 bits per decay for hot sources or impatient users
- Results use **rejection sampling**, so no die face is favoured
- **SELF-TEST** in Settings rolls a D6 non-stop and shows the bit balance, a face histogram and a chi-square check, so you can verify the dice yourself

## Requirements

A Geiger counter module with its pulse output on **pin A7**. The app turns on 5V on the GPIO header while it runs. The uSv/h conversion is approximate and depends on the tube: this is a toy and a curiosity, not a safety dosimeter.
