v1.2:
Fix biased randomness: timestamp decays with the TIM2 hardware timer in real time instead of the CPU cycle counter, which stops while the CPU sleeps. Add SELF-TEST screen (bit balance, D6 histogram, chi-square). SELF-TEST lives in SETTINGS.

v1.1:
Fix crash on start: release EXTI line 7 from the expansion module service while the app runs.

v1.0:
First release. Rad monitor (CPM, uSv/h, gauge, history graph, session dose), Yes/No oracle and atomic die D2-D100 powered by radioactive decay timing, PURE (von Neumann) and TURBO entropy modes, LED blinkenlights, Geiger clicks, vibration, settings saved to SD card.
