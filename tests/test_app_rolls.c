/*
 * Single rolls through the app's own job_start() and process_tick(): the key
 * is pressed at a random moment between decays, one answer is taken, repeat.
 * SELF-TEST and test_oracle_core.c roll non-stop from one start, so they do
 * not see a bias in the first bit after the press. Build and run: make test
 */
#include "../atomic_oracle.c"

uint32_t emu_tick = 0;
uint32_t furi_get_tick(void) {
    return emu_tick;
}

static uint64_t rng_state = 0x9E3779B97F4A7C15ull;
static double rng_unit(void) {
    uint64_t z = (rng_state += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    return ((z >> 11) + 0.5) * (1.0 / 9007199254740992.0);
}
/* Seconds to the next decay, or an idle pause, with the given mean. */
static double wait_s(double mean) {
    return -log(rng_unit()) * mean;
}

static double now_s;

static void decay(App* app) {
    emu_tick = (uint32_t)(uint64_t)(now_s * 1000.0);
    process_tick(app, (uint32_t)(uint64_t)(now_s * TIMER_HZ), emu_tick);
}

static int single_rolls(const char* name, uint8_t entropy, uint32_t sides, float limit) {
    enum { ROLLS = 100000 };
    const double mean = 60.0 / 25.0; /* 25 CPM background */
    static App app;
    uint32_t hist[100] = {0};

    memset(&app, 0, sizeof(app));
    settings_default(&app.settings);
    app.settings.led = false;
    app.settings.clicks = false;
    app.settings.entropy = entropy;
    app.tim2_owned = true;
    app.screen = sides == 2 ? ScreenOracle : ScreenDice;
    now_s = 0;
    double next = wait_s(mean);

    for(int i = 0; i < ROLLS; i++) {
        /* The user thinks for a while; decays keep coming between rolls. */
        double press = now_s + 1.0 + wait_s(5.0);
        app.phase = PhaseIdle;
        while(next < press) {
            now_s = next;
            decay(&app);
            next = now_s + wait_s(mean);
        }
        now_s = press;
        job_start(&app, sides);
        while(app.phase == PhaseHarvest) {
            now_s = next;
            decay(&app);
            next = now_s + wait_s(mean);
        }
        hist[app.result]++;
    }

    float chi2 = oracle_chi2_uniform(hist, sides);
    printf("  %-28s rolls %d chi2 %8.2f (limit %.1f) first/last face %.3f/%.3f\n", name, ROLLS,
           (double)chi2, (double)limit, hist[0] / (double)ROLLS, hist[sides - 1] / (double)ROLLS);
    if(chi2 < limit) return 0;
    fprintf(stderr, "FAIL: %s is biased\n", name);
    return 1;
}

int main(void) {
    /* Critical values at p = 0.001 */
    int failures = 0;
    failures += single_rolls("PURE yes/no, single", EntropyPure, 2, 10.8f);
    failures += single_rolls("PURE D6, single", EntropyPure, 6, 20.5f);
    failures += single_rolls("PURE D20, single", EntropyPure, 20, 43.8f);
    failures += single_rolls("TURBO D6, single", EntropyTurbo, 6, 20.5f);
    if(failures) return 1;
    printf("App roll tests passed\n");
    return 0;
}
