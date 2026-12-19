/* Minimal host mock of the Flipper canvas API for previewing art.c */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct Canvas Canvas;
typedef enum { ColorWhite = 0, ColorBlack = 1, ColorXOR = 2 } Color;
typedef enum { FontPrimary, FontSecondary, FontKeyboard, FontBigNumbers } Font;
typedef enum { AlignLeft, AlignRight, AlignTop, AlignBottom, AlignCenter } Align;
void canvas_draw_dot(Canvas* c, int32_t x, int32_t y);
void canvas_draw_line(Canvas* c, int32_t x1, int32_t y1, int32_t x2, int32_t y2);
void canvas_draw_circle(Canvas* c, int32_t x, int32_t y, size_t r);
void canvas_draw_disc(Canvas* c, int32_t x, int32_t y, size_t r);
void canvas_set_color(Canvas* c, Color color);
void canvas_set_font(Canvas* c, Font font);
void canvas_draw_str_aligned(Canvas* c, int32_t x, int32_t y, Align h, Align v, const char* s);
