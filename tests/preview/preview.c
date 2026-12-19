/* Renders every die to a PBM so the line art can be checked on a PC. */
#include "gui/canvas.h"
#include "../../art.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W 128
#define H 64
struct Canvas { uint8_t px[H][W]; Color color; };

static void put(Canvas* c, int32_t x, int32_t y) {
    if(x < 0 || y < 0 || x >= W || y >= H) return;
    c->px[y][x] = c->color == ColorXOR ? !c->px[y][x] : (c->color == ColorBlack);
}
void canvas_draw_dot(Canvas* c, int32_t x, int32_t y) { put(c, x, y); }
void canvas_draw_line(Canvas* c, int32_t x1, int32_t y1, int32_t x2, int32_t y2) {
    int32_t dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1, dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1, e = dx + dy;
    for(;;) {
        put(c, x1, y1);
        if(x1 == x2 && y1 == y2) break;
        int32_t e2 = 2 * e;
        if(e2 >= dy) { e += dy; x1 += sx; }
        if(e2 <= dx) { e += dx; y1 += sy; }
    }
}
static void circ(Canvas* c, int32_t x0, int32_t y0, int32_t r, bool fill) {
    for(int32_t y = -r; y <= r; y++)
        for(int32_t x = -r; x <= r; x++) {
            int32_t d = x * x + y * y;
            if(fill ? d <= r * r + r : (d <= r * r + r && d >= r * r - r)) put(c, x0 + x, y0 + y);
        }
}
void canvas_draw_circle(Canvas* c, int32_t x, int32_t y, size_t r) { circ(c, x, y, (int32_t)r, false); }
void canvas_draw_disc(Canvas* c, int32_t x, int32_t y, size_t r) { circ(c, x, y, (int32_t)r, true); }
void canvas_set_color(Canvas* c, Color color) { c->color = color; }
void canvas_set_font(Canvas* c, Font f) { (void)c; (void)f; }
/* 3x5 digit font approximating FontSecondary placement */
static const char* glyph(char ch) {
    switch(ch) {
    case '0': return "111101101101111"; case '1': return "010110010010111";
    case '2': return "111001111100111"; case '4': return "101101111001001";
    case '8': return "111101111101111"; case '%': return "101001010100101";
    default: return "000000000000000";
    }
}
void canvas_draw_str_aligned(Canvas* c, int32_t x, int32_t y, Align h, Align v, const char* s) {
    int32_t w = (int32_t)strlen(s) * 4 - 1;
    if(h == AlignCenter) x -= w / 2;
    if(v == AlignCenter) y -= 2;
    for(; *s; s++, x += 4) {
        const char* g = glyph(*s);
        for(int r = 0; r < 5; r++) for(int k = 0; k < 3; k++) if(g[r * 3 + k] == '1') put(c, x + k, y + r);
    }
}

int main(int argc, char** argv) {
    static Canvas c;
    memset(&c, 0, sizeof(c));
    c.color = ColorBlack;
    const uint8_t sides[] = {2, 4, 6, 8, 10, 12, 20, 100};
    float rot = argc > 1 ? (float)atof(argv[1]) : 0.0f;
    int32_t r = argc > 2 ? atoi(argv[2]) : 14;
    if(r > 15) {
        /* Big icons: two per screen, pick the pair with argv[3] (0..3) */
        int pair = argc > 3 ? atoi(argv[3]) : 0;
        for(int i = 0; i < 2; i++) art_die(&c, sides[pair * 2 + i], 32 + i * 64, 32, r, rot);
    } else {
        for(int i = 0; i < 8; i++) art_die(&c, sides[i], 16 + (i % 4) * 32, 16 + (i / 4) * 32, r, rot);
    }
    printf("P1\n%d %d\n", W, H);
    for(int y = 0; y < H; y++) { for(int x = 0; x < W; x++) printf("%d ", c.px[y][x]); printf("\n"); }
    return 0;
}
