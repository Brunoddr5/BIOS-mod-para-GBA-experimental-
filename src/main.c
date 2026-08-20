#include <stdint.h>

#define REG_DISPCNT (*(volatile uint16_t*)0x04000000)
#define REG_VCOUNT  (*(volatile uint16_t*)0x04000006)
#define VRAM        ((volatile uint16_t*)0x06000000)

#define MODE3       0x0003
#define BG2_ENABLE  0x0400
#define WIDTH       240
#define HEIGHT      160

static inline void wait_vblank(void) {
    while (REG_VCOUNT >= 160) {}
    while (REG_VCOUNT < 160) {}
}

static inline uint16_t rgb15(int r, int g, int b) {
    return (uint16_t)((r & 31) | ((g & 31) << 5) | ((b & 31) << 10));
}

static void clear(uint16_t c) {
    for (int i = 0; i < WIDTH * HEIGHT; ++i)
        VRAM[i] = c;
}

static void rect(int x, int y, int w, int h, uint16_t c) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > WIDTH)  w = WIDTH - x;
    if (y + h > HEIGHT) h = HEIGHT - y;
    if (w <= 0 || h <= 0) return;

    for (int yy = 0; yy < h; ++yy) {
        volatile uint16_t *p = VRAM + (y + yy) * WIDTH + x;
        for (int xx = 0; xx < w; ++xx) p[xx] = c;
    }
}

/* Tiny procedural pixel-art chick. */
static void chick(int cx, int cy, int sitting) {
    const uint16_t yellow = rgb15(31, 26, 2);
    const uint16_t orange = rgb15(31, 12, 0);
    const uint16_t black  = rgb15(2, 2, 2);
    const uint16_t white  = rgb15(31, 31, 31);

    int body_y = cy + (sitting ? 6 : 0);

    rect(cx - 15, body_y - 12, 30, 25, yellow);
    rect(cx - 10, body_y - 19, 20, 10, yellow);
    rect(cx + 8, body_y - 15, 7, 5, yellow);
    rect(cx - 18, body_y - 6, 7, 13, yellow);

    /* eyes */
    rect(cx - 6, body_y - 16, 3, 3, black);
    rect(cx + 6, body_y - 16, 3, 3, black);

    /* beak */
    rect(cx - 3, body_y - 10, 6, 4, orange);

    if (!sitting) {
        rect(cx - 12, body_y + 13, 6, 8, orange);
        rect(cx + 6, body_y + 13, 6, 8, orange);
    } else {
        rect(cx - 14, body_y + 12, 11, 5, orange);
        rect(cx + 3, body_y + 12, 11, 5, orange);
    }

    /* small wing highlight */
    rect(cx - 13, body_y - 2, 8, 8, white);
}

static void worm(int x, int y, int length) {
    const uint16_t red = rgb15(25, 5, 2);
    const uint16_t dark = rgb15(12, 2, 1);

    for (int i = 0; i < length; ++i) {
        int yy = y + ((i & 3) == 1 ? 2 : 0);
        rect(x + i * 3, yy, 4, 4, (i & 1) ? red : dark);
    }
}

static void ground(void) {
    const uint16_t dirt = rgb15(14, 7, 2);
    const uint16_t grass = rgb15(4, 20, 3);
    rect(0, 126, WIDTH, 4, grass);
    rect(0, 130, WIDTH, 30, dirt);
}

static void frame(int phase) {
    const uint16_t sky = rgb15(20, 27, 31);
    clear(sky);
    ground();

    int cx = 120;
    int cy;

    if (phase < 50) {
        cy = 93;
        chick(cx, cy, 0);
        worm(135, 128, 8);
    } else if (phase < 100) {
        cy = 93;
        chick(cx, cy, 0);
        /* worm gradually pulled upward */
        int rise = phase - 50;
        worm(135, 128 - rise / 2, 8);
    } else if (phase < 125) {
        cy = 93 + (phase - 100) / 2;
        chick(cx, cy, 0);
        worm(135, 103, 8);
    } else {
        cy = 105;
        chick(cx, cy, 1);
        worm(135, 103, 8);
    }
}

int main(void) {
    REG_DISPCNT = MODE3 | BG2_ENABLE;

    for (int phase = 0; phase < 150; ++phase) {
        wait_vblank();
        frame(phase);
    }

    /* Hold the final frame. */
    while (1) {
        wait_vblank();
        frame(149);
    }
}
