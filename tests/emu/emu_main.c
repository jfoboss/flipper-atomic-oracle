/*
 * Renders every screen of the app to PBM files using the real fonts.
 * Usage: emu <outdir>
 */
#include "../../atomic_oracle.c"

Canvas* emu_canvas_alloc(void);
int emu_canvas_pixel(Canvas* c, int x, int y);

static Canvas* canvas;
static const char* outdir;

static void shot(App* app, const char* name) {
    draw_callback(canvas, app);
    char path[256];
    snprintf(path, sizeof(path), "%s/%s.pbm", outdir, name);
    FILE* f = fopen(path, "w");
    if(!f) {
        perror(path);
        exit(1);
    }
    fprintf(f, "P1\n128 64\n");
    for(int y = 0; y < 64; y++) {
        for(int x = 0; x < 128; x++) fputc(emu_canvas_pixel(canvas, x, y) ? '1' : '0', f);
        fputc('\n', f);
    }
    fclose(f);
}

static App* fresh(void) {
    static App app;
    memset(&app, 0, sizeof(app));
    settings_default(&app.settings);
    app.tim2_owned = true;
    app.start_ms = emu_tick - 120000;
    app.secs_elapsed = 120;
    app.cpm = 24;
    app.usvh = 24 * tubes[0].usv_per_cpm;
    app.needle = (log10f(app.usvh) + 2.0f) / 4.0f;
    app.dose_usv = 0.0065f;
    app.total_ticks = 48;
    app.last_tick_ms = emu_tick - 300;
    for(int i = 0; i < GRAPH_BUCKETS; i++) app.graph[i] = (uint16_t)((i * 7 + (i * i) % 5) % 4);
    app.frame = 9; /* blinking elements visible */
    app.dice_idx = 2;
    return &app;
}

int main(int argc, char** argv) {
    outdir = argc > 1 ? argv[1] : ".";
    canvas = emu_canvas_alloc();
    srand(1);
    App* a;

    a = fresh();
    a->screen = ScreenBoot;
    a->screen_since = emu_tick - 3000;
    shot(a, "01_boot");

    a = fresh();
    a->screen = ScreenMenu;
    shot(a, "02_menu");

    a = fresh();
    a->screen = ScreenGeiger;
    shot(a, "03_rad_monitor");

    a = fresh();
    a->screen = ScreenOracle;
    shot(a, "04_oracle_idle");

    a = fresh();
    a->screen = ScreenOracle;
    job_start(a, 2);
    a->job_decays = 1;
    a->spin = 20;
    a->tick_flash_until = emu_tick + 50;
    shot(a, "05_oracle_harvest");

    a = fresh();
    a->screen = ScreenOracle;
    job_start(a, 2);
    a->phase = PhaseReveal;
    a->reveal_start = emu_tick - 300;
    shot(a, "06_oracle_reveal");

    a = fresh();
    a->screen = ScreenOracle;
    job_start(a, 2);
    a->phase = PhaseResult;
    a->result = 1;
    a->job_decays = 3;
    a->job.raw_bits = 1;
    shot(a, "07_oracle_yes");
    a->result = 0;
    a->job_decays = 1;
    shot(a, "08_oracle_no");

    static const char* const dnames[] = {"d2", "d4", "d6", "d8", "d10", "d12", "d20", "d100"};
    for(int i = 0; i < (int)DICE_COUNT; i++) {
        char name[32];
        a = fresh();
        a->screen = ScreenDice;
        a->dice_idx = (uint8_t)i;
        snprintf(name, sizeof(name), "10_die_%s_idle", dnames[i]);
        shot(a, name);
        job_start(a, dice_sides[i]);
        a->job_decays = 5;
        a->job.bits_have = 1;
        a->spin = 35;
        snprintf(name, sizeof(name), "11_die_%s_harvest", dnames[i]);
        shot(a, name);
        a->phase = PhaseResult;
        a->result = dice_sides[i] - 1 - (dice_sides[i] > 2 ? 1 : 0);
        a->job_decays = 9;
        a->job.raw_bits = 4;
        snprintf(name, sizeof(name), "12_die_%s_result", dnames[i]);
        shot(a, name);
    }

    a = fresh();
    a->screen = ScreenSettings;
    a->settings_sel = 4;
    shot(a, "20_settings");

    a = fresh();
    a->screen = ScreenTest;
    job_start(a, 6);
    static const uint32_t hist[6] = {10, 7, 14, 11, 5, 16};
    memcpy(a->test_hist, hist, sizeof(hist));
    a->test_rolls = 63;
    a->test_bits[0] = 120;
    a->test_bits[1] = 132;
    shot(a, "21_self_test");
    return 0;
}
